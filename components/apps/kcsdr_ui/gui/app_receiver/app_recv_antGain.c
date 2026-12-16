#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"

static void recvAntGainDgtKeyInit(uint8_t style);
static void recvAntGain_initstyle(void)//暂时调用这个style   因为用相同的背景
{
	lv_style_copy(&apprecv_bsc->CTDT_bck_style, &lv_style_pretty);
	apprecv_bsc->CTDT_bck_style.text.color = LV_COLOR_BLACK;
//	apprecv_bsc->CTDT_bck_style.body.main_color = LV_COLOR_MAKE(0xCC,0xCC,0xCC);
//	apprecv_bsc->CTDT_bck_style.body.grad_color = LV_COLOR_MAKE(0xCC,0xCC,0xCC);
	apprecv_bsc->CTDT_bck_style.body.main_color = LV_COLOR_MAKE(0x69,0x69,0x69);
	apprecv_bsc->CTDT_bck_style.body.grad_color = LV_COLOR_MAKE(0x69,0x69,0x69);
//	apprecv_bsc->CTDT_bck_style.body.main_color = LV_COLOR_TEAL;
//	apprecv_bsc->CTDT_bck_style.body.grad_color = LV_COLOR_TEAL;
	apprecv_bsc->CTDT_bck_style.body.padding.hor = 0;
	apprecv_bsc->CTDT_bck_style.body.padding.ver = 0;
	apprecv_bsc->CTDT_bck_style.body.radius = 0;
}
static void recvAntGainInitDis(void)
{
	recvAntGain_initstyle();
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&apprecv_bsc->CTDT_bck_style);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,200, 40);
	lv_obj_set_pos(apprecv_bsc->newMsgWinObj,80,78);
	appRecv_win_mode_now_dis = 9;

	apprecv_bsc->AntGain_numtop_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->AntGain_numtop_obj,&apprecv_bsc->menu_bck_style);
//	lv_obj_set_style(apprecv_bsc->AntGain_numtop_obj,&apprecv_bsc->menu_bck_style_ecdsel);
	lv_label_set_body_draw(apprecv_bsc->AntGain_numtop_obj,true);

	apprecv_bsc->AntGain_num_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->AntGain_num_obj,&apprecv_bsc->CTDT_bck_style);

	apprecv_bsc->AntGain_num_unit_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->AntGain_num_unit_obj,&apprecv_bsc->CTDT_bck_style);

	char buf[100];
	lv_label_set_text(apprecv_bsc->AntGain_numtop_obj,cp_recv_AntGain1[str_recv.en_lan][APP_RECEIVER_NAME]);
	snprintf(buf,100,"%.2f",apprecvSaveValue[apprecv_base_chan].antGain);
	lv_label_set_text(apprecv_bsc->AntGain_num_obj,buf);
	lv_label_set_text(apprecv_bsc->AntGain_num_unit_obj,"dB");

	lv_obj_set_pos(apprecv_bsc->AntGain_numtop_obj, 20,8);
	lv_obj_align(apprecv_bsc->AntGain_num_obj,apprecv_bsc->AntGain_numtop_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(apprecv_bsc->AntGain_num_unit_obj,apprecv_bsc->AntGain_num_obj,LV_ALIGN_OUT_RIGHT_MID,4,0);
}

static void exitWin(void)
{
	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		lv_obj_del(apprecv_bsc->newMsgWinObj);
		apprecv_bsc->newMsgWinObj = NULL;
		appRecv_win_mode_now_dis = 0;
	}
}
static bool recvExitAntGain = false;
extern int recvLevMenuAdvance(void * param);
static void recvExitNumKeyAntGain(void)
{
	exitWin();
	recvInitButton();
	recv_init_str->LevMenuMore = 0;
//	recvMenuMore3();
//	recvHighMenuMore3(NULL);
	recvLevMenuAdvance(NULL);
	extern void recvEncodeUpCommonInit(void);
	recvEncodeUpCommonInit();
	recvExitAntGain = false;
}
extern void appRecvReturnOldGain(void);
extern void appRecvReturnNewGain(void);
static void recvSetAntGain(uint8_t style)
{
	appRecvReturnOldGain();
	apprecvSaveValue[apprecv_base_chan].antGain = (float)pubNumKey->set_value;
	apprecvSaveValue[apprecv_base_chan].antGain_step = (float)pubNumKey->set_step;
	appRecvReturnNewGain();
	if(style == 0)
	{
		if(recvExitAntGain == true)
			recvAntGainDgtKeyInit(1);
	}

}
static void dgt_stepBack_otherSet(void);
static void recvAntGainDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 2;
	pubNumKey->data_accuracy.bufsize_long = 6;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value =100.0;
	pubNumKey->set_min_value =-100.0;
	pubNumKey->set_step = (double)apprecvSaveValue[apprecv_base_chan].antGain_step;
	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].antGain;
	pubNumKey->exit_refresh_button = recvExitNumKeyAntGain;
	pubNumKey->set_value_fun = recvSetAntGain;
	pubNumKey->topObjBck = apprecv_bsc->AntGain_numtop_obj;
	pubNumKey->numObj = apprecv_bsc->AntGain_num_obj;
	pubNumKey->unitObj = apprecv_bsc->AntGain_num_unit_obj;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->dgt_stepBack_otherSet = dgt_stepBack_otherSet;
	pubNumKey->align_style =16;
	pubNumKey->enableDisStr = true;
	snprintf(pubNumKey->unit,20,"%s","dB");
	if(style == 0)
		pub_numkey_init();
	else
		other_pubnumkey_enterinit();
}
int apprecv_setAntGain(void * param)
{
	exitWin();
	recvAntGainInitDis();
	recvExitAntGain = true;
	extern void recvEcdUpCommonClearStyle(void);
	recvEcdUpCommonClearStyle();
	RecvEcdNotDgtMenu_Exit();
	recvAntGainDgtKeyInit(0);
	return 0;
}
static void dgt_stepBack_otherSet(void)
{
	apprecv_setAntGain(NULL);
}
void recvReturnAntGainWin(void)
{
	apprecv_setAntGain(NULL);
}
