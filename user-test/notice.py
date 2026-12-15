"""Apply optional bilingual notes to a complete KC908 upgrade."""
import argparse
import hashlib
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


def validate(data):
    if (len(data) <= END or data[:4] != b'LCK\0' or
            data[4:28].rstrip(b'\0') != b'15'):
        raise ValueError('Expected a V15 upgrade')
    end = HEADER
    for i in range(8):
        offset, size = struct.unpack_from('<II', data, 28 + i * 8)
        if offset != end or not size or (i == 0 and size != 2 * SLOT):
            raise ValueError('Expected a full package with a 1024-byte notice')
        end += size
    if end != len(data) or checksum(data) != struct.unpack_from('<H', data, 92)[0]:
        raise ValueError('Package length or checksum mismatch')


def notice(language):
    text = (HERE / ('notice.' + language)).read_text(encoding='utf-8').rstrip('\n')
    encoded = text.encode('utf-8')
    if len(encoded) >= SLOT or b'\0' in encoded:
        raise ValueError('Invalid notice for ' + language)
    return encoded.ljust(SLOT, b'\0')


def update(source, target):
    original = source.read_bytes()
    validate(original)
    data = bytearray(original)
    data[HEADER:END] = notice('en') + notice('zh')
    struct.pack_into('<H', data, 92, checksum(data))
    validate(data)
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
