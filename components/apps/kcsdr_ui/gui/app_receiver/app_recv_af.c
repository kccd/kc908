#include "app_recv_af.h"
#include "app_recv_encode_down.h"
#include "app_recv_shiftFun.h"



//#define USE_TONE_UNIT
extern uint8_t AFVol;


bool AF_UI_init = false;
uint8_t appRecv_WinStyle = 0;//窗口比例
extern int calculate_str(double str_data,uint8_t default_dec_len,char* strNum,char*strUnit,bool use_s);

static void recvLevSqlManualDgtKeyInit(uint8_t style);
static int recvMenuSql(void * param);
static int intrecvMenuLevSql(void * param);
static void recvModeLevSqlBut(void);

static void recvAFMenuMore2(void);
static void recvMenu_but(void);
static void itf_recvDTCT(void);
void recvAFMenu_fun(uint8_t style);

static int intrecvMenuSoundSql(void * param);
extern bool recvMute_Mode;
static int recvAFTONE(void* param);
static int recvModuMenuAGC(void * param);
static int recvSqlCTDT_but(void *param);
extern void recv_ctdtcss_icon_refresh(void);
static int recvAFExitAFBw(void * param);
static void recvSqlCTDT_but_color(void);
static int recvSqlCt(void* param);
static void recvaf_ColorButRefresh(void)
{

	if(recv_init_str->AFMenuMore == 0)
	{
//		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_Tone[str_recv.en_lan][APP_RECEIVER_NAME],recvAFTONE);
		if(recvMainMenuVFO.key3.shortdownfun == recvAFTONE)
		{
			recvReturnButtonColor();
			if(apprecvSaveValue[apprecv_base_chan].tone_flag == true)
			{
				recvMainMenu.button3->background_color_index = 4;
			}
		}
	}
	else if(recv_init_str->AFMenuMore == 1)
	{
//		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_AGC[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenuAGC);
		if(recvMainMenuVFO.key3.shortdownfun == recvModuMenuAGC)
		{
			recvReturnButtonColor();
			if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag > 0)
			{
				recvMainMenu.button3->background_color_index = 4;
			}
		}
	}
	else if(recv_init_str->AFMenuMore == 2)
	{
		recvReturnButtonColor();
		if(apprecvSaveValue[apprecv_base_chan].vad_mode_flag == 1)
		{
			recvMainMenu.button1->background_color_index = 4;
		}

		if(recvMute_Mode == true)
		{
			recvMainMenu.button2->background_color_index = 4;
		}

		if(apprecvSaveValue[apprecv_base_chan].AFHPF_mode_flag == 1)
		{
			recvMainMenu.button3->background_color_index = 4;
		}
	}
}
// static int intrecvMenuCTCSS(void * param);
static void recvafSql_ColorButRefresh(void)
{
	recvReturnButtonColor();

	if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
#ifdef USE_SET_SOUNDSQL
	if(apprecvSaveValue[apprecv_base_chan].soundsql_flag == true)
	{
		recvMainMenu.button2->background_color_index = 4;
	}

#else
	if(recvMainMenuVFO.key2.shortdownfun == intrecvMenuSoundSql)
	{
		if(apprecvSaveValue[apprecv_base_chan].soundsql_flag == true)
		{
			recvMainMenu.button2->background_color_index = 4;
		}
	}

	if(recvMainMenuVFO.key3.shortdownfun == recvSqlCTDT_but)
	{
		if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 1 || apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 2)
		{
			recvMainMenu.button3->background_color_index = 4;
		}
	}
#endif
}
static void itf_recv_lev_SQLRefresh(float data,bool onoff)
{
	switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
	{
		case 0:	data = data - 0 - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		case 1:	data = data - 107.0 - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		case 2:	data = data - 73.0 - apprecvSaveValue[apprecv_base_chan].LevOffset;	break;
		case 3:	data = data - UNIT_ADD_DBUV_M1() - apprecvSaveValue[apprecv_base_chan].LevOffset; break;
		case 4:	data = data - UNIT_ADD_DBW_M2() - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		default:break;
	}
	itf_recv_afLevSql(data,onoff);
}
void recvRefreshLevSql_only(void)
{
	int base_id = 3;char buf_num[100];
	if(apprecvSaveValue[apprecv_base_chan].levsql_flag == false)
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,"OFF");
	else
	{
		snprintf(buf_num,100,"%.1f",apprecvSaveValue[apprecv_base_chan].levsql);
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,buf_num);
	}
	lv_label_set_text(apprecv_bsc->AFms_obj[base_id].obj_unit,apprecv_bsc->lev_unit);

	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	recv_LevSql_refresh();
}
void recvRefreshLevSql(bool is_init)
{
	if(is_init == false)
	{
		switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
		{
			case 0:	apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql + 0 + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
			case 1:	apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
			case 2:	apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
			case 3:	apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
			case 4:	apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
			default:break;
		}
	}

	recvRefreshLevSql_only();
}


//#ifdef USE_SET_SOUNDSQL
static void recv_SoundSql_refresh(void);
//#endif
static void recvRefreshSoundSql(void)
{
#ifdef USE_SET_SOUNDSQL
	int base_id = 4;char buf_num[100];
	if(apprecvSaveValue[apprecv_base_chan].soundsql_flag == false)
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,"OFF");
	else
	{
		snprintf(buf_num,100,"%d",(uint8_t)apprecvSaveValue[apprecv_base_chan].soundsql);
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,buf_num);
	}
	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	recv_SoundSql_refresh();
#else
	int base_id = 4;
	if(apprecvSaveValue[apprecv_base_chan].soundsql_flag == false)
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,"OFF");
	else
	{
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,"ON");
	}
	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	recv_SoundSql_refresh();
#endif
}
static void itf_recv_Tone_Refresh(float data,bool onoff)
{
	switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
	{
		case 0:	data = data - 0 - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		case 1:	data = data - 107.0 - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		case 2:	data = data - 73.0 - apprecvSaveValue[apprecv_base_chan].LevOffset;	break;
		case 3:	data = data - UNIT_ADD_DBUV_M1() - apprecvSaveValue[apprecv_base_chan].LevOffset; break;
		case 4:	data = data - UNIT_ADD_DBW_M2() - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		default:break;
	}
	itf_rec_AFTone_set(data,onoff);
}
void recvRefreshTone_only(void)
{
	int base_id = 2;char buf_num[100];
	if(apprecvSaveValue[apprecv_base_chan].tone_flag == false)
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,"OFF");
	else
	{
		snprintf(buf_num,100,"%.1f",apprecvSaveValue[apprecv_base_chan].tone);
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,buf_num);
	}
//	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_label_set_text(apprecv_bsc->AFms_obj[base_id].obj_unit,apprecv_bsc->lev_unit);
#ifdef USE_TONE_UNIT
	lv_obj_align(apprecv_bsc->AFms_obj[base_id].obj_unit,apprecv_bsc->AFms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
#else
	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
#endif
	itf_recv_Tone_Refresh(apprecvSaveValue[apprecv_base_chan].tone,apprecvSaveValue[apprecv_base_chan].tone_flag);
}

void recvRefreshTone(bool is_init)
{
	if(is_init == false)
	{
		switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
		{
			case 0:	apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone + 0 + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
			case 1:	apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
			case 2:	apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
			case 3:	apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset; break;
			case 4:	apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
			default:break;
		}
	}
	recvRefreshTone_only();
}

void recvRefreshCWTone(void)
{
	if(AF_UI_init == false) return;
	int base_id = 6;char buf_num[100];
	snprintf(buf_num,100,"%d",apprecvSaveValue[apprecv_base_chan].cwTone);
	lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,buf_num);
//	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_label_set_text(apprecv_bsc->AFms_obj[base_id].obj_unit,"Hz");
//	lv_obj_align(apprecv_bsc->AFms_obj[base_id].obj_unit,apprecv_bsc->AFms_obj[base_id].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(apprecv_bsc->AFms_obj[base_id].obj_unit,apprecv_bsc->AFms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
	itf_rec_AFCWTone_set(apprecvSaveValue[apprecv_base_chan].cwTone);
}
void refreshCTDTDis(void)
{
	int baseID = 5;
	char buf_num[100];
	if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 0)
	{
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_unit,"OFF");
		lv_obj_set_hidden(apprecv_bsc->AFms_obj[baseID].num_txt,true);
//		lv_obj_align(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->AFms_obj[baseID].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
//		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_unit,LV_ALIGN_OUT_RIGHT_MID,10,0);
		lv_obj_align(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_unit,LV_ALIGN_OUT_LEFT_MID,-5,0);
	}
	else if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 1)
	{
		lv_obj_set_hidden(apprecv_bsc->AFms_obj[baseID].num_txt,false);
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_unit,"CTS");
		snprintf(buf_num,100,"%.1f",apprecvSaveValue[apprecv_base_chan].ctdtsql_ct);
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,buf_num);
//		lv_obj_align(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->AFms_obj[baseID].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
//		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_unit,LV_ALIGN_OUT_RIGHT_MID,10,0);
		lv_obj_align(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_unit,LV_ALIGN_OUT_LEFT_MID,-5,0);
	}
	else if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 2)
	{
		lv_obj_set_hidden(apprecv_bsc->AFms_obj[baseID].num_txt,false);
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_unit,"DCS");
		snprintf(buf_num,100,"%d",apprecvSaveValue[apprecv_base_chan].ctdtsql_dt);
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,buf_num);
//		lv_obj_align(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->AFms_obj[baseID].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
//		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_unit,LV_ALIGN_OUT_RIGHT_MID,10,0);
		lv_obj_align(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_unit,LV_ALIGN_OUT_LEFT_MID,-5,0);
	}
	itf_recvDTCT();

}

void recvRefreshAgc(void)
{
	int base_id = 7;
	if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 0)
	{
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,cp_recv_OFF[str_recv.en_lan][APP_RECEIVER_NAME]);
	}
	else if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 1)
	{
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,cp_recv_slow[str_recv.en_lan][APP_RECEIVER_NAME]);
	}
	else if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 2)
	{
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,cp_recv_middle[str_recv.en_lan][APP_RECEIVER_NAME]);
	}
	else if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 3)
	{
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,cp_recv_fast[str_recv.en_lan][APP_RECEIVER_NAME]);
	}
	itf_recv_agc(apprecvSaveValue[apprecv_base_chan].agc_mode_flag);
	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_set_hidden(apprecv_bsc->AFms_obj[base_id].obj_unit,true);
}

void recvRefreshVAD(void)
{
	int base_id = 8;
	if(apprecvSaveValue[apprecv_base_chan].vad_mode_flag == 0)
	{
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,"OFF");
		itf_recv_vad(false);
	}
	else
	{
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,"ON");
		itf_recv_vad(true);
	}
//	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
//	lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
	lv_obj_set_hidden(apprecv_bsc->AFms_obj[base_id].obj_unit,true);

}

void recvRefreshAFHPF(void)
{
	int base_id = 9;
	if(apprecvSaveValue[apprecv_base_chan].AFHPF_mode_flag == 0)
	{
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,"OFF");
		itf_recv_AFHPF(false);
	}
	else
	{
		lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,"ON");
		itf_recv_AFHPF(true);
	}
	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_set_hidden(apprecv_bsc->AFms_obj[base_id].obj_unit,true);
}
extern bool recvEnterEcdAFAGC_flag;
extern int recvEcdAFAGCEnter_Exit(void * param);
static void recvRefreshAgc_top(void);
//uint8_t recvModuMenuAGC_old_state = 1;
int recvModuMenuAGC_add(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 0)
	{
		apprecvSaveValue[apprecv_base_chan].agc_mode_flag = 1;

	}
	else if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 1)
	{
		apprecvSaveValue[apprecv_base_chan].agc_mode_flag = 2;
	}
	else if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 2)
	{
		apprecvSaveValue[apprecv_base_chan].agc_mode_flag = 3;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].agc_mode_flag = 0;
	}

//	if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag != 0)
//	{
//		recvModuMenuAGC_old_state = apprecvSaveValue[apprecv_base_chan].agc_mode_flag;
//	}
	recvaf_ColorButRefresh();
	recvRefreshAgc_top();
	return 0;
}

