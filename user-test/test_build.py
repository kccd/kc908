"""Small offline tests. These never need production files or a cross compiler."""
import hashlib
import io
from pathlib import Path
import struct
import subprocess
import sys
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

    def test_version_formats(self):
        for version in ('2', '1.2.3', '12.34.56-rc1', '1.0.0+build_2', '9' * 23):
            for prefix in ('', 'v', 'V'):
                self.assertEqual(notice.normalize_version(prefix + version), version)
        for value in ('', 'V', 'vV1', '9' * 24, '1..2', '1.', '.2', '1/2',
                      '1 2', '1\n', '1;echo', '1\x00', '\uff11', '1\\2'):
            with self.subTest(version=value), self.assertRaises(ValueError):
                notice.normalize_version(value)

    def test_github_build_requires_version_and_separate_output(self):
        for args in [[], ['--version', '../bad'], ['--version', '1', '--development'],
                     ['--version', '1', '--output', 'other.kc'],
                     ['--version', '1', '--build-board'], ['--apps']]:
            with self.subTest(args=args):
                proc = subprocess.run(
                    [sys.executable, '-B', str(board.HERE / 'build.py'), '--github'] + args,
                    stdout=subprocess.PIPE, stderr=subprocess.PIPE)
                self.assertEqual(proc.returncode, 2, proc.stderr)

    def test_package_structure(self):
        data = bytearray(notice.HEADER)
        data[:9] = b'LCK\x001.2.3'
        for i, size in enumerate([1024] + [4] * 7):
            struct.pack_into('<II', data, 28 + 8 * i, len(data), size)
            data.extend(bytes(size))
        struct.pack_into('<H', data, 92, notice.checksum(data))
        notice.validate(data, 'v1.2.3')
        with self.assertRaisesRegex(ValueError, 'does not match'):
            notice.validate(data, '1.2.4')
        for bad in (b'', b'V1.2', b'1\x002', b'1' * 24, b'\xff'):
            changed = bytearray(data)
            changed[4:28] = bad.ljust(24, b'\0')
            with self.assertRaises(ValueError):
                notice.validate(changed)
        for offset in (0, 28, 92, notice.HEADER):
            changed = bytearray(data)
            changed[offset] ^= 1
            with self.assertRaises(ValueError):
                notice.validate(changed)
        with self.assertRaises(ValueError):
            notice.validate(data[:-1])

    def test_bilingual_notice_keeps_requested_version(self):
        data = bytearray(notice.HEADER)
        data[:4] = b'LCK\0'
        version = '3.21.0-beta2'
        data[4:28] = version.encode().ljust(24, b'\0')
        for i, size in enumerate([1024] + [4] * 7):
            struct.pack_into('<II', data, 28 + i * 8, len(data), size)
            data.extend(bytes(size))
        struct.pack_into('<H', data, 92, notice.checksum(data))
        src, dst = self.root / 'test.raw', self.root / 'package.kc'
        src.write_bytes(data)
        with patch.object(notice, 'HERE', self.root):
            (self.root / 'notice.en').write_text('New', encoding='utf-8')
            (self.root / 'notice.zh').write_text('\u65b0', encoding='utf-8')
            with self.assertRaises(ValueError):
                notice.update(src, dst, '3.21.1')
            self.assertFalse(dst.exists())
            notice.update(src, dst, version)
        out = dst.read_bytes()
        notice.validate(out, version)
        self.assertEqual(out[4:28], data[4:28])
        self.assertEqual(out[notice.HEADER:notice.HEADER + 3], b'New')
