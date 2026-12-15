/* Included by common/menuBar.c. Only the spectrum digital-key list can open it. */
#include <sys/stat.h>
extern int kc908_picker_submit(void);
static lv_obj_t *picker_card, *picker_bar, *picker_rows[2], *picker_note;
static lv_style_t picker_dark, picker_light, picker_active, picker_label_style;
static lv_style_t picker_softkey;
static unsigned picker_choice;
static bool picker_en;

static lv_obj_t *picker_box(lv_obj_t *parent, int x, int y, int w, int h, lv_style_t *style)
{
    lv_obj_t *o = lv_obj_create(parent, NULL);
    if (o) {
        lv_obj_set_style(o, style);
        lv_obj_set_size(o, w, h);
        lv_obj_set_pos(o, x, y);
    }
    return o;
}

static lv_obj_t *picker_label(lv_obj_t *parent, const char *text, int x, int y)
{
    lv_obj_t *o = lv_label_create(parent, NULL);
    if (o) {
        lv_obj_set_style(o, &picker_label_style);
        lv_label_set_text(o, text);
        lv_obj_set_pos(o, x, y);
    }
    return o;
}

static void picker_close(void)
{
    if (picker_card) lv_obj_del(picker_card);
    if (picker_bar) lv_obj_del(picker_bar);
    picker_card = picker_bar = picker_note = NULL;
    picker_rows[0] = picker_rows[1] = NULL;
}

static void picker_select(unsigned choice)
{
    picker_choice = choice;
    lv_obj_set_style(picker_rows[choice], &picker_active);
    lv_obj_set_style(picker_rows[1-choice], &picker_light);
    lv_label_set_text(picker_note, choice ? (picker_en ? "Close without loading" : "关闭窗口，不重载固件") :
        (picker_en ? "Loading briefly interrupts measurement" : "加载时测量会短暂中断"));
}

int kc908_picker_open(void *unused)
{
    (void)unused;
    if (picker_card || CUR_UI_STATUS != SPECTRUM || GetKeyLock() ||
        spec_autoSet_flag || !isUsb30LocalMode || enter_win_flag) return 0;
    picker_en = str_config.en_lan == ENGLISH;
    lv_style_copy(&picker_dark, &lv_style_plain);
    picker_dark.body.main_color = picker_dark.body.grad_color = LV_COLOR_HEX(0x101b2a);
    lv_style_copy(&picker_light, &picker_dark);
    picker_light.body.main_color = picker_light.body.grad_color = LV_COLOR_HEX(0x24384e);
    lv_style_copy(&picker_active, &picker_dark);
    picker_active.body.main_color = picker_active.body.grad_color = LV_COLOR_HEX(0x006d96);
    lv_style_copy(&picker_label_style, &lv_style_plain);
    picker_label_style.text.color = LV_COLOR_WHITE;
    picker_card = picker_box(lv_layer_top(), 110, 94, 580, 254, &picker_dark);
    picker_bar = picker_box(lv_layer_top(), 0, 450, 800, 30, &menubar_parent_style);
    if (!picker_card || !picker_bar) goto fail;
    lv_style_copy(&picker_softkey, &menu_background_style[0]);
    picker_softkey.body.main_color = picker_softkey.body.grad_color = LV_COLOR_WHITE;
    picker_softkey.text.color = LV_COLOR_BLACK;
    for (int i = 0; i < 5; ++i) {
        lv_obj_t *button = picker_box(picker_bar, 1 + 163*i, 0, 146, 30, &picker_softkey);
        if (!button) goto fail;
        if (i == 0 || i == 4) {
            lv_obj_t *label = lv_label_create(button, NULL);
            if (!label) goto fail;
            lv_label_set_style(label, &picker_softkey);
            lv_label_set_text(label, i == 0 ? (picker_en ? "Confirm" : "确定") :
                                               (picker_en ? "Close" : "关闭"));
            lv_obj_align(label, NULL, LV_ALIGN_CENTER, 0, 0);
        }
    }
    if (!picker_label(picker_card, picker_en ? "Custom FPGA Firmware" : "自定义FPGA固件加载测试", 24, 16)) goto fail;
    picker_rows[0] = picker_box(picker_card, 18, 60, 544, 48, &picker_active);
    picker_rows[1] = picker_box(picker_card, 18, 114, 544, 48, &picker_light);
    if (!picker_rows[0] || !picker_rows[1]) goto fail;
    if (!picker_label(picker_rows[0], "KC908 / kc908_test.bit.bin", 15, 10) ||
        !picker_label(picker_rows[1], picker_en ? "Keep current firmware" : "保持当前固件", 15, 10) ||
        !picker_label(picker_card, picker_en ? "Select: knob   Confirm: F1 / ENTER / press" : "旋转选择，F1 ENTER 或按下编码器确认", 24, 174)) goto fail;
    picker_note = picker_label(picker_card, "", 24, 210);
    if (!picker_note) goto fail;
    picker_select(0);
    return 0;
fail:
    picker_close();
    return 0;
}

static bool picker_handle(uint16_t key)
{
    struct stat st;
    if (!picker_card) return false;
    if (CUR_UI_STATUS != SPECTRUM || key == KEY_NOR_POWER_DOWN || key == KEY_MUX_POWER_DOWN ||
        key == KEY_NOR_POWER_LONG || key == KEY_NOR_POWER_CONTINUE || !isUsb30LocalMode) {
        picker_close();
        return false;
    }
    if (key == KEY_NOR_F5_DOWN) picker_close();
    else if ((key > KEY_ENCODER_UP_MINIMUM && key < KEY_ENCODER_UP_MAXIMUM) ||
             (key > KEY_ENCODER_DOWN_MINIMUM && key < KEY_ENCODER_DOWN_MAXIMUM) ||
             (key > KEY_ENCODER_USER_MINIMUM && key < KEY_ENCODER_USER_MAXIMUM)) {
        if (key != KEY_ENCODER_UP_BASE && key != KEY_ENCODER_DOWN_BASE && key != KEY_ENCODER_USER_BASE)
            picker_select(1-picker_choice);
    } else if (key == KEY_NOR_F1_DOWN || key == KEY_NOR_ENTER_DOWN || key == KEY_NOR_ENCODER_UP_DOWN ||
               key == KEY_NOR_ENCODER_DOWN_DOWN || key == KEY_NOR_ENCODER_USER_DOWN) {
        if (picker_choice) picker_close();
        else if (GetRunflag() != RUN || b_spec_sweep_single)
            lv_label_set_text(picker_note, picker_en ? "Continuous sweep required" : "请先开启连续扫描");
        else if (stat("/run/kc908-switch.sock", &st) || !S_ISSOCK(st.st_mode))
            lv_label_set_text(picker_note, picker_en ? "Unavailable or already used this boot" : "服务未就绪或本次开机已加载");
        else if (kc908_picker_submit() == 0) picker_close();
        else lv_label_set_text(picker_note, picker_en ? "Request unavailable" : "暂时无法提交请求");
    }
    return true;
}
