#include <math.h>
#include "app_recv_display.h"
#include "stdbool.h"
#include "stdint.h"
typedef struct{
	lv_obj_t * top_obj;
	lv_obj_t * num_obj;
	lv_obj_t * unit_obj;
}mrk_step_obj;
static char buf_num[100],buf_unit[100];

static lv_style_t mrk_step_bck_style;
static lv_obj_t * mrk_step_real_freq_obj;


static mrk_step_obj mrk_step_mode;
static mrk_step_obj mrk_step_freq;
static mrk_step_obj mrk_step_pixel;
static float freq_temp = 1.25e3;
static float mrk_step_step = 1.0;
static uint16_t mrk_step_pixel_step = 1;

static lv_obj_t * dispMrkStepInChart_obj = NULL;

extern void recvMrkStep_buttonExit(void);
static void recvMrkStepButton(void);
static void recvMrkStepFreqDgtKeyInit(uint8_t style);
static void recvMrkStepPixelDgtKeyInit(uint8_t style);
static void recvDispMrkStepInChart_init(void);
void recvDispMrkStepInChartRefresh(void);
static void recvDispMrkStepInChartRefresh_bsc(void);

static void recvMrkStep_initstyle(void)
{
	lv_style_copy(&mrk_step_bck_style, &lv_style_pretty);
	mrk_step_bck_style.text.color = LV_COLOR_BLACK;
	mrk_step_bck_style.body.main_color = LV_COLOR_MAKE(0xCC,0xCC,0xCC);
	mrk_step_bck_style.body.grad_color = LV_COLOR_MAKE(0xCC,0xCC,0xCC);
	mrk_step_bck_style.body.padding.hor = 0;
	mrk_step_bck_style.body.padding.ver = 0;
	mrk_step_bck_style.body.radius = 0;
}

void recvMrkStep_init_freq(void)
{
	apprecvSaveValue[apprecv_base_chan].mrk_step_freq = apprecvSaveValue[apprecv_base_chan].span * 1e3 / 800
														* apprecvSaveValue[apprecv_base_chan].mrk_step;
	recvDispMrkStepInChart_init();
}

void recvMrkStepDisDelete(void)
{
	lv_obj_del(apprecv_bsc->newMsgWinObj);
	apprecv_bsc->newMsgWinObj = NULL;
}
static void recvMrkStep_butColor_refresh(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].mrk_step_by_normal == 1)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	else
	{
		recvMainMenu.button2->background_color_index = 4;
	}
}

static void recvMrkStep_disHid_refresh(void)
{
	if(apprecvSaveValue[apprecv_base_chan].mrk_step_by_normal == 1)
	{
		lv_label_set_text(mrk_step_mode.num_obj,cp_recv_mrk_step_byNormal[str_recv.en_lan][APP_RECEIVER_NAME]);
		lv_obj_set_hidden(mrk_step_freq.top_obj,true);
		lv_obj_set_hidden(mrk_step_freq.num_obj,true);
		lv_obj_set_hidden(mrk_step_real_freq_obj,true);
		lv_obj_set_hidden(mrk_step_freq.unit_obj,true);

		lv_obj_set_hidden(mrk_step_pixel.top_obj,true);
		lv_obj_set_hidden(mrk_step_pixel.num_obj,true);
	}
	else
	{
		lv_label_set_text(mrk_step_mode.num_obj,cp_recv_Custom[str_recv.en_lan][APP_RECEIVER_NAME]);
		lv_obj_set_hidden(mrk_step_freq.top_obj,false);
		lv_obj_set_hidden(mrk_step_freq.num_obj,false);
		lv_obj_set_hidden(mrk_step_freq.unit_obj,false);
		lv_obj_set_hidden(mrk_step_real_freq_obj,false);

		lv_obj_set_hidden(mrk_step_pixel.top_obj,false);
		lv_obj_set_hidden(mrk_step_pixel.num_obj,false);
	}
}
void recvMrkStepInitDis(void)
{
	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		return;
	}
	recvMrkStep_initstyle();
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&mrk_step_bck_style);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,440, 106);
	lv_obj_set_pos(apprecv_bsc->newMsgWinObj,180,180);

	appRecv_win_mode_now_dis = 14;

	mrk_step_mode.top_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(mrk_step_mode.top_obj,&apprecv_bsc->menu_bck_style);
	lv_label_set_body_draw(mrk_step_mode.top_obj,true);
	lv_label_set_text(mrk_step_mode.top_obj,cp_recv_mrk_step_mode[str_recv.en_lan][APP_RECEIVER_NAME]);

	mrk_step_mode.num_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(mrk_step_mode.num_obj,&mrk_step_bck_style);


	mrk_step_freq.top_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(mrk_step_freq.top_obj,&apprecv_bsc->menu_bck_style);
	lv_label_set_body_draw(mrk_step_freq.top_obj,true);
	lv_label_set_text(mrk_step_freq.top_obj,cp_recv_mrk_step_freq[str_recv.en_lan][APP_RECEIVER_NAME]);

	calculate_str(apprecvSaveValue[apprecv_base_chan].mrk_step_freq/1e3,6,buf_num,buf_unit,true);
