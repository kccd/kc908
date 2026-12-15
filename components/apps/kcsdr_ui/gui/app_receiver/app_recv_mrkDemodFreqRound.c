#include <math.h>
#include "app_recv_display.h"
#include "stdbool.h"
#include "stdint.h"


static lv_style_t recvMrkDemodFreqRound_bck_style;

typedef struct{
	lv_obj_t * top_obj;
	lv_obj_t * num_obj;
	lv_obj_t * unit_obj;
}recvMrkDemodFreqRound_obj;
static char buf_num[100],buf_unit[100];

static recvMrkDemodFreqRound_obj recvMrkDemodFreqRound_mode;
static recvMrkDemodFreqRound_obj recvMrkDemodFreqRound_freq;
static recvMrkDemodFreqRound_obj recvMrkDemodFreqRound_space;

static float mrk_demod_round_start_step = 1.0;
static float mrk_demod_round_space_step = 0.001;

static lv_obj_t * disprecvMrkDemodFreqRoundStartInChart_obj = NULL;
static lv_obj_t * disprecvMrkDemodFreqRoundRoundInChart_obj = NULL;

extern void recv_marker_demod_onOff(uint8_t status);
extern int recvMrkDemodMenuExit(void * param);
extern 	void recv_mek_set_edit_return(void);
static int recvMrkDemodFreqRound_enter(void * param);

static int recvMrkDemodFreqRoundStart_enter(void * param);
static int recvMrkDemodFreqRoundspace_enter(void * param);
static void recvMrkDemodFreqRoundFreqInChart_init(void);
static void recvMrkDemodFreqRound_disp_hid_refresh(void);
static void recvMrkDemodFreqRoundFreqInChartRefresh_bsc(void);
static void recvMrkDemodFreqRoundStartDgtKeyInit(uint8_t style);
static void recvMrkDemodFreqRoundSpaceDgtKeyInit(uint8_t style);

static void recvMrkDemodRoundDisDelete(void)
{
	lv_obj_del(apprecv_bsc->newMsgWinObj);
	apprecv_bsc->newMsgWinObj = NULL;
	appRecv_win_mode_now_dis = 0;
}
/*
 *接口初始化函数.,在进入接收机后立马初始化该函数,主要作用是显示在表格上
 */
void recvMrkDemodRound_init_freq(void)
{

	recvMrkDemodFreqRoundFreqInChart_init();
}

static void recvMarkMenu1ButColorRefresh(void)
{
	if(recv_dis->marker_cnt + 1 == apprecvSaveValue[apprecv_base_chan].demod_status)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	else
	{
		recvMainMenu.button1->background_color_index = 0;
	}

	if(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_onoff == 1)
	{
		recvMainMenu.button2->background_color_index = 4;
	}
	else
	{
		recvMainMenu.button2->background_color_index = 0;
	}

}

//extern int recvMarkerSpan_enlarge(void * param);
static void recvMrkZoomInButRefresh(void)
{
//	if(apprecvSaveValue[apprecv_base_chan].demod_status - 1 == recv_dis->marker_cnt)
//	{
//		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_MarkerSpan[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerSpan_enlarge);
//	}
//	else
//	{
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	}
}
/*
 *mrk解调的开关.分为四级 不同的入口对应了不同参数
 */
static  int recv_marker1_demod_onOff(void * param)
{
	recv_marker_demod_onOff(1);
	recvMrkDemodFreqRound_disp_hid_refresh();
	recvMrkZoomInButRefresh();
	return 0;
}
static  int recv_marker2_demod_onOff(void * param)
{
	recv_marker_demod_onOff(2);
	recvMrkDemodFreqRound_disp_hid_refresh();
	recvMrkZoomInButRefresh();
	return 0;
}
static  int recv_marker3_demod_onOff(void * param)
{
	recv_marker_demod_onOff(3);
	recvMrkDemodFreqRound_disp_hid_refresh();
	recvMrkZoomInButRefresh();
	return 0;
}
static  int recv_marker4_demod_onOff(void * param)
{
	recv_marker_demod_onOff(4);
	recvMrkDemodFreqRound_disp_hid_refresh();
	recvMrkZoomInButRefresh();
	return 0;
}

