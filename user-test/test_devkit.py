"""Offline checks for the three development input archives."""
import hashlib
import io
from pathlib import Path
import tarfile
import tempfile
import unittest
from unittest import mock

import devkit


def entries(data, prefix):
    pos = 0
    result = {}
    while pos < len(data):
        header = data[pos:pos + 110]
        if len(header) != 110 or header[:6] != b'070701':
            raise ValueError('Invalid newc header')
        size = int(header[54:62], 16)
        n = int(header[94:102], 16)
        start = pos + 110
        filename = data[start:start+n-1].decode('utf8')
        if not n or data[start+n-1] != 0:
            raise ValueError('Invalid filename')
        start = (start+n+3) & ~3
        pos = (start+size+3) & ~3
        if pos > len(data):
            raise ValueError('Truncated archive')
        if filename == 'TRAILER!!!':
            if prefix or any(data[pos:]):
                raise ValueError('Invalid archive trailer')
            return result
        result[filename.lstrip('./')] = data[start:start+size]
    if not prefix:
        raise ValueError('Missing trailer')
    return result


class DevelopmentInputs(unittest.TestCase):
    def test_inputs_and_sanitized_filesystems(self):
        with tempfile.TemporaryDirectory() as d:
            p = devkit.prepare(Path(d) / 'kit', False)
            fixed = devkit.checksums(devkit.HERE / 'inputs.sha256')
            self.assertEqual(len(devkit.checksums(devkit.HERE / 'arm-deps.sha256')), 1206)
            for item in devkit.FIRMWARE | {'init', 'etc/init.d/update_rootfs.sh'}:
                self.assertEqual(hashlib.sha256((p / item).read_bytes()).hexdigest(),
                                 fixed[item])
            for name in ('base.cpio', 'rootfs.prefix'):
                fs = entries((p / name).read_bytes(), name.endswith('.prefix'))
                self.assertIn(b'root:!:', fs['etc/passwd'])
                self.assertNotIn('etc/kc908/upgrade.key', fs)
                self.assertFalse(any(f.startswith('etc/rc') and 'inetd' in f for f in fs))
                self.assertFalse(any(line.strip() and not line.lstrip().startswith(b'#')
                                     for line in fs.get('etc/inetd.conf', b'').splitlines()))
                self.assertIn(b'iface usb0 inet manual', fs['etc/network/interfaces'])
                self.assertFalse(any(f.endswith(('.nky', '.pem', '.pfx', '.key'))
                                     for f in fs))

    def test_unsafe_member_and_bad_checksum(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d)
            buf = io.BytesIO()
            with tarfile.open(fileobj=buf, mode='w:xz') as arc:
                link = tarfile.TarInfo('stage/file')
                link.type = tarfile.SYMTYPE
                link.linkname = '../../other'
                arc.addfile(link)
            data = buf.getvalue()
            (path / 'a').write_bytes(data)
            for digest in ('0' * 64, hashlib.sha256(data).hexdigest()):
                (path / 'SHA256SUMS').write_text(digest + '  a\n')
                with mock.patch.object(devkit, 'INPUTS', path):
                    with self.assertRaises(ValueError):
                        devkit.unpack(path / 'out', 'a', {'stage/file': '0' * 64})
            self.assertFalse((path / 'out').exists())

    def test_separate_manifest(self):
        self.assertEqual(len(devkit.DEV_KEY), 16)
        self.assertEqual(devkit.dev_digest('init', 'original'), 'original')
        ref = devkit.checksums(devkit.HERE / 'inputs.sha256')['rootfs.prefix']
        self.assertNotEqual(devkit.dev_digest('rootfs.prefix', ref), ref)