//	printf_str("str = %s,%s",buf_num,buf_unit);

	mrk_step_freq.num_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(mrk_step_freq.num_obj,&mrk_step_bck_style);
	lv_label_set_text(mrk_step_freq.num_obj,buf_num);

	mrk_step_freq.unit_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(mrk_step_freq.unit_obj,&mrk_step_bck_style);
	lv_label_set_text(mrk_step_freq.unit_obj,buf_unit);

	char buf[120];
	snprintf(buf,120,"%s:%s%s",cp_recv_mrk_step_real[str_recv.en_lan][APP_RECEIVER_NAME],buf_num,buf_unit);

	mrk_step_real_freq_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(mrk_step_real_freq_obj,&mrk_step_bck_style);
	lv_label_set_body_draw(mrk_step_real_freq_obj,true);
	lv_label_set_text(mrk_step_real_freq_obj,buf);


	mrk_step_pixel.top_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(mrk_step_pixel.top_obj,&apprecv_bsc->menu_bck_style);
	lv_label_set_body_draw(mrk_step_pixel.top_obj,true);
	lv_label_set_text(mrk_step_pixel.top_obj,cp_recv_mrk_step_pixel[str_recv.en_lan][APP_RECEIVER_NAME]);

	mrk_step_pixel.num_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(mrk_step_pixel.num_obj,&mrk_step_bck_style);

	snprintf(buf,120,"%d",apprecvSaveValue[apprecv_base_chan].mrk_step);
	lv_label_set_text(mrk_step_pixel.num_obj,buf);

	mrk_step_pixel.unit_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(mrk_step_pixel.unit_obj,&mrk_step_bck_style);
	lv_label_set_text(mrk_step_pixel.unit_obj,cp_recv_mrk_step_pixel[str_recv.en_lan][APP_RECEIVER_NAME]);

	recvMrkStep_disHid_refresh();

	lv_obj_set_pos(mrk_step_mode.top_obj, 20,10);
	lv_obj_align(mrk_step_mode.num_obj,mrk_step_mode.top_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);

	lv_obj_set_pos(mrk_step_freq.top_obj, 20,41);
	lv_obj_align(mrk_step_freq.num_obj,mrk_step_freq.top_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(mrk_step_freq.unit_obj,mrk_step_freq.num_obj,LV_ALIGN_OUT_RIGHT_MID,4,0);

	lv_obj_align(mrk_step_real_freq_obj,apprecv_bsc->newMsgWinObj,LV_ALIGN_IN_RIGHT_MID,-10,0);

	lv_obj_set_pos(mrk_step_pixel.top_obj, 20,72);
	lv_obj_align(mrk_step_pixel.num_obj,mrk_step_pixel.top_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(mrk_step_pixel.unit_obj,mrk_step_pixel.num_obj,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_set_hidden(mrk_step_pixel.unit_obj,true);
}
static int recvMrkStepMenuExit(void * param)
{
	recvMrkStepDisDelete();
	recvMrkStep_buttonExit();
	return 0;
}
static int recvMrkStepNormalBut(void * param)
{
	apprecvSaveValue[apprecv_base_chan].mrk_step_by_normal = 1;
	recvMrkStep_disHid_refresh();
	pubNumKey_enter_exit();
	recvButtonClearDgt();
	recvMrkStepButton();
	if(apprecvSaveValue[apprecv_base_chan].mrk_step_by_normal == 1)
	{
		lv_obj_set_hidden(dispMrkStepInChart_obj,true);
	}
	else
	{
		lv_obj_set_hidden(dispMrkStepInChart_obj,false);
	}
	return 0;
}
static int recvMrkStepCustomBut(void * param)
{
	apprecvSaveValue[apprecv_base_chan].mrk_step_by_normal = 0;
	recvMrkStep_disHid_refresh();
	pubNumKey_enter_exit();
	recvButtonClearDgt();
	recvMrkStepButton();
	if(apprecvSaveValue[apprecv_base_chan].mrk_step_by_normal == 1)
	{
		lv_obj_set_hidden(dispMrkStepInChart_obj,true);
	}
	else
	{
		lv_obj_set_hidden(dispMrkStepInChart_obj,false);
	}
	return 0;
}


static void recvExitNumKeyMrkStep(void)
{
	recvMrkStepButton();
}
static void recvSetMrkStepFreqRealRefresh(void)
{
	float index = apprecvSaveValue[apprecv_base_chan].span * 1e3 / 800;
	apprecvSaveValue[apprecv_base_chan].mrk_step = (uint16_t)(freq_temp/index + 0.5);
	apprecvSaveValue[apprecv_base_chan].mrk_step_freq = index * apprecvSaveValue[apprecv_base_chan].mrk_step;
	calculate_str(apprecvSaveValue[apprecv_base_chan].mrk_step_freq/1e3,6,buf_num,buf_unit,true);
	char buf[120];
	snprintf(buf,120,"%s:%s%s",cp_recv_mrk_step_real[str_recv.en_lan][APP_RECEIVER_NAME],buf_num,buf_unit);
	lv_label_set_text(mrk_step_real_freq_obj,buf);
	lv_obj_align(mrk_step_real_freq_obj,apprecv_bsc->newMsgWinObj,LV_ALIGN_IN_RIGHT_MID,-10,0);
	snprintf(buf,120,"%d",apprecvSaveValue[apprecv_base_chan].mrk_step);
	lv_label_set_text(mrk_step_pixel.num_obj,buf);
	recvDispMrkStepInChartRefresh_bsc();
}
static void recvSetMrkStepFreq(uint8_t style)
{
	freq_temp = (float)pubNumKey->set_value*1e3;
	mrk_step_step = (float)pubNumKey->set_step * 1e3;
	apprecvSaveValue[apprecv_base_chan].mrk_step_freq = freq_temp;
	recvSetMrkStepFreqRealRefresh();
	if(style == 1)return;
	recvMrkStepFreqDgtKeyInit(1);
}

static void recvMrkStepFreqDgtKeyInit(uint8_t style)
{
//	printf_str("apprecvSaveValue[apprecv_base_chan].span / 4 = %f\n",apprecvSaveValue[apprecv_base_chan].span / 4);
//	printf_str("apprecvSaveValue[apprecv_base_chan].span / 800 = %f\n",apprecvSaveValue[apprecv_base_chan].span / 800);
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 8;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = apprecvSaveValue[apprecv_base_chan].span / 4;
	pubNumKey->set_min_value = apprecvSaveValue[apprecv_base_chan].span / 800;
	pubNumKey->set_step = mrk_step_step/1000.0;
	pubNumKey->set_value = freq_temp / 1000.0;
	pubNumKey->exit_refresh_button = recvExitNumKeyMrkStep;
	pubNumKey->set_value_fun = recvSetMrkStepFreq;
	pubNumKey->topObjBck = mrk_step_freq.top_obj;
	pubNumKey->numObj = mrk_step_freq.num_obj;
	pubNumKey->unitObj = mrk_step_freq.unit_obj;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style =12;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = false;
	pubNumKey->numUnitBck_obj = NULL;
	snprintf(pubNumKey->unit,20,"%s","kHz");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int recvMrkStepFreq_enter(void * param)
{
	pubNumKey_enter_exit();
	recvMrkStepFreqDgtKeyInit(0);
	return 0;
}
static void recvSetMrkStepPixelRefresh(void)
{
	float index = apprecvSaveValue[apprecv_base_chan].span * 1e3 / 800;
	apprecvSaveValue[apprecv_base_chan].mrk_step_freq = index * apprecvSaveValue[apprecv_base_chan].mrk_step;
	freq_temp = apprecvSaveValue[apprecv_base_chan].mrk_step_freq;
	calculate_str(apprecvSaveValue[apprecv_base_chan].mrk_step_freq/1e3,6,buf_num,buf_unit,true);
	char buf[120];
	snprintf(buf,120,"%s:%s%s",cp_recv_mrk_step_real[str_recv.en_lan][APP_RECEIVER_NAME],buf_num,buf_unit);
	lv_label_set_text(mrk_step_freq.num_obj,buf_num);
	lv_label_set_text(mrk_step_freq.unit_obj,buf_unit);
	lv_obj_align(mrk_step_freq.num_obj,mrk_step_freq.top_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(mrk_step_freq.unit_obj,mrk_step_freq.num_obj,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_label_set_text(mrk_step_real_freq_obj,buf);
	lv_obj_align(mrk_step_real_freq_obj,apprecv_bsc->newMsgWinObj,LV_ALIGN_IN_RIGHT_MID,-10,0);
	recvDispMrkStepInChartRefresh_bsc();
}
static void recvExitNumKeyMrkStepPixel(void)
{
	recvMrkStepButton();
}
static void recvSetMrkStepPixel(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].mrk_step = (uint16_t)pubNumKey->set_value;
	mrk_step_pixel_step = (uint16_t)pubNumKey->set_step;
	recvSetMrkStepPixelRefresh();
	if(style == 1)return;
	recvMrkStepPixelDgtKeyInit(1);
}
static void recvMrkStepPixelDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value =200;
	pubNumKey->set_min_value =1;
	pubNumKey->set_step = (double)mrk_step_pixel_step;
	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].mrk_step;
	pubNumKey->exit_refresh_button = recvExitNumKeyMrkStepPixel;
	pubNumKey->set_value_fun = recvSetMrkStepPixel;
	pubNumKey->topObjBck = mrk_step_pixel.top_obj;
	pubNumKey->numObj = mrk_step_pixel.num_obj;
	pubNumKey->unitObj = mrk_step_pixel.unit_obj;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style =17;
	pubNumKey->enableDisStr = false;
	snprintf(pubNumKey->unit,20,"%s"," ");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
static int recvMrkStepPixel_enter(void * param)
{
	pubNumKey_enter_exit();
	recvMrkStepPixelDgtKeyInit(0);
	return 0;
}
static void recvMrkStepButton(void)
{
	recvMrkStep_butColor_refresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMrkStepMenuExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_mrk_step_byNormal[str_recv.en_lan][APP_RECEIVER_NAME],recvMrkStepNormalBut);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_Custom[str_recv.en_lan][APP_RECEIVER_NAME],recvMrkStepCustomBut);
	if(apprecvSaveValue[apprecv_base_chan].mrk_step_by_normal == 0)
	{
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_mrk_step_freq[str_recv.en_lan][APP_RECEIVER_NAME],recvMrkStepFreq_enter);
		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_mrk_step_pixel[str_recv.en_lan][APP_RECEIVER_NAME],recvMrkStepPixel_enter);
	}
	else
	{
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	}
}
int recvMrkStep_button_Enter(void * param)
{
	freq_temp = apprecvSaveValue[apprecv_base_chan].mrk_step_freq;
	pubNumKey_enter_exit();
	recvMrkStepInitDis();
	recvMrkStepButton();
	recvButtonClearDgt();
//	recvMrkStepFreqDgtKeyInit(1);
	return 0;
}

