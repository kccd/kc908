#include "app_recv.h"
#include "app_receiver.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"
#include "app_recv_waterfall.h"
#include "app_recv_vfo.h"
#include "app_recv_encode_down.h"
#include "app_recv_shiftFun.h"
#include "../app_config/app_cfg_sysset_basic.h"

extern UI_STATUS CUR_UI_STATUS;
static bool recv_exit(void * param);
static void recvBtnRamInit(__configmenubar* menu);
extern int runstopfun(void *parm);
extern void SetShiftModefun(int (*fun)(void*));
extern int recvHighMenu(void *param);
__configmenubar recvMainMenu;
configmenugroupnode recvMainMenuVFO;
__strdigitalbatton recvDgtBtn;
receiverStr str_recv;
recv_init_str_t *recv_init_str=NULL;
bool recvNewOBJ = false;
bool recvVFOApply = false;

int  recv_exit_runstop_flag = 1;
bool recv_run_stop_flag_all = true;

uint8_t now_marker_is = 0;
uint8_t recv_now_chan_is = 0;

float recv_fft_AbsdataTemp[RECVFFTBUF_LEN];
static void app_recv_father_bck_crt(void)
{
//	printf_str("**************************************************");
	recv_init_str->app_recv_father_obj=lv_obj_create(lv_scr_act(), NULL);//创建背景
	lv_obj_set_size(recv_init_str->app_recv_father_obj, 800, 420);
	lv_obj_set_pos(recv_init_str->app_recv_father_obj,0,30);

	lv_style_copy(&recv_init_str->app_recv_father_obj_style, &lv_style_plain);
	recv_init_str->app_recv_father_obj_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	recv_init_str->app_recv_father_obj_style.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	recv_init_str->app_recv_father_obj_style.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	lv_obj_set_style(recv_init_str->app_recv_father_obj, &recv_init_str->app_recv_father_obj_style);
}
static const char *cp_lan[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"Receiver"},
	/// Chinese simplified
	{"接收机"},
	/// Chinese traditional
	{""},
};
static void app_recv_disInit(void)
{
	str_recv.en_theme = strfunc_app_config.getTheme();
	str_recv.en_lan = strfunc_app_config.getLanguage();
	userrunmode(cp_lan[str_recv.en_lan][APP_RECEIVER_NAME]);
}
static int recvMenuBar(void * param)
{
	menuStr* button;
	configmenunode* menunode;
	struct list_head *pstr_head = recvMainMenu.phead;
	struct list_head *pstr_menu = &recvMainMenuVFO.key1.str_node;

	 if(pstr_menu == NULL || pstr_head == NULL)
	 {
	 	return 0;
	 }
	for(uint8_t num=0 ;num<5; num++)
	{
		button = list_entry(pstr_head, typeof(*button), str_node);
		menunode = list_entry(pstr_menu,typeof(*menunode),str_node);
		button->func = menunode->shortdownfun;
		button->longfunc = menunode->longdownfun;
		button->cfun = menunode->continuefunc;
		button->shiftfunc = menunode->shiftfunc;
		button->pi8_text = menunode->text;
		pstr_head = pstr_head->next;
		pstr_menu = pstr_menu->next;
	}
	return 0;
}

static uint16_t recvRecordGetCnt = 0;
bool recvRecordingFlag = false;
extern void recvDealRecordStatus(void);
void recvGetRecordstatus(void)
{
	if(recvRecordingFlag == true)
	{
	    if(recvRecordGetCnt < 5)//0.5秒
	    {
	    	recvRecordGetCnt++;
	    }
	    else
	    {
	    	recvDealRecordStatus();
	    	recvRecordGetCnt = 0;
	    }
	}
	else
	{
		recv_PlaseWaitMsg_exit();
	}
}

bool recvTaskFlag = false;

extern bool recv_enter_sft_step_flag;
extern void but_shift_step_refresh(void);
//extern void recv_record_msg_status(void);
extern void recvVFOChangedNotSavedRefresh(void);
extern void recvGainRefreshThread(void);
extern void recvCheckSoundIconNeedDisplay(bool is_run);
extern void recv_demod_freq_refresh(void);
extern void recv_clr_levSql_flag(void);
static void recv_refresh_channal_butColor(void);

