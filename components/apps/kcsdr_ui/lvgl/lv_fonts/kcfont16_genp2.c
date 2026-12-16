/* Generated KC908 bitmap font. OFL-1.1, see KCFont-OFL.txt.
 * Derived from Noto Sans CJK SC, Copyright 2014-2021 Adobe. */
#include "lvgl/lvgl.h"
static const uint8_t pixels[] = {
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,5,167,0,0,0,32,0,44,41,80,
    1,191,253,96,88,4,128,30,195,21,176,44,41,96,157,0,0,0,5,167,0,231,0,0,
    0,0,0,1,244,0,0,0,0,0,3,243,0,0,0,0,0,1,244,0,0,0,0,0,
    0,232,0,0,0,0,0,0,142,16,0,32,0,0,0,29,213,72,242,0,0,0,1,157,
    235,64,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,24,162,0,34,34,34,0,150,60,0,223,255,255,16,192,12,16,215,
    0,0,0,150,60,0,215,0,0,0,25,163,0,215,0,0,0,0,0,0,216,34,33,0,
    0,0,0,223,255,245,0,0,0,0,215,0,0,0,0,0,0,215,0,0,0,0,0,0,
    215,0,0,0,0,0,0,215,0,0,0,0,0,0,165,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,
};
static const lv_font_glyph_dsc_t metrics[] = {
    {14, 0},
    {13, 112},
};
static const uint32_t codes[] = {
    8451,8457,
    0
};
lv_font_t kcfont16_genp2 = {
    .unicode_first = 8451, .unicode_last = 8457,
    .h_px = 16, .bpp = 4, .monospace = 0,
    .glyph_bitmap = pixels, .glyph_dsc = metrics, .glyph_cnt = 2,
    .unicode_list = codes,
    .get_bitmap = lv_font_get_bitmap_sparse,
    .get_width = lv_font_get_width_sparse,
    .next_page = NULL
};