int recvModuMenuAGC_Sub(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 0)
	{
		apprecvSaveValue[apprecv_base_chan].agc_mode_flag = 3;

	}
	else if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 1)
	{
		apprecvSaveValue[apprecv_base_chan].agc_mode_flag = 0;
	}
	else if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 2)
	{
		apprecvSaveValue[apprecv_base_chan].agc_mode_flag = 1;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].agc_mode_flag = 2;
	}

//	if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag != 0)
//	{
//		recvModuMenuAGC_old_state = apprecvSaveValue[apprecv_base_chan].agc_mode_flag;
//	}
	recvaf_ColorButRefresh();
	recvRefreshAgc_top();
	return 0;
}
static int recvModuMenuAGC_onoff(void * param);
static void recvRefreshAgcButColor(void)
{
	if(recvMainMenuVFO.key1.shortdownfun == recvModuMenuAGC_onoff)
	{
		recvReturnButtonColor();
		if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 0)
		{
			recvMainMenu.button1->background_color_index = 4;
		}
		else if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 1)
		{
			recvMainMenu.button2->background_color_index = 4;
		}
		else if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 2)
		{
			recvMainMenu.button3->background_color_index = 4;
		}
		else if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 3)
		{
			recvMainMenu.button4->background_color_index = 4;
		}
	}
}
static void recvRefreshAgc_top(void)
{
	recvRefreshAgc();
	recvRefreshAgcButColor();


	extern void recvAFAGCEcdEnterInit(void);
	recvAFAGCEcdEnterInit();
	if(recvEnterEcdAFAGC_flag == true)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFAGCEnter_Exit);
	}
	else
	{
		extern int recvEcdAFAGCSel(void * param);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFAGCSel);
	}
}

static int recvModuMenuAGC_onoff(void * param)
{
//	if(apprecvSaveValue[apprecv_base_chan].agc_mode_flag == 0)
//	{
//		apprecvSaveValue[apprecv_base_chan].agc_mode_flag = recvModuMenuAGC_old_state;
//	}
//	else
//	{
		apprecvSaveValue[apprecv_base_chan].agc_mode_flag = 0;
//	}
	recvRefreshAgc_top();
	return 0;
}

static int recvModuMenuAGC_slow(void * param)
{
	apprecvSaveValue[apprecv_base_chan].agc_mode_flag = 1;
	recvRefreshAgc_top();
	return 0;
}

static int recvModuMenuAGC_mid(void * param)
{
	apprecvSaveValue[apprecv_base_chan].agc_mode_flag = 2;
	recvRefreshAgc_top();
	return 0;
}

static int recvModuMenuAGC_fast(void * param)
{
	apprecvSaveValue[apprecv_base_chan].agc_mode_flag = 3;
	recvRefreshAgc_top();
	return 0;
}

static int recvModuMenuAGC_menu(void * param)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvAFExitAFBw);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OFF[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenuAGC_onoff);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_slow[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenuAGC_slow);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_middle[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenuAGC_mid);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_fast[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenuAGC_fast);
	recvRefreshAgcButColor();
	return 0;
}
static int recvModuMenuAGC(void * param)
{
	RecvEcdNotDgtMenu_Exit();
//	recvModuMenuAGC_addSub(param);
	recvModuMenuAGC_menu(param);
	return 0;
}
/**
 *
 * vad
 */

extern bool recvEnterEcdAFVAD_flag;
extern int recvEcdAFVADEnter_Exit(void * param);
static void recvAFMenuMore3(void);
int recvModuMenuVAD_addSub(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].vad_mode_flag == 1)
	{
		apprecvSaveValue[apprecv_base_chan].vad_mode_flag = 0;
		recvRefreshVAD();
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].vad_mode_flag = 1;
		recvRefreshVAD();
	}
	recvaf_ColorButRefresh();
	extern void recvAFVADEcdEnterInit(void);
	recvAFVADEcdEnterInit();
	if(recvEnterEcdAFVAD_flag == true)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFVADEnter_Exit);
	}
	else
	{
		extern int recvEcdAFVADSel(void * param);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFVADSel);
	}
	return 0;
}
int recvModuMenuVAD(void * param)
{
	RecvEcdNotDgtMenu_Exit();
	recvModuMenuVAD_addSub(param);
	return 0;
}



/**
 *
 * HPF
 */

extern bool recvEnterEcdAFHPF_flag;
extern int recvEcdAFHPFEnter_Exit(void * param);
static void recvAFMenuMore3(void);
int recvModuMenuHPF_addSub(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].AFHPF_mode_flag == 1)
	{
		apprecvSaveValue[apprecv_base_chan].AFHPF_mode_flag = 0;
		recvRefreshAFHPF();
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].AFHPF_mode_flag = 1;
		recvRefreshAFHPF();
	}
	recvaf_ColorButRefresh();
	extern void recvAFHPFEcdEnterInit(void);
	recvAFHPFEcdEnterInit();
	if(recvEnterEcdAFHPF_flag == true)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFHPFEnter_Exit);
	}
	else
	{
		extern int recvEcdAFHPFSel(void * param);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFHPFSel);
	}
	return 0;
}
int recvModuMenuHPF(void * param)
{
	RecvEcdNotDgtMenu_Exit();
	recvModuMenuHPF_addSub(param);
	return 0;
}



void appRecv_af_bscInit(uint8_t chan)
{
	/*****************************
	 *
	 * AF
	 *
	 ******************************/
	int i = 0;
	lv_obj_set_hidden(apprecv_bsc->bsc_massage_bck[1],true);

	apprecv_bsc->AFTopic_obj = lv_label_create(apprecv_bsc->bsc_massage_bck[5],NULL);
	lv_obj_set_style(apprecv_bsc->AFTopic_obj,&apprecv_bsc->topic_style);
	lv_label_set_text(apprecv_bsc->AFTopic_obj,cp_recv_AF[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_body_draw(apprecv_bsc->AFTopic_obj,true);
	lv_obj_align(apprecv_bsc->AFTopic_obj,apprecv_bsc->bsc_massage_bck[5],LV_ALIGN_IN_TOP_MID,0,0);

	for(i = 0; i < 10;i++)
	{
		apprecv_bsc->AFms_obj[i].obj_bck = lv_obj_create(apprecv_bsc->bsc_massage_bck[5],NULL);
		lv_obj_set_style(apprecv_bsc->AFms_obj[i].obj_bck,&apprecv_bsc->bckempty_style);
		lv_obj_set_size(apprecv_bsc->AFms_obj[i].obj_bck,200,28);

		apprecv_bsc->AFms_obj[i].obj_txt = lv_label_create(apprecv_bsc->AFms_obj[i].obj_bck,NULL);
		lv_obj_set_style(apprecv_bsc->AFms_obj[i].obj_txt,&apprecv_bsc->menu_bck_style);
		lv_label_set_body_draw(apprecv_bsc->AFms_obj[i].obj_txt,true);

		apprecv_bsc->AFms_obj[i].num_txt = lv_label_create(apprecv_bsc->AFms_obj[i].obj_bck,NULL);
		lv_obj_set_style(apprecv_bsc->AFms_obj[i].num_txt,&apprecv_bsc->menu_num_style);

		apprecv_bsc->AFms_obj[i].obj_unit = lv_label_create(apprecv_bsc->AFms_obj[i].obj_bck,NULL);
		lv_obj_set_style(apprecv_bsc->AFms_obj[i].obj_unit,&apprecv_bsc->menu_num_style);
		if(i >= 1)
		{
			lv_obj_set_pos(apprecv_bsc->AFms_obj[i].obj_bck,0,29*i+27);
		}
		else
		{
			lv_obj_set_pos(apprecv_bsc->AFms_obj[0].obj_bck,0,27);
		}
	}

	 int baseID = 0;
	 char buf_num[100],buf_unit[100];
	/****************AFBW*****0*****/
	lv_obj_set_pos(apprecv_bsc->AFms_obj[baseID].obj_txt,2,2);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_txt, cp_recv_AFBW1[str_recv.en_lan][APP_RECEIVER_NAME]);
	calculate_str(apprecvSaveValue[chan].AFbw/1000.0,6,buf_num,buf_unit,false);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,buf_num);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_unit,buf_unit);

	lv_obj_align(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);

	itf_recv_AF_bw((int64_t)(apprecvSaveValue[apprecv_base_chan].AFbw*1000+0.5));

	/****************音量*******1***/
	baseID++;
	lv_obj_set_pos(apprecv_bsc->AFms_obj[baseID].obj_txt,2,2);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_txt, cp_recv_VOL1[str_recv.en_lan][APP_RECEIVER_NAME]);
	snprintf(buf_num,100,"%d",AFVol);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,buf_num);

	itf_RecvAFvol_set(AFVol);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_unit,"%");
//	lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
//	lv_obj_align(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->AFms_obj[baseID].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);

	/****************TONE*****2*****/
	baseID++;
	lv_obj_set_pos(apprecv_bsc->AFms_obj[baseID].obj_txt,2,2);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_txt, cp_recv_Tone1[str_recv.en_lan][APP_RECEIVER_NAME]);
	recvRefreshTone(true);
#ifdef USE_TONE_UNIT

#else
	lv_obj_set_hidden(apprecv_bsc->AFms_obj[baseID].obj_unit,true);
#endif

	/****************levsql*****3*****/
	baseID++;
	lv_obj_set_pos(apprecv_bsc->AFms_obj[baseID].obj_txt,2,2);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_txt, cp_recv_levSQL_demod1[str_recv.en_lan][APP_RECEIVER_NAME]);
	recvRefreshLevSql(true);
	lv_obj_set_hidden(apprecv_bsc->AFms_obj[baseID].obj_unit,true);

	/****************Sound SQL****4******/
	baseID++;
	lv_obj_set_pos(apprecv_bsc->AFms_obj[baseID].obj_txt,2,2);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_txt, cp_recv_soundSQL_demod1[str_recv.en_lan][APP_RECEIVER_NAME]);
	recvRefreshSoundSql();
	lv_obj_set_hidden(apprecv_bsc->AFms_obj[baseID].obj_unit,true);



	/****************CT/DT CSS SQL******5****/
	baseID++;
	lv_obj_set_pos(apprecv_bsc->AFms_obj[baseID].obj_txt,2,2);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_txt, cp_recv_CTDTSQL_demod1[str_recv.en_lan][APP_RECEIVER_NAME]);
	refreshCTDTDis();

	/**************CW**TONE*****6*****/ //5
	AF_UI_init = true;
	baseID++;
	lv_obj_set_pos(apprecv_bsc->AFms_obj[baseID].obj_txt,2,2);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_txt, cp_recv_cwTone1[str_recv.en_lan][APP_RECEIVER_NAME]);
	recvRefreshCWTone();

	/****************AGC*****7*****/ //6
	baseID++;
	lv_obj_set_pos(apprecv_bsc->AFms_obj[baseID].obj_txt,2,2);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_txt, cp_recv_AGC1[str_recv.en_lan][APP_RECEIVER_NAME]);
	recvRefreshAgc();

	/************VAD*********8*****/  //7
	baseID++;
	lv_obj_set_pos(apprecv_bsc->AFms_obj[baseID].obj_txt,2,2);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_txt, cp_recv_VAD1[str_recv.en_lan][APP_RECEIVER_NAME]);
	recvRefreshVAD();

	/************AF BW-HPF*********9*****/  //8
	baseID++;
	lv_obj_set_pos(apprecv_bsc->AFms_obj[baseID].obj_txt,2,2);
	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_txt, cp_recv_AFHPF1[str_recv.en_lan][APP_RECEIVER_NAME]);
	recvRefreshAFHPF();
}


 /************************************************************
 * AF的AF->界面*
 * *
 *
 * **********************/
/********************************************/
/***********************************************************
************************************************************
* 的AF-> BW 界面*
* *
*
* **********************/
static void exitWin(void);
static int recvAFBWAdd(void * param);
static int recvAFBWSub(void * param);
static void recvRfreshAFBW(void);
static void recvAFbwManualDgtKeyInit(uint8_t style);
static void recvRfreshAFBWCul(double freq);
static int recvBw300Hz(void * param);
static int recvBw3300Hz(void * param);
static int recvBw6kHz(void * param);
static int recvAFExitAFBw(void * param)
{
//	recvInitButton();
//	recvAFmenu(param);

	exitWin();
	recvInitButton();
	recv_init_str->AFMenuMore = 1;
	recvAFMenuMore2();

	return 0;
}