extern int recvMarkerMenuAutoPeak_fast(void * param);
extern void recvDealRecordStopMsg(void);
static void recv_send_stop_msg(void)
{
	itf_recv_runStop(0);
}
static void app_recv_main(void *parameter)
{
	if(recv_enter_sft_step_flag == true)
	{
		but_shift_step_refresh();
	}
	else
	{
		recvMenuBar(NULL);
	}
	RunFlag* flag = (RunFlag*)parameter;
	if(*flag == RUN)
	{
		apprecv_run_stop_spec();
		recvGainRefreshThread();
		if(recvTaskFlag == false)
		{
			recvTaskFlag = true;
			apprecv_wf_thread_runStop(true);
			apprecv_bsc_thread_runStop(true);
			appRecvReSend_itf();
			itf_recv_runStop(1);
			recv_run_stop_flag_all = true;
		}
		lv_obj_align(apprecv_bsc->ms_obj[0].num_txt,apprecv_bsc->ms_obj[0].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);//刷新下 DemodMode 的对齐方式
		recvCheckSoundIconNeedDisplay(true);
	}
	else if(*flag == TIMEOUT)
	{
		apprecv_run_stop_spec();
		if(recvTaskFlag == true)
		{
			recvTaskFlag = false;
			apprecv_wf_thread_runStop(false);
			apprecv_bsc_thread_runStop(false);

			if(recvRecordingFlag == true)
			{
				recvDealRecordStopMsg();
				strfunc_common.delay_do_fun = recv_send_stop_msg;
			}
			else
			{
				itf_recv_runStop(0);
			}
			recv_run_stop_flag_all = false;
			extern void recvStopDealline(void);
			recvStopDealline();
		}
		recvCheckSoundIconNeedDisplay(false);
		appRecv_demod_freq = apprecvSaveValue[apprecv_base_chan].demod_freq / 1e6;
	}
	else
	{
		appCfg_powerOff();
	}
    recvVFOChangedNotSavedRefresh();
    recv_demod_freq_refresh();

    recv_clr_levSql_flag();

//	extern void display_for_ctcss_refresh(lv_obj_t * farther_obj,uint8_t dis_style,uint8_t dis_onoff);
//	display_for_ctcss_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle,apprecvSaveValue[apprecv_base_chan].ctcss_display);
	extern void display_for_CTDT_refresh(uint8_t dis_style,uint8_t dis_onoff);
	display_for_CTDT_refresh(appRecv_WinStyle,apprecvSaveValue[apprecv_base_chan].ctcss_display);



}
void recv_is_spec_peakList_to_recv_init(void)
{
	apprecv_leaveStr.win_status = 0;
	apprecv_leaveStr.vfo_status = 0;
	apprecv_leaveStr.is_demod_af = 0;
	apprecv_leaveStr.cursor_marker = 4;
	extern void apprecv_ClearVFOchanEnterMode(void);
	apprecv_ClearVFOchanEnterMode();
}
str_status_port recv_status_port1={
		{
			false,//port1 left
			false
		},
		{
			true,
			false
		},
	};