static void recvMrkDemodBut_main(uint8_t mrk_index)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMrkDemodMenuExit);

	if(mrk_index == 1)
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OnOff[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker1_demod_onOff);
	else if(mrk_index == 2)
		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OnOff[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker2_demod_onOff);
	else if(mrk_index == 3)
		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OnOff[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker3_demod_onOff);
	else
		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OnOff[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker4_demod_onOff);

	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_mrk_demod_freqRound[str_recv.en_lan][APP_RECEIVER_NAME],recvMrkDemodFreqRound_enter);

	recvMrkZoomInButRefresh();

	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
}



/*
 * 进入取整的初始化函数,整个文件的入口函数.
 */
void recvMrkDemodFreqRound_init(uint8_t mrk_index)
{
	recvMrkDemodBut_main(mrk_index);
	recvMarkMenu1ButColorRefresh();
	recv_mek_set_edit_return();
}
void recvFastChgMrkButColorRefreshForDemodOnOff(void)
{
	if(recvMainMenuVFO.key2.shortdownfun == recvMrkDemodFreqRound_enter)
	{
		recvMarkMenu1ButColorRefresh();
		recvMrkDemodFreqRound_init(recv_dis->marker_cnt+1);
	}
}
/*
 *
 *弹窗显示创建
 *
 */
static void recvMrkDemodFreqRound_initstyle(void)
{
	lv_style_copy(&recvMrkDemodFreqRound_bck_style, &lv_style_pretty);
	recvMrkDemodFreqRound_bck_style.text.color = LV_COLOR_BLACK;
	recvMrkDemodFreqRound_bck_style.body.main_color = LV_COLOR_MAKE(0x80,0x80,0x80);
	recvMrkDemodFreqRound_bck_style.body.grad_color = LV_COLOR_MAKE(0x80,0x80,0x80);
	recvMrkDemodFreqRound_bck_style.body.padding.hor = 0;
	recvMrkDemodFreqRound_bck_style.body.padding.ver = 0;
	recvMrkDemodFreqRound_bck_style.body.radius = 0;
}
static void recvMrkDemodFreqRoundInitDis(void)
{
	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		return;
	}
	recvMrkDemodFreqRound_initstyle();

	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&recvMrkDemodFreqRound_bck_style);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,300, 106);
	lv_obj_set_pos(apprecv_bsc->newMsgWinObj,240,180);

	appRecv_win_mode_now_dis = 15; //这里是显示类型.第几类

	recvMrkDemodFreqRound_mode.top_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(recvMrkDemodFreqRound_mode.top_obj,&apprecv_bsc->menu_bck_style_cannotseld);
	lv_label_set_body_draw(recvMrkDemodFreqRound_mode.top_obj,true);
	lv_label_set_text(recvMrkDemodFreqRound_mode.top_obj,cp_recv_mrk_demod_freqRound[str_recv.en_lan][APP_RECEIVER_NAME]);

	recvMrkDemodFreqRound_mode.num_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(recvMrkDemodFreqRound_mode.num_obj,&recvMrkDemodFreqRound_bck_style);


	recvMrkDemodFreqRound_freq.top_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(recvMrkDemodFreqRound_freq.top_obj,&apprecv_bsc->menu_bck_style_cannotseld);
	lv_label_set_body_draw(recvMrkDemodFreqRound_freq.top_obj,true);
	lv_label_set_text(recvMrkDemodFreqRound_freq.top_obj,cp_recv_mrk_demod_startFreq[str_recv.en_lan][APP_RECEIVER_NAME]);

	calculate_str(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_start,6,buf_num,buf_unit,true);