static int recvBWCustom(void * param)
{
	recvAFbwManualDgtKeyInit(0);
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].AFbw_mode=8;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->selMsgWinstyle);
	return 0;
}
static void returnBWAddButton(void)
{
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvAFBWAdd,recvAFBWAdd,recvAFBWAdd,recvAFBWAdd);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvAFBWSub,recvAFBWSub,recvAFBWSub,recvAFBWSub);

	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvAFBWSub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvAFBWAdd);


}
static void returnAFBWButton(void)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvAFExitAFBw);
	recvModifybutton(&recvMainMenuVFO.key1,"300Hz",recvBw300Hz);
	recvModifybutton(&recvMainMenuVFO.key2,"3.3kHz",recvBw3300Hz);
	recvModifybutton(&recvMainMenuVFO.key3,"6kHz",recvBw6kHz);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_Custom[str_recv.en_lan][APP_RECEIVER_NAME],recvBWCustom);
	returnBWAddButton();
}
static void recvExitNumKeyAFbw_spec(void)
{
	returnAFBWButton();
}
static void recvSetAFbw(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].AFbw = pubNumKey->set_value * 1000.0;
	apprecvSaveValue[apprecv_base_chan].AFbw_custom = pubNumKey->set_value * 1000.0;
	apprecvSaveValue[apprecv_base_chan].AFbw_step = pubNumKey->set_step * 1000.0;
	if(style == 1)return;
	recvRfreshAFBW();
	recvAFbwManualDgtKeyInit(1);
	if(style == 0)
	returnBWAddButton();
}
static void recvAFbwManualDgtKeyInit(uint8_t style)
{
	uint8_t base_id = 0;
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 8;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 0.015;
	pubNumKey->set_min_value = 0.0003;
	pubNumKey->set_step =apprecvSaveValue[apprecv_base_chan].AFbw_step/1000.0;
	pubNumKey->set_value =apprecvSaveValue[apprecv_base_chan].AFbw_custom/1000.0;
	pubNumKey->exit_refresh_button = recvExitNumKeyAFbw_spec;
	pubNumKey->set_value_fun = recvSetAFbw;
	pubNumKey->topObjBck = apprecv_bsc->AFms_obj[base_id].obj_txt;
	pubNumKey->numObj = apprecv_bsc->AFms_obj[base_id].num_txt;
	pubNumKey->unitObj = apprecv_bsc->AFms_obj[base_id].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style =12;
	pubNumKey->enableDisStr = true;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = apprecv_bsc->AFms_obj[base_id].obj_bck;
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
static int recvAFBWinitDgtKey(void * param)
{
	recvAFbwManualDgtKeyInit(0);
	return 0;
}
static void recvRfreshAFBWCul(double freq)
{
	apprecvSaveValue[apprecv_base_chan].AFbw = freq;
	uint8_t base_id = 0;
	char buf_num[100],buf_unit[100];
	calculate_str(apprecvSaveValue[apprecv_base_chan].AFbw/1000.0,6,buf_num,buf_unit,false);
	lv_label_set_text(apprecv_bsc->AFms_obj[base_id].num_txt,buf_num);
	lv_label_set_text(apprecv_bsc->AFms_obj[base_id].obj_unit,buf_unit);
	lv_obj_align(apprecv_bsc->AFms_obj[base_id].obj_unit,apprecv_bsc->AFms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(apprecv_bsc->AFms_obj[base_id].num_txt,apprecv_bsc->AFms_obj[base_id].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
	itf_recv_AF_bw((int64_t)(apprecvSaveValue[apprecv_base_chan].AFbw*1000+0.5));
}
static void recvRfreshAFBW(void)
{
	int base_id = 0;
	switch(apprecvSaveValue[apprecv_base_chan].AFbw_mode)
	{
		case 0:	recvRfreshAFBWCul(0.3);break;
		case 1:	recvRfreshAFBWCul(1);break;
		case 2:	recvRfreshAFBWCul(2.4);break;
		case 3:	recvRfreshAFBWCul(3.3);break;
		case 4:	recvRfreshAFBWCul(6);break;
		case 5:	recvRfreshAFBWCul(9);break;
		case 6:	recvRfreshAFBWCul(12);break;
		case 7:	recvRfreshAFBWCul(15);break;
		case 8:
			apprecvSaveValue[apprecv_base_chan].AFbw = apprecvSaveValue[apprecv_base_chan].AFbw_custom;
			recvRfreshAFBWCul(apprecvSaveValue[apprecv_base_chan].AFbw);
			break;
		default:break;
	}
	lv_obj_align(apprecv_bsc->ms_obj[base_id].num_txt,apprecv_bsc->ms_obj[base_id].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
//	printf_str("afbw\n");
}
static int recvAFBWAdd(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->notselMsgWinstyle);
	if(apprecvSaveValue[apprecv_base_chan].AFbw_mode < 8)
	{
		apprecvSaveValue[apprecv_base_chan].AFbw_mode++;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].AFbw_mode=0;
	}
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->selMsgWinstyle);

	if(apprecvSaveValue[apprecv_base_chan].AFbw_mode == 8)
	{
		recvAFbwManualDgtKeyInit(1);
		returnBWAddButton();
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvAFBWinitDgtKey);
	}
	else
	{
		pubNumKey_enter_exit();
		recvInitButton();
		returnAFBWButton();
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvAFExitAFBw);
	}
	recvRfreshAFBW();
	return 0;
}
static int recvAFBWSub(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->notselMsgWinstyle);
	if(apprecvSaveValue[apprecv_base_chan].AFbw_mode > 0)
	{
		apprecvSaveValue[apprecv_base_chan].AFbw_mode--;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].AFbw_mode=8;
	}
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->selMsgWinstyle);


	if(apprecvSaveValue[apprecv_base_chan].AFbw_mode == 8)
	{
		recvAFbwManualDgtKeyInit(1);
		returnBWAddButton();
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvAFBWinitDgtKey);
	}
	else
	{
		pubNumKey_enter_exit();
		recvInitButton();
		returnAFBWButton();
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvAFExitAFBw);
	}
	recvRfreshAFBW();
	return 0;
}
void recvAFBWInitDis(void)
{
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&apprecv_bsc->newMsgWinstyle);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,380, 130);
	lv_obj_set_pos(apprecv_bsc->newMsgWinObj,110,150);

	appRecv_win_mode_now_dis = 3;

	int i = 0;
	int end = 9;
	for(i = 0; i < end; i ++)
	{
		apprecv_bsc->butMsgWinObj[i] = lv_obj_create(apprecv_bsc->newMsgWinObj,NULL);
		lv_obj_set_size(apprecv_bsc->butMsgWinObj[i] ,100, 30);
		if(i < 3)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + i*120,10);
		}
		else if(i >= 3 && i < 6)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i-3)*120,50);
		}
		else if(i >= 6 && i < 9)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i-6)*120,90);
		}
		else if(i >= 9 && i < 12)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i-9)*120,130);
		}
		lv_obj_set_style(apprecv_bsc->butMsgWinObj[i],&apprecv_bsc->notselMsgWinstyle);
		apprecv_bsc->labMsgWinObj[i] = lv_label_create(apprecv_bsc->butMsgWinObj[i],NULL);
	}
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->selMsgWinstyle);
	i = 0;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"300Hz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"1kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"2.4kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"3.3kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"6kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"9kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"12kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"15kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_Custom[str_recv.en_lan][APP_RECEIVER_NAME]);
	for(i = 0;i < end; i ++)
	{
		lv_obj_align(apprecv_bsc->labMsgWinObj[i],apprecv_bsc->butMsgWinObj[i],LV_ALIGN_CENTER,4,0);
	}
}

uint8_t recv_AFBWMakPos(double AFBw)
{
	uint64_t AFBw_Uint = (uint64_t)(AFBw*1e3+0.5);
	switch(AFBw_Uint)
	{
		case 300:
		{
			return 0;
		}
		case 1000:
		{
			return 1;
		}
		case 2400:
		{
			return 2;
		}
		case 3300:
		{
			return 3;
		}
		case 6000:
		{
			return 4;
		}
		case 9000:
		{
			return 5;
		}
		case 12000:
		{
			return 6;
		}
		case 15000:
		{
			return 7;
		}
	}
	return 8;
}
int recvAFAFBWMenu(void * param)
{
	apprecvSaveValue[apprecv_base_chan].AFbw_mode = recv_AFBWMakPos(apprecvSaveValue[apprecv_base_chan].AFbw);
	RecvEcdNotDgtMenu_Exit_onlyClearNum();
	returnAFBWButton();
	if(apprecvSaveValue[apprecv_base_chan].AFbw_mode == 8)
	{
		recvAFbwManualDgtKeyInit(1);
		returnBWAddButton();
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvAFBWinitDgtKey);
	}
	else
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvAFExitAFBw);
	}

	exitWin();
	recvAFBWInitDis();
	recvReturnButtonColor();
	extern void recvAFBWEcdEnterInit(void);
	recvAFBWEcdEnterInit();
	return 0;
}
static int recvBw300Hz(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->notselMsgWinstyle);

	apprecvSaveValue[apprecv_base_chan].AFbw_mode = 0;//300Hz

	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->selMsgWinstyle);
	pubNumKey_enter_exit();
	recvInitButton();
	returnAFBWButton();
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvAFExitAFBw);

	recvRfreshAFBW();
	return 0;
}

static int recvBw3300Hz(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->notselMsgWinstyle);

	apprecvSaveValue[apprecv_base_chan].AFbw_mode = 3;//3.3kHz

	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->selMsgWinstyle);
	pubNumKey_enter_exit();
	recvInitButton();
	returnAFBWButton();
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvAFExitAFBw);

	recvRfreshAFBW();
	return 0;
}