void init_recv_port_status(void)
{

	if(get_ct_ver_rf_status() == RB_V_4G  || get_ct_ver_rf_status() == RB_V_43G)
	{
		apprecvSaveValue[apprecv_base_chan].input_port = PORT2;
	}

	if(apprecvSaveValue[apprecv_base_chan].input_port == PORT1)
	{
		recv_status_port1.P1.RX = true;
		recv_status_port1.P1.TX = false;
		recv_status_port1.P2.RX = false;
		recv_status_port1.P2.TX = false;
	}
	else
	{
		recv_status_port1.P1.RX = false;
		recv_status_port1.P1.TX = false;
		recv_status_port1.P2.RX = true;
		recv_status_port1.P2.TX = false;

	}
	status_port = &recv_status_port1;
	itf_recv_port(apprecvSaveValue[apprecv_base_chan].input_port);
}
void recvReturnButtonColor(void)
{
	recvMainMenu.button1->background_color_index = 0;
	recvMainMenu.button1->background_color_index_mask = 0;
	recvMainMenu.button2->background_color_index = 0;
	recvMainMenu.button2->background_color_index_mask = 0;
	recvMainMenu.button3->background_color_index = 0;
	recvMainMenu.button3->background_color_index_mask = 0;
	recvMainMenu.button4->background_color_index = 0;
	recvMainMenu.button4->background_color_index_mask = 0;
	recvMainMenu.button5->background_color_index = 0;
	recvMainMenu.button5->background_color_index_mask = 0;
}
#ifdef USE_FAST_EXIT
extern bool VfoChangeEnable;
#endif
extern bool AF_UI_init;
extern void recv_shift_att_init(void);
extern void recv_shift_amp_init(void);
static void recv_mode_init(void);
extern void recvdpx_init(void);
extern void recvTrace_init_func(void);
extern void recvEncodeUpCommonInit(void);
extern void recvEcodeUpCommonInit_first(void);
extern int encode_down_exit(void * param);
extern void recvRefreshPeakListChanDPram(void);
extern void recvMrkStep_init_freq(void);
extern void recvMrkDemodRound_init_freq(void);
extern apprecv_display_t * recv_dis;
bool recv_not_clear_stop_flag = false;
void recv_main(void)
{
	recv_not_clear_stop_flag = true;
	void * param = NULL;
#ifdef USE_FAST_EXIT
	if((CUR_UI_STATUS == RECEIVER) && (VfoChangeEnable == false))
	{
		strfunc_menuBar.changeHead((struct list_head *)&recvMainMenu.phead,MENU_LEV3);
		return ;
	}
#endif

#ifdef USE_FAST_EXIT
	if((delresappfun.delappfun != NULL) && (delresappfun.delappfun != recv_exit))
	{
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;
	}
#else
	if((delresappfun.delappfun != NULL))
	{
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;
	}
#endif
	recv_not_clear_stop_flag = false;

	AF_UI_init =  false;
	app_recv_disInit();

	init_recv_port_status();
	recv_init_str = (recv_init_str_t *)malloc(sizeof(recv_init_str_t));
	memset(recv_init_str,0,sizeof(recv_init_str_t));
	recvReturnMenuMore();
	app_recv_father_bck_crt();

	if(CUR_UI_STATUS != RECEIVER)//如果默认频道是峰值列表，则在首次进入接收机的时候需要更新center和频段
		recvRefreshPeakListChanDPram();


	CUR_UI_STATUS = RECEIVER;
	delresappfun.delappfun = recv_exit;
	delresappfun.restorefun = (void *)recv_main;
	recvBtnRamInit(&recvMainMenu);
	recvInitButton1();
	recvMenuBasicSet();
	app_recv_basic_init();
	recv_vfo_segmentation_icon_refresh();
	recvdpx_init();

	recvReturnButtonColor();
	encode_down_exit(NULL);
	recvTaskFlag = true;
	runstopfun((void *)(&recv_exit_runstop_flag));
	itf_recv_runStop(recv_exit_runstop_flag);
	if(recv_exit_runstop_flag == 1)
	{
		recv_run_stop_flag_all = true;
	}
	else
	{
		recv_run_stop_flag_all = false;
	}

//	recvNewOBJ = true;

	return_modeMenuStyle();
	recvEnter_flagFalse();

	recv_shift_mute_refresh_init();
	recv_shift_att_init();
	recv_shift_amp_init();

	recv_mode_init();

//	printf_str("creating thread..........\n");
	if(recvThread_RS_flag.bsc_run == false)
	{
		pthread_create(&apprecv_bsc->getBscValue_ps,NULL,apprecv_bsc_get_value,NULL);
//		pthread_detach(apprecv_bsc->getBscValue_ps);
	}
	strfunc_appBar.app_func_set((int(*)(void* par))app_recv_main);
	recvTrace_init_func();

	recvEcodeUpCommonInit_first();

	if(recvVFOApply == true)
	{
		recvVFOApply = false;
	}
	else
	{
		recvReturnOldLeaveMode();
	}
	extern void appRecvVFOABOldStatusInit(void);
	appRecvVFOABOldStatusInit();
	cfg_userRefClockCal_display_init_fun();
//	printf_str("now_marker_is = %d ;cnt = %d\n",now_marker_is,recv_dis->marker_cnt);
//	printf_str("recv_now_chan_is = %d;new = %d \n",recv_now_chan_is,apprecv_base_chan);
//	if(recv_now_chan_is != apprecv_base_chan)
//	{
//		recv_now_chan_is = apprecv_base_chan;
//	}
//	else
//	{
		if(now_marker_is >= 0 && now_marker_is < 4)
		{
			if(recv_dis->mrk_onoff[now_marker_is] == ON1)
			{
				recv_dis->marker_cnt = now_marker_is;
				recv_move_mrkx_arrow_lab(appRecv_WinStyle);
			}
		}
//	}



	extern void recv_apeak_mask_dis_init(void);
	recv_apeak_mask_dis_init();
	recvMrkStep_init_freq();
	recvMrkDemodRound_init_freq();
//	printf_str("recv_dis->marker_cnt = %d\n",recv_dis->marker_cnt);
	recv_refresh_channal_butColor();
	recv_refresh_apeak_mask_display(appRecv_WinStyle);
}

extern uint8_t recv_wf_img_map[WF_X * WF_Y * 4];
extern uint8_t recv_wf_img_map_mini[WF_X * WF_Y * 4];
extern apprecv_wf_t * apprecv_wf;
extern bool recv_chg_ch_flag;
extern int RecvVFOCHToSave_Exit(void * param);