//	printf_str("str = %s,%s",buf_num,buf_unit);

	recvMrkDemodFreqRound_freq.num_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(recvMrkDemodFreqRound_freq.num_obj,&recvMrkDemodFreqRound_bck_style);
	lv_label_set_text(recvMrkDemodFreqRound_freq.num_obj,buf_num);

	recvMrkDemodFreqRound_freq.unit_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(recvMrkDemodFreqRound_freq.unit_obj,&recvMrkDemodFreqRound_bck_style);
	lv_label_set_text(recvMrkDemodFreqRound_freq.unit_obj,buf_unit);

//	char buf[100];

	recvMrkDemodFreqRound_space.top_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(recvMrkDemodFreqRound_space.top_obj,&apprecv_bsc->menu_bck_style_cannotseld);
	lv_label_set_body_draw(recvMrkDemodFreqRound_space.top_obj,true);
	lv_label_set_text(recvMrkDemodFreqRound_space.top_obj,cp_recv_mrk_demod_roundSpace[str_recv.en_lan][APP_RECEIVER_NAME]);

	calculate_str(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_space,6,buf_num,buf_unit,true);

	recvMrkDemodFreqRound_space.num_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(recvMrkDemodFreqRound_space.num_obj,&recvMrkDemodFreqRound_bck_style);

	lv_label_set_text(recvMrkDemodFreqRound_space.num_obj,buf_num);

	recvMrkDemodFreqRound_space.unit_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(recvMrkDemodFreqRound_space.unit_obj,&recvMrkDemodFreqRound_bck_style);
	lv_label_set_text(recvMrkDemodFreqRound_space.unit_obj,buf_unit);
//
//	recvMrkStep_disHid_refresh();
//
	lv_obj_set_pos(recvMrkDemodFreqRound_mode.top_obj, 20,10);
	lv_obj_align(recvMrkDemodFreqRound_mode.num_obj,recvMrkDemodFreqRound_mode.top_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
//
	lv_obj_set_pos(recvMrkDemodFreqRound_freq.top_obj, 20,41);
	lv_obj_align(recvMrkDemodFreqRound_freq.num_obj,recvMrkDemodFreqRound_freq.top_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(recvMrkDemodFreqRound_freq.unit_obj,recvMrkDemodFreqRound_freq.num_obj,LV_ALIGN_OUT_RIGHT_MID,4,0);

	lv_obj_set_pos(recvMrkDemodFreqRound_space.top_obj, 20,72);
	lv_obj_align(recvMrkDemodFreqRound_space.num_obj,recvMrkDemodFreqRound_space.top_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(recvMrkDemodFreqRound_space.unit_obj,recvMrkDemodFreqRound_space.num_obj,LV_ALIGN_OUT_RIGHT_MID,4,0);
//	lv_obj_set_hidden(recvMrkDemodFreqRound_space.unit_obj,true);
}

static int recvMrkDemodFreqRoundExit(void *param)
{
	recvMrkDemodFreqRound_init(recv_dis->marker_cnt + 1);
	recvMrkDemodRoundDisDelete();
	return 0;
}
static void recvMrkDemodFreqRoundButColor(void)
{
	if(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_onoff == 1)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	else
	{
		recvMainMenu.button1->background_color_index = 0;
	}

	recvMainMenu.button2->background_color_index = 0;
}

static void recvMrkDemodFreqRound_onoffDisplayRefresh(void)
{
	if(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_onoff == 1)
	{
		lv_label_set_text(recvMrkDemodFreqRound_mode.num_obj,cp_recv_ON[str_recv.en_lan][APP_RECEIVER_NAME]);
	}
	else
	{
		lv_label_set_text(recvMrkDemodFreqRound_mode.num_obj,cp_recv_OFF[str_recv.en_lan][APP_RECEIVER_NAME]);
	}
	lv_obj_align(recvMrkDemodFreqRound_mode.num_obj,recvMrkDemodFreqRound_mode.top_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
}
static int recvMrkDemodFreqRound_onoff(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_onoff == 1)
	{
		apprecvSaveValue[apprecv_base_chan].mrk_demod_round_onoff = 0;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].mrk_demod_round_onoff = 1;
	}
	recvMrkDemodFreqRoundButColor();
	recvMrkDemodFreqRound_onoffDisplayRefresh();
	recvMrkDemodFreqRound_disp_hid_refresh();
	return 0;
}
static void recvMrkDemodFreqRound_but(void)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMrkDemodFreqRoundExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_mrk_demod_onoff[str_recv.en_lan][APP_RECEIVER_NAME],recvMrkDemodFreqRound_onoff);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_mrk_demod_startFreq[str_recv.en_lan][APP_RECEIVER_NAME],recvMrkDemodFreqRoundStart_enter);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_mrk_demod_roundSpace[str_recv.en_lan][APP_RECEIVER_NAME],recvMrkDemodFreqRoundspace_enter);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
}
static int recvMrkDemodFreqRound_enter(void * param)
{
	recvMrkDemodFreqRoundButColor();
	recvMrkDemodFreqRound_but();
	pubNumKey_enter_exit();
	recvMrkDemodFreqRoundInitDis();
	recvMrkDemodFreqRound_onoffDisplayRefresh();
	recvButtonClearDgt();
	return 0;
}