static int recvBw6kHz(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->notselMsgWinstyle);

	apprecvSaveValue[apprecv_base_chan].AFbw_mode = 4;//6kHz

	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].AFbw_mode],&apprecv_bsc->selMsgWinstyle);
	pubNumKey_enter_exit();
	recvInitButton();
	returnAFBWButton();
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvAFExitAFBw);

	recvRfreshAFBW();
	return 0;
}
/************************************************************
* 的AF-> volum 界面*
* *
*
* **********************/
//extern void recv_shift_mute_cancal(void);
extern uint8_t AFVol_step;
int appRecvAFVol(void * param);
static void recvAFVolManualDgtKeyInit(uint8_t style);
static void recvExitNumKeyAFVol(void)
{
	recvInitButton();
	recvMenu_but();
}
static void recvSetAFVol(uint8_t style)
{
	AFVol = (uint8_t)pubNumKey->set_value;
	AFVol_step = (uint8_t)pubNumKey->set_step;
//	recv_shift_mute_cancal();
	itf_RecvAFvol_set(AFVol);
	if(style == 1)return;
	recvAFVolManualDgtKeyInit(1);
}
static void recvAFVolManualDgtKeyInit(uint8_t style)
{
	uint8_t base_id = 1;
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 100;
	pubNumKey->set_min_value = 0;
	pubNumKey->set_step = (double)AFVol_step;
	pubNumKey->set_value = (double)AFVol;
	pubNumKey->exit_refresh_button = recvExitNumKeyAFVol;
	pubNumKey->set_value_fun = recvSetAFVol;
	pubNumKey->topObjBck = apprecv_bsc->AFms_obj[base_id].obj_txt;
	pubNumKey->numObj = apprecv_bsc->AFms_obj[base_id].num_txt;
	pubNumKey->unitObj = apprecv_bsc->AFms_obj[base_id].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style =11;
	pubNumKey->enableDisStr = true;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = apprecv_bsc->AFms_obj[base_id].obj_bck;
	snprintf(pubNumKey->unit,20,"%%");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
int appRecvAFVol(void * param)
{
	RecvEcdNotDgtMenu_Exit_onlyClearNum();
//	recv_shift_mute_cancal();
	recvAFVolManualDgtKeyInit(0);
	recvReturnButtonColor();
	extern void recvAFVOLEcdEnterInit(void);
	recvAFVOLEcdEnterInit();
	return 0;
}
void recvAFVolManualDgtKeyInit_ecdSet(void)
{
	recvAFVolManualDgtKeyInit(1);
}

/*********************************
 ************************************************************
 * 的AF-> SQL 界面*
 * *
 *
 * **********************/
/*
 * 更新LevSql
 */


void recv_LevSql_refresh(void)
{
	int i = 0;
	if(apprecvSaveValue[apprecv_base_chan].levsql_flag == false)
	{
		if(apprecv_bsc->levSql_ser != NULL)
		{
			apprecv_bsc->levSql_ser = lv_chart_del_series(apprecv_bsc->bsc_chart_obj,apprecv_bsc->levSql_ser);
		}
	}
	else
	{
		if(apprecv_bsc->levSql_ser == NULL)
		{
			apprecv_bsc->levSql_ser = lv_chart_add_series(apprecv_bsc->bsc_chart_obj, LV_COLOR_LIME);
		}
		for(i = 0; i < RECVDISLEN; i ++)
		{
			apprecv_bsc->levSql_ptr[i] = apprecvSaveValue[apprecv_base_chan].levsql;
		}
		lv_chart_set_points_not_refresh(apprecv_bsc->bsc_chart_obj, apprecv_bsc->levSql_ser, apprecv_bsc->levSql_ptr);
	}
	lv_chart_refresh(apprecv_bsc->bsc_chart_obj); /*Required after direct set*/
//	printf_str("apprecvSaveValue[apprecv_base_chan].levsql = %f\n",apprecvSaveValue[apprecv_base_chan].levsql);
	itf_recv_lev_SQLRefresh(apprecvSaveValue[apprecv_base_chan].levsql,apprecvSaveValue[apprecv_base_chan].levsql_flag);
}
static int recvLevSqlOff(void * param)
{
//	static uint8_t lev_sql_onoff = 1;
	if(apprecvSaveValue[apprecv_base_chan].levsql_flag  == true)
	{

//		lev_sql_onoff = 0;
		pubNumKey_enter_exit();
		recvInitButton();
		recvModeLevSqlBut();
		int baseID = 3;
		apprecvSaveValue[apprecv_base_chan].levsql_flag = false;
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,"OFF");
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->lev_unit);
		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
		recv_LevSql_refresh();
		recvLevSqlManualDgtKeyInit(1);
		recvMainMenu.button1->background_color_index = 0;
		recvMainMenu.button2->background_color_index = 0;
	}
	else
	{
//		recvReturnButtonColor();
		pubNumKey_enter_exit();
		apprecvSaveValue[apprecv_base_chan].levsql_flag = true;
		recv_LevSql_refresh();
		recvLevSqlManualDgtKeyInit(0);
		recvModeLevSqlBut();
		recvMainMenu.button1->background_color_index = 4;
	}

	extern void recvAFLEVSQLEcdEnterInit(void);
	recvAFLEVSQLEcdEnterInit();
	return 0;
}
int recvLevSql_select(void * param)
{
	RecvEcdNotDgtMenu_Exit_onlyClearNum();
	pubNumKey_enter_exit();
	apprecvSaveValue[apprecv_base_chan].levsql_flag = true;
	recv_LevSql_refresh();
	if(pubNumKey != NULL)
		pubNumKey->select_style = 1;
	recvLevSqlManualDgtKeyInit(0);
	recvReturnButtonColor();
	extern void recvAFLEVSQLEcdEnterInit(void);
	recvAFLEVSQLEcdEnterInit();
	return 0;
}

void recvLevSqlManualDgtKeyInit_ecdSet(void)
{
	recvLevSqlManualDgtKeyInit(1);
}
static int recvModeLevSqlExit(void * param)
{
	pubNumKey_enter_exit();
	if(apprecvSaveValue[apprecv_base_chan].levsql_flag == false)
	{
		int baseID = 3;
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,"OFF");
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->lev_unit);
		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	}
	recvMenuSql(param);
	return 0;
}
static void recvModeLevSqlBut(void)
{
	if(pubNumKey != NULL)
		pubNumKey->select_style = 2;
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvModeLevSqlExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OnOff[str_recv.en_lan][APP_RECEIVER_NAME],recvLevSqlOff);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_Select[str_recv.en_lan][APP_RECEIVER_NAME],recvLevSql_select);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	extern void recvAFLEVSQLEcdEnterInit(void);
	recvAFLEVSQLEcdEnterInit();
}
static void recvExitNumKeyLevSql(void)
{
	recvModeLevSqlBut();
	if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	extern void recvEcdAFLevSqlButtonAddSubReturn(void);
	recvEcdAFLevSqlButtonAddSubReturn();
}
static void recvSetLevSql(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].levsql = (float)pubNumKey->set_value;
	apprecvSaveValue[apprecv_base_chan].levsql_step = (float)pubNumKey->set_step;
	if(style == 1)return;
	apprecvSaveValue[apprecv_base_chan].levsql_flag = true;
	if(pubNumKey != NULL)
	{
		if(pubNumKey->select_style == 2)
		{
			recvMainMenu.button1->background_color_index = 4;
		}
	}
	recv_LevSql_refresh();
	recvLevSqlManualDgtKeyInit(1);
//	printf_str("apprecvSaveValue[apprecv_base_chan].levsql = %f\n",apprecvSaveValue[apprecv_base_chan].levsql);
}
extern float recv_lev_sql_min;
static void recvLevSqlManualDgtKeyInit(uint8_t style)
{
	uint8_t base_id = 3;
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 1;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
	{
		case 0:
		{
			pubNumKey->set_max_value = RECVMAXREF + apprecvSaveValue[apprecv_base_chan].LevOffset;
			pubNumKey->set_min_value = recv_lev_sql_min + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
		case 1:
		{
			pubNumKey->set_max_value = RECVMAXREF + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
			pubNumKey->set_min_value = recv_lev_sql_min + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
		case 2:
		{
			pubNumKey->set_max_value = RECVMAXREF + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
			pubNumKey->set_min_value = recv_lev_sql_min + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
		case 3:
		{
			pubNumKey->set_max_value = RECVMAXREF + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset;
			pubNumKey->set_min_value = recv_lev_sql_min + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
		case 4:
		{
			pubNumKey->set_max_value = RECVMAXREF + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;
			pubNumKey->set_min_value = recv_lev_sql_min + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
	}
	pubNumKey->set_step =(double)apprecvSaveValue[apprecv_base_chan].levsql_step;
	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].levsql;
	pubNumKey->exit_refresh_button = recvExitNumKeyLevSql;
	pubNumKey->set_value_fun = recvSetLevSql;
	pubNumKey->topObjBck = apprecv_bsc->AFms_obj[base_id].obj_txt;
	pubNumKey->numObj = apprecv_bsc->AFms_obj[base_id].num_txt;
	pubNumKey->unitObj = apprecv_bsc->AFms_obj[base_id].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style =9;
	pubNumKey->enableDisStr = true;
	pubNumKey->enableNumUnitBck =true;
	pubNumKey->numUnitBck_obj = apprecv_bsc->AFms_obj[base_id].obj_bck;
	snprintf(pubNumKey->unit,20,"%s",apprecv_bsc->lev_unit);
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
static int intrecvMenuLevSql(void * param)
{
	RecvEcdNotDgtMenu_Exit_onlyClearNum();
	recvReturnButtonColor();
	pubNumKey_enter_exit();
	if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
	{
		apprecvSaveValue[apprecv_base_chan].levsql_flag = true;
		recv_LevSql_refresh();
		recvLevSqlManualDgtKeyInit(0);
		recvModeLevSqlBut();
		recvMainMenu.button1->background_color_index = 4;
	}
	else
	{
		recvMainMenu.button1->background_color_index = 0;
		apprecvSaveValue[apprecv_base_chan].levsql_flag = false;
		recvLevSqlManualDgtKeyInit(0);
		recvModeLevSqlBut();
		int baseID = 3;
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,"OFF");
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->lev_unit);
		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	}

	return 0;
}
int recv_shift_funAFLevSql(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
	{
		apprecvSaveValue[apprecv_base_chan].levsql_flag = false;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].levsql_flag = true;
	}

	recvRefreshLevSql_only();
	pubNumKey_enter_exit();

	recvModeLevSqlBut();
	if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
		recvLevSql_select(param);
	else
	{
		extern void recvLeaveReturnSetSelID(uint8_t setID);
		recvLeaveReturnSetSelID(33);
	}
	return 0;
}

static uint16_t user2_levSql_cnt = 0;
static bool user2_levSql_fun_flag = false;

int recv_user2_levSql_fun(void * param)
{
	user2_levSql_fun_flag = true;
	user2_levSql_cnt = 0;
//	printf_str("aaa\n");
	return 0;
}
static bool recv_levSql_old_flag;
static bool recv_mute_old_flag;
static bool recv_soundsql_old_flag;
static uint8_t recv_ctdtsql_old_flag = 0;
static uint8_t recv_sql_chg_status = 0;
extern void recv_set_mute_on_only(void);
extern void recv_set_mute_off_only(void);
extern void recv_set_mute_on(void);
extern void recv_set_mute_off(void);
extern void intrecvMenuSoundSql_addSub_refr(void);
static void recv_user2_levSql_fun_real(bool flag)
{
//	printf("____________________ \n");
//	printf("flag:: flag = %d\n",flag);
//	printf("flag:: levsql_flag = %d\n",apprecvSaveValue[apprecv_base_chan].levsql_flag);
//	printf("flag:: recvMute_Mode = %d\n",recvMute_Mode);
//	printf("flag:: soundsql_flag = %d\n",apprecvSaveValue[apprecv_base_chan].soundsql_flag);
//	printf("flag:: ctdtsql_mode = %d\n",apprecvSaveValue[apprecv_base_chan].ctdtsql_mode);
//	printf("flag:: recv_sql_chg_status = %d\n",recv_sql_chg_status);

	if(flag == true)
	{
		if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true || recvMute_Mode == true
				|| apprecvSaveValue[apprecv_base_chan].soundsql_flag == true ||
				apprecvSaveValue[apprecv_base_chan].ctdtsql_mode != 0)
		{
			recv_sql_chg_status = 1;

			if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode != 0)
			{
				recv_ctdtsql_old_flag = apprecvSaveValue[apprecv_base_chan].ctdtsql_mode;
				apprecvSaveValue[apprecv_base_chan].ctdtsql_mode = 0;
				refreshCTDTDis();

				recv_ctdtcss_icon_refresh();
				if(recvMainMenuVFO.key1.shortdownfun == recvSqlCt)
				recvSqlCTDT_but_color();
			}

			if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
			{
				recv_levSql_old_flag = true;
				apprecvSaveValue[apprecv_base_chan].levsql_flag = false;
				recv_LevSql_refresh();
			}

			if(recvMute_Mode ==true)
			{
				recv_mute_old_flag = recvMute_Mode;
				recv_set_mute_off();
			}


			if(apprecvSaveValue[apprecv_base_chan].soundsql_flag == true)
			{
				recv_soundsql_old_flag = true;
				apprecvSaveValue[apprecv_base_chan].soundsql_flag = false;
			}
			intrecvMenuSoundSql_addSub_refr();

		}
		else
		{
			recv_sql_chg_status = 0;
			recv_set_mute_on_only();
		}
	}
	else
	{
		if(recv_sql_chg_status == 1)
		{
			if(recv_ctdtsql_old_flag != 0)
			{
				apprecvSaveValue[apprecv_base_chan].ctdtsql_mode = recv_ctdtsql_old_flag;
				recv_ctdtsql_old_flag = 0;
				refreshCTDTDis();

				recv_ctdtcss_icon_refresh();
				if(recvMainMenuVFO.key1.shortdownfun == recvSqlCt)
				recvSqlCTDT_but_color();
			}

			if(recv_levSql_old_flag == true)
			{
				recv_levSql_old_flag = false;
				apprecvSaveValue[apprecv_base_chan].levsql_flag = true;
				recv_LevSql_refresh();
			}

			if(recv_mute_old_flag == true)
			{
				recv_mute_old_flag = false;
				recv_set_mute_on();
			}

			if(recv_soundsql_old_flag == true)
			{
				recv_soundsql_old_flag = false;
				apprecvSaveValue[apprecv_base_chan].soundsql_flag = true;
			}

			intrecvMenuSoundSql_addSub_refr();
		}
		else
		{
			recv_sql_chg_status = 0;
			recv_set_mute_off_only();
		}
	}
//	printf("================== \n");
//	printf("flag:: flag = %d\n",flag);
//	printf("flag:: levsql_flag = %d\n",apprecvSaveValue[apprecv_base_chan].levsql_flag);
//	printf("flag:: recvMute_Mode = %d\n",recvMute_Mode);
//	printf("flag:: soundsql_flag = %d\n",apprecvSaveValue[apprecv_base_chan].soundsql_flag);
//	printf("flag:: ctdtsql_mode = %d\n",apprecvSaveValue[apprecv_base_chan].ctdtsql_mode);
//	printf("flag:: recv_sql_chg_status = %d\n",recv_sql_chg_status);
//
//	printf("================== \n");
//	printf("================== \n");

}
void recv_clr_levSql_flag(void)
{
	if(user2_levSql_cnt < 10)
	{
		user2_levSql_cnt++;
	}
	else
	{
		user2_levSql_fun_flag = false;
	}

	static bool flag;
	if(flag != user2_levSql_fun_flag)
	{
		recv_user2_levSql_fun_real(user2_levSql_fun_flag);
	}
	flag = user2_levSql_fun_flag;
}
/*********************
 * soundSql
 */