extern void apprecvExitSaveLeaveStatus(void);
extern void recvClearSoundIcon(void);
//extern void recv_clear_apeak_mask_list(void);
extern void recv_apeak_mask_flag_clear(void);
extern uint8_t recv_data_refresh_is_first;
bool recv_is_func_flag = false;
bool recv_not_stop_flag = false;
static bool recv_exit(void * param)
{
//	printf_str("exit\n");
	now_marker_is = recv_dis->marker_cnt;
	apprecvExitSaveLeaveStatus();
	pubNumKey_enter_exit();
	recv_recording_exit();
	shift_fun_exit_all();
	if( recv_run_stop_flag_all == true)
	{
		recv_exit_runstop_flag = 1;
	}
	else
	{
		recv_exit_runstop_flag = 0;
		memcpy(recv_fft_AbsdataTemp,apprecv_bsc->fft_AbsdataTemp,sizeof(float) * RECVFFTBUF_LEN);
	}
	memcpy(recv_wf_img_map,apprecv_wf->img_map_ptr,WF_X * WF_Y *4);
	memcpy(recv_wf_img_map_mini,apprecv_wf->img_map_mini_ptr,WF_X * WF_Y *4);

	lv_obj_del(recv_init_str->app_recv_father_obj);
	apprecv_pthread_bsc_exit();

	free(recvMainMenu.button1);
	free(recvMainMenu.button2);
	free(recvMainMenu.button3);
	free(recvMainMenu.button4);
	free(recvMainMenu.button5);
	recvMainMenu.button1 = NULL;
	recvMainMenu.button2 = NULL;
	recvMainMenu.button3 = NULL;
	recvMainMenu.button4 = NULL;
	recvMainMenu.button5 = NULL;

	apprecv_pthread_waterfall_exit();
	app_recv_basic_exit();
	free(recv_init_str);recv_init_str = NULL;

	Exit_Chan();
	RecvVFOCHToSave_Exit(param);
	recvNewOBJ = false;
	recvVFOApply = false;
	SetShiftModefun(NULL);
	recvMenuBasicSet_NULL();
	if(recv_chg_ch_flag == true)
	{
		recv_chg_ch_flag = false;
//		printf_str("now vfo ---->>>\n");
	}
	else if(recv_is_func_flag == true)
	{
		recv_is_func_flag = false;
		recv_not_stop_flag = true;
//		printf_str("now func ---->>>\n");
	}
	else
	{
		if(recvRecordingFlag == true)
		{
			recvDealRecordStopMsg();
			strfunc_common.delay_do_fun = recv_send_stop_msg;
		}
		else
		{
			itf_recv_runStop(0);
		}
//		printf_str("stop---!!\n");
	}
	extern void display_for_ctdt_exit(void);
	display_for_ctdt_exit();
	recvClearSoundIcon();
	recv_data_refresh_is_first = 0;
	appRecv_demod_freq = apprecvSaveValue[apprecv_base_chan].demod_freq / 1e6;

	cfg_userRefClockCal_display_exit_fun();
//	recv_clear_apeak_mask_list();
	recv_apeak_mask_flag_clear();
	return true;
}
static void recvBtnRamInit(__configmenubar* menu)
{
	strfunc_list.head_init(&menu->head);
	if(menu->button1 != NULL) return ;

	if(menu->button1 == NULL) menu->button1 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button1,0,sizeof(menuStr));
	menu->button1->u16_keyBind = KEY_NOR_F1_DOWN;
	menu->button1->u16_longkeyBind = KEY_NOR_F1_LONG;
	menu->button1->u16_shiftkeyBind = KEY_MUX_F1_DOWN;
	menu->button1->u16_continue = KEY_NOR_F1_CONTINUE;
	strfunc_appBar.add(menu->button1,&menu->head);

	if(menu->button2 == NULL) menu->button2 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button2,0,sizeof(menuStr));
	menu->button2->u16_keyBind = KEY_NOR_F2_DOWN;
	menu->button2->u16_longkeyBind = KEY_NOR_F2_LONG;
	menu->button2->u16_shiftkeyBind = KEY_MUX_F2_DOWN;
	menu->button2->u16_continue = KEY_NOR_F2_CONTINUE;
	strfunc_appBar.add(menu->button2,&menu->head);

	if(menu->button3 == NULL) menu->button3 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button3,0,sizeof(menuStr));
	menu->button3->u16_keyBind = KEY_NOR_F3_DOWN;
	menu->button3->u16_longkeyBind = KEY_NOR_F3_LONG;
	menu->button3->u16_shiftkeyBind = KEY_MUX_F3_DOWN;
	menu->button3->u16_continue = KEY_NOR_F3_CONTINUE;
	strfunc_appBar.add(menu->button3,&menu->head);

	if(menu->button4 == NULL) menu->button4 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button4,0,sizeof(menuStr));
	menu->button4->u16_keyBind = KEY_NOR_F4_DOWN;
	menu->button4->u16_longkeyBind = KEY_NOR_F4_LONG;
	menu->button4->u16_shiftkeyBind = KEY_MUX_F4_DOWN;
	menu->button4->u16_continue = KEY_NOR_F4_CONTINUE;
	strfunc_appBar.add(menu->button4,&menu->head);

	if(menu->button5 == NULL) menu->button5 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button5,0,sizeof(menuStr));
	menu->button5->u16_keyBind = KEY_NOR_F5_DOWN;
	menu->button5->u16_longkeyBind = KEY_NOR_F5_LONG;
	menu->button5->u16_shiftkeyBind = KEY_MUX_F5_DOWN;
	menu->button5->u16_continue = KEY_NOR_F5_CONTINUE;
	strfunc_appBar.add(menu->button5,&menu->head);
	menu->phead= menu->head.next;

}
void recvModifybutton(configmenunode* node,char* chart,
		int (*shortdownfun)(void* param))
{
	node->text = chart;
	node->shortdownfun = shortdownfun;
	node->longdownfun = NULL;
	node->shiftfunc = NULL;
	node->continuefunc = NULL;
}

