"""Locate and validate the separately distributed KC908 board support files."""
import hashlib
import io
import os
from pathlib import Path
import shutil
import subprocess
import tarfile

import devkit

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
ARCHIVE = 'kc908-v15-board-1.tar.xz'
DIGEST = '339879104e80c5974b2fb7e0d24f4fd0680c9e8160f31db66a5b87419556de6e'


def manifest(name):
    for line in (HERE / name).read_text().splitlines():
        digest, filename = line.split('  ', 1)
        yield filename, digest


def check(path, expected):
    if not path.is_file():
        raise ValueError('Missing required input: {}'.format(path))
    if hashlib.sha256(path.read_bytes()).hexdigest() != expected:
        raise ValueError('SHA-256 mismatch: {}'.format(path))


def extract(path, target):
    if not path.is_file():
        raise ValueError('Supply a separately authorized board kit via KC908_BOARD_ARCHIVE '
                         'or KC908_INPUTS. It is not distributed here.')
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != DIGEST:
        raise ValueError('Invalid board archive: {}'.format(path))
    # Only create regular files in a new directory. No links or tar metadata.
    target.mkdir()
    with tarfile.open(fileobj=io.BytesIO(data), mode='r:xz') as archive:
        for item in archive:
            name = Path(item.name)
            if not item.isfile() or name.is_absolute() or '..' in name.parts:
                raise ValueError('Invalid board member: ' + item.name)
            out = target / name
            out.parent.mkdir(parents=True, exist_ok=True)
            with archive.extractfile(item) as src, out.open('xb') as dst:
                shutil.copyfileobj(src, dst)


def generated_file(name):
    return name in ('kernel.bin', 'system.dtb') or name.startswith('test-modules/')


def assemble(target, inputs, generated, development=False):
    # Only the files built in the current invocation may replace board inputs.
    target.mkdir()
    for name, digest in manifest('inputs.sha256'):
        if name.startswith(('sdk/', 'fpga/')):
            continue
        source = (generated if generated_file(name) else inputs) / name
        out = target / name
        out.parent.mkdir(parents=True, exist_ok=True)
        if not source.is_file() or not source.stat().st_size:
            raise ValueError('Missing or empty board file: ' + name)
        shutil.copyfile(source, out)
        if not generated_file(name):
            check(out, devkit.dev_digest(name, digest) if development else digest)
    return target


def prepare(work, apps_only=False, build_board=False, development=False):
    # An explicit archive takes precedence over legacy machine settings.
    archive = os.environ.get('KC908_BOARD_ARCHIVE')
    legacy = os.environ.get('KC908_INPUTS') or os.environ.get('KC908_V15_INPUTS')
    if development:
        inputs = devkit.prepare(work / 'development', apps_only)
        stage, libs = inputs / 'stage', inputs / 'libs'
        if not apps_only:
            os.environ['KC908_INITRAMFS'] = str(inputs / 'base.cpio')
    elif apps_only and not archive and os.getenv('KC908_STAGE') and os.getenv('KC908_LIBS'):
        inputs = work
        stage = Path(os.environ['KC908_STAGE']).expanduser().resolve()
        libs = Path(os.environ['KC908_LIBS']).expanduser().resolve()
    elif apps_only and not archive and not legacy and not (ROOT / ARCHIVE).exists():
        inputs = devkit.prepare(work / 'development', True)
        stage, libs = inputs / 'stage', inputs / 'libs'
    elif archive or not legacy:
        inputs = work / 'board'
        extract(Path(archive).expanduser() if archive else ROOT / ARCHIVE, inputs)
        stage, libs = inputs / 'stage', inputs / 'libs'
    else:
        inputs = Path(legacy).expanduser().resolve()
        stage = Path(os.getenv('KC908_STAGE', str(inputs / 'stage'))).expanduser().resolve()
        libs = Path(os.getenv('KC908_LIBS', str(inputs / 'libs'))).expanduser().resolve()
    for name, digest in manifest('arm-deps.sha256'):
        directory, rel = name.split('/', 1)
        check({'stage': stage, 'libs': libs}[directory] / rel, digest)
    os.environ.update(KC908_STAGE=str(stage), KC908_LIBS=str(libs))
    if apps_only:
        return inputs, []
    modules = []
    for name, digest in manifest('inputs.sha256'):
        base = ROOT if name.startswith(('sdk/', 'fpga/')) else inputs
        if not (build_board and generated_file(name)):
            check(base / name, devkit.dev_digest(name, digest) if development else digest)
        if name.startswith('test-modules/'):
            modules.append(name)
    return inputs, modules


def tools(apps_only):
    home = Path(os.getenv('KC908_PETALINUX', '/opt/petalinux-v2016.2-final')).expanduser().resolve()
    tools_dir = home / 'tools/linux-i386'
    prefix = os.environ.get('CROSS_COMPILE') or str(
        tools_dir / 'gcc-arm-linux-gnueabi/bin/arm-linux-gnueabihf-')
    if '/' in prefix:
        prefix = str(Path(prefix).expanduser().resolve())
    os.environ['CROSS_COMPILE'] = prefix
    os.environ['PATH'] = str(tools_dir / 'petalinux/bin') + os.pathsep + os.environ['PATH']
    mkimage = os.getenv('MKIMAGE') or str(tools_dir / 'petalinux/bin/unexport/mkimage')
    required = ['make', 'sh', 'awk', 'sha256sum', 'sed', 'find', 'mktemp', prefix + 'gcc', prefix + 'strip']
    if not apps_only:
        required += ['g++', 'pkg-config', 'moc', 'dtc', mkimage]
    missing = [name for name in required if not shutil.which(name)]
    if missing:
        raise ValueError('Required tools missing: ' + ', '.join(missing))
    if not apps_only and subprocess.call(['pkg-config', '--exists', 'Qt5Widgets']):
        raise ValueError('Qt5Widgets development files missing')
    if not apps_only:
        os.environ['QT_SELECT'] = 'qt5'
        version = subprocess.check_output(['moc', '-v'], stderr=subprocess.STDOUT)
        if b'moc 5.' not in version:
            raise ValueError('Expected Qt 5 moc')
    if subprocess.check_output([prefix + 'gcc', '-dumpmachine']).strip() != b'arm-linux-gnueabihf':
        raise ValueError('Expected an arm-linux-gnueabihf toolchain')
    return str(Path(shutil.which(mkimage)).resolve()) if not apps_only else None
