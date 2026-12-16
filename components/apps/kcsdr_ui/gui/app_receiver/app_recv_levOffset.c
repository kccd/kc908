#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"


static void recvLevOffsetDgtKeyInit(uint8_t style);
static void recvLevOffset_initstyle(void)//暂时调用这个style   因为用相同的背景
{
	lv_style_copy(&apprecv_bsc->CTDT_bck_style, &lv_style_pretty);
	apprecv_bsc->CTDT_bck_style.text.color = LV_COLOR_BLACK;
//	apprecv_bsc->CTDT_bck_style.body.main_color = LV_COLOR_MAKE(0xCC,0xCC,0xCC);
//	apprecv_bsc->CTDT_bck_style.body.grad_color = LV_COLOR_MAKE(0xCC,0xCC,0xCC);
	apprecv_bsc->CTDT_bck_style.body.main_color = LV_COLOR_MAKE(0x69,0x69,0x69);
	apprecv_bsc->CTDT_bck_style.body.grad_color = LV_COLOR_MAKE(0x69,0x69,0x69);
	apprecv_bsc->CTDT_bck_style.body.padding.hor = 0;
	apprecv_bsc->CTDT_bck_style.body.padding.ver = 0;
	apprecv_bsc->CTDT_bck_style.body.radius = 0;
}
static void recvLevOffsetInitDis(void)
{
	recvLevOffset_initstyle();
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&apprecv_bsc->CTDT_bck_style);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,200, 40);
	lv_obj_set_pos(apprecv_bsc->newMsgWinObj,80,78);
	appRecv_win_mode_now_dis = 10;

	apprecv_bsc->LevOffset_numtop_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->LevOffset_numtop_obj,&apprecv_bsc->menu_bck_style);
	lv_label_set_body_draw(apprecv_bsc->LevOffset_numtop_obj,true);

	apprecv_bsc->LevOffset_num_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->LevOffset_num_obj,&apprecv_bsc->CTDT_bck_style);

	apprecv_bsc->LevOffset_num_unit_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->LevOffset_num_unit_obj,&apprecv_bsc->CTDT_bck_style);

	char buf[100];
	lv_label_set_text(apprecv_bsc->LevOffset_numtop_obj,cp_recv_LevOffset1[str_recv.en_lan][APP_RECEIVER_NAME]);
	snprintf(buf,100,"%.2f",apprecvSaveValue[apprecv_base_chan].LevOffset);
	lv_label_set_text(apprecv_bsc->LevOffset_num_obj,buf);
	lv_label_set_text(apprecv_bsc->LevOffset_num_unit_obj,"dB");

	lv_obj_set_pos(apprecv_bsc->LevOffset_numtop_obj, 20,8);
	lv_obj_align(apprecv_bsc->LevOffset_num_obj,apprecv_bsc->LevOffset_numtop_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(apprecv_bsc->LevOffset_num_unit_obj,apprecv_bsc->LevOffset_num_obj,LV_ALIGN_OUT_RIGHT_MID,4,0);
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
static bool recvExitLevOffset = false;
extern int recvLevMenuMore2(void * param);
static void recvExitNumKeyLevOffset(void)
{
	exitWin();
	recvInitButton();
	recv_init_str->LevMenuMore = 1;

//	extern void recvLevMenuButtonReturn(void);
//	recvLevMenuButtonReturn();
	recvLevMenuMore2(NULL);
	extern void recvEncodeUpCommonInit(void);
	recvEncodeUpCommonInit();
	recvExitLevOffset =  false;
//	printf_str("exit lev offset\n");
}
extern void appRecvReturnOldGain(void);
extern void appRecvReturnNewGain(void);
static void recvSetLevOffset(uint8_t style)
{

	appRecvReturnOldGain();
	apprecvSaveValue[apprecv_base_chan].LevOffset = (float)(pubNumKey->set_value);
	apprecvSaveValue[apprecv_base_chan].LevOffset_step = (float)(pubNumKey->set_step);
//	printf_str("offset = %f",apprecvSaveValue[apprecv_base_chan].LevOffset);
	appRecvReturnNewGain();
	if(style == 0)
	{
		if(recvExitLevOffset == true)
		recvLevOffsetDgtKeyInit(1);
//		printf_str("enter lev offset\n");
	}
}
static void dgt_stepBack_otherSet(void);
static void recvLevOffsetDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 2;
	pubNumKey->data_accuracy.decimal_long = 2;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 100.0;
	pubNumKey->set_min_value =-100.0;
	pubNumKey->set_step = (double)apprecvSaveValue[apprecv_base_chan].LevOffset_step;
	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].LevOffset;
	pubNumKey->exit_refresh_button = recvExitNumKeyLevOffset;
	pubNumKey->set_value_fun = recvSetLevOffset;
	pubNumKey->topObjBck = apprecv_bsc->LevOffset_numtop_obj;
	pubNumKey->numObj = apprecv_bsc->LevOffset_num_obj;
	pubNumKey->unitObj = apprecv_bsc->LevOffset_num_unit_obj;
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
	{
		other_pubnumkey_enterinit();
	}
}
int apprecv_setLevOffset(void * param)
{

	pubNumKey_enter_exit();
	exitWin();
	recvLevOffsetInitDis();
	recvExitLevOffset = true;
	extern void recvEcdUpCommonClearStyle(void);
	recvEcdUpCommonClearStyle();
	RecvEcdNotDgtMenu_Exit();

	recvLevOffsetDgtKeyInit(0);
//	printf_str("pubNumKey->set_step = %f\n",pubNumKey->set_step);
	return 0;
}
static void dgt_stepBack_otherSet(void)
{
	apprecv_setLevOffset(NULL);
}
void recvReturnLevOffsetWin(void)
{
	apprecv_setLevOffset(NULL);
}