void recvModifybutton_longfun(configmenunode* node,char* chart,
		int (*shortdownfun)(void* param))
{
	node->text = chart;
	node->shortdownfun = shortdownfun;
	node->longdownfun = shortdownfun;
	node->shiftfunc = shortdownfun;
	node->continuefunc = shortdownfun;
}
void recvMenuStrInit(menuStr* menu,uint16_t button,int (*fun)(void* param))
{
	menu->func = fun;
	menu->u16_keyBind = button;
	strfunc_menuBar.add(menu,&recvDgtBtn.head);
}
void recvMenStrInitOnlyChgFun(menuStr* menu,uint16_t button,int (*fun)(void* param))
{
	menu->func = fun;
	menu->u16_keyBind = button;
	if(button == KEY_NOR_ENTER_DOWN && menu == &recvDgtBtn.Enter)
	{
		recvDgtBtn.enter_up.func = fun;
		recvDgtBtn.enter_up.u16_keyBind = KEY_NOR_ENCODER_UP_DOWN;

		recvDgtBtn.enter_front.func = fun;
		recvDgtBtn.enter_front.u16_keyBind = KEY_NOR_ENCODER_USER_DOWN;
	}

	if(button == KEY_ENCODER_UP_FORWARD && menu == &recvDgtBtn.Add_up)
	{
		recvDgtBtn.Add_front.func = fun;
		recvDgtBtn.Add_front.u16_keyBind = KEY_ENCODER_USER_FORWARD;
	}

	if(button == KEY_ENCODER_UP_BACKWARD && menu == &recvDgtBtn.Sub_up)
	{
		recvDgtBtn.Sub_front.func = fun;
		recvDgtBtn.Sub_front.u16_keyBind = KEY_ENCODER_USER_BACKWARD;
	}
}
menuStr* recv_menustrinit(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,
		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param))
{
	menu->func = fun;
	menu->longfunc = lfun;
	menu->cfun = cfun;
	menu->u16_continue = cbat;
	menu->u16_keyBind = batton;
	menu->u16_longkeyBind = longbat;
	menu->shiftfunc = sfun;
	strfunc_menuBar.add(menu,&recvDgtBtn.head);
	return menu;
}
void recv_menustrinitOnlyChgfun(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,
		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param))
{
	menu->func = fun;
	menu->longfunc = lfun;
	menu->cfun = cfun;
	menu->u16_continue = cbat;
	menu->u16_keyBind = batton;
	menu->u16_longkeyBind = longbat;
	menu->u16_shiftkeyBind = shiftbat;

	if(KEY_MUX_SUB_DOWN == shiftbat)
	{
		menu->shiftfunc = recvChgDispStyle;
	}
	else
	{
		menu->shiftfunc = sfun;
	}
}
extern __modebasicparamset modebasicparamset;
int recvModuMenu_Enter(void * param)
{
	recvInitButton();
	recvEnter_flagFalse();
	apprecv_bsc->EnterModu_flag = true;
	apprecv_bsc->DisModu_flag = true;
	recvModuMenu(param);
	return 0;
}

void recvAFMenuFastShift(void * param)
{
	recvEnter_flagFalse();
	apprecv_bsc->EnterAF_flag = true;
	apprecv_bsc->DisAF_flag = true;
	recvInitButton();
	recvAFmenu(param);
}