/*********************************/
static void itf_recv_sound_SQLRefresh(uint8_t data,bool onoff)
{
	itf_recv_afSoundSql(data,onoff);
}
static void recv_SoundSql_refresh(void)
{
	itf_recv_sound_SQLRefresh(apprecvSaveValue[apprecv_base_chan].soundsql,apprecvSaveValue[apprecv_base_chan].soundsql_flag);
}

#ifdef USE_SET_SOUNDSQL
static void recvSoundSqlManualDgtKeyInit(uint8_t style);
static void recvModeSoundSqlBut(void);

static int recvSoundSqlOff(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].soundsql_flag  == true)
	{
		pubNumKey_enter_exit();
		recvInitButton();
		recvModeSoundSqlBut();
		int baseID = 4;
		apprecvSaveValue[apprecv_base_chan].soundsql_flag = false;
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,"OFF");
		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
		recv_SoundSql_refresh();
		recvSoundSqlManualDgtKeyInit(1);
		recvMainMenu.button1->background_color_index = 0;
	}
	else
	{
		pubNumKey_enter_exit();
		apprecvSaveValue[apprecv_base_chan].soundsql_flag = true;
		recv_SoundSql_refresh();
		recvSoundSqlManualDgtKeyInit(0);
		recvModeSoundSqlBut();
		recvMainMenu.button1->background_color_index = 4;
	}
	extern void recvAFSOUNDSQLEcdEnterInit(void);
	recvAFSOUNDSQLEcdEnterInit();
	return 0;
}
int recvSoundSql_select(void * param)
{
	pubNumKey_enter_exit();
	apprecvSaveValue[apprecv_base_chan].soundsql_flag = true;
	recv_SoundSql_refresh();
	if(pubNumKey != NULL)
	pubNumKey->select_style = 1;
	recvSoundSqlManualDgtKeyInit(0);
	recvReturnButtonColor();
	extern void recvAFSOUNDSQLEcdEnterInit(void);
	recvAFSOUNDSQLEcdEnterInit();
	return 0;
}
static int recvModeSoundSqlExit(void * param)
{
	recvMenuSql(param);
	if(apprecvSaveValue[apprecv_base_chan].soundsql_flag == false)
	{
		int baseID = 4;
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,"OFF");
		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	}

	return 0;
}
static void recvModeSoundSqlBut(void)
{
	if(pubNumKey != NULL)
		pubNumKey->select_style = 2;
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvModeSoundSqlExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OnOff[str_recv.en_lan][APP_RECEIVER_NAME],recvSoundSqlOff);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_Select[str_recv.en_lan][APP_RECEIVER_NAME],recvSoundSql_select);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	extern void recvAFSOUNDSQLEcdEnterInit(void);
	recvAFSOUNDSQLEcdEnterInit();
}
static void recvExitNumKeySoundSql(void)
{
	recvModeSoundSqlBut();
	if(apprecvSaveValue[apprecv_base_chan].soundsql_flag == true)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	extern void recvEcdAFSoundSqlButtonAddSubReturn(void);
	recvEcdAFSoundSqlButtonAddSubReturn();
}
static void recvSetSoundSql(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].soundsql = (uint8_t)pubNumKey->set_value;
	apprecvSaveValue[apprecv_base_chan].soundsql_step = (uint8_t)pubNumKey->set_step;
	if(style == 1)return;
	apprecvSaveValue[apprecv_base_chan].soundsql_flag = true;
	if(pubNumKey != NULL)
	{
		if(pubNumKey->select_style == 2)
		{
			recvMainMenu.button1->background_color_index = 4;
		}
	}
	recv_SoundSql_refresh();
	recvSoundSqlManualDgtKeyInit(1);
}
static void recvSoundSqlManualDgtKeyInit(uint8_t style)
{
	uint8_t base_id = 4;
	pubNumKey->data_accuracy.interger_long = 2;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 2;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;

	pubNumKey->set_max_value = 10;
	pubNumKey->set_min_value = 0;

	pubNumKey->set_step =(double)apprecvSaveValue[apprecv_base_chan].soundsql_step;
	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].soundsql;
	pubNumKey->exit_refresh_button = recvExitNumKeySoundSql;
	pubNumKey->set_value_fun = recvSetSoundSql;
	pubNumKey->topObjBck = apprecv_bsc->AFms_obj[base_id].obj_txt;
	pubNumKey->numObj = apprecv_bsc->AFms_obj[base_id].num_txt;
	pubNumKey->unitObj = apprecv_bsc->AFms_obj[base_id].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style =9;
	pubNumKey->enableDisStr = true;
	pubNumKey->enableNumUnitBck =true;
	pubNumKey->numUnitBck_obj = apprecv_bsc->AFms_obj[base_id].obj_bck;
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
static int intrecvMenuSoundSql(void * param)
{
	recvReturnButtonColor();
	pubNumKey_enter_exit();

	if(apprecvSaveValue[apprecv_base_chan].soundsql_flag == true)
	{
		recv_SoundSql_refresh();
		recvSoundSqlManualDgtKeyInit(0);
		recvModeSoundSqlBut();
		recvMainMenu.button1->background_color_index = 4;
	}
	else
	{
		recvMainMenu.button1->background_color_index = 0;
		apprecvSaveValue[apprecv_base_chan].soundsql_flag = false;
		recvSoundSqlManualDgtKeyInit(0);
		recvModeSoundSqlBut();
		int baseID = 4;
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,"OFF");
		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	}
	return 0;
}
#else

//AF soundsql

extern bool recvEnterEcdAFSoundSql_flag;
extern int recvEcdAFSoundSqlEnter_Exit(void * param);

//static int intrecvMenuSoundSql(void * param)
//{
//	recvReturnButtonColor();
//	pubNumKey_enter_exit();
//	int baseID = 4;
//	if(apprecvSaveValue[apprecv_base_chan].soundsql_flag == true)
//	lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,"OFF");
//	lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
//}
void intrecvMenuSoundSql_addSub_refr(void)
{
	recvRefreshSoundSql();
	if(recvMainMenuVFO.key2.shortdownfun == intrecvMenuSoundSql)
	recvafSql_ColorButRefresh();
}
int intrecvMenuSoundSql_addSub(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].soundsql_flag == 1)
	{
		apprecvSaveValue[apprecv_base_chan].soundsql_flag = 0;

	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].soundsql_flag = 1;
	}
	recvRefreshSoundSql();
	if(recvMainMenuVFO.key2.shortdownfun == intrecvMenuSoundSql)
	recvafSql_ColorButRefresh();
	extern void recvAFSOUNDSQLEcdEnterInit(void);
	recvAFSOUNDSQLEcdEnterInit();

	if(recvEnterEcdAFSoundSql_flag == true)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFSoundSqlEnter_Exit);
	}
	else
	{
		extern int recvEcdAFSoundSqlSel(void * param);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFSoundSqlSel);
	}
	return 0;
}
int intrecvMenuSoundSql(void * param)
{
	RecvEcdNotDgtMenu_Exit();
	intrecvMenuSoundSql_addSub(param);
	return 0;
}
#endif
/********************
 *
 *
 * recvAFButton的界面
 * CTDTsql-->
 *
 *
 * **************************/

static void recvCTFreqDgtKeyInit(uint8_t style);
static int recvSqlCt_but(void * param);
static int recvSqlDt_but(void * param);
static void recvCTPhaseDgtKeyInit(uint8_t style);
static void recvDTCodeDgtKeyInit(uint8_t style);
extern void recvAFCTCDEcdEnterInit(void);
static void itf_recvDTCT(void)
{
	itf_rec_AFCTDTSql_set(
			apprecvSaveValue[apprecv_base_chan].ctdtsql_mode,
			apprecvSaveValue[apprecv_base_chan].ctdtsql_ct,
			apprecvSaveValue[apprecv_base_chan].ctsql_phase,
			apprecvSaveValue[apprecv_base_chan].ctdtsql_dt,
			apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag);
	itf_recv_AFCTCSS_analysis_onOff(apprecvSaveValue[apprecv_base_chan].ctcss_display);
	itf_recv_AFCDCSS_analysis_onOff(apprecvSaveValue[apprecv_base_chan].cdcss_display);
}
static void recvCTDT_initstyle(void)
{
	lv_style_copy(&apprecv_bsc->CTDT_bck_style, &lv_style_pretty);
	apprecv_bsc->CTDT_bck_style.text.color = LV_COLOR_BLACK;
	apprecv_bsc->CTDT_bck_style.body.main_color = LV_COLOR_MAKE(0x80,0x80,0x80);
	apprecv_bsc->CTDT_bck_style.body.grad_color = LV_COLOR_MAKE(0x80,0x80,0x80);
	apprecv_bsc->CTDT_bck_style.body.padding.hor = 0;
	apprecv_bsc->CTDT_bck_style.body.padding.ver = 0;
	apprecv_bsc->CTDT_bck_style.body.radius = 0;
}
void recvSqlCTDTInitDis(void)
{
	recvCTDT_initstyle();
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&apprecv_bsc->CTDT_bck_style);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,250, 106);
	lv_obj_set_pos(apprecv_bsc->newMsgWinObj,180,180);
	appRecv_win_mode_now_dis = 5;

	apprecv_bsc->CT_DT_top_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->CT_DT_top_obj,&apprecv_bsc->menu_bck_style_cannotseld);
	lv_label_set_body_draw(apprecv_bsc->CT_DT_top_obj,true);
	lv_label_set_text(apprecv_bsc->CT_DT_top_obj,cp_recv_CTDTSQL_demod1[str_recv.en_lan][APP_RECEIVER_NAME]);


	apprecv_bsc->CT_DT_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->CT_DT_obj,&apprecv_bsc->CTDT_bck_style);

	apprecv_bsc->CTDT_numtop_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->CTDT_numtop_obj,&apprecv_bsc->menu_bck_style_cannotseld);
	lv_label_set_body_draw(apprecv_bsc->CTDT_numtop_obj,true);

	apprecv_bsc->CTDT_num_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->CTDT_num_obj,&apprecv_bsc->CTDT_bck_style);


	apprecv_bsc->CTDT_othtop_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->CTDT_othtop_obj,&apprecv_bsc->menu_bck_style_cannotseld);
	lv_label_set_body_draw(apprecv_bsc->CTDT_othtop_obj,true);

	apprecv_bsc->CTDT_oth_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->CTDT_oth_obj,&apprecv_bsc->CTDT_bck_style);

	apprecv_bsc->CTDT_num_unit_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->CTDT_num_unit_obj,&apprecv_bsc->CTDT_bck_style);

	apprecv_bsc->CTDT_oth_unit_obj = lv_label_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(apprecv_bsc->CTDT_oth_unit_obj,&apprecv_bsc->CTDT_bck_style);
	char buf[100];
	if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 1)
	{
		lv_label_set_text(apprecv_bsc->CT_DT_obj,cp_recv_CTCSSSQL[str_recv.en_lan][APP_RECEIVER_NAME]);
		lv_label_set_text(apprecv_bsc->CTDT_numtop_obj,cp_recv_CTfreq1[str_recv.en_lan][APP_RECEIVER_NAME]);
		snprintf(buf,100,"%.1f",apprecvSaveValue[apprecv_base_chan].ctdtsql_ct);
		lv_label_set_text(apprecv_bsc->CTDT_num_obj,buf);
		lv_label_set_text(apprecv_bsc->CTDT_num_unit_obj,"Hz");
		lv_label_set_text(apprecv_bsc->CTDT_othtop_obj,cp_recv_CTphase1[str_recv.en_lan][APP_RECEIVER_NAME]);
		snprintf(buf,100,"%d",apprecvSaveValue[apprecv_base_chan].ctsql_phase);
		lv_label_set_text(apprecv_bsc->CTDT_oth_obj,buf);
		lv_label_set_text(apprecv_bsc->CTDT_oth_unit_obj,"°");
		lv_obj_set_hidden(apprecv_bsc->CTDT_othtop_obj,true);
		lv_obj_set_hidden(apprecv_bsc->CTDT_oth_obj,true);
		lv_obj_set_hidden(apprecv_bsc->CTDT_oth_unit_obj,true);
	}
	else if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 2)
	{
		lv_label_set_text(apprecv_bsc->CT_DT_obj,cp_recv_DTCSSSQL[str_recv.en_lan][APP_RECEIVER_NAME]);
		lv_label_set_text(apprecv_bsc->CTDT_numtop_obj,cp_recv_DTCode1[str_recv.en_lan][APP_RECEIVER_NAME]);
		snprintf(buf,100,"%d",apprecvSaveValue[apprecv_base_chan].ctdtsql_dt);
		lv_label_set_text(apprecv_bsc->CTDT_num_obj,buf);
		lv_label_set_text(apprecv_bsc->CTDT_othtop_obj,cp_recv_DTInv1[str_recv.en_lan][APP_RECEIVER_NAME]);
		if(apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag == 1)
		{
			lv_label_set_text(apprecv_bsc->CTDT_oth_obj,cp_recv_DTInv_INVERT[str_recv.en_lan][APP_RECEIVER_NAME]);
		}
		else if(apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag == 2)
		{
			lv_label_set_text(apprecv_bsc->CTDT_oth_obj,cp_recv_DTInv_BOTH[str_recv.en_lan][APP_RECEIVER_NAME]);
		}
		else
		{
			lv_label_set_text(apprecv_bsc->CTDT_oth_obj,cp_recv_DTInv_NORMAL[str_recv.en_lan][APP_RECEIVER_NAME]);
		}
		lv_obj_set_hidden(apprecv_bsc->CTDT_num_unit_obj,true);
		lv_obj_set_hidden(apprecv_bsc->CTDT_oth_unit_obj,true);

//		lv_obj_set_hidden(apprecv_bsc->CTDT_othtop_obj,false);
//		lv_obj_set_hidden(apprecv_bsc->CTDT_oth_obj,false);
	}
	lv_obj_set_pos(apprecv_bsc->CT_DT_top_obj, 20,10);
	lv_obj_align(apprecv_bsc->CT_DT_obj,apprecv_bsc->CT_DT_top_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);

	lv_obj_set_pos(apprecv_bsc->CTDT_numtop_obj, 20,41);
	lv_obj_align(apprecv_bsc->CTDT_num_obj,apprecv_bsc->CTDT_numtop_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);

	lv_obj_set_pos(apprecv_bsc->CTDT_othtop_obj, 20,72);
	lv_obj_align(apprecv_bsc->CTDT_oth_obj,apprecv_bsc->CTDT_othtop_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);

	lv_obj_align(apprecv_bsc->CTDT_num_unit_obj,apprecv_bsc->CTDT_num_obj,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(apprecv_bsc->CTDT_oth_unit_obj,apprecv_bsc->CTDT_oth_obj,LV_ALIGN_OUT_RIGHT_MID,4,0);
}
static int recvSqlCTDT(void * param)
{
	exitWin();
	recvSqlCTDTInitDis();
	return 0;
}
static int recvSqlCtDt_exit(void * param)
{
	pubNumKey_enter_exit();
	recvInitButton();
	exitWin();
	recvSqlCTDT_but(param);
	return 0;
}
static void recvExitNumKeyCtFreq(void)
{
	void * param = NULL;
	recvSqlCt_but(param);
}
//static double ctfreq_step = 1.0;
static void recvSetCtFreq(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].ctdtsql_ct = (float)(pubNumKey->set_value * 1e6);
	apprecvSaveValue[apprecv_base_chan].ctdtsql_ct_step = pubNumKey->set_step * 1e6;
	if(style == 1)return;
	lv_obj_set_style(apprecv_bsc->CTDT_num_obj,&apprecv_bsc->CTDT_bck_style);
	refreshCTDTDis();
	recvCTFreqDgtKeyInit(1);
}