void recvFastChgMrkButColorRefreshForDemodFreqRound(void)
{
	if(recvMainMenuVFO.key2.shortdownfun == recvMrkDemodFreqRoundStart_enter)
	{
		recvMrkDemodFreqRoundButColor();
	}
}
/*
 *数字按键部分
 *数字按键部分
 *
 *
 */

static void recvExitNumKeyDemodFreqRoundStart(void)
{
	recvMrkDemodFreqRound_but();
	recvMrkDemodFreqRoundButColor();
}
static void recvMrkDemodFreqRoundStartFreq(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].mrk_demod_round_start = (double)pubNumKey->set_value;
	mrk_demod_round_start_step = (float)pubNumKey->set_step;
	recvMrkDemodFreqRoundFreqInChartRefresh_bsc();
	if(style == 1)return;
	recvMrkDemodFreqRoundStartDgtKeyInit(1);
}
static void recvMrkDemodFreqRoundStartDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 5;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 12;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = KC908FreqRange.RX_PORT2_MAXFREQ;
	pubNumKey->set_min_value = 0.0;
	pubNumKey->set_step = mrk_demod_round_start_step;
	pubNumKey->set_value = apprecvSaveValue[apprecv_base_chan].mrk_demod_round_start;
	pubNumKey->exit_refresh_button = recvExitNumKeyDemodFreqRoundStart;
	pubNumKey->set_value_fun = recvMrkDemodFreqRoundStartFreq;
	pubNumKey->topObjBck = recvMrkDemodFreqRound_freq.top_obj;
	pubNumKey->numObj = recvMrkDemodFreqRound_freq.num_obj;
	pubNumKey->unitObj = recvMrkDemodFreqRound_freq.unit_obj;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style = 6;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = false;
	pubNumKey->numUnitBck_obj = NULL;
	snprintf(pubNumKey->unit,20,"%s","MHz");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int recvMrkDemodFreqRoundStart_enter(void * param)
{
	pubNumKey_enter_exit();
	recvMrkDemodFreqRoundStartDgtKeyInit(0);
	return 0;
}
/*
 * round space
 *
 */
