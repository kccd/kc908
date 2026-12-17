"""Build a custom KC908 package or verify the public ARM application build."""
import argparse
import ctypes
import hashlib
import os
from pathlib import Path
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile

sys.dont_write_bytecode = True
import board
import custom_firmware as custom
import devkit
import notice

HERE = Path(__file__).resolve().parent
RUNTIME = HERE / 'runtime'
EPOCH = 1797321310
APP_HASHES = {
    'kcsdr_system': '5d147bf1b620b85527c7727a2fb834e7e2f161c591d0b843de91fc27a5c7beb8',
    'kcsdr_ui': '3b58dbbb1c15cf92e01fa19fdef9f10504779cc1fca126f39fb87bbaf6602dcf',
}


def verify(path, expected):
    actual = hashlib.sha256(path.read_bytes()).hexdigest()
    if actual != expected:
        raise ValueError('KC908 checksum mismatch for {}: {}'.format(path, actual))


def run(*args):
    subprocess.run([str(arg) for arg in args], check=True)


def newc(entries, first_inode=1):
    # Fixed metadata and order keep the initramfs independent of host uid and mtime.
    out = bytearray()
    for inode, (name, mode, data) in enumerate(entries + [('TRAILER!!!', 0, b'')], first_inode):
        name = name.encode('ascii') + b'\0'
        fields = (inode, mode, 0, 0, 1, 0, len(data), 0, 0, 0, 0, len(name), 0)
        out.extend(b'070701' + b''.join(b'%08x' % x for x in fields) + name)
        out.extend(bytes(-len(out) % 4))
        out.extend(data)
        out.extend(bytes(-len(out) % 4))
    out.extend(bytes(-len(out) % 512))
    return out


def build_rootfs(inputs, github=False):
    # The checked prefix contains only unchanged newc records, without the
    # two application slots or trailer. Use the same ELF bytes in both places.
    run('sh', HERE / 'build_apps.sh', Path.cwd(), 'sdk' if github else 'file')
    entries = []
    for name in ('kcsdr_system', 'kcsdr_ui'):
        data = Path(name).read_bytes()
        if data[:6] != b'\x7fELF\x01\x01' or data[18:20] != b'\x28\x00':
            raise ValueError('Expected a 32-bit ARM executable: ' + name)
        entries.append(('bin/' + name, 0o100755, data))
    prefix = (inputs / 'rootfs.prefix').read_bytes()
    # Only the end of the entire archive is padded to a 512-byte block.
    archive = prefix + newc(entries, first_inode=0x70000000)
    archive += bytes(-len(archive) % 512)
    Path('rootfs.cpio').write_bytes(archive)


def initramfs(inputs, modules, images):
    manual = images.get(custom.FPGA)
    digest = hashlib.sha256(manual).hexdigest() if manual else ''
    run('sh', RUNTIME / 'bundle.sh', 'kcsdr_ui', 'kcsdr_system',
        HERE.parent / 'fpga/kc908_test.bit.bin', 'key-bundle', digest)
    update = 'etc/init.d/update_rootfs.sh'
    entries = [('init', 0o100755, (inputs / 'init').read_bytes()),
               ('test-modules', 0o40755, b''), ('key-bundle', 0o40755, b''),
               (update, 0o100755, (inputs / update).read_bytes())]
    for name in sorted(modules):
        entries.append((name, 0o100400, (inputs / name).read_bytes()))
    for name in ('hx9508.bit.bin', 'stop-dma', 'panel-init', 'reset-release',
                 'key-worker', 'switch.sh', 'arm.sh', 'SHA256SUMS'):
        mode = 0o100400 if name in ('hx9508.bit.bin', 'SHA256SUMS') else 0o100700
        path = Path('key-bundle') / name
        entries.append((str(path), mode, path.read_bytes()))
    if manual:
        entries.append(('key-bundle/custom.bit.bin', 0o100400, manual))
    archive = Path('key.cpio')
    archive.write_bytes(newc(entries))


def build_fit(mkimage):
    shutil.copyfile(RUNTIME / 'key.its', 'key.its')
    image = Path('image.ub')
    run(mkimage, '-f', 'key.its', image)
    # PetaLinux 2016.2 mkimage uses wall time. Only normalize the root timestamp.
    data = bytearray(image.read_bytes())
    magic, size, root, strings = struct.unpack_from('>4I', data)
    node, name, prop, length, index = struct.unpack_from('>5I', data, root)
    if (magic != 0xd00dfeed or size != len(data) or
            (node, name, prop, length) != (1, 0, 3, 4) or
            not data.startswith(b'timestamp\0', strings + index)):
        raise ValueError('Unexpected FIT header or root timestamp')
    struct.pack_into('>I', data, root + 20, EPOCH)
    for name in ('kernel.bin', 'system.dtb', 'key.cpio'):
        if Path(name).read_bytes() not in data:
            raise ValueError('Missing FIT payload: ' + name)
    image.write_bytes(data)