static int recvAFMenu_Enter(void * param)
{
	recvEnter_flagFalse();
	apprecv_bsc->EnterAF_flag = true;
	apprecv_bsc->DisAF_flag = true;
	recvInitButton();
	recvAFmenu(param);
	return 0;
}
void recvLeaveReturnAF(void)
{
	recvAFMenu_Enter(NULL);
}
static int recv_span_fun(void * param)
{
	recvCentMenu_spec(param);
	extern void recv_get_span_fun(void);
	recv_get_span_fun();
	return 0;
}
extern int recv_shift_Amp(void * param);
static int appRecv_shift_lev_fun(void * param)
{
	bool is_new = itf_GetKey_isNew_flag();
	if(is_new == true)
	{
		recv_shift_Amp(NULL);
	}
	else
	{
		recv_shift_Marker(NULL);
	}
	return 0;
}
extern int recv_user2_levSql_fun(void * param);
extern void recvRbwManual_other(void);
extern void recvRbwAuto_other(void);
static int recv_shift_span(void * param)
{
	recvCentMenu_spec(param);
	recvRBWMenu(param);
	if(apprecvSaveValue[apprecv_base_chan].RBW_manual == false)
	{
		recvRbwManual_other();
	}
	else
	{
		recvRbwAuto_other();
	}
	return 0;
}
void recvMenuBasicSet(void)
{
	modebasicparamset.AF.func = recvAFMenu_Enter;
	modebasicparamset.AF.longfunc = NULL;
	modebasicparamset.AF.shiftfunc = recv_shift_Tone;
	modebasicparamset.RFCF.func = recvCentMenu_spec;
	modebasicparamset.RFCF.longfunc = NULL;
	modebasicparamset.RFCF.shiftfunc = recv_shift_IF_BW_chg;
	modebasicparamset.Modu.func = recvModuMenu_Enter;
	modebasicparamset.Modu.longfunc = NULL;
	modebasicparamset.Modu.shiftfunc = recv_shift_demod;
	modebasicparamset.LEV.func = recvLevMenu_spec;
	modebasicparamset.LEV.longfunc = NULL;
	modebasicparamset.LEV.shiftfunc = appRecv_shift_lev_fun;

	modebasicparamset.Span.func = recv_span_fun;
	modebasicparamset.Span.longfunc = NULL;
	modebasicparamset.Span.shiftfunc = recv_shift_span;

	modebasicparamset.Marker.func = recv_shift_Marker;
	modebasicparamset.Marker.longfunc = NULL;
	modebasicparamset.Marker.shiftfunc = NULL;

	modebasicparamset.User1.func = NULL;
	modebasicparamset.User1.cfun = NULL;
	modebasicparamset.User1.shiftfunc = NULL;

	modebasicparamset.User2.func = recv_user2_levSql_fun;
	modebasicparamset.User2.cfun = recv_user2_levSql_fun;
	modebasicparamset.User2.longfunc = recv_user2_levSql_fun;
	modebasicparamset.User2.shiftfunc = recv_shift_levSql;
}
void recvLeaveReturnLevel(void)
{
	recvLevMenu_spec(NULL);
}
void recvMenuBasicSet_NULL(void)
{
	modebasicparamset.AF.func = NULL;
	modebasicparamset.AF.longfunc = NULL;
	modebasicparamset.AF.shiftfunc = NULL;
	modebasicparamset.RFCF.func = NULL;
	modebasicparamset.RFCF.longfunc = NULL;
	modebasicparamset.RFCF.shiftfunc = NULL;
	modebasicparamset.Modu.func = NULL;
	modebasicparamset.Modu.longfunc = NULL;
	modebasicparamset.Modu.shiftfunc = NULL;
	modebasicparamset.LEV.func = NULL;
	modebasicparamset.LEV.longfunc = NULL;
	modebasicparamset.LEV.shiftfunc = NULL;

	modebasicparamset.Span.func = NULL;
	modebasicparamset.Span.longfunc = NULL;
	modebasicparamset.Span.shiftfunc = NULL;

	modebasicparamset.Marker.func = NULL;
	modebasicparamset.Marker.longfunc = NULL;
	modebasicparamset.Marker.shiftfunc = NULL;

	modebasicparamset.User1.func = NULL;
	modebasicparamset.User1.cfun = NULL;
	modebasicparamset.User1.shiftfunc = NULL;

	modebasicparamset.User2.func = NULL;
	modebasicparamset.User2.cfun = NULL;
	modebasicparamset.User2.shiftfunc = NULL;

	recvDgtBtn.Digital2.shiftfunc = NULL;//重定义shift 功能
	recvDgtBtn.Digital3.shiftfunc = NULL;//重定义shift 功能
	recvDgtBtn.Digital5.shiftfunc = NULL;//重定义shift 功能
	recvDgtBtn.Digital7.shiftfunc = NULL;//重定义shift 功能
	recvDgtBtn.Digital8.shiftfunc = NULL;//重定义shift 功能
	recvDgtBtn.DigitalDot.shiftfunc = NULL;
}
int recvBackMainBtn(void * param)
{
	recvEnter_flagFalse();
	recvReturnButtonColor();
	pubNumKey_enter_exit();
	recvMenuBasicSet();
	recvInitButton();
	return 0;
}
/********************recvInitButtonMore的界面**************************/
int recvInitButtonMore(void *param)
{
	recv_init_str->mainMenuMore++;
	if(recv_init_str->mainMenuMore == 3)
	{
		recv_init_str->mainMenuMore = 0;
	}
	switch(recv_init_str->mainMenuMore)
	{
		case 0:recvInitButton();break;
		case 1:recvMenuMore2();break;
		case 2:recvMenuMore3();break;
		default:break;
	}
//	printf_str("recv_init_str->mainMenuMore = %d\n",recv_init_str->mainMenuMore);
	return 0;
}
void recvReturnMenuMore(void)
{
	recv_init_str->mainMenuMore = 0;
	recv_init_str->detMenuMore = 0;
	recv_init_str->levDetMenuMore = 0;
	recv_init_str->AFMenuMore = 0;
	recv_init_str->dBDivMore = 0;
	recv_init_str->dpxMore = 0;
	recv_init_str->wfScaleMore = 0;
	recv_init_str->unitMore = 0;
	recv_init_str->LevAlcMore = 0;
	recv_init_str->moduUnitMore = 0;
	recv_init_str->LevMenuMore = 0;

}
static void recv_refresh_channal_butColor(void)
{
	if(recvMainMenuVFO.key1.shortdownfun != appRecvChannelSave)
	{
		return;
	}
	if(apprecv_base_chan == 0 || apprecv_base_chan == 1)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	else if(apprecv_base_chan == 2)
	{
		recvMainMenu.button2->background_color_index = 4;
	}
	else if(apprecv_base_chan == 3)
	{
		recvMainMenu.button3->background_color_index = 4;
	}

}

extern int appRecvPeakList(void * param);
extern int recvAutoSet_defaultParam(void *param);
extern void recvMarkerAutoMaxEditDispClear(void);
void recvInitButton1(void)
{
	recvReturnButtonColor();
	recvReturnMenuMore();

	/******************refresh  button****************/
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_freqchan[str_recv.en_lan][APP_RECEIVER_NAME],appRecvChannelSave);
	strfunc_list.head_init(&recvMainMenuVFO.key1.str_node);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_chan[str_recv.en_lan][APP_RECEIVER_NAME],appRecvChannel);
	strfunc_list.add_tail(&recvMainMenuVFO.key2.str_node,&recvMainMenuVFO.key1.str_node);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_marker[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMenu3_spec);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_PeakList[str_recv.en_lan][APP_RECEIVER_NAME],appRecvPeakList);
	strfunc_list.add_tail(&recvMainMenuVFO.key3.str_node,&recvMainMenuVFO.key1.str_node);
