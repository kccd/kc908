#include "app_recv_demod.h"

static void recvModuDemodInitDis(void);

void recvModuDemodButColorRefresh(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].demod_mode_onoff != DEMOD_OFF)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	recvMainMenu.button4->background_color_index_mask = 1;
}
static int recvModuDemodOnOff(void * param)
{

	if(appRecv_win_mode_now_dis != 0)
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demod_mode],&apprecv_bsc->notselMsgWinstyle);

	if(apprecvSaveValue[apprecv_base_chan].demod_mode_onoff == DEMOD_OFF)
	{
		apprecvSaveValue[apprecv_base_chan].demod_mode = apprecvSaveValue[apprecv_base_chan].demod_mode_temp;
		apprecvSaveValue[apprecv_base_chan].demod_mode_onoff = 1;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].demod_mode_onoff = 0;
	}

	recvModuChangeDemod_mode_refresh();

	recvModuDemodButColorRefresh();
	return 0;
}
static int change_mode(int step)
{
    uint8_t mode = apprecvSaveValue[apprecv_base_chan].demod_mode;
    if (mode < DEMOD_FM || mode > DEMOD_IQ) mode = DEMOD_FM;
    lv_obj_set_style(apprecv_bsc->butMsgWinObj[mode], &apprecv_bsc->notselMsgWinstyle);
    mode = DEMOD_FM + (mode - DEMOD_FM + step + DEMOD_IQ) % DEMOD_IQ;
    apprecvSaveValue[apprecv_base_chan].demod_mode = mode;
    apprecvSaveValue[apprecv_base_chan].demod_mode_temp = mode;
    lv_obj_set_style(apprecv_bsc->butMsgWinObj[mode], &apprecv_bsc->selMsgWinstyle);
    recvModuDemodChangeRefresh();
    return 0;
}
static int recvDemodModeAdd(void *param) { return change_mode(1); }
static int recvDemodModeSub(void *param) { return change_mode(-1); }
void recvModuDispClear(void)
{
	lv_obj_set_style(apprecv_bsc->ms_obj[0].num_txt,&apprecv_bsc->menu_bck_style_notsel);
	lv_label_set_body_draw(apprecv_bsc->ms_obj[0].num_txt,false);

	lv_obj_set_style(apprecv_bsc->ms_obj[1].num_txt,&apprecv_bsc->menu_bck_style_notsel);
	lv_label_set_body_draw(apprecv_bsc->ms_obj[1].num_txt,false);

}
void recvModuMenuButtonAddSub(void)
{
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvDemodModeAdd,recvDemodModeAdd,recvDemodModeAdd,recvDemodModeAdd);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvDemodModeSub,recvDemodModeSub,recvDemodModeSub,recvDemodModeSub);

	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvDemodModeSub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,recvDemodModeAdd);
}
void recvModuDemodEctEnter(void)
{
    recvModuMenu(NULL);
    recvModuMenuButton_onlyDemod(NULL);
}

int recvModuMenuButton_onlyDemod(void * param)
{
	recvModuDispClear();
	recvReturnButtonColor();
	recvExitMsgWin_only();
	recvModuDemodInitDis();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenu);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);

	extern void recvDEMODEcdEnterInit(void);
	recvDEMODEcdEnterInit();
	recvModuMenuButtonAddSub();
	recvHighlightDemodMode();
	return 0;
}
void recvModuMenuButton(void)
{
	pubNumKey_enter_exit();
	recvExitMsgWin_only();


	recvModuDemodButColorRefresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],return_moduMenu);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OnOff[str_recv.en_lan][APP_RECEIVER_NAME],recvModuDemodOnOff);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_Demod_forbut[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenuButton_onlyDemod);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_BW[str_recv.en_lan][APP_RECEIVER_NAME],recvModuDemodBWMenu);
	recvModifybutton(&recvMainMenuVFO.key4,"",NULL);

	extern void recvDEMODEcdEnterInit(void);
	recvDEMODEcdEnterInit();
//	recvModuMenuButtonAddSub();
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdDemodSel);
}
static void recvModuDemodInitDis(void)
{
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&apprecv_bsc->newMsgWinstyle);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,380, 90);
	lv_obj_set_pos(apprecv_bsc->newMsgWinObj,110,100);
	appRecv_win_mode_now_dis = 1;
	int i = 0;
	int i_temp = 0;
	int max_demod_num = DEMOD_IQ + 1;
	for(i = 1; i < max_demod_num; i ++)
	{
		apprecv_bsc->butMsgWinObj[i] = lv_obj_create(apprecv_bsc->newMsgWinObj,NULL);
		lv_obj_set_size(apprecv_bsc->butMsgWinObj[i] ,100, 30);
		i_temp = i - 1;
		if(i_temp < 3)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + i_temp*120,10);
		}
		else if(i_temp < 6)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i_temp - 3)*120,50);
		}
		lv_obj_set_style(apprecv_bsc->butMsgWinObj[i],&apprecv_bsc->notselMsgWinstyle);
		apprecv_bsc->labMsgWinObj[i] = lv_label_create(apprecv_bsc->butMsgWinObj[i],NULL);
	}

	if (apprecvSaveValue[apprecv_base_chan].demod_mode < DEMOD_FM || apprecvSaveValue[apprecv_base_chan].demod_mode >= max_demod_num) apprecvSaveValue[apprecv_base_chan].demod_mode = DEMOD_FM;

	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demod_mode],&apprecv_bsc->selMsgWinstyle);
//	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_OFF],cp_recv_OFF[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_FM],cp_recv_demodulatorFM[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_AM],cp_recv_demodulatorAM[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_USB],cp_recv_demodulatorUsb[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_LSB],cp_recv_demodulatorLsb[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_CW],cp_recv_demodulatorCW[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_IQ],"IQ");
	for(i = 1;i < max_demod_num; i ++)
	{
		lv_obj_align(apprecv_bsc->labMsgWinObj[i],apprecv_bsc->butMsgWinObj[i],LV_ALIGN_CENTER,4,0);
	}
}
