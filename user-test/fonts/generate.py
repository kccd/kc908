"""Generate LVGL 5 font pages using Noto Sans CJK SC Regular 2.004."""
import hashlib
import json
from pathlib import Path
import sys

from PIL import Image, ImageFont
from fontTools.ttLib import TTFont

HERE = Path(__file__).resolve().parent
DEST = HERE.parents[1] / 'components/apps/kcsdr_ui/lvgl/lv_fonts'
SHA = '2c76254f6fc379fddfce0a7e84fb5385bb135d3e399294f6eeb6680d0365b74b'


def raster(face, char, height, fixed, bits):
    # Keep punctuation on the same baseline as numbers and Chinese text.
    if char in (' ', '\x7f', '\uff00'):
        width = fixed or max(1, height // 3)
        return width, bytes(height * ((width * bits + 7) // 8))
    mask, offset = face.getmask2(char, mode='L', anchor='ls')
    bounds = mask.getbbox()
    if not bounds:
        raise ValueError('empty glyph U+%04X' % ord(char))
    x0, y0, x1, y1 = bounds
    wide = ord(char) >= 0x3000
    limit = fixed or (height if wide or ord(char) >= 128 else height // 2 + 1)
    width = min(limit, x1 - x0)
    rows = min(y1 - y0, height)
    top = max(0, min(height - rows, round(height * .84) + offset[1] + y0))
    if wide and 0x4e00 <= ord(char) <= 0x9fff:
        width = max(width, round(height * .86))
    ink = min(width, x1 - x0)
    left = (width - ink) // 2
    stride = (width * bits + 7) // 8
    out = bytearray(stride * height)
    # Keep advances and the baseline unchanged. Integrate coverage across
    # compressed stems instead of dropping source columns by point sampling.
    glyph = Image.frombytes('L', mask.size, bytes(mask)).crop(bounds)
    if glyph.size != (ink, rows):
        glyph = glyph.resize((ink, rows), Image.Resampling.LANCZOS)
    # A small decimal point has no fully covered pixel at 16 px. Normalize
    # its peak while retaining the original mask, baseline and advance.
    if height == 16 and char == '.':
        peak = glyph.getextrema()[1]
        if 0 < peak < 255:
            glyph = glyph.point(lambda v: v * 255 / peak)
    coverage = glyph.tobytes()
    for y in range(rows):
        for x in range(ink):
            pixel = (coverage[y * ink + x] * ((1 << bits) - 1) + 127) // 255
            pos = (x + left) * bits
            out[(top + y) * stride + pos // 8] |= pixel << (8 - bits - pos % 8)
    if not any(out):
        raise ValueError('blank output U+%04X' % ord(char))
    return width, out


def generate(path, page):
    name, height, bits = page['name'], page['height'], page['bpp']
    face = ImageFont.truetype(str(path), round(height * .90),
                              layout_engine=ImageFont.Layout.BASIC)
    points = list(map(ord, page['chars']))
    assert points == sorted(set(points))
    assert page['sparse'] or points == list(range(points[0], points[-1] + 1))
    packed, metrics = bytearray(), []
    for point in points:
        width, data = raster(face, chr(point), height, page['fixed'], bits)
        assert 0 < width < 256 and len(data) == height * ((width * bits + 7) // 8)
        metrics.append('    {%d, %d},' % (width, len(packed)))
        packed.extend(data)
    assert len(packed) < 1 << 24
    lines = ['/* Generated KC908 bitmap font. OFL-1.1, see KCFont-OFL.txt.',
             ' * Derived from Noto Sans CJK SC, Copyright 2014-2021 Adobe. */',
             '#include "lvgl/lvgl.h"', 'static const uint8_t pixels[] = {']
    for i in range(0, len(packed), 24):
        lines.append('    ' + ','.join(map(str, packed[i:i+24])) + ',')
    lines += ['};', 'static const lv_font_glyph_dsc_t metrics[] = {', *metrics, '};']
    if page['sparse']:
        lines.append('static const uint32_t codes[] = {')
        for i in range(0, len(points), 16):
            lines.append('    ' + ','.join(map(str, points[i:i+16])) + ',')
        lines.append('    0\n};')
    if page['link'] != 'NULL':
        lines.append('extern lv_font_t %s;' % page['link'][1:])
    mode = 'sparse' if page['sparse'] else 'continuous'
    lines += ['lv_font_t %s = {' % name,
              '    .unicode_first = %d, .unicode_last = %d,' % (points[0], points[-1]),
              '    .h_px = %d, .bpp = %d, .monospace = %d,' % (height, bits, page['fixed']),
              '    .glyph_bitmap = pixels, .glyph_dsc = metrics, .glyph_cnt = %d,' % len(points),
              '    .unicode_list = %s,' % ('codes' if page['sparse'] else 'NULL'),
              '    .get_bitmap = lv_font_get_bitmap_%s,' % mode,
              '    .get_width = lv_font_get_width_%s,' % mode,
              '    .next_page = %s' % page['link'], '};', '']
    (DEST / (name + '.c')).write_bytes('\n'.join(lines).encode('ascii'))


def main(path):
    if hashlib.sha256(path.read_bytes()).hexdigest() != SHA:
        raise ValueError('Expected Noto Sans CJK SC Regular 2.004')
    pages = json.loads((HERE / 'pages.json').read_text(encoding='utf-8'))
    with TTFont(str(path)) as font:
        missing = {ord(c) for p in pages for c in p['chars']} - set(font.getBestCmap())
    if missing - {127, 0xff00}:
        raise ValueError('Missing Unicode characters: %r' % missing)
    for page in pages:
        generate(path, page)
    print('Generated', len(pages), 'pages,', sum(len(p['chars']) for p in pages), 'entries')


if __name__ == '__main__':
    main(Path(sys.argv[1]))
