"""Exercise the Qt packer and SDK receiver using only disposable test data."""
import os
from pathlib import Path
import subprocess
import tempfile
import unittest

import build
import notice


class SDKTests(unittest.TestCase):
    def test_versioned_packages(self):
        with tempfile.TemporaryDirectory() as tmp:
            before = Path.cwd()
            os.chdir(tmp)
            try:
                self.run_packer()
            finally:
                os.chdir(str(before))

    def run_packer(self):
        key = Path.cwd() / 'demo.key'
        key.write_bytes(os.urandom(16))
        os.environ.update(KC908_PACK_KEY_FILE=str(key), QT_SELECT='qt5')
        for name in ['image.ub', 'kcsdr_ui', 'kcsdr_system', 'fpga.bit.bin',
                     'rootfs.cpio', 'rtthread.bin', 'HX9580_RBDrive.bin']:
            Path(name).write_bytes(os.urandom(4096))
        out, _ = build.package('1.2.3-rc1')
        notice.validate(out.read_bytes(), '1.2.3-rc1')
        build.verify_sdk_package(out, '1.2.3-rc1')
        # A valid header cannot detect a mismatch with the source application.
        Path('kcsdr_ui').write_bytes(b'changed')
        with self.assertRaisesRegex(ValueError, 'round-trip mismatch: kcsdr_ui'):
            build.verify_sdk_package(out, '1.2.3-rc1')
        Path('kcsdr_ui').write_bytes(os.urandom(4096))
        for value in ['V1.0.0', 'v2', '3.4.5+build_2', '9' * 23]:
            with self.subTest(value=value):
                out.unlink()
                subprocess.run(['./pack_user_test', '--version', value, 'image.ub'],
                               check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
                notice.validate(out.read_bytes(), value)
        out.unlink()
        for value in ['', 'v', 'vV1', '1..2', '1/2', '1 2', '1.2.', '9' * 24]:
            with self.subTest(value=value):
                proc = subprocess.run(['./pack_user_test', '--version', value, 'image.ub'],
                                      stdout=subprocess.PIPE, stderr=subprocess.PIPE)
                self.assertEqual(proc.returncode, 2)
                self.assertFalse(out.exists())


if __name__ == '__main__':
    unittest.main()
