#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"


static void recvdBDivDgtKeyInit(uint8_t style);
static void recvdBDiv_initstyle(void)//暂时调用这个style   因为用相同的背景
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
static void recvdBDivInitDis(void)
{
	recvdBDiv_initstyle();
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&apprecv_bsc->CTDT_bck_style);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,200, 40);
	lv_obj_set_pos(apprecv_bsc->newMsgWinObj,80,70);
	appRecv_win_mode_now_dis = 10;

	apprecv_bsc->dBDiv_numtop_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->dBDiv_numtop_obj,&apprecv_bsc->menu_bck_style);
	lv_label_set_body_draw(apprecv_bsc->dBDiv_numtop_obj,true);

	apprecv_bsc->dBDiv_num_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->dBDiv_num_obj,&apprecv_bsc->CTDT_bck_style);

	apprecv_bsc->dBDiv_num_unit_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->dBDiv_num_unit_obj,&apprecv_bsc->CTDT_bck_style);

	char buf[100];
	lv_label_set_text(apprecv_bsc->dBDiv_numtop_obj,cp_recv_dbDiv[str_recv.en_lan][APP_RECEIVER_NAME]);
	snprintf(buf,100,"%.1f",apprecvSaveValue[apprecv_base_chan].Ref_scale);
	lv_label_set_text(apprecv_bsc->dBDiv_num_obj,buf);
	lv_label_set_text(apprecv_bsc->dBDiv_num_unit_obj,"dB");

	lv_obj_set_pos(apprecv_bsc->dBDiv_numtop_obj, 20,8);
	lv_obj_align(apprecv_bsc->dBDiv_num_obj,apprecv_bsc->dBDiv_numtop_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(apprecv_bsc->dBDiv_num_unit_obj,apprecv_bsc->dBDiv_num_obj,LV_ALIGN_OUT_RIGHT_MID,4,0);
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
static bool recvExitdBDiv = false;
static void recvExitNumKeydBDiv(void)
{
	exitWin();
	recvButtonClearDgt();

	recvLevMenuButtonReturn();
	recvLevMenuAdvance(NULL);
	extern void recvEncodeUpCommonInit(void);
	recvEncodeUpCommonInit();
	recvExitdBDiv =  false;
//	printf_str("exit lev offset\n");
}
//extern void app_recv_refresh_uint(void);
extern void recvdBDivSetEny(float dbdiv);
static void recvSetdBDiv(uint8_t style)
{

	apprecvSaveValue[apprecv_base_chan].Ref_scale = (float)(pubNumKey->set_value);
	apprecvSaveValue[apprecv_base_chan].Ref_scale_step = (float)(pubNumKey->set_step);
//	printf_str("dBDiv = %f",apprecvSaveValue[apprecv_base_chan].Ref_scale);
//	app_recv_refresh_uint();

	recvdBDivSetEny(apprecvSaveValue[apprecv_base_chan].Ref_scale);
	if(style == 0)
	{
		if(recvExitdBDiv == true)
		recvdBDivDgtKeyInit(1);
//		printf_str("enter lev offset\n");
	}
}
static void dgt_stepBack_otherSet(void);
static void recvdBDivDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 4;
	pubNumKey->data_accuracy.decimal_long = 1;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 20;
	pubNumKey->set_min_value =1;
	pubNumKey->set_step = (double)apprecvSaveValue[apprecv_base_chan].Ref_scale_step;
	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].Ref_scale;
	pubNumKey->exit_refresh_button = recvExitNumKeydBDiv;
	pubNumKey->set_value_fun = recvSetdBDiv;
	pubNumKey->topObjBck = apprecv_bsc->dBDiv_numtop_obj;
	pubNumKey->numObj = apprecv_bsc->dBDiv_num_obj;
	pubNumKey->unitObj = apprecv_bsc->dBDiv_num_unit_obj;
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
int apprecv_setdBDiv(void * param)
{

	pubNumKey_enter_exit();
	exitWin();
	recvdBDivInitDis();
	recvExitdBDiv = true;
	extern void recvEcdUpCommonClearStyle(void);
	recvEcdUpCommonClearStyle();
	RecvEcdNotDgtMenu_Exit();
	recvdBDivDgtKeyInit(0);
//	printf_str("pubNumKey->set_step = %f\n",pubNumKey->set_step);
	return 0;
}
static void dgt_stepBack_otherSet(void)
{
	apprecv_setdBDiv(NULL);
}
