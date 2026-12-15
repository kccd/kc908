
/*********************
 *      INCLUDES
 *********************/
#include "lv_demo_music.h"


typedef struct {
    lv_style_t wavWinTop_style;
    lv_style_t wavWinCnt_style;
    lv_style_t wavName_style;

    lv_obj_t *wavWinBck_obj;
    lv_obj_t *wavWinTop_obj;
    lv_obj_t *wavWinCnt_obj;

    lv_obj_t *wavName_obj;
    lv_obj_t *wavPlay_obj;
    lv_obj_t *wavRateBck_obj;
    lv_obj_t *wavRateCnt_obj;
    lv_obj_t *wavStartBar_obj;
    lv_obj_t *wavStopBar_obj;
}wav_struct;

static wav_struct dcmt_wav;
/**********************
 *   GLOBAL FUNCTIONS
 **********************/
static void wav_style_init(void)
{
//	lv_style_copy(dcmt_wav.wavWinTop_style, &lv_style_plain);
//	dcmt_wav.wavWinTop_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
//	dcmt_wav.wavWinTop_style.body.grad_color = lv_color_hex(0x343247);
//	dcmt_wav.wavWinTop_style.body.main_color = lv_color_hex(0x343247);
//
//	lv_style_copy(dcmt_wav.wavWinCnt_style, &lv_style_plain);
//	dcmt_wav.wavWinCnt_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
//	dcmt_wav.wavWinCnt_style.body.grad_color = lv_color_hex(0x343247);
//	dcmt_wav.wavWinCnt_style.body.main_color = lv_color_hex(0x343247);


}
static void wav_obj_init(lv_obj_t * farther_obj)
{
	dcmt_wav.wavWinBck_obj=lv_obj_create(farther_obj, NULL);
	lv_obj_set_size(dcmt_wav.wavWinBck_obj, 800, 420);
	lv_obj_set_pos(dcmt_wav.wavWinBck_obj,0,0);
	lv_obj_set_style(dcmt_wav.wavWinBck_obj, &dcmt_wav.wavWinCnt_style);
}
void lv_demo_music(lv_obj_t * farther_obj,cfg_dcmt_struct *cfg_dcmt)
{
	wav_style_init();
	wav_obj_init(farther_obj);
}


