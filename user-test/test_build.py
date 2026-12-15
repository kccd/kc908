"""Small offline tests. These never need production files or a cross compiler."""
import hashlib
import io
from pathlib import Path
import struct
import tarfile
import tempfile
import unittest
from unittest.mock import patch

import board
import notice


class BuildTests(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        self.archive = self.root / board.ARCHIVE
        self.output = self.root / 'board'

    def test_wrong_archive_rejected_before_extraction(self):
        self.archive.write_bytes(b'invalid')
        with self.assertRaisesRegex(ValueError, 'Invalid board archive'):
            board.extract(self.archive, self.output)
        self.assertFalse(self.output.exists())

    def test_reject_traversal_and_links(self):
        for name, kind in [('../outside', tarfile.REGTYPE), ('link', tarfile.SYMTYPE)]:
            with self.subTest(name=name), tempfile.TemporaryDirectory() as tmp:
                with tarfile.open(str(self.archive), 'w:xz') as tar:
                    item = tarfile.TarInfo(name)
                    item.type = kind
                    tar.addfile(item)
                digest = hashlib.sha256(self.archive.read_bytes()).hexdigest()
                with patch.object(board, 'DIGEST', digest), self.assertRaises(ValueError):
                    board.extract(self.archive, Path(tmp) / 'kit')
                self.assertFalse((Path(tmp) / 'outside').exists())

    def test_archive_and_file_integrity(self):
        with tarfile.open(str(self.archive), 'w:xz') as tar:
            item = tarfile.TarInfo('libs/example')
            item.size = 3
            tar.addfile(item, io.BytesIO(b'abc'))
        digest = hashlib.sha256(self.archive.read_bytes()).hexdigest()
        with patch.object(board, 'DIGEST', digest):
            board.extract(self.archive, self.output)
        target = self.output / 'libs/example'
        expected = hashlib.sha256(b'abc').hexdigest()
        board.check(target, expected)
        target.write_bytes(b'123')
        with self.assertRaises(ValueError):
            board.check(target, expected)

    def test_notice_byte_limit(self):
        path = self.root / 'notice.zh'
        with patch.object(notice, 'HERE', self.root):
            path.write_bytes(b'')
            self.assertEqual(notice.notice('zh'), bytes(512))
            path.write_text('测' * 170 + 'a', encoding='utf-8')
            self.assertEqual(len(notice.notice('zh')), 512)
            for invalid in (b'ab\0cd', b'A' * 512):
                path.write_bytes(invalid)
                with self.assertRaises(ValueError):
                    notice.notice('zh')

    def test_package_structure(self):
        data = bytearray(notice.HEADER)
        data[:6] = b'LCK\x0015'
        for i, size in enumerate([1024] + [4] * 7):
            struct.pack_into('<II', data, 28 + 8 * i, len(data), size)
            data.extend(bytes(size))
        struct.pack_into('<H', data, 92, notice.checksum(data))
        notice.validate(data)
        for offset in (4, 28, 92, notice.HEADER):
            changed = bytearray(data)
            changed[offset] ^= 1
            with self.assertRaises(ValueError):
                notice.validate(changed)
        with self.assertRaises(ValueError):
            notice.validate(data[:-1])