//	if(get_ct_ver_rf_status() == RB_V_4G)
//	{
//		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_marker[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMenu3_spec);
//	}
//	else
//	{
//		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_Port[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuSetPort);
//	}
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_autoSet[str_recv.en_lan][APP_RECEIVER_NAME],recvAutoSet_defaultParam);

	strfunc_list.add_tail(&recvMainMenuVFO.key4.str_node,&recvMainMenuVFO.key1.str_node);
//	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_menuMore13[str_recv.en_lan][APP_RECEIVER_NAME],recvInitButtonMore);
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_advanced[str_recv.en_lan][APP_RECEIVER_NAME],recvHighMenu);
	strfunc_list.add_tail(&recvMainMenuVFO.key5.str_node,&recvMainMenuVFO.key1.str_node);

	strfunc_list.head_init(&recvDgtBtn.head);
	recvMenuStrInit(&recvDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,NULL);
	recvMenuStrInit(&recvDgtBtn.Digital1,KEY_NOR_ONE_DOWN,NULL);
	recvMenuStrInit(&recvDgtBtn.Digital2,KEY_NOR_TWO_DOWN,NULL);
	recvMenuStrInit(&recvDgtBtn.Digital3,KEY_NOR_THREE_DOWN,NULL);
	recvMenuStrInit(&recvDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,NULL);
	recvMenuStrInit(&recvDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,NULL);
	recvMenuStrInit(&recvDgtBtn.Digital6,KEY_NOR_SIX_DOWN,NULL);
	recvMenuStrInit(&recvDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
	recvMenuStrInit(&recvDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
	recvMenuStrInit(&recvDgtBtn.Digital9,KEY_NOR_NINE_DOWN,NULL);
	recvMenuStrInit(&recvDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);

	recvDgtBtn.Digital0.u16_shiftkeyBind = KEY_MUX_ZERO_DOWN;
	recvDgtBtn.Digital2.u16_shiftkeyBind = KEY_MUX_TWO_DOWN;
	recvDgtBtn.Digital3.u16_shiftkeyBind = KEY_MUX_THREE_DOWN;

	recvDgtBtn.Digital5.u16_shiftkeyBind = KEY_MUX_FIVE_DOWN;
	recvDgtBtn.Digital6.u16_shiftkeyBind = KEY_MUX_SIX_DOWN;
	recvDgtBtn.Digital7.u16_shiftkeyBind = KEY_MUX_SEVEN_DOWN;
	recvDgtBtn.Digital8.u16_shiftkeyBind = KEY_MUX_EIGHT_DOWN;
	recvDgtBtn.DigitalDot.u16_shiftkeyBind = KEY_MUX_DOT_DOWN;

	recvDgtBtn.Digital0.shiftfunc = recvMarkerMenuAutoPeak_fast;//重定义shift 功能
	recvDgtBtn.Digital2.shiftfunc = Record_Start_IQ;//重定义shift 功能
	recvDgtBtn.Digital3.shiftfunc = Record_Start_AF;//重定义shift 功能

	recvDgtBtn.Digital5.shiftfunc = recvMarkerShiftToMax;//重定义shift 功能
	recvDgtBtn.Digital6.shiftfunc = recv_shift_mute;//重定义shift 功能
	recvDgtBtn.Digital7.shiftfunc = recv_shift_step;//重定义shift 功能
	recvDgtBtn.Digital8.shiftfunc = recv_shift_Att;
	recvDgtBtn.DigitalDot.shiftfunc = recv_shift_dot_vfo_segmentation_chg;

	recv_menustrinit(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvEncodeUpAddCommon,recvEncodeUpAddCommon,recvEncodeUpAddCommon,recvEncodeUpAddCommon);

	recv_menustrinit(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvEncodeUpSubCommon,recvEncodeUpSubCommon,recvEncodeUpSubCommon,recvEncodeUpSubCommon);

	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvEncodeUpSubCommon,recvEncodeUpSubCommon,recvEncodeUpSubCommon,recvEncodeUpSubCommon);

	recvMenuStrInit(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);//recvCentMenu_spec


	if(apprecv_base_chan == 2)
	{
		recvMenuStrInit(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,AppRecvCHSub);
		recvMenuStrInit(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  AppRecvCHAdd);


	}
	else if(apprecv_base_chan == 3)
	{
		recvMenuStrInit(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,AppRecvPeakListSub);
		recvMenuStrInit(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  AppRecvPeakListAdd);

	}
	else
	{
		recvMenuStrInit(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvEncodeUpSubCommon);
		recvMenuStrInit(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvEncodeUpAddCommon);
	}

	recvMenuStrInit(&recvDgtBtn.Add_front,KEY_ENCODER_USER_FORWARD,recvEncodeUpSubCommon);
	recvMenuStrInit(&recvDgtBtn.Sub_front,KEY_ENCODER_USER_BACKWARD,  recvEncodeUpAddCommon);

	recvMenuStrInit(&recvDgtBtn.enter_up,KEY_NOR_ENCODER_UP_DOWN,NULL);
	recvMenuStrInit(&recvDgtBtn.enter_front,KEY_NOR_ENCODER_USER_DOWN,NULL);

	SetShiftModefun(recv_shift_port_chg);

	recvDgtBtn.temphead = recvDgtBtn.head.next;
	digital_head = recvDgtBtn.temphead;
	strfunc_menuBar.changeHead((struct list_head *)&recvMainMenu.phead,MENU_LEV3);
}
void recvAddSubEncodeFunSet(int (*add)(void* param),int (*sub)(void* param),int (*enter)(void* param))
{
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			add,add,add,add);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			sub,sub,sub,sub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,enter);

	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,sub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,add );
}
void recvInitButton_AddSub(void)
{
	recvDgtBtn.Digital0.shiftfunc = recvMarkerMenuAutoPeak_fast;//重定义shift 功能
	recvDgtBtn.Digital2.shiftfunc = Record_Start_IQ;//重定义shift 功能
	recvDgtBtn.Digital3.shiftfunc = Record_Start_AF;//重定义shift 功能
	recvDgtBtn.Digital5.shiftfunc = recvMarkerShiftToMax;//重定义shift 功能
	recvDgtBtn.Digital6.shiftfunc = recv_shift_mute;//重定义shift 功能
	recvDgtBtn.Digital7.shiftfunc = recv_shift_step;//重定义shift 功能
	recvDgtBtn.Digital8.shiftfunc = recv_shift_Att;
	recvDgtBtn.DigitalDot.shiftfunc = recv_shift_dot_vfo_segmentation_chg;

	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvEncodeUpAddCommon,recvEncodeUpAddCommon,recvEncodeUpAddCommon,recvEncodeUpAddCommon);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvEncodeUpSubCommon,recvEncodeUpSubCommon,recvEncodeUpSubCommon,recvEncodeUpSubCommon);

	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);

	if(apprecv_base_chan == 2)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,AppRecvCHSub);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  AppRecvCHAdd);
	}
	else if(apprecv_base_chan == 3)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,AppRecvPeakListSub);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  AppRecvPeakListAdd);
	}
	else
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvEncodeUpSubCommon);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,recvEncodeUpAddCommon);
	}

	if(apprecv_base_chan > 1)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_front,KEY_ENCODER_USER_FORWARD,recvEncodeUpSubCommon);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_front,KEY_ENCODER_USER_BACKWARD,  recvEncodeUpAddCommon);
	}
}
void recv_clearDgtButton(void)
{
	recvReturnButtonColor();
	recvReturnMenuMore();
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital1,KEY_NOR_ONE_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital2,KEY_NOR_TWO_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital3,KEY_NOR_THREE_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital6,KEY_NOR_SIX_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital9,KEY_NOR_NINE_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);//recvCentMenu_spec
}
void recvButtonClearDgt(void)
{
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital1,KEY_NOR_ONE_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital2,KEY_NOR_TWO_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital3,KEY_NOR_THREE_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital6,KEY_NOR_SIX_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital9,KEY_NOR_NINE_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
}