static void recvCTFreqDgtKeyInit(uint8_t style)
{

	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 7;
	pubNumKey->data_accuracy.bufsize_long = 9;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value =400/1e6;
	pubNumKey->set_min_value =50/1e6;
	pubNumKey->set_step = (double)apprecvSaveValue[apprecv_base_chan].ctdtsql_ct_step /1e6;
	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].ctdtsql_ct/1e6;
	pubNumKey->exit_refresh_button = recvExitNumKeyCtFreq;
	pubNumKey->set_value_fun = recvSetCtFreq;
	pubNumKey->topObjBck = apprecv_bsc->CTDT_numtop_obj;
	pubNumKey->numObj = apprecv_bsc->CTDT_num_obj;
	pubNumKey->unitObj = apprecv_bsc->CTDT_num_unit_obj;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style =17;
	pubNumKey->enableDisStr = false;
	snprintf(pubNumKey->unit,20,"%s","Hz");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
static void recvExitNumKeyCtPhase(void)
{
	void * param = NULL;
	recvSqlCt_but(param);
}
static int16_t ctphase_step = 1;
static void recvSetCtPhase(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].ctsql_phase = (int16_t)pubNumKey->set_value;
	ctphase_step = (int16_t)pubNumKey->set_step;
	if(style == 1)return;
	lv_obj_set_style(apprecv_bsc->CTDT_oth_obj,&apprecv_bsc->CTDT_bck_style);
	refreshCTDTDis();
	recvCTPhaseDgtKeyInit(1);
}
static void recvCTPhaseDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value =180;
	pubNumKey->set_min_value =-180;
	pubNumKey->set_step = (double)ctphase_step;
	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].ctsql_phase;
	pubNumKey->exit_refresh_button = recvExitNumKeyCtPhase;
	pubNumKey->set_value_fun = recvSetCtPhase;
	pubNumKey->topObjBck = apprecv_bsc->CTDT_othtop_obj;
	pubNumKey->numObj = apprecv_bsc->CTDT_oth_obj;
	pubNumKey->unitObj = apprecv_bsc->CTDT_oth_unit_obj;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style =11;
	pubNumKey->enableDisStr = false;
	snprintf(pubNumKey->unit,20,"%s","°");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
static int recvSqlCtFreq(void* param)
{
	pubNumKey_enter_exit();
	lv_obj_set_style(apprecv_bsc->CTDT_num_obj,&apprecv_bsc->CTDT_bck_style);
	lv_obj_set_style(apprecv_bsc->CTDT_oth_obj,&apprecv_bsc->CTDT_bck_style);
	recvCTFreqDgtKeyInit(0);
	return 0;
}
static int recvSqlCtPhase(void* param)
{
	pubNumKey_enter_exit();
	lv_obj_set_style(apprecv_bsc->CTDT_num_obj,&apprecv_bsc->CTDT_bck_style);
	lv_obj_set_style(apprecv_bsc->CTDT_oth_obj,&apprecv_bsc->CTDT_bck_style);
	recvCTPhaseDgtKeyInit(0);
	return 0;
}
static int recvSqlCt_but(void * param)
{
	recvReturnButtonColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCtDt_exit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_CTfreq[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCtFreq);
//	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_CTphase[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCtPhase);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	lv_obj_set_style(apprecv_bsc->CTDT_numtop_obj,&apprecv_bsc->menu_bck_style_ecdsel);
	return 0;
}
static void recvExitNumKeyDTCode(void)
{
	void * param = NULL;
	recvSqlDt_but(param);
}
static void recvSetDTCode(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].ctdtsql_dt = (uint16_t)pubNumKey->set_value;
	apprecvSaveValue[apprecv_base_chan].ctdtsql_dt_step = (uint16_t)pubNumKey->set_step;
	if(style == 1)return;
	lv_obj_set_style(apprecv_bsc->CTDT_num_obj,&apprecv_bsc->CTDT_bck_style);
	refreshCTDTDis();
	recvDTCodeDgtKeyInit(1);
}
static void recvDTCodeDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value =777;
	pubNumKey->set_min_value =0;
	pubNumKey->set_step = (double)apprecvSaveValue[apprecv_base_chan].ctdtsql_dt_step;
	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].ctdtsql_dt;
	pubNumKey->exit_refresh_button = recvExitNumKeyDTCode;
	pubNumKey->set_value_fun = recvSetDTCode;
	pubNumKey->topObjBck = apprecv_bsc->CTDT_numtop_obj;
	pubNumKey->numObj = apprecv_bsc->CTDT_num_obj;
	pubNumKey->unitObj = apprecv_bsc->CTDT_num_unit_obj;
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
static int recvSqlDtCode(void* param)
{
	pubNumKey_enter_exit();
	lv_obj_set_style(apprecv_bsc->CTDT_num_obj,&apprecv_bsc->CTDT_bck_style);
	lv_obj_set_style(apprecv_bsc->CTDT_oth_obj,&apprecv_bsc->CTDT_bck_style);
	recvDTCodeDgtKeyInit(0);
	return 0;
}
static int recvSqlDtInv(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag == 0)
	{
		apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag = 1;
		lv_label_set_text(apprecv_bsc->CTDT_oth_obj,cp_recv_DTInv_INVERT[str_recv.en_lan][APP_RECEIVER_NAME]);
		recvMainMenu.button2->background_color_index = 0;
	}
	else if(apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag == 1)
	{
		apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag = 2;
		lv_label_set_text(apprecv_bsc->CTDT_oth_obj,cp_recv_DTInv_BOTH[str_recv.en_lan][APP_RECEIVER_NAME]);
		recvMainMenu.button2->background_color_index = 0;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag = 0;
		lv_label_set_text(apprecv_bsc->CTDT_oth_obj,cp_recv_DTInv_NORMAL[str_recv.en_lan][APP_RECEIVER_NAME]);
		recvMainMenu.button2->background_color_index = 0;
	}
	itf_recvDTCT();
	return 0;
}
static int recvSqlDt_but(void * param)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCtDt_exit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_DTCode[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlDtCode);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_DTInv[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlDtInv);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvReturnButtonColor();
//	if(apprecvSaveValue[apprecv_base_chan].dtsqlinv_flag == 1)
//	{
//		recvMainMenu.button2->background_color_index = 4;
//	}
	return 0;
}
void recvSetCTCSS_OnOFF(uint8_t onoff)
{
	apprecvSaveValue[apprecv_base_chan].ctdtsql_mode = onoff;
}
static void recvSqlCTDT_but_color(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 1)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 2)
	{
		recvMainMenu.button2->background_color_index = 4;
	}

	if(apprecvSaveValue[apprecv_base_chan].ctcss_display == 1)
	{
		recvMainMenu.button4->background_color_index = 4;
	}
}

static int recvSqlCt(void* param)
{
	recvAddSubEncodeFunSet(NULL,NULL,NULL);
	recvSetCTCSS_OnOFF(1);
	recvSqlCTDT(param);
	recvCTFreqDgtKeyInit(1);
	recvSqlCt_but(param);
	refreshCTDTDis();
	recv_ctdtcss_icon_refresh();
	recvAFCTCDEcdEnterInit();
	return 0;
}
static int recvSqlDt(void* param)
{
	recvAddSubEncodeFunSet(NULL,NULL,NULL);
	recvSetCTCSS_OnOFF(2);
	recvSqlCTDT(param);
	recvDTCodeDgtKeyInit(1);
	recvSqlDt_but(param);
	refreshCTDTDis();
	recv_ctdtcss_icon_refresh();
	recvAFCTCDEcdEnterInit();
	return 0;
}
static int recvSqlCTDtOFF(void* param)
{
	recvSetCTCSS_OnOFF(0);
	refreshCTDTDis();
	recv_ctdtcss_icon_refresh();
	recvSqlCTDT_but_color();
	recvAFCTCDEcdEnterInit();
	return 0;
}
int recvCTDT_select(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 1)
	{
		recvSqlCt(NULL);
	}
	else if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 2)
	{
		recvSqlDt(NULL);
	}
	else
	{
		recvSqlCTDT_but(NULL);
	}
	return 0;
}
//亚音分析的开关/

