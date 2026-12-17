"""Apply optional bilingual notes to a complete KC908 upgrade."""
import argparse
import hashlib
import re
from pathlib import Path
import struct
import sys

HERE = Path(__file__).resolve().parent
HEADER = 95
SLOT = 512
END = HEADER + 2 * SLOT


def checksum(data):
    # update_crc_check passes read_size/2 as a BYTE count to update_checksum_gen.
    body = memoryview(data)[HEADER:]
    count = len(body) // 2
    words = body[:count & ~1]
    if sys.byteorder == 'little':
        total = sum(words.cast('H'))
    else:
        total = sum(x for (x,) in struct.iter_unpack('<H', words))
    if count & 1:
        total += body[count - 1]
    while total >> 16:
        total = (total & 0xffff) + (total >> 16)
    return ~total & 0xffff


def normalize_version(value):
    """Return exactly the ASCII version stored in the 24-byte device field."""
    if value.startswith(('V', 'v')):
        value = value[1:]
    if len(value) > 23 or not re.fullmatch(r'[0-9][A-Za-z0-9]*(?:[._+-][A-Za-z0-9]+)*', value):
        raise ValueError('Use 1-23 ASCII characters, e.g. 1.2.3 or 1.2.3-rc1')
    return value


def validate(data, expected_version=None):
    if len(data) <= END or data[:4] != b'LCK\0':
        raise ValueError('Expected a KC908 upgrade')
    field = bytes(data[4:28])
    version = normalize_version(field.rstrip(b'\0').decode('ascii'))
    if field != version.encode('ascii').ljust(24, b'\0'):
        raise ValueError('Malformed version field')
    if expected_version is not None and version != normalize_version(expected_version):
        raise ValueError('Package version does not match requested version')
    end = HEADER
    for i in range(8):
        offset, size = struct.unpack_from('<II', data, 28 + i * 8)
        if offset != end or not size or (i == 0 and size != 2 * SLOT):
            raise ValueError('Expected a full package with a 1024-byte notice')
        end += size
    if end != len(data) or checksum(data) != struct.unpack_from('<H', data, 92)[0]:
        raise ValueError('Package length or checksum mismatch')


def notice(language, prefix=''):
    text = (HERE / ('notice.' + language)).read_text(encoding='utf-8').rstrip('\n')
    if prefix:
        text = (prefix + '\n' + text).rstrip('\n')
    encoded = text.encode('utf-8')
    if len(encoded) >= SLOT or b'\0' in encoded:
        raise ValueError('Invalid notice for ' + language)
    return encoded.ljust(SLOT, b'\0')


def update(source, target, expected_version=None, warnings=None):
    original = source.read_bytes()
    validate(original, expected_version)
    data = bytearray(original)
    warnings = warnings or {}
    data[HEADER:END] = b''.join(notice(lang, warnings.get(lang, '')) for lang in ('en', 'zh'))
    struct.pack_into('<H', data, 92, checksum(data))
    validate(data, expected_version)
    if data[:92] != original[:92] or data[94] != original[94] or data[END:] != original[END:]:
        raise ValueError('Changes outside the notice and checksum')
    digest = hashlib.sha256(data).hexdigest()
    with target.open('xb') as output:
        output.write(data)
    if target.read_bytes() != data:
        raise IOError('Readback mismatch')
    print(digest, target)
    return digest


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('target', type=Path, help='new file, never overwritten')
    args = parser.parse_args()
    update(args.source, args.target)