void recvInitButton(void)
{
	recvReturnButtonColor();
	recvReturnMenuMore();

	/******************refresh  button****************/
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_freqchan[str_recv.en_lan][APP_RECEIVER_NAME],appRecvChannelSave);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_chan[str_recv.en_lan][APP_RECEIVER_NAME],appRecvChannel);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_PeakList[str_recv.en_lan][APP_RECEIVER_NAME],appRecvPeakList);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_marker[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMenu3_spec);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_autoSet[str_recv.en_lan][APP_RECEIVER_NAME],recvAutoSet_defaultParam);
//	if(get_ct_ver_rf_status() == RB_V_4G)
//	{
//		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_marker[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMenu3_spec);
//	}
//	else
//	{
//		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_Port[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuSetPort);
//	}
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_advanced[str_recv.en_lan][APP_RECEIVER_NAME],recvHighMenu);


	recvButtonClearDgt();
	recvInitButton_AddSub();
	recvEncodeUpCommonInit();
	RecvEcdNotDgtMenu_Exit();
	recv_refresh_channal_butColor();
	recvMarkerAutoMaxEditDispClear();
}
extern void Exit_chan_mode_fun(void);
extern int recvExitCentSet(void * param);
static void RecvMode_fun(void * param)
{
	Exit_chan_mode_fun();
	recvCenterMenu_fun(2);
	recvExitCentSet(NULL);
}

static void recv_mode_func_press_fisrt(struct list_head **par)
{
	*par = recvMainMenu.phead->prev;
}

static void recv_mode_init(void)
{
	mode_function.press_first = recv_mode_func_press_fisrt;
	mode_function.press_second = RecvMode_fun;
	mode_function.press_third = NULL;
}