static int recvSqlCTAnalysis(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].ctcss_display == 0)
	{
		apprecvSaveValue[apprecv_base_chan].ctcss_display = 1;
		apprecvSaveValue[apprecv_base_chan].cdcss_display = 1;
		recvMainMenu.button4->background_color_index = 4;
		CTDT_display_OnOff(true);
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].ctcss_display = 0;
		apprecvSaveValue[apprecv_base_chan].cdcss_display = 0;
		recvMainMenu.button4->background_color_index = 0;
		CTDT_display_OnOff(false);
	}
	itf_recv_AFCTCSS_analysis_onOff(apprecvSaveValue[apprecv_base_chan].ctcss_display);
	itf_recv_AFCDCSS_analysis_onOff(apprecvSaveValue[apprecv_base_chan].cdcss_display);
	return 0;
}
static int recvSqlCTDT_but(void *param)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuSql);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_CTCSSSQL[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCt);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_DTCSSSQL[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlDt);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_ctdtOFF[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCTDtOFF);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_Analysis[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCTAnalysis);
	recvSqlCTDT_but_color();
	recvAddSubEncodeFunSet(recvEncodeUpAddCommon,recvEncodeUpSubCommon,recvCTDT_select);
	recvAFCTCDEcdEnterInit();
	return 0;
}
/*
 *
 *
 *
 *
 */
//static void recvModeCTCSSBut(void);
//static void recvCTCSSManualDgtKeyInit(uint8_t style);
//static int recvMenuCTCSS(void * param)
//{
//	pubNumKey_enter_exit();
//	recvMenuSql(param);
//	return 0;
//}
//static int recvModeCTCSSExit(void * param)
//{
//	pubNumKey_enter_exit();
//	if(apprecvSaveValue[apprecv_base_chan].ctcss_onoff == 0)
//	{
//		int baseID = 5;
//		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,"OFF");
//		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
//	}
//	recvMenuCTCSS(param);
//	return 0;
//}
//static int recvCTCSSOnOff(void * param)
//{
//	if(apprecvSaveValue[apprecv_base_chan].ctcss_onoff  == 1)
//	{
//		recvMainMenu.button1->background_color_index = 0;
//		pubNumKey_enter_exit();
//		recvInitButton();
//		recvModeCTCSSBut();
//		int baseID = 5;
//		recvSetCTCSS_OnOFF(false);
////		apprecvSaveValue[apprecv_base_chan].ctcss_display = 0;
//		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,"OFF");
//		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
//		recvCTCSSManualDgtKeyInit(1);
//	}
//	else
//	{
//		pubNumKey_enter_exit();
//		recvSetCTCSS_OnOFF(true);
////		apprecvSaveValue[apprecv_base_chan].ctcss_display = 1;
//		recvCTCSSManualDgtKeyInit(0);
//		recvModeCTCSSBut();
//		recvMainMenu.button1->background_color_index = 4;
//	}
//	recv_ctdtcss_icon_refresh();
//	itf_recvDTCT();
//	extern void recvAFCTCDEcdEnterInit(void);
//	recvAFCTCDEcdEnterInit();
//	return 0;
//}
//int recvCTCSS_select(void * param)
//{
//	RecvEcdNotDgtMenu_Exit_onlyClearNum();
//	pubNumKey_enter_exit();
//	recvSetCTCSS_OnOFF(true);
////	apprecvSaveValue[apprecv_base_chan].ctcss_display = 1;
//	if(pubNumKey != NULL)
//		pubNumKey->select_style = 1;
//	recvCTCSSManualDgtKeyInit(0);
//	recvReturnButtonColor();
//	itf_recvDTCT();
//	recv_ctdtcss_icon_refresh();
//	extern void recvAFCTCDEcdEnterInit(void);
//	recvAFCTCDEcdEnterInit();
//	return 0;
//}
////亚音分析的开关/
//static int recvSqlCTAnalysis(void * param)
//{
//	if(apprecvSaveValue[apprecv_base_chan].ctcss_display == 0)
//	{
//		apprecvSaveValue[apprecv_base_chan].ctcss_display = 1;
//		recvMainMenu.button3->background_color_index = 4;
//	}
//	else
//	{
//		apprecvSaveValue[apprecv_base_chan].ctcss_display = 0;
//		recvMainMenu.button3->background_color_index = 0;
//	}
//	itf_recv_AFCTCSS_analysis_onOff(apprecvSaveValue[apprecv_base_chan].ctcss_display);
//	return 0;
//}
//static void recvModeCTCSSBut(void)
//{
//	if(pubNumKey != NULL)
//		pubNumKey->select_style = 2;
//	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvModeCTCSSExit);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OnOff[str_recv.en_lan][APP_RECEIVER_NAME],recvCTCSSOnOff);
//	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_Select[str_recv.en_lan][APP_RECEIVER_NAME],recvCTCSS_select);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_Analysis[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCTAnalysis);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	extern void recvAFCTCDEcdEnterInit(void);
//	recvAFCTCDEcdEnterInit();
//}
//static int intrecvMenuCTCSS(void * param)
//{
//	RecvEcdNotDgtMenu_Exit_onlyClearNum();
//	recvReturnButtonColor();
//	pubNumKey_enter_exit();
//	if(apprecvSaveValue[apprecv_base_chan].ctcss_onoff == 1)
//	{
//		recvCTCSSManualDgtKeyInit(0);
//		recvModeCTCSSBut();
//		recvMainMenu.button1->background_color_index = 4;
//	}
//	else
//	{
//		recvMainMenu.button1->background_color_index = 0;
//		recvCTCSSManualDgtKeyInit(0);
//		recvSetCTCSS_OnOFF(false);
//		recvModeCTCSSBut();
//		int baseID = 5;
//		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,"OFF");
//		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
//	}
//	recv_ctdtcss_icon_refresh();
//	return 0;
//}
//static void recvExitNumKeyCTCSS(void)
//{
//	recvModeCTCSSBut();
//	if(apprecvSaveValue[apprecv_base_chan].ctcss_onoff == 1)
//	{
//		recvMainMenu.button1->background_color_index = 4;
//	}
//	extern void recvEcdAFCTCSSButtonAddSubReturn(void);
//	recvEcdAFCTCSSButtonAddSubReturn();
//}
//static void recvSetCTCSS(uint8_t style)
//{
//	apprecvSaveValue[apprecv_base_chan].ctdtsql_ct = (float)pubNumKey->set_value * 1e6;
//	apprecvSaveValue[apprecv_base_chan].ctdtsql_ct_step = (float)pubNumKey->set_step * 1e6;
//	if(style == 1)return;
//	recvSetCTCSS_OnOFF(true);
////	apprecvSaveValue[apprecv_base_chan].ctcss_display = 1;
//	itf_recvDTCT();
//	if(pubNumKey != NULL)
//	{
//		if(pubNumKey->select_style == 2)
//		{
//			recvMainMenu.button1->background_color_index = 1;
//		}
//	}
//	recv_ctdtcss_icon_refresh();
//	recvCTCSSManualDgtKeyInit(1);
////	printf_str("apprecvSaveValue[apprecv_base_chan].ctdtsql_ct = %f\n",
////			apprecvSaveValue[apprecv_base_chan].ctdtsql_ct);
//}
//void recvCTCSSManualDgtKeyInit_ecdSet(void)
//{
//	recvCTCSSManualDgtKeyInit(1);
//
//}
//static void recvCTCSSManualDgtKeyInit(uint8_t style)
//{
//	uint8_t base_id = 5;
//	pubNumKey->data_accuracy.interger_long = 1;
//	pubNumKey->data_accuracy.decimal_long = 7;
//	pubNumKey->data_accuracy.bufsize_long = 8;
//	pubNumKey->data_redefine_uint = true;
//	pubNumKey->data_symbol =false;
//
//	pubNumKey->set_max_value = 400 / 1e6;
//	pubNumKey->set_min_value = 50 / 1e6;
//
//	pubNumKey->set_step =(double)apprecvSaveValue[apprecv_base_chan].ctdtsql_ct_step/1e6;
//	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].ctdtsql_ct/1e6;
//
//	pubNumKey->exit_refresh_button = recvExitNumKeyCTCSS;
//	pubNumKey->set_value_fun = recvSetCTCSS;
//	pubNumKey->topObjBck = apprecv_bsc->AFms_obj[base_id].obj_txt;
//	pubNumKey->numObj = apprecv_bsc->AFms_obj[base_id].num_txt;
//	pubNumKey->unitObj = apprecv_bsc->AFms_obj[base_id].obj_unit;
//	pubNumKey->font = LV_FONT_DEFAULT;
//	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
//	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
//	pubNumKey->pubdgtbtn = &recvDgtBtn;
//	pubNumKey->pubMainMenu =&recvMainMenu;
//	pubNumKey->align_style =17;
//	pubNumKey->enableDisStr = true;
//	pubNumKey->enableNumUnitBck =true;
//	pubNumKey->numUnitBck_obj = apprecv_bsc->AFms_obj[base_id].obj_bck;
//	snprintf(pubNumKey->unit,20,"%s","Hz");
//	if(style == 0)
//	{
//		pub_numkey_init();
//	}
//	else
//	{
//		other_pubnumkey_enterinit();
//	}
//}

/******************/

static int recvMenuSqlExit(void * param)
{
	recvAFMenu_fun(2);
	RecvEcdNotDgtMenu_Exit();
	return 0;
}
static void recvMenuSqlBut(void)
{
	recvInitButton();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuSqlExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_levSQL_demod[str_recv.en_lan][APP_RECEIVER_NAME],intrecvMenuLevSql);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_soundSQL_demod[str_recv.en_lan][APP_RECEIVER_NAME],intrecvMenuSoundSql);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_CTDTSQL_demod[str_recv.en_lan][APP_RECEIVER_NAME],recvSqlCTDT_but);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvafSql_ColorButRefresh();
}
static int recvMenuSql(void * param)
{
	pubNumKey_enter_exit();
	recvMenuSqlBut();
	return 0;
}


/********************
 *
 *
 * recvAFButton的界面
 * TONE-->
 *
 *
 * **************************/
static void recvAFToneBut(void);
static void recvAFToneManualDgtKeyInit(uint8_t style);
static int intrecvMenuTone(void * param)
{
	pubNumKey_enter_exit();
	apprecvSaveValue[apprecv_base_chan].tone_flag = true;
	recvAFToneManualDgtKeyInit(0);
	recvAFToneBut();
	return 0;
}
static int recvToneOff(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].tone_flag == true)
	{
		pubNumKey_enter_exit();
		recvInitButton();
		recvAFToneBut();
		int baseID = 2;
		apprecvSaveValue[apprecv_base_chan].tone_flag = false;
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].num_txt,"OFF");
//		lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
		lv_label_set_text(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->lev_unit);

#ifdef USE_TONE_UNIT
	lv_obj_align(apprecv_bsc->AFms_obj[baseID].obj_unit,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
#else
	lv_obj_align(apprecv_bsc->AFms_obj[baseID].num_txt,apprecv_bsc->AFms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
#endif
		itf_recv_Tone_Refresh(apprecvSaveValue[apprecv_base_chan].tone,apprecvSaveValue[apprecv_base_chan].tone_flag);
		recvAFToneManualDgtKeyInit(1);
		recvMainMenu.button1->background_color_index = 0;
	}
	else
	{
		intrecvMenuTone(param);
		itf_recv_Tone_Refresh(apprecvSaveValue[apprecv_base_chan].tone,apprecvSaveValue[apprecv_base_chan].tone_flag);
		recvMainMenu.button1->background_color_index = 4;
	}
	extern void recvAFTONEEcdEnterInit(void);
	recvAFTONEEcdEnterInit();
	return 0;
}
static int intrecvMenuTone_exit(void * param)
{
	pubNumKey_enter_exit();
	recvRefreshTone_only();
	recvInitButton();
	recvMenu_but();
	recvaf_ColorButRefresh();

	return 0;
}
int recvAFTONE_select(void* param)
{
	RecvEcdNotDgtMenu_Exit_onlyClearNum();
	apprecvSaveValue[apprecv_base_chan].tone_flag = true;
	pubNumKey_enter_exit();
	if(pubNumKey != NULL)
		pubNumKey->select_style = 1;
	recvAFToneManualDgtKeyInit(0);
	recvReturnButtonColor();
	extern void recvAFTONEEcdEnterInit(void);
	recvAFTONEEcdEnterInit();
	return 0;
}
static void recvAFToneBut(void)
{
	if(pubNumKey != NULL)
		pubNumKey->select_style = 2;
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],intrecvMenuTone_exit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OnOff[str_recv.en_lan][APP_RECEIVER_NAME],recvToneOff);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_Select[str_recv.en_lan][APP_RECEIVER_NAME],recvAFTONE_select);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
}

