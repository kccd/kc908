"""Explicit, build-local KC908 hardware overrides. Never change the stock inputs."""
import hashlib
import struct

FPGA = 'kc908_test.bit.bin'
PM = 'rtthread.bin'
RF = 'HX9580_RBDrive.bin'
# Conservative limits for application images (including the SDK's CRC).
LIMITS = {FPGA: 2775616, PM: 64 * 1024 - 4, RF: 128 * 1024 - 4}
LABELS = {FPGA: 'FPGA (Shift+2)', PM: 'PM MCU', RF: 'RF MCU'}


def validate(name, data):
    size = len(data)
    if size < 64 or size > LIMITS[name] or size % 4:
        raise ValueError('Invalid size or word alignment: ' + name)
    if name == FPGA:
        # Match the full, little-endian PCAP image used by switch.sh.
        if size != LIMITS[FPGA] or data[48:52] != struct.pack('<I', 0xaa995566):
            raise ValueError('Expected a full KC908 .bit.bin with PCAP sync word')
        header = struct.unpack_from('<128I', data)
        idcode = next((value for cmd, value in zip(header[13:], header[14:])
                       if cmd == 0x30018001), None)
        if idcode != 0x03727093:
            raise ValueError('Unexpected FPGA device ID')
        return
    # The installed PM updater initializes its transfer command only after
    # processing a full 2048-byte block, including the SDK's four CRC bytes.
    if name == PM and size + 4 < 2048:
        raise ValueError('Power MCU image too small for the device updater: ' + name)
    # Both stock applications start at 0x08020000. These checks cannot
    # establish the board revision, peripherals or bootloader compatibility.
    sp, reset = struct.unpack_from('<II', data)
    if not (0x20000000 < sp <= 0x20020000 and sp % 4 == 0 and
            reset & 1 and 0x08020000 <= reset - 1 < 0x08020000 + size):
        raise ValueError('Invalid MCU application vector table: ' + name)


def load(folder, stock_hashes):
    if folder.is_symlink() or not folder.is_dir():
        raise ValueError('Expected a local custom-firmware directory')
    images = {}
    for path in sorted(folder.iterdir()):
        name = path.name
        if name == 'README.md':
            continue
        if name not in LIMITS or path.is_symlink() or not path.is_file():
            raise ValueError('Unexpected custom firmware input: ' + name)
        with path.open('rb') as f:
            data = f.read(LIMITS[name] + 1)
        validate(name, data)
        digest = hashlib.sha256(data).hexdigest()
        if name in (PM, RF) and digest == stock_hashes[RF if name == PM else PM]:
            raise ValueError('Wrong MCU image: ' + name)
        images[name] = data
        print('Custom firmware:', name, len(data), 'SHA-256', digest, flush=True)
    if not images:
        raise ValueError('CUSTOM_FIRMWARE=1 requires at least one file in custom-firmware/')
    return images


def warning(images):
    if not images:
        return {}
    names = ', '.join(LABELS[name] for name in (FPGA, PM, RF) if name in images)
    return {'en': 'Unofficial KC908 firmware: ' + names + '\nCheck hardware compatibility before upgrading.',
            'zh': '非官方 KC908 固件：' + names + '\n升级前请确认硬件兼容性。'}
