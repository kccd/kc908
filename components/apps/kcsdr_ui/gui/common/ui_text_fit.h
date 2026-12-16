#ifndef KC908_UI_TEXT_FIT_H
#define KC908_UI_TEXT_FIT_H
#include "../../lvgl/lvgl.h"
#include <string.h>

/* Fit a display copy into one line. Keep the extension and whole UTF-8 characters.
 * The source name/path is owned by the caller and is never modified. */
static inline void ui_file_label(lv_obj_t *label, const char *text, lv_coord_t width)
{
    const lv_style_t *style = lv_obj_get_style(label);
    char out[260]; /* KC908 path limit is 200 bytes. */
    size_t end = 0, start = 0;
    if (!text) text = "";
    lv_label_set_recolor(label, false);
    for (size_t i = 0; text[i]; ) {
        size_t begin = i;
        unsigned char c = (unsigned char)text[i++];
        while (((unsigned char)text[i] & 0xc0) == 0x80) ++i;
        size_t size = i - begin;
        if (size > sizeof(out) - 4 - end) break;
        if (c < 32 || size > 4 || (c >= 128 && (c < 194 || c > 244 ||
                size != (c < 224 ? 2 : c < 240 ? 3 : 4)))) {
            out[end++] = '?';
        } else {
            uint32_t index = 0;
            uint32_t cp = lv_txt_encoded_next(text + begin, &index);
            if (!lv_font_get_width(style->text.font, cp)) out[end++] = '?';
            else { memcpy(out + end, text + begin, size); end += size; }
        }
    }
    out[end] = 0;
    if (lv_txt_get_width(out, end, style->text.font, style->text.letter_space,
                         LV_TXT_FLAG_NONE) > width) {
        /* Three ASCII dots also work with the small fallback fonts. */
        int room = width - lv_txt_get_width("...", 3, style->text.font,
                                            style->text.letter_space, LV_TXT_FLAG_NONE)
                         - style->text.letter_space;
        /* Retain the title and enough of the beginning to distinguish similar files. */
        uint32_t first = 0;
        int prefix = 0;
        while (first < end) {
            uint32_t next = first;
            uint32_t cp = lv_txt_encoded_next(out, &next);
            int advance = lv_font_get_width(style->text.font, cp) + style->text.letter_space;
            if (prefix + advance > room / 3) break;
            first = next;
            prefix += advance;
        }
        room -= prefix;
        start = end;
        while (start > first) {
            size_t prev = start - 1;
            while (prev && ((unsigned char)out[prev] & 0xc0) == 0x80) --prev;
            uint32_t index = 0;
            uint32_t cp = lv_txt_encoded_next(out + prev, &index);
            room -= lv_font_get_width(style->text.font, cp);
            if (room < 0) break;
            start = prev;
            room -= style->text.letter_space;
        }
        memmove(out + first + 3, out + start, end - start + 1);
        memcpy(out + first, "...", 3);
    }
    lv_label_set_text(label, out);
}

/* Position each caption independently of the width of translated text. */
static inline lv_obj_t *ui_column(lv_obj_t *bar, lv_style_t *style,
                                  const char *title, lv_coord_t center)
{
    lv_obj_t *label = lv_label_create(bar, NULL);
    if (style) lv_obj_set_style(label, style);
    lv_label_set_text(label, title);
    lv_obj_align(label, bar, LV_ALIGN_IN_LEFT_MID, center - lv_obj_get_width(label)/2, 0);
    return label;
}

static inline lv_obj_t *ui_record_header(lv_obj_t *bar, bool english)
{
    ui_column(bar, NULL, english ? "Name" : "名称", 302);
    ui_column(bar, NULL, english ? "Time" : "时间", 650);
    return ui_column(bar, NULL, english ? "Index" : "序号", 36);
}
#endif
