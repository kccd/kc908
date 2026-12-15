/* Generated KC908 bitmap font. OFL-1.1, see KCFont-OFL.txt.
 * Derived from Noto Sans CJK SC, Copyright 2014-2021 Adobe. */
#include "lvgl/lvgl.h"
static const uint8_t pixels[] = {
    0,0,0,0,0,0,0,0,25,0,0,0,34,64,191,64,97,131,145,128,34,75,0,0,
    25,13,0,0,0,13,0,0,0,29,0,0,0,13,0,0,0,14,0,0,0,11,0,0,
    0,3,214,192,0,0,190,64,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    40,0,0,0,150,15,255,0,130,13,0,0,150,13,0,0,41,13,0,0,0,14,0,0,
    0,15,253,0,0,13,0,0,0,13,0,0,0,13,0,0,0,13,0,0,0,9,0,0,
    0,0,0,0,0,0,0,0,
};
static const lv_font_glyph_dsc_t metrics[] = {
    {14, 0},
    {13, 64},
};
static const uint32_t codes[] = {
    8451,8457,
    0
};
lv_font_t kcfont16_genp2 = {
    .unicode_first = 8451, .unicode_last = 8457,
    .h_px = 16, .bpp = 2, .monospace = 0,
    .glyph_bitmap = pixels, .glyph_dsc = metrics, .glyph_cnt = 2,
    .unicode_list = codes,
    .get_bitmap = lv_font_get_bitmap_sparse,
    .get_width = lv_font_get_width_sparse,
    .next_page = NULL
};