def payloads(header):
    return [('image.ub', 2), ('fpga.bit.bin', 2), ('rootfs.cpio', 2),
            ('rtthread.bin', 4), ('HX9580_RBDrive.bin', 4),
            ('kcsdr_system', 0), ('kcsdr_ui', header[94])]


def package(version, images=None):
    sdk = HERE.parent / 'sdk'
    run('moc', sdk / 'package_linux.h', '-o', 'moc_package.cpp')
    flags = subprocess.check_output(['pkg-config', '--cflags', '--libs', 'Qt5Widgets'])
    run('g++', '-O2', '-fPIC', '-std=c++11', '-I', sdk, sdk / 'pack_user_test.cpp',
        sdk / 'package_linux.cpp', 'moc_package.cpp', sdk / 'tea.cpp',
        *shlex.split(flags.decode()), '-o', 'pack_user_test')
    os.environ['QT_QPA_PLATFORM'] = 'offscreen'
    run('./pack_user_test', '--version', version, Path('image.ub').resolve())
    release = Path('sdr_908.kc')
    raw = Path('user-test.raw')
    release.rename(raw)
    # A structurally valid package must also include every input in full.
    with raw.open('rb') as f:
        header = f.read(notice.HEADER)
    if len(header) != notice.HEADER or header[94] > 3:
        raise ValueError('Invalid KC908 package header')
    for i, (name, extra) in enumerate(payloads(header), 1):
        size, = struct.unpack_from('<I', header, 32 + 8 * i)
        if Path(name).stat().st_size + extra != size:
            raise ValueError('Package payload size mismatch: ' + name)
    return release, notice.update(raw, release, version, custom.warning(images))