static void recvExitNumKeyDemodFreqRoundSpace(void)
{
	recvMrkDemodFreqRound_but();
	recvMrkDemodFreqRoundButColor();
}
static void recvMrkDemodFreqRoundSpaceFreq(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].mrk_demod_round_space = (double)pubNumKey->set_value;
	mrk_demod_round_space_step = (float)pubNumKey->set_step;
	recvMrkDemodFreqRoundFreqInChartRefresh_bsc();
	if(style == 1)return;
	recvMrkDemodFreqRoundSpaceDgtKeyInit(1);
}
static void recvMrkDemodFreqRoundSpaceDgtKeyInit(uint8_t style)
{

	pubNumKey->data_accuracy.interger_long = 5;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 12;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 15.0;
	pubNumKey->set_min_value = 0.0001;
	pubNumKey->set_step = mrk_demod_round_space_step;
	pubNumKey->set_value = apprecvSaveValue[apprecv_base_chan].mrk_demod_round_space;
	pubNumKey->exit_refresh_button = recvExitNumKeyDemodFreqRoundSpace;
	pubNumKey->set_value_fun = recvMrkDemodFreqRoundSpaceFreq;
	pubNumKey->topObjBck = recvMrkDemodFreqRound_space.top_obj;
	pubNumKey->numObj = recvMrkDemodFreqRound_space.num_obj;
	pubNumKey->unitObj = recvMrkDemodFreqRound_space.unit_obj;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style = 6;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = false;
	pubNumKey->numUnitBck_obj = NULL;
	snprintf(pubNumKey->unit,20,"%s","MHz");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int recvMrkDemodFreqRoundspace_enter(void * param)
{
	pubNumKey_enter_exit();
	recvMrkDemodFreqRoundSpaceDgtKeyInit(0);
	return 0;
}


/**
 * *显示FSP 和 FST 的刷新
   *注,这里有频率小数收整功能(未使用)
*/
static void recvMrkDemodFreqRoundFreqInChartRefresh_bsc(void)
{
	char buf[120];
	calculate_str(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_start,6,buf_num,buf_unit,true);

//	uint8_t len = calculate_disbuf_len(buf_num,3);
//	printf_str("str_len = %d\n",len);

	if(disprecvMrkDemodFreqRoundStartInChart_obj == NULL)return;

//	if(len != 0)
//		buf_num[len] = '\0';

	snprintf(buf,120,"FST:%s%s",buf_num,buf_unit);

	lv_label_set_text(disprecvMrkDemodFreqRoundStartInChart_obj,buf);
	lv_obj_set_pos(disprecvMrkDemodFreqRoundStartInChart_obj, 240, 0);


	calculate_str(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_space,6,buf_num,buf_unit,true);

//	uint8_t len = calculate_disbuf_len(buf_num,3);
//	printf_str("str_len = %d\n",len);

	if(disprecvMrkDemodFreqRoundRoundInChart_obj == NULL)return;

//	if(len != 0)
//		buf_num[len] = '\0';

	snprintf(buf,120,"FSP:%s%s",buf_num,buf_unit);

	lv_label_set_text(disprecvMrkDemodFreqRoundRoundInChart_obj,buf);
	lv_obj_set_pos(disprecvMrkDemodFreqRoundRoundInChart_obj, 240, 16);
}
static void recvMrkDemodFreqRound_disp_hid_refresh(void)
{
	if(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_onoff == 1 && apprecvSaveValue[apprecv_base_chan].demod_status != 0)
	{
		lv_obj_set_hidden(disprecvMrkDemodFreqRoundStartInChart_obj,false);
		lv_obj_set_hidden(disprecvMrkDemodFreqRoundRoundInChart_obj,false);
	}
	else
	{
		lv_obj_set_hidden(disprecvMrkDemodFreqRoundStartInChart_obj,true);
		lv_obj_set_hidden(disprecvMrkDemodFreqRoundRoundInChart_obj,true);
	}
}

static void recvMrkDemodFreqRoundFreqInChart_init(void)
{
	disprecvMrkDemodFreqRoundStartInChart_obj= lv_label_create(apprecv_bsc->bsc_chart_obj,NULL);
	lv_obj_set_style(disprecvMrkDemodFreqRoundStartInChart_obj, &apprecv_bsc->line_style);
	disprecvMrkDemodFreqRoundRoundInChart_obj = lv_label_create(apprecv_bsc->bsc_chart_obj,NULL);
	lv_obj_set_style(disprecvMrkDemodFreqRoundRoundInChart_obj, &apprecv_bsc->line_style);

	recvMrkDemodFreqRoundFreqInChartRefresh_bsc();
	recvMrkDemodFreqRound_disp_hid_refresh();
}
/*
 * 通过获取当前频率,重新根据起始和间隔,进行频率取整
 * 如果计算出取整频率大于span/2 ,则返回中心频率,如果取整开关和mrk解调开关没有同时打开,则返回传递值
 * now_freq ->传递当前频率(浮点)
 *
 */
double recvMrkDemodFreqRealFreqGetFromFreq(double now_freq)
{

	int64_t now_freq_int = (int64_t)(now_freq * 1e6 + 0.5);
	int64_t peak_freqround_start = (int64_t)(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_start*1e6 + 0.5);
	int64_t peak_freqround_space = (int64_t)(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_space*1e6 + 0.5);
	if(apprecvSaveValue[apprecv_base_chan].demod_status != 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_onoff == 1)
		{
			if(now_freq_int >= peak_freqround_start)
			{
				now_freq_int = peak_freqround_start + (int64_t)((float)(now_freq_int - peak_freqround_start)/peak_freqround_space + 0.5) * peak_freqround_space;
			}
			else
			{
				now_freq_int = peak_freqround_start - (int64_t)((float)(peak_freqround_start - now_freq_int)/peak_freqround_space + 0.5) * peak_freqround_space;
			}

			int64_t offset = 0;
			int64_t center = (int64_t)(apprecvSaveValue[apprecv_base_chan].center * 1e6 + 0.5);
			if(now_freq_int > center)
			{
				offset = now_freq_int - center;
			}
			else
			{
				offset = center - now_freq_int;
			}
			if(offset > (int64_t)(apprecvSaveValue[apprecv_base_chan].span * 1e6 / 2 + 0.5))
			{
				now_freq_int = center;
			}

			return (double)now_freq_int / 1e6;
		}
	}
	return now_freq;
}
/*
 * 通过获取当前频率,重新根据起始和间隔,进行频率取整
 * 如果计算出取整频率大于span/2 ,则返回中心频率,如果取整开关和mrk解调开关没有同时打开,则返回传递值
 * now_freq ->传递当前频率(整型)
 *
 */
