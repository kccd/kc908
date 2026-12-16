"""Offline, pinned KC908 development inputs. Never loads a device key."""
import hashlib
import io
from pathlib import Path
import tarfile

HERE = Path(__file__).resolve().parent
INPUTS = HERE.parent / 'toolchain' / 'inputs'
ARM = 'arm-target.tar.xz'
BASE = 'rootfs-dev.tar.xz'
HARDWARE = 'hardware.tar.xz'
DEV_KEY = b'KC908-DEMO-ONLY!'
FIRMWARE = {'fpga.bit.bin', 'rtthread.bin', 'HX9580_RBDrive.bin'}
ROOTFS = {'base.cpio', 'init', 'rootfs.prefix', 'etc/init.d/update_rootfs.sh'}


def checksums(path):
    result = {}
    for line in path.read_text(encoding='utf8').splitlines():
        digest, name = line.split('  ', 1)
        if (not name or name in result or len(digest) != 64
                or any(x not in '0123456789abcdef' for x in digest)
                or name.startswith('/') or '\\' in name
                or any(c in ('', '.', '..') for c in name.split('/'))):
            raise ValueError('Invalid checksum entry in ' + path.name)
        result[name] = digest
    return result


def unpack(target, name, expected):
    data = (INPUTS / name).read_bytes()
    digest = checksums(INPUTS / 'SHA256SUMS')[name]
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError('Invalid development archive: ' + name)
    remaining = dict(expected)
    with tarfile.open(fileobj=io.BytesIO(data), mode='r:xz') as entries:
        for item in entries:
            if item.name not in remaining or not item.isfile() or not 0 < item.size < 32000000:
                raise ValueError('Unexpected archive member in ' + name)
            f = target / item.name
            f.parent.mkdir(parents=True, exist_ok=True)
            content = entries.extractfile(item).read()
            if hashlib.sha256(content).hexdigest() != remaining.pop(item.name):
                raise ValueError('Invalid development file: ' + item.name)
            with f.open('xb') as out:
                out.write(content)
    if remaining:
        raise ValueError('Incomplete development archive: ' + name)


def prepare(target, apps_only):
    target.mkdir()
    arm = checksums(HERE / 'arm-deps.sha256')
    if not all(f.startswith(('stage/', 'libs/')) for f in arm):
        raise ValueError('Invalid ARM manifest')
    unpack(target, ARM, arm)
    if not apps_only:
        base = checksums(INPUTS / 'base.sha256')
        if set(base) != FIRMWARE | ROOTFS:
            raise ValueError('Invalid board manifest')
        for name, group in [(BASE, ROOTFS), (HARDWARE, FIRMWARE)]:
            unpack(target, name, {k: base[k] for k in group})
    return target


def dev_digest(name, default):
    if name == 'rootfs.prefix':
        return checksums(INPUTS / 'base.sha256')[name]
    return default