static void recvExitNumKeyAFTone(void)
{
	recvAFToneBut();
	if(apprecvSaveValue[apprecv_base_chan].tone_flag == true)
	recvMainMenu.button1->background_color_index = 4;
	extern void recvEcdAFToneButtonAddSubReturn(void);
	recvEcdAFToneButtonAddSubReturn();
}
static void recvSetAFtone(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].tone = (float)pubNumKey->set_value;
	apprecvSaveValue[apprecv_base_chan].tone_step = (float)pubNumKey->set_step;
	recvRefreshTone_only();

	if(style == 1)return;
	apprecvSaveValue[apprecv_base_chan].tone_flag = true;
	if(pubNumKey != NULL)
	{
		if(pubNumKey->select_style == 2)
		{
			recvMainMenu.button1->background_color_index = 4;
		}
	}
	recvRefreshTone_only();
//	printf_str("-)_0-)_)-\n");
	recvAFToneManualDgtKeyInit(1);

}
static void recvAFToneManualDgtKeyInit(uint8_t style)
{
	uint8_t base_id = 2;
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 1;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
	{
		case 0:
		{
			pubNumKey->set_max_value = RECVMAXREF + apprecvSaveValue[apprecv_base_chan].LevOffset;
			pubNumKey->set_min_value = RECVMINREF + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
		case 1:
		{
			pubNumKey->set_max_value = RECVMAXREF + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
			pubNumKey->set_min_value = RECVMINREF + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
		case 2:
		{
			pubNumKey->set_max_value = RECVMAXREF + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
			pubNumKey->set_min_value = RECVMINREF + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
		case 3://UNIT_ADD_DBUV_M1()
		{
			pubNumKey->set_max_value = RECVMAXREF + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset;
			pubNumKey->set_min_value = RECVMINREF + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
		case 4://UNIT_ADD_DBW_M2()
		{
			pubNumKey->set_max_value = RECVMAXREF + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;
			pubNumKey->set_min_value = RECVMINREF + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
	}
	pubNumKey->set_step =(double)apprecvSaveValue[apprecv_base_chan].tone_step;
	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].tone;
	pubNumKey->exit_refresh_button = recvExitNumKeyAFTone;
	pubNumKey->set_value_fun = recvSetAFtone;
	pubNumKey->topObjBck = apprecv_bsc->AFms_obj[base_id].obj_txt;
	pubNumKey->numObj = apprecv_bsc->AFms_obj[base_id].num_txt;
	pubNumKey->unitObj = apprecv_bsc->AFms_obj[base_id].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
#ifdef USE_TONE_UNIT
	pubNumKey->align_style =10;
#else
	pubNumKey->align_style =9;
#endif
	pubNumKey->enableDisStr = true;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = apprecv_bsc->AFms_obj[base_id].obj_bck;
	snprintf(pubNumKey->unit,20,"%s",apprecv_bsc->lev_unit);
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int recvAFTONE(void* param)
{
	RecvEcdNotDgtMenu_Exit_onlyClearNum();

	pubNumKey_enter_exit();
	recvAFToneManualDgtKeyInit(0);
	recvReturnButtonColor();
	recvAFToneBut();
	if(apprecvSaveValue[apprecv_base_chan].tone_flag == true)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	extern void recvAFTONEEcdEnterInit(void);
	recvAFTONEEcdEnterInit();
	return 0;
}
void recvAFToneManualDgtKeyInit_ecdSet(void)
{
	recvAFToneManualDgtKeyInit(1);
}

int recv_shift_funAFTONE(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].tone_flag == true)
	{
		apprecvSaveValue[apprecv_base_chan].tone_flag = false;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].tone_flag = true;
	}
//	apprecvSaveValue[apprecv_base_chan].tone_flag = true;
	recvRefreshTone_only();
	pubNumKey_enter_exit();
//	recvAFToneManualDgtKeyInit(0);
	recvAFToneBut();
	if(apprecvSaveValue[apprecv_base_chan].tone_flag == true)
	{
		recvAFTONE_select(param);
	}
	else
	{
		extern void recvLeaveReturnSetSelID(uint8_t setID);
		recvLeaveReturnSetSelID(32);
	}
	return 0;
}



/********************
 *
 *
 * recvAFButton的界面
 * CW TONE-->
 *
 *
 * **************************/
static void recvExitNumKeyAFcwTone(void)
{

	recvInitButton();
	recv_init_str->AFMenuMore = 1;
	recvAFMenuMore2();

}
static void recvSetAFcwtone(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].cwTone = (uint16_t)pubNumKey->set_value;
	apprecvSaveValue[apprecv_base_chan].cwTone_step = (uint16_t)pubNumKey->set_step;
//	if(style == 1)return;
	recvRefreshCWTone();
}
static void recvAFcwToneManualDgtKeyInit(uint8_t style)
{
	uint8_t base_id = 6;
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 2000;
	pubNumKey->set_min_value = 500;
	pubNumKey->set_step = (double)apprecvSaveValue[apprecv_base_chan].cwTone_step;
	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].cwTone;
	pubNumKey->exit_refresh_button = recvExitNumKeyAFcwTone;
	pubNumKey->set_value_fun = recvSetAFcwtone;
	pubNumKey->topObjBck = apprecv_bsc->AFms_obj[base_id].obj_txt;
	pubNumKey->numObj = apprecv_bsc->AFms_obj[base_id].num_txt;
	pubNumKey->unitObj = apprecv_bsc->AFms_obj[base_id].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style =11;
	pubNumKey->enableDisStr = true;
	pubNumKey->enableNumUnitBck =true;
	pubNumKey->numUnitBck_obj = apprecv_bsc->AFms_obj[base_id].obj_bck;
	snprintf(pubNumKey->unit,20,"Hz");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

int recvAFcwTONE(void* param)
{
	RecvEcdNotDgtMenu_Exit_onlyClearNum();
	pubNumKey_enter_exit();
	recvAFcwToneManualDgtKeyInit(0);
	recvReturnButtonColor();
	extern void recvAFCWToneEcdEnterInit(void);
	recvAFCWToneEcdEnterInit();
	return 0;
}
void recvAFcwToneManualDgtKeyInit_ecdSet(void)
{
	recvAFcwToneManualDgtKeyInit(1);
}

/********************
 *
 *
 * recvAFButton的界面
 *
 *
 * **************************/
static int recvAFMenuMore(void *param);
static void recvAFMenuMore2(void)
{
//	recvReturnButtonColor();
//	printf_str("recv_init_str->AFMenuMore = %d\n",recv_init_str->AFMenuMore);

	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],return_AFMenu);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_Tone[str_recv.en_lan][APP_RECEIVER_NAME],recvAFTONE);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_AFBW[str_recv.en_lan][APP_RECEIVER_NAME],recvAFAFBWMenu);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_cwTone[str_recv.en_lan][APP_RECEIVER_NAME],recvAFcwTONE);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_AGC[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenuAGC);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore23[str_recv.en_lan][APP_RECEIVER_NAME],recvAFMenuMore);
	recvaf_ColorButRefresh();
}
void setAFMenu2NumButReturn(void)
{
	recvAFMenuMore2();
}
void recvLeaveReturnAFMoreAFBW(void)
{
	recvAFAFBWMenu(NULL);
}
extern int recv_shift_mute(void * param);
static void recvAFMenuMore3(void)
{
//	recvModuMenuVAD
//	recvReturnButtonColor();
	recvaf_ColorButRefresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],return_AFMenu);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_VAD[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenuVAD);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_Mute[str_recv.en_lan][APP_RECEIVER_NAME],recv_shift_mute);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_AFHPF[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenuHPF);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore33[str_recv.en_lan][APP_RECEIVER_NAME],recvAFMenuMore);
}
void setAFMenu3NumButReturn(void)
{
	recvAFMenuMore3();
}
void recvLeaveReturnAFMore(void)
{
	recvAFMenuMore(NULL);
}
static int recvAFMenuMore(void *param)
{
	recv_init_str->AFMenuMore++;
	if(recv_init_str->AFMenuMore == 3)
	{
		recv_init_str->AFMenuMore = 0;
	}
	switch(recv_init_str->AFMenuMore)
	{
		case 0:recvAFMenu_fun(2);break;
		case 1:recvAFMenuMore2();break;
		case 2:recvAFMenuMore3();break;
		default:break;
	}
	RecvEcdNotDgtMenu_Exit();
	return 0;
}
extern int RecvVFOCHToSave_Exit(void * param);
static void exitWin(void)
{
	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		lv_obj_del(apprecv_bsc->newMsgWinObj);
		apprecv_bsc->newMsgWinObj = NULL;
		appRecv_win_mode_now_dis = 0;
	}
	RecvVFOCHToSave_Exit(NULL);
}
int return_AFMenu(void * param)
{
	shift_fun_exit_all();
//	Recv_record_Win_other_exit();
//	recv_shift_step_exit();
	exitWin();
	recvBackMainBtn(param);
	return_modeMenuStyle();
	extern void recvCenterEcdEnterInit(void);
	recvCenterEcdEnterInit();
	pubNumKey_enter_exit();
	extern void recvEcdSetInitChange(uint8_t ID,bool isOld);
	recvEcdSetInitChange(4,false);
	return 0;
}
static void recvMenu_but(void)
{
	recvaf_ColorButRefresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],return_AFMenu);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_VOL[str_recv.en_lan][APP_RECEIVER_NAME],appRecvAFVol);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_SQL[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuSql);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_Tone[str_recv.en_lan][APP_RECEIVER_NAME],recvAFTONE);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore13[str_recv.en_lan][APP_RECEIVER_NAME],recvAFMenuMore);

//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_AFBW[str_recv.en_lan][APP_RECEIVER_NAME],recvAFAFBWMenu);
//	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_VOL[str_recv.en_lan][APP_RECEIVER_NAME],appRecvAFVol);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_SQL[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuSql);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore12[str_recv.en_lan][APP_RECEIVER_NAME],recvAFMenuMore);
}
//style == 0 正常进入AF
//style == 1 路过AF
//style == 2 经过AF 回到AF页面
void recvAFMenu_fun(uint8_t style)
{
	shift_fun_exit_all();
	pubNumKey_enter_exit();
	recvReturnMenuMore();
	exitWin();
	recvMenu_but();
	recvaf_ColorButRefresh();

	if(appRecv_WinStyle < 4)
	{
		int style = appRecv_WinStyle;
		switch(appRecv_WinStyle)
		{
			case 0:appRecv_WinStyle = 4; break;
			case 1:appRecv_WinStyle = 5; break;
			case 2:appRecv_WinStyle = 6; break;
			case 3:appRecv_WinStyle = 7; break;
		}
		apprecv_change_dis_grap(appRecv_WinStyle);
		apprecv_bsc->old_style = style;
		recv_refresh_apeak_mask_display(appRecv_WinStyle);
	}
	else
	{
		mode_hid_dis_style1(appRecv_WinStyle);
	}

	strfunc_menuBar.changeHead((struct list_head *)&recvMainMenu.phead,MENU_LEV3);
	if(style == 0)
	{
		extern void recvAFBWEcdEnterInit(void);
		recvAFBWEcdEnterInit();
		extern int recvEcdAFBwSel(void * param);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFBwSel);
	}

}
int recvAFmenu(void * param)
{
	recvAFMenu_fun(0);
	return 0;
}

void appRecvAfRefresh_itf(void)
{
	recv_LevSql_refresh();
	recvRfreshAFBW();
	itf_RecvAFvol_set(AFVol);
	itf_recv_Tone_Refresh(apprecvSaveValue[apprecv_base_chan].tone,apprecvSaveValue[apprecv_base_chan].tone_flag);
	recvRefreshCWTone();
	itf_recv_afSoundSql(apprecvSaveValue[apprecv_base_chan].soundsql,apprecvSaveValue[apprecv_base_chan].soundsql_flag);
	itf_recvDTCT();
}