def verify_sdk_package(release, version):
    """Check the freshly built application payloads with the receiver adapter."""
    sdk = HERE.parent / 'sdk'
    adapter = HERE.parent / 'components/apps/kcsdr_system/update/sdk_decoder.cpp'
    data = release.read_bytes()
    notice.validate(data, version)
    run('g++', '-std=c++11', '-O2', '-fno-strict-aliasing', '-I', sdk, adapter,
        sdk / 'tea.cpp', '-shared', '-fPIC', '-o', 'check_package.so')
    decode = ctypes.CDLL(str(Path('check_package.so').resolve())).tea_decode
    decode.argtypes = [ctypes.c_void_p, ctypes.c_int]
    decode.restype = ctypes.c_int
    # Like the receiver, put the payload in aligned storage, off the packed header.
    buf = bytearray(memoryview(data)[notice.END:])
    address = ctypes.addressof(ctypes.c_ubyte.from_buffer(buf))
    if not decode(address, len(buf)):
        raise ValueError('Receiver rejected SDK payload')
    body = memoryview(buf)
    for i, (name, extra) in enumerate(payloads(data), 1):
        offset, size = struct.unpack_from('<II', data, 28 + i * 8)
        start = offset - notice.END
        part = body[start:start + size]
        if part[:size - extra] != Path(name).read_bytes():
            raise ValueError('SDK round-trip mismatch: ' + name)
        if i <= 3:
            words = part[:-2]
            total = sum(words[:len(words) & ~1].cast('H'))
            if len(words) & 1:
                total += words[-1]
            while total >> 16:
                total = (total & 65535) + (total >> 16)
            if struct.unpack_from('<H', part, size - 2)[0] != (~total & 65535):
                raise ValueError('Receiver checksum mismatch: ' + name)
        elif i in (4, 5):
            crc = 0xffffffff
            for word, in struct.iter_unpack('<I', part[:-4]):
                crc ^= word
                for _ in range(32):
                    crc = ((crc << 1) & 0xffffffff) ^ (0x04c11db7 if crc >> 31 else 0)
            if crc != struct.unpack_from('<I', part, size - 4)[0]:
                raise ValueError('Receiver CRC mismatch: ' + name)
    print('Verified all seven SDK payloads against the build inputs')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--verify', action='store_true', help='Compare the public ARM applications against the reference build')
    mode.add_argument('--apps', action='store_true', help='Only build the ARM applications')
    mode.add_argument('--doctor', action='store_true', help='Check tools and board inputs')
    parser.add_argument('--output', type=Path, help='New package file (never overwrite a different file)')
    parser.add_argument('--build-board', action='store_true',
                        help='Build kernel, device tree and drivers from source for this package')
    parser.add_argument('--version', help='Firmware version, e.g. 1.2.3')
    mode.add_argument('--development', action='store_true', help='Offline test package only')
    mode.add_argument('--github', action='store_true',
                      help='Build an upgrade with bundled inputs and the repository SDK')
    parser.add_argument('--custom-firmware', action='store_true',
                        help='Use selected local runtime FPGA and MCU images for --github')
    args = parser.parse_args()
    if args.custom_firmware and not args.github:
        parser.error('--custom-firmware requires --github')
    bundled = args.github or args.development
    if bundled:
        if args.output or args.build_board:
            parser.error('Bundled builds accept only --version')
        args.build_board = True
    if args.version is not None:
        try:
            args.version = notice.normalize_version(args.version)
        except ValueError as exc:
            parser.error(str(exc))
    elif not (args.apps or args.verify or args.doctor):
        parser.error('Specify a firmware version with make VERSION=1.2.3 or --version 1.2.3')
    os.umask(0o077)
    apps_only = args.apps or args.verify
    if args.output and (apps_only or args.doctor):
        parser.error('--output only applies to full packaging')
    if args.build_board and (apps_only or args.doctor):
        parser.error('--build-board requires a full package')
    if args.build_board and not bundled and not os.getenv('KC908_INITRAMFS'):
        parser.error('Set KC908_INITRAMFS to an authorized, matching base initramfs')
    images = {}
    if args.custom_firmware:
        images = custom.load(HERE.parent / 'custom-firmware', dict(board.manifest('inputs.sha256')))
    mkimage = board.tools(apps_only)
    root = HERE.parent
    target = (args.output or root / 'build' / (args.version or 'apps') / 'sdr_908.kc').absolute()
    if args.github:
        folder = 'github-custom' if images else 'github'
        target = root / 'build' / folder / args.version / 'sdr_908.kc'
        os.environ.pop('KC908_PACK_KEY_FILE', None)
        print('Building a KC908 upgrade with the repository SDK and bundled inputs.', flush=True)
    if args.development:
        target = root / 'build' / 'offline-test' / args.version / 'sdr_908.kc.test-only'
        print('Offline test only. Not for device installation.', flush=True)
    with tempfile.TemporaryDirectory(prefix='kc908-') as temp:
        inputs, modules = board.prepare(Path(temp), apps_only, args.build_board, bundled)
        if args.development:
            demo = Path(temp) / 'demo.key'
            demo.write_bytes(devkit.DEV_KEY)
            os.environ['KC908_PACK_KEY_FILE'] = str(demo)
        if not apps_only and not args.github:
            key = os.environ.get('KC908_PACK_KEY_FILE')
            path = Path(key).expanduser().resolve() if key else None
            if not path or not path.is_file() or path.stat().st_size != 16:
                raise ValueError('Set KC908_PACK_KEY_FILE to a local 16-byte file')
            if root == path.parent or root in path.parents:
                raise ValueError('Keep the key file outside the repository')
            os.environ['KC908_PACK_KEY_FILE'] = str(path)
        if args.build_board:
            generated = Path(temp) / 'generated'
            run('sh', HERE / 'build_board.sh', generated)
            inputs = board.assemble(Path(temp) / 'assembled', inputs, generated / 'files', bundled)
        if args.doctor:
            print('OK: host tools, SDK, FPGA, board files and target libraries')
            return
        if apps_only:
            apps_dir = root / ('build/verify' if args.verify else 'build/apps')
            run('sh', HERE / 'build_apps.sh', apps_dir)
            if args.verify:
                for app, digest in APP_HASHES.items():
                    verify(apps_dir / app, digest)
                print('Verified public KC908 ARM applications')
            print('ARM applications:', apps_dir)
            return

        target.parent.mkdir(parents=True, exist_ok=True)
        # Work on the output filesystem for atomic publishing after all checks.
        with tempfile.TemporaryDirectory(dir=str(target.parent)) as work:
            original = Path.cwd()
            try:
                os.chdir(work)
                for name in ('kernel.bin', 'system.dtb', 'fpga.bit.bin',
                             'rtthread.bin', 'HX9580_RBDrive.bin'):
                    if name in (custom.PM, custom.RF) and name in images:
                        Path(name).write_bytes(images[name])
                    else:
                        shutil.copyfile(inputs / name, name)
                build_rootfs(inputs, args.github)
                initramfs(inputs, modules, images)
                build_fit(mkimage)
                release, digest = package(args.version, images)
                verify(release, digest)
                if args.github:
                    verify_sdk_package(release, args.version)
                    verify(release, digest)
                if args.output:
                    try:
                        os.link(str(release), str(target))
                    except FileExistsError:
                        verify(target, digest)
                else:
                    os.replace(str(release), str(target))
            finally:
                os.chdir(str(original))
    print('Built KC908', args.version, digest, target)


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as exc:
        sys.exit('KC908: {}'.format(exc))