int64_t recvMrkDemodFreqRealFreqGetFromFreq_int64_t(int64_t now_freq)
{
	int64_t now_freq_int = now_freq;
	int64_t peak_freqround_start = (int64_t)(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_start*1e6 + 0.5);
	int64_t peak_freqround_space = (int64_t)(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_space*1e6 + 0.5);
	if(apprecvSaveValue[apprecv_base_chan].demod_status != 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].mrk_demod_round_onoff == 1)
		{
			if(now_freq_int >= peak_freqround_start)
			{
				now_freq_int = peak_freqround_start + (int64_t)((float)(now_freq_int - peak_freqround_start)/peak_freqround_space + 0.5) * peak_freqround_space;
			}
			else
			{
				now_freq_int = peak_freqround_start - (int64_t)((float)(peak_freqround_start - now_freq_int)/peak_freqround_space + 0.5) * peak_freqround_space;
			}

			int64_t offset = 0;
			int64_t center = (int64_t)(apprecvSaveValue[apprecv_base_chan].center * 1e6 + 0.5);
			if(now_freq_int > center)
			{
				offset = now_freq_int - center;
			}
			else
			{
				offset = center - now_freq_int;
			}
			if(offset > (int64_t)(apprecvSaveValue[apprecv_base_chan].span * 1e6 / 2 + 0.5))
			{
				now_freq_int = center;
			}

			return now_freq_int;
		}
	}
	return now_freq;
}