/***
*
*/
static void recvDispMrkStepInChartRefresh_bsc(void)
{
	char buf[120];
	calculate_str(apprecvSaveValue[apprecv_base_chan].mrk_step_freq/1e3,6,buf_num,buf_unit,true);

	uint8_t len = calculate_disbuf_len(buf_num,3);
//	printf_str("str_len = %d\n",len);

	if(dispMrkStepInChart_obj == NULL)return;

	if(len != 0)
		buf_num[len] = '\0';

	snprintf(buf,120,"MrkStep:%s%s",buf_num,buf_unit);

	lv_label_set_text(dispMrkStepInChart_obj,buf);
	lv_obj_set_pos(dispMrkStepInChart_obj, 240, 0);
}
void recvDispMrkStepInChartRefresh(void)
{

	float index = apprecvSaveValue[apprecv_base_chan].span * 1e3 / 800;
	apprecvSaveValue[apprecv_base_chan].mrk_step_freq = index * apprecvSaveValue[apprecv_base_chan].mrk_step;
	freq_temp = apprecvSaveValue[apprecv_base_chan].mrk_step_freq;
	recvDispMrkStepInChartRefresh_bsc();
}

static void recvDispMrkStepInChart_init(void)
{
	dispMrkStepInChart_obj= lv_label_create(apprecv_bsc->bsc_chart_obj,NULL);
	lv_obj_set_style(dispMrkStepInChart_obj, &apprecv_bsc->line_style);
	recvDispMrkStepInChartRefresh_bsc();
	if(apprecvSaveValue[apprecv_base_chan].mrk_step_by_normal == 1)
	{
		lv_obj_set_hidden(dispMrkStepInChart_obj,true);
	}
	else
	{
		lv_obj_set_hidden(dispMrkStepInChart_obj,false);
	}
}




