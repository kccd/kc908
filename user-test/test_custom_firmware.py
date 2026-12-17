"""Exercise local inputs and routing without running any hardware operations."""
import contextlib
import hashlib
import io
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

import board
import build
import custom_firmware as custom
import notice
from test_devkit import entries


class CustomFirmwareTests(unittest.TestCase):
    def setUp(self):
        output = mock.patch('sys.stdout', new_callable=io.StringIO)
        output.start()
        self.addCleanup(output.stop)
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.inputs = self.root / 'custom-firmware'
        self.inputs.mkdir()
        self.hashes = dict(board.manifest('inputs.sha256'))
        self.fpga = (board.ROOT / 'fpga' / custom.FPGA).read_bytes()
        self.mcu = struct.pack('<II', 0x20003308, 0x080201a1) + bytes(4096)

    def load(self):
        return custom.load(self.inputs, self.hashes)

    def test_opt_in(self):
        def command(*args):
            return subprocess.check_output(
                ['make', '-n', 'package-github', 'VERSION=2', *args],
                env=dict(os.environ, CUSTOM_FIRMWARE='1'), cwd=str(board.ROOT),
                stderr=subprocess.PIPE)
        self.assertNotIn(b'--custom-firmware', command())
        self.assertNotIn(b'--custom-firmware', command('CUSTOM_FIRMWARE=0'))
        self.assertIn(b'--custom-firmware', command('CUSTOM_FIRMWARE=1'))
        with self.assertRaises(subprocess.CalledProcessError):
            command('CUSTOM_FIRMWARE=2')
        with self.assertRaises(SystemExit), contextlib.redirect_stderr(io.StringIO()):
            with mock.patch.object(sys, 'argv', ['build', '--apps', '--custom-firmware']):
                build.main()

    def test_reject_ambiguous_or_unsafe_inputs(self):
        (self.inputs / 'README.md').touch()
        with self.assertRaises(ValueError):
            self.load()
        for name in ('fpga.bit.bin', 'BOOT.BIN', 'other.bin', 'rtthread.BIN'):
            path = self.inputs / name
            path.write_bytes(self.mcu)
            with self.assertRaises(ValueError):
                self.load()
            path.unlink()
        (self.inputs / custom.RF).symlink_to(self.inputs / 'README.md')
        with self.assertRaises(ValueError):
            self.load()

    def test_image_checks(self):
        bad_id = bytearray(self.fpga)
        bad_id[128] ^= 1
        for data in (b'', self.fpga[:-4], self.fpga + bytes(4), bytes(len(self.fpga)), bad_id):
            with self.assertRaises(ValueError):
                custom.validate(custom.FPGA, data)
        for name in (custom.PM, custom.RF):
            for data in (b'', self.mcu[:-1], bytes(4096), self.mcu + bytes(custom.LIMITS[name]),
                         self.mcu[:4] + bytes(4) + self.mcu[8:]):
                with self.assertRaises(ValueError):
                    custom.validate(name, data)
        with self.assertRaisesRegex(ValueError, 'too small'):
            custom.validate(custom.PM, self.mcu[:1024])
        (self.inputs / custom.RF).write_bytes(self.mcu)
        self.hashes[custom.PM] = hashlib.sha256(self.mcu).hexdigest()
        with self.assertRaisesRegex(ValueError, 'Wrong MCU'):
            self.load()

    def test_warnings(self):
        self.assertEqual(custom.warning({}), {})
        warnings = custom.warning({custom.PM: self.mcu})
        for language in ('zh', 'en'):
            slot = notice.notice(language, warnings[language])
            self.assertIn(b'PM MCU', slot)
            self.assertNotIn(b'RF MCU', slot)
            self.assertNotIn(b'FPGA', slot)
            with self.assertRaises(ValueError):
                notice.notice(language, 'x' * 512)

    def test_all_combinations(self):
        # Only replace the expensive compiler and SDK steps. Exercise the real
        # selection, copy, bundle, digest and newc assembly logic on varied inputs.
        stock = self.root / 'stock'
        stock.mkdir()
        for name in ('kernel.bin', 'system.dtb', 'fpga.bit.bin', custom.PM, custom.RF, 'init'):
            (stock / name).write_bytes(name.encode())
        update = stock / 'etc/init.d/update_rootfs.sh'
        update.parent.mkdir(parents=True)
        update.touch()
        compiler = self.root / 'stub-gcc'
        compiler.write_text('#!/bin/sh\nfor arg do last=$arg; done\ntouch "$last"\n')
        compiler.chmod(0o700)
        manual = self.fpga[:-4] + b'TEST'
        samples = {custom.FPGA: manual, custom.PM: self.mcu, custom.RF: self.mcu + b'TEST'}
        (self.root / 'user-test').mkdir()
        (self.root / 'fpga').symlink_to(board.ROOT / 'fpga', target_is_directory=True)

        def fake_apps(*args):
            Path('kcsdr_ui').write_bytes(b'ui')
            Path('kcsdr_system').write_bytes(b'system')

        def inspect(*args):
            self.assertEqual(Path('fpga.bit.bin').read_bytes(), b'fpga.bit.bin')
            for name in (custom.PM, custom.RF):
                self.assertEqual(Path(name).read_bytes(), selected.get(name, name.encode()))
            files = entries(Path('key.cpio').read_bytes(), False)
            self.assertEqual(files['key-bundle/hx9508.bit.bin'], self.fpga)
            self.assertEqual(files.get('key-bundle/custom.bit.bin'), selected.get(custom.FPGA))
            # Stop before any /proc, /sys, service management or device access.
            script, marker, _ = files['key-bundle/switch.sh'].decode().partition('engine=$(pidof')
            self.assertTrue(marker)
            script = script.replace('cd /run/key-live', 'cd key-bundle') + 'trap - EXIT; echo "$bit"\n'
            bit = Path('key-bundle/custom.bit.bin')
            if custom.FPGA in selected:
                bit.write_bytes(manual)
            def choose():
                return subprocess.check_output(['sh', '-c', script, 'sh', '42'],
                                               stderr=subprocess.PIPE).splitlines()[-1]
            self.assertEqual(choose(), b'custom.bit.bin' if custom.FPGA in selected else b'hx9508.bit.bin')
            if custom.FPGA in selected:
                bit.write_bytes(b'bad')
                with self.assertRaises(subprocess.CalledProcessError):
                    choose()
            marker = Path('key-bundle/auto-pid')
            marker.write_text('42')
            self.assertEqual(choose(), b'hx9508.bit.bin')
            marker.write_text('43')
            with self.assertRaises(subprocess.CalledProcessError):
                choose()
            result = Path('sdr_908.kc')
            result.write_bytes(b'test')
            return result, hashlib.sha256(b'test').hexdigest()

        for mask in range(8):
            selected = {k: samples[k] for i, k in enumerate(sorted(samples)) if mask & (1 << i)}
            for name in samples:
                path = self.inputs / name
                if not mask or name in selected:
                    path.write_bytes(samples[name])
                elif path.exists():
                    path.unlink()
            args = ['build', '--github', '--version', str(mask)]
            if mask:
                args.append('--custom-firmware')
            with self.subTest(mask=mask), mock.patch.object(sys, 'argv', args), \
                    mock.patch.dict(os.environ, CROSS_COMPILE=str(self.root / 'stub-')), \
                    mock.patch.object(build, 'HERE', self.root / 'user-test'), \
                    mock.patch.multiple(board, tools=lambda _: None, prepare=lambda *a: (stock, []),
                                        assemble=lambda *a: stock), \
                    mock.patch.multiple(build, run=self.run_stub, build_rootfs=fake_apps,
                                        build_fit=lambda *a: None, package=inspect,
                                        verify_sdk_package=lambda *a: None):
                build.main()
                kind = 'github-custom' if mask else 'github'
                self.assertTrue((self.root / 'build' / kind / str(mask) / 'sdr_908.kc').is_file())

    @staticmethod
    def run_stub(*args):
        if args[1] == build.RUNTIME / 'bundle.sh':
            subprocess.run([str(arg) for arg in args], check=True, stdout=subprocess.PIPE)
