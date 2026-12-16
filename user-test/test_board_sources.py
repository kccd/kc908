"""Offline checks for the board sources and build input boundaries."""
import hashlib
import subprocess
from pathlib import Path
import tempfile
import unittest
from unittest import mock

import board


class BoardSources(unittest.TestCase):
    def test_firmware_version_does_not_override_kernel_version(self):
        def probe(*args):
            return subprocess.check_output(
                ['make', '-s', '--no-print-directory', '-f', 'Makefile', '-f', '-',
                 'probe', *args], cwd=str(board.ROOT),
                input=(b'probe:\n'
                       b'\t@$(MAKE) -C linux kernelversion\n')).strip()

        kernel = probe()
        self.assertTrue(kernel)
        self.assertEqual(probe('VERSION=1.2.3-rc1'), kernel)

    def test_board_sources(self):
        root = board.ROOT
        config = (root / 'linux/arch/arm/configs/kc908_defconfig').read_bytes()
        self.assertIn(b'CONFIG_FB_KC908=y', config)
        self.assertIn(b'CONFIG_INITRAMFS_SOURCE=""', config)
        dt = (root / 'device-tree/system-top.dts').read_bytes()
        self.assertIn(b'/memreserve/ 0x3fe79000 0x177000;', dt)
        keys = (root / 'drivers/kc_keyboard.c').read_bytes()
        self.assertIn(b'{0x1d, 0x7e}', keys)
        settings = (root / 'rootfs/config').read_bytes()
        self.assertNotIn(b'CONFIG_ROOTFS_ROOT_PASSWD=', settings)
        self.assertIn(b'CONFIG_ROOTFS_COMPONENT_APPS_NAME_KCSDR_UI=y', settings)
        self.assertIn(b'CONFIG_ROOTFS_COMPONENT_APPS_NAME_KCSDR_SYSTEM=y', settings)

    def test_source_input_selection(self):
        names = [path for path, digest in board.manifest('inputs.sha256')]
        files = {path for path in names if board.generated_file(path)}
        self.assertEqual(len(files), 14)
        self.assertEqual({p for p in files if not p.startswith('test-modules/')},
                         {'kernel.bin', 'system.dtb'})
        drivers = {f.stem for f in (board.ROOT / 'drivers').glob('*.c')}
        self.assertEqual(len(drivers), 6)
        for driver in drivers:
            self.assertIn('test-modules/' + driver + '.ko', files)

    def test_assembly_uses_new_kernel_and_checks_external_files(self):
        with tempfile.TemporaryDirectory() as folder:
            d = Path(folder)
            inputs, generated = d / 'base', d / 'built'
            inputs.mkdir()
            generated.mkdir()
            (inputs / 'kernel.bin').write_bytes(b'old')
            (generated / 'kernel.bin').write_bytes(b'new')
            (inputs / 'init').write_bytes(b'init')
            pairs = [('kernel.bin', hashlib.sha256(b'old').hexdigest()),
                     ('init', hashlib.sha256(b'init').hexdigest())]
            with mock.patch.object(board, 'manifest', return_value=pairs):
                out = board.assemble(d / 'result', inputs, generated)
                self.assertEqual((out / 'kernel.bin').read_bytes(), b'new')
                self.assertEqual((inputs / 'kernel.bin').read_bytes(), b'old')
                (inputs / 'init').write_bytes(b'invalid')
                with self.assertRaises(ValueError):
                    board.assemble(d / 'invalid', inputs, generated)
                (generated / 'kernel.bin').write_bytes(b'')
                with self.assertRaises(ValueError):
                    board.assemble(d / 'empty', inputs, generated)
