#include <math.h>
#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"
#define USE_NEW_GAINSET
extern void recv_shift_att_init(void);
extern int recvLevMenu2_GainExit(void * param);
extern void appRecv_refresh_levUnit(void);
extern float recvRefToDBM(float *ref,uint8_t levUnit_mode);

extern void recvAttEcdEnterInit(void);
extern void recvAmpEcdEnterInit(void);

int recv_setGain_menu(void * param);
int recv_setGain_menu1(void * param);
static int recvSetGainAdvance(void * param);
static int recvSetGainALCATT(void * param);
static int recvSetGainALC(void *param);
static int recvSetGainALCRFGain(void * param);
static int recvSetGainALCIFGain(void * param);
static int recvSetGainREF(void *param);
static int recvSetGainREFATT(void * param);
static int recvSetGainREFRFGain(void * param);
static int recvSetGainREFIFGain(void * param);
static int recv_setGain_limit(void * param);
static uint8_t appRecvWinGainLimitStatus = 0;
static lv_style_t limitWinStyle;

/*itfRecvSetGetAMP
 *设置AMP
 *设置AMP 单位dB
 *设置AMP_Manual 是否为手动模式：true 是手动模式 false 是自动模式
 */
static void itfRecvSetGetAMP_temp(uint8_t *AMP,bool AMP_Manual)
{
//	printf_str("*AMP = %d,AMP_Manual = %d\n",*AMP,AMP_Manual);
	itfRecvSetGetAMP(AMP,AMP_Manual);
}

static void recvGainLimitWinDelete(void)
{
	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		lv_obj_del(apprecv_bsc->newMsgWinObj);
		apprecv_bsc->newMsgWinObj = NULL;
		appRecv_win_mode_now_dis = 0;
	}
}

static void recvGainLimitWinCreate(char * dis_str)
{
	recvGainLimitWinDelete();
	appRecv_win_mode_now_dis = 13;
	if(apprecv_bsc->newMsgWinObj == NULL)
	{
		lv_style_copy(&limitWinStyle, &lv_style_plain);
		limitWinStyle.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
		limitWinStyle.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
		limitWinStyle.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);


		apprecv_bsc->newMsgWinObj = lv_label_create(recv_init_str->app_recv_father_obj,NULL);
		lv_obj_set_style(apprecv_bsc->newMsgWinObj,&limitWinStyle);
//		lv_obj_set_pos(limit_msg_obj,100,400);
		lv_obj_set_style(apprecv_bsc->newMsgWinObj, &limitWinStyle);
		lv_label_set_body_draw(apprecv_bsc->newMsgWinObj,true);
	}
	lv_label_set_text(apprecv_bsc->newMsgWinObj,dis_str);
	lv_obj_align(apprecv_bsc->newMsgWinObj,recv_init_str->app_recv_father_obj,LV_ALIGN_IN_BOTTOM_MID,0,-50);
}

void recvGainFollowIconRefresh(uint8_t wfStyle)//recvGainFollowIconRefresh(appRecv_WinStyle);
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].gain_limit_onoff == 0)
		{
//			lv_label_set_text(apprecv_bsc->bsc_FollowGainIcon,"#FF0000 RLC#");
			lv_obj_set_hidden(apprecv_bsc->bsc_FollowGainIcon, true);
		}
		else
		{
			lv_obj_set_hidden(apprecv_bsc->bsc_FollowGainIcon, false);
//			lv_label_set_text(apprecv_bsc->bsc_FollowGainIcon,"#FF0000 RLC limit#");
			lv_label_set_text(apprecv_bsc->bsc_FollowGainIcon,"#FF0000 limit#");
		}
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		char buf[100];
		if(apprecvSaveValue[apprecv_base_chan].gain_limit_onoff == 0)
		{
//			snprintf(buf,100,"#FF0000 ALC %ddB#",apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain);
			lv_obj_set_hidden(apprecv_bsc->bsc_FollowGainIcon, true);
		}
		else
		{
//			snprintf(buf,100,"#FF0000 ALC %ddB limit#",apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain);
			snprintf(buf,100,"#FF0000 limit#");
			lv_obj_set_hidden(apprecv_bsc->bsc_FollowGainIcon, false);
		}
		lv_label_set_text(apprecv_bsc->bsc_FollowGainIcon,buf);
	}

	switch(wfStyle)
	{
		case 0://1:1
		case 4:
			lv_obj_set_pos(apprecv_bsc->bsc_FollowGainIcon, 5, 164);
			break;
		case 1:
		case 5:
			lv_obj_set_pos(apprecv_bsc->bsc_FollowGainIcon, 5, 73);
			break;
		case 2:
		case 6:
			lv_obj_set_pos(apprecv_bsc->bsc_FollowGainIcon, 5, 253);
			break;
		case  3:
		case  7:
			lv_obj_set_pos(apprecv_bsc->bsc_FollowGainIcon, 5, 323);
			break;
		default:break;
	}
}

static void apprecv_refresh_att(void)
{
	char buf_num[100];
	memset(buf_num,0,sizeof(char)*100);

	lv_obj_set_hidden(apprecv_bsc->st_obj[0].num_txt,false);
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byRef == false)
		{
			snprintf(buf_num,100,"#FFFF00 %.0f#",apprecvSaveValue[apprecv_base_chan].Att_byRef);
			lv_label_set_text(apprecv_bsc->st_obj[0].num_txt,buf_num);
			lv_label_set_text(apprecv_bsc->st_obj[0].obj_unit,"#FFFF00 dB#");
		}
		else
		{
			snprintf(buf_num,100,"%.0f",apprecvSaveValue[apprecv_base_chan].Att_byRef);
			lv_label_set_text(apprecv_bsc->st_obj[0].num_txt,buf_num);
			lv_label_set_text(apprecv_bsc->st_obj[0].obj_unit,"dB");
		}
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc == false)
		{
			snprintf(buf_num,100,"#FFFF00 %.0f#",apprecvSaveValue[apprecv_base_chan].Att_byAlc);
			lv_label_set_text(apprecv_bsc->st_obj[0].num_txt,buf_num);
			lv_label_set_text(apprecv_bsc->st_obj[0].obj_unit,"#FFFF00 dB#");
		}
		else
		{
			snprintf(buf_num,100,"%.0f",apprecvSaveValue[apprecv_base_chan].Att_byAlc);
			lv_label_set_text(apprecv_bsc->st_obj[0].num_txt,buf_num);
			lv_label_set_text(apprecv_bsc->st_obj[0].obj_unit,"dB");
		}
	}

	lv_obj_align(apprecv_bsc->st_obj[0].obj_unit,apprecv_bsc->st_obj[0].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(apprecv_bsc->st_obj[0].num_txt,apprecv_bsc->st_obj[0].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
}
void recv_att_refresh(float att,bool manual)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		apprecvSaveValue[apprecv_base_chan].Att_manual_byRef = manual;
		apprecvSaveValue[apprecv_base_chan].Att_byRef = att;
		itfRecvSetGetATT(&apprecvSaveValue[apprecv_base_chan].Att_byRef,apprecvSaveValue[apprecv_base_chan].Att_manual_byRef);
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc = manual;
		apprecvSaveValue[apprecv_base_chan].Att_byAlc = att;
		itfRecvSetGetATT(&apprecvSaveValue[apprecv_base_chan].Att_byAlc,apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc);
	}

	apprecv_refresh_att();
	recv_shift_att_init();
}
static void recvLevATTButColorRefresh(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byRef == true)
		{
			recvMainMenu.button2->background_color_index = 6;
		}
		else
		{
			recvMainMenu.button1->background_color_index = 5;
		}
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc == true)
		{
			recvMainMenu.button2->background_color_index = 6;
		}
		else
		{
			recvMainMenu.button1->background_color_index = 5;
		}
	}
}
static int recv_Att_Auto(void* param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		recv_att_refresh(apprecvSaveValue[apprecv_base_chan].Att_byRef,false);
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		recv_att_refresh(apprecvSaveValue[apprecv_base_chan].Att_byAlc,false);
	}
	recvGainRefATTAMPIFGainRefresh(4);
	recvLevATTButColorRefresh();
	recvAttEcdEnterInit();
	return 0;
}
static void recvLevAttManualButColorRefresh(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byRef == true)
		{
			if(apprecvSaveValue[apprecv_base_chan].Att_byRef == 0)
			{
				recvMainMenu.button1->background_color_index = 6;
			}
			else if(apprecvSaveValue[apprecv_base_chan].Att_byRef == 10)
			{
				recvMainMenu.button2->background_color_index = 6;
			}
			else if(apprecvSaveValue[apprecv_base_chan].Att_byRef == 20)
			{
				recvMainMenu.button3->background_color_index = 6;
			}
			else if(apprecvSaveValue[apprecv_base_chan].Att_byRef == 30)
			{
				recvMainMenu.button4->background_color_index = 6;
			}
		}
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc == true)
		{
			if(apprecvSaveValue[apprecv_base_chan].Att_byAlc == 0)
			{
				recvMainMenu.button1->background_color_index = 6;
			}
			else if(apprecvSaveValue[apprecv_base_chan].Att_byAlc == 10)
			{
				recvMainMenu.button2->background_color_index = 6;
			}
			else if(apprecvSaveValue[apprecv_base_chan].Att_byAlc == 20)
			{
				recvMainMenu.button3->background_color_index = 6;
			}
			else if(apprecvSaveValue[apprecv_base_chan].Att_byAlc == 30)
			{
				recvMainMenu.button4->background_color_index = 6;
			}
		}
	}
}
static int recvLevATT0(void * param)
{
	recv_att_refresh(0.0,true);
	recvLevAttManualButColorRefresh();
	recvAttEcdEnterInit();
	return 0;
}

static int recvLevATT10(void * param)
{
	recv_att_refresh(10,true);
	recvLevAttManualButColorRefresh();
	recvAttEcdEnterInit();
	return 0;
}

static int recvLevATT20(void * param)
{
	recv_att_refresh(20,true);
	recvLevAttManualButColorRefresh();
	recvAttEcdEnterInit();
	return 0;
}

static int recvLevATT30(void * param)
{
	recv_att_refresh(30,true);
	recvLevAttManualButColorRefresh();
	recvAttEcdEnterInit();
	return 0;
}

static int recv_Att_Manual(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)//alc
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCATT);
	else
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainREFATT);
//	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCATT);
	recvModifybutton(&recvMainMenuVFO.key1,"0",recvLevATT0);
	recvModifybutton(&recvMainMenuVFO.key2,"10",recvLevATT10);
	recvModifybutton(&recvMainMenuVFO.key3,"20",recvLevATT20);
	recvModifybutton(&recvMainMenuVFO.key4,"30",recvLevATT30);

	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		recv_att_refresh(apprecvSaveValue[apprecv_base_chan].Att_byRef,true);
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		recv_att_refresh(apprecvSaveValue[apprecv_base_chan].Att_byAlc,true);
	}
	recvLevAttManualButColorRefresh();
	recvAttEcdEnterInit();
	return 0;
}
void recv_shift_att_chg_port_but(void)
{
	if(recvMainMenuVFO.key1.shortdownfun == recvLevATT0)
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc == true)
		{
			recv_Att_Manual(NULL);
		}
		else
		{
			recvSetGainALCATT(NULL);
		}
	}
	if(recvMainMenuVFO.key1.shortdownfun == recv_Att_Auto)
	{
		if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
		{
			recvSetGainREFATT(NULL);
		}
		else
		{
			recvSetGainALCATT(NULL);
		}
	}
	if(recvMainMenuVFO.key1.shortdownfun == recvSetGainALCATT)
	{
		recv_setGain_menu1(NULL);
	}
}
static int recvSetGainALCATT(void * param)
{
	recvLevATTButColorRefresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_menu1);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_AutoATT[str_recv.en_lan][APP_RECEIVER_NAME],recv_Att_Auto);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_ManualATT[str_recv.en_lan][APP_RECEIVER_NAME],recv_Att_Manual);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	return 0;
}
static void recvLevAmpButColorRefresh(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == true)
		{
			recvMainMenu.button2->background_color_index = 6;
		}
		else
		{
			recvMainMenu.button1->background_color_index = 5;
		}
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == true)
		{
			recvMainMenu.button2->background_color_index = 6;
		}
		else
		{
			recvMainMenu.button1->background_color_index = 5;
		}
	}

}

static void apprecv_refresh_AMP(void)
{
	extern uint8_t recvEcdGetSelID(void);
	uint8_t ecdNum = recvEcdGetSelID();//amp is 3
//	printf_str("ecdNum =  %d\n",ecdNum);
	if(ecdNum != 3)
	{
		lv_obj_set_style(apprecv_bsc->st_obj[2].obj_txt,&apprecv_bsc->menu_bck_style_cannotseld);
	}
	else
	{
		lv_obj_set_style(apprecv_bsc->st_obj[2].obj_txt,&apprecv_bsc->menu_bck_style_ecdsel);
	}

	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == false)
		{
			switch(apprecvSaveValue[apprecv_base_chan].Amp_byRef)
			{
				case 0:	lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "#FFFF00 0dB#");break;
				case 20:lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "#FFFF00 20#");break;
				case 40:{
					lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "#FFFF00 40#");
					if(ecdNum != 3)
					{
						lv_obj_set_style(apprecv_bsc->st_obj[2].obj_txt,&apprecv_bsc->menu_bck_style_cannotseld_forAmp);
					}
					break;
				}
				default:lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "#FFFF00 0dB#");break;
			}
		}
		else
		{
			switch(apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual)
			{
				case 0:	lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "0dB");break;
				case 20:lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "20");break;
				case 40:{
					lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "40");
					if(ecdNum != 3)
					{
						lv_obj_set_style(apprecv_bsc->st_obj[2].obj_txt,&apprecv_bsc->menu_bck_style_cannotseld_forAmp);
					}
					break;
				}
				default:lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "0dB");break;
			}
		}
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == false)
		{
			switch(apprecvSaveValue[apprecv_base_chan].Amp_byAlc)
			{
				case 0:	lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "#FFFF00 0dB#");break;
				case 20:lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "#FFFF00 20#");break;
				case 40:{
					lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "#FFFF00 40#");
					if(ecdNum != 3)
					{
						lv_obj_set_style(apprecv_bsc->st_obj[2].obj_txt,&apprecv_bsc->menu_bck_style_cannotseld_forAmp);
					}
					break;
				}
				default:lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "#FFFF00 0dB#");break;
			}
		}
		else
		{
			switch(apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual)
			{
				case 0:	lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "0dB");break;
				case 20:lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "20");break;
				case 40:{
					lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "40");
					if(ecdNum != 3)
					{
						lv_obj_set_style(apprecv_bsc->st_obj[2].obj_txt,&apprecv_bsc->menu_bck_style_cannotseld_forAmp);
					}
					break;
				}
				default:lv_label_set_text(apprecv_bsc->st_obj[2].num_txt, "0dB");break;
			}
		}
	}

	lv_obj_align(apprecv_bsc->st_obj[2].num_txt,apprecv_bsc->st_obj[2].obj_bck,LV_ALIGN_CENTER,0,0);
}
//extern void recv_shift_amp_init(void);
void recvLevAmpRefresh(void)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == true)
		{
			itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual,apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef);
		}
		else
		{
			itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byRef,apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef);
		}
//		printf_str("apprecvSaveValue[apprecv_base_chan].Amp_byRef = %d\n",apprecvSaveValue[apprecv_base_chan].Amp_byRef);

//		printf_str("apprecvSaveValue[apprecv_base_chan].Amp_byRef = %d\n",apprecvSaveValue[apprecv_base_chan].Amp_byRef);
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == true)
		{
			itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual,apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc);
		}
		else
		{
			itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byAlc,apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc);
		}

	}
//	recv_shift_amp_init();
	apprecv_refresh_AMP();
}
static int recv_Amp_Auto(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef = false;
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc = false;
	}

	recvLevAmpButColorRefresh();
	recvLevAmpRefresh();
	recvGainRefATTAMPIFGainRefresh(4);
	recvAmpEcdEnterInit();
	return 0;
}

static void recvLevAmpManualButColorRefresh(void)
{
//	printf_str("apprecvSaveValue[apprecv_base_chan].use_ref_or_alc = %d\n",apprecvSaveValue[apprecv_base_chan].use_ref_or_alc);
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == true)
		{
//			printf_str("apprecvSaveValue[apprecv_base_chan].use_ref_or_alc = %d\n",apprecvSaveValue[apprecv_base_chan].use_ref_or_alc);
//			printf_str("apprecvSaveValue[apprecv_base_chan].Amp_byRef = %d\n",apprecvSaveValue[apprecv_base_chan].Amp_byRef);
			switch(apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual)
			{
				case 0:
				{
					recvMainMenu.button1->background_color_index = 6;
				}break;
				case 20:
				{
					recvMainMenu.button2->background_color_index = 6;
				}break;
				case 40:
				{
					recvMainMenu.button3->background_color_index = 6;
				}break;
			}
		}
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == true)
		{
			switch(apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual)
			{
				case 0:
				{
					recvMainMenu.button1->background_color_index = 6;
				}break;
				case 20:
				{
					recvMainMenu.button2->background_color_index = 6;
				}break;
				case 40:
				{
					recvMainMenu.button3->background_color_index = 6;
				}break;
			}
		}
	}

}
static int recvLevAmpManual0(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef = true;
		apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual = 0;
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc = true;
		apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual = 0;
	}

	recvLevAmpManualButColorRefresh();
	recvLevAmpRefresh();
	recvAmpEcdEnterInit();
	return 0;
}

static int recvLevAmpManual20(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef = true;
		apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual = 20;
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc = true;
		apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual = 20;
	}
	recvLevAmpManualButColorRefresh();
	recvLevAmpRefresh();
	recvAmpEcdEnterInit();
	return 0;
}

static int recvLevAmpManual40(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef = true;
		apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual = 40;
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc = true;
		apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual = 40;
	}
	recvLevAmpManualButColorRefresh();
	recvLevAmpRefresh();
	recvAmpEcdEnterInit();
	return 0;
}

static int recv_Amp_Manual(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)//alc
	{
		apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef = true;
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc = true;
	}
//	printf_str("apprecvSaveValue[apprecv_base_chan].Amp_byRef = %d\n",apprecvSaveValue[apprecv_base_chan].Amp_byRef);
	recvLevAmpRefresh();
	recvLevAmpManualButColorRefresh();
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)//alc
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCRFGain);
	else
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainREFRFGain);

//	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCRFGain);
	if(apprecvSaveValue[apprecv_base_chan].center > 6000.0)
	{
		recvModifybutton(&recvMainMenuVFO.key1,"--",NULL);
	}
	else
	{
		recvModifybutton(&recvMainMenuVFO.key1,"0dB",recvLevAmpManual0);
	}

	recvModifybutton(&recvMainMenuVFO.key2,"20dB",recvLevAmpManual20);
	recvModifybutton(&recvMainMenuVFO.key3,"40dB",recvLevAmpManual40);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);

	recvAmpEcdEnterInit();
	return 0;
}

static int recvSetGainALCRFGain(void * param)
{
	printf_str("recvSetGainALCRFGain\n");
	recvLevAmpButColorRefresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_menu1);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_AMP_auto[str_recv.en_lan][APP_RECEIVER_NAME],recv_Amp_Auto);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_AMP_manual[str_recv.en_lan][APP_RECEIVER_NAME],recv_Amp_Manual);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	return 0;
}

static void recvLevIFGainButColorRefresh(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef == true)
		{
			recvMainMenu.button2->background_color_index = 6;
		}
		else
		{
			recvMainMenu.button1->background_color_index = 5;
		}
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc == true)
		{
			recvMainMenu.button2->background_color_index = 6;
		}
		else
		{
			recvMainMenu.button1->background_color_index = 5;
		}
	}

}
static void apprecv_refresh_IFGain(void)
{
	char buf[40];
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef == true)
		{
			snprintf(buf,40,"IFGain:%ddB",apprecvSaveValue[apprecv_base_chan].IFGain_byRef);
		}
		else
		{
			snprintf(buf,40,"#FFFF00 IFGain:%ddB#",apprecvSaveValue[apprecv_base_chan].IFGain_byRef);
		}
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc == true)
		{
			snprintf(buf,40,"IFGain:%ddB",apprecvSaveValue[apprecv_base_chan].IFGain_byAlc);
		}
		else
		{
			snprintf(buf,40,"#FFFF00 IFGain:%ddB#",apprecvSaveValue[apprecv_base_chan].IFGain_byAlc);
		}
	}

	lv_label_set_text(apprecv_bsc->bsc_windowdis_lab[1],buf);
	lv_obj_set_pos(apprecv_bsc->bsc_windowdis_lab[1], 65, 0);
}
static void recvLevIFGainRefresh(void)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		itfRecvSetGetIFGAIN(&apprecvSaveValue[apprecv_base_chan].IFGain_byRef,apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef);
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		itfRecvSetGetIFGAIN(&apprecvSaveValue[apprecv_base_chan].IFGain_byAlc,apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc);
	}
	apprecv_refresh_IFGain();
}
static int recv_IFGain_Auto(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef = false;
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc = false;
	}
	recvLevIFGainButColorRefresh();
	recvLevIFGainRefresh();
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static void recvLevIFGainManualButColorRefresh(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef == true)
		{
			switch(apprecvSaveValue[apprecv_base_chan].IFGain_byRef)
			{
				case 0:
				{
					recvMainMenu.button1->background_color_index = 6;
				}break;
				case 10:
				{
					recvMainMenu.button2->background_color_index = 6;
				}break;
				case 20:
				{
					recvMainMenu.button3->background_color_index = 6;
				}break;
				case 30:
				{
					recvMainMenu.button4->background_color_index = 6;
				}break;
			}
		}
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc == true)
		{
			switch(apprecvSaveValue[apprecv_base_chan].IFGain_byAlc)
			{
				case 0:
				{
					recvMainMenu.button1->background_color_index = 6;
				}break;
				case 10:
				{
					recvMainMenu.button2->background_color_index = 6;
				}break;
				case 20:
				{
					recvMainMenu.button3->background_color_index = 6;
				}break;
				case 30:
				{
					recvMainMenu.button4->background_color_index = 6;
				}break;
			}
		}
	}

}
static int recvLevIFGainManual0(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef = true;
		apprecvSaveValue[apprecv_base_chan].IFGain_byRef = 0;
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc = true;
		apprecvSaveValue[apprecv_base_chan].IFGain_byAlc = 0;
	}

	recvLevIFGainManualButColorRefresh();
	recvLevIFGainRefresh();
	return 0;
}
static int recvLevIFGainManual10(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef = true;
		apprecvSaveValue[apprecv_base_chan].IFGain_byRef = 10;
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc = true;
		apprecvSaveValue[apprecv_base_chan].IFGain_byAlc = 10;
	}

	recvLevIFGainManualButColorRefresh();
	recvLevIFGainRefresh();
	return 0;
}
static int recvLevIFGainManual20(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef = true;
		apprecvSaveValue[apprecv_base_chan].IFGain_byRef = 20;
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc = true;
		apprecvSaveValue[apprecv_base_chan].IFGain_byAlc = 20;
	}

	recvLevIFGainManualButColorRefresh();
	recvLevIFGainRefresh();
	return 0;
}
static int recvLevIFGainManual30(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef = true;
		apprecvSaveValue[apprecv_base_chan].IFGain_byRef = 30;
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc = true;
		apprecvSaveValue[apprecv_base_chan].IFGain_byAlc = 30;
	}
	recvLevIFGainManualButColorRefresh();
	recvLevIFGainRefresh();
	return 0;
}
static int recv_IFGain_Manual(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef = true;
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc = true;
	}
	recvLevIFGainRefresh();
	recvLevIFGainManualButColorRefresh();
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)//alc
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCIFGain);
	else
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainREFIFGain);
	recvModifybutton(&recvMainMenuVFO.key1,"0dB",recvLevIFGainManual0);
	recvModifybutton(&recvMainMenuVFO.key2,"10dB",recvLevIFGainManual10);
	recvModifybutton(&recvMainMenuVFO.key3,"20dB",recvLevIFGainManual20);
	recvModifybutton(&recvMainMenuVFO.key4,"30dB",recvLevIFGainManual30);
	return 0;
}
static int recvSetGainALCIFGain(void * param)
{
	recvLevIFGainButColorRefresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_menu1);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_IFGain_auto[str_recv.en_lan][APP_RECEIVER_NAME],recv_IFGain_Auto);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_IFGain_manual[str_recv.en_lan][APP_RECEIVER_NAME],recv_IFGain_Manual);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	return 0;
}

static void recvGainHysteresisButColor(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain == 10)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain == 20)
	{
		recvMainMenu.button2->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain == 30)
	{
		recvMainMenu.button3->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain == 40)
	{
		recvMainMenu.button4->background_color_index = 4;
	}
}
static void recvSetGainHyteresisSetFun(void)
{
	itfRecvSetGetGAINHyteresis(&apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain);
	recvGainHysteresisButColor();
	recvGainFollowIconRefresh(appRecv_WinStyle);
}

static int recvSetGainHysteresis10(void * param)
{
	apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain = 10;
	recvSetGainHyteresisSetFun();
	return 0;
}

static int recvSetGainHysteresis20(void * param)
{
	apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain = 20;
	recvSetGainHyteresisSetFun();
	return 0;
}


static int recvSetGainHysteresis30(void * param)
{
	apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain = 30;
	recvSetGainHyteresisSetFun();
	return 0;
}


static int recvSetGainHysteresis40(void * param)
{
	apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain = 40;
	recvSetGainHyteresisSetFun();
	return 0;
}

//static int recvSetGainHysteresis50(void * param)
//{
//	apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain = 50;
//	recvSetGainHyteresisSetFun();
//	return 0;
//}

static int recvSetGainALCHysteresis(void * param)
{
	itfRecvSetGetGAINHyteresis(&apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain);
	recvGainHysteresisButColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainAdvance);
	recvModifybutton(&recvMainMenuVFO.key1,"10dB",recvSetGainHysteresis10);
	recvModifybutton(&recvMainMenuVFO.key2,"20dB",recvSetGainHysteresis20);
	recvModifybutton(&recvMainMenuVFO.key3,"30dB",recvSetGainHysteresis30);
	recvModifybutton(&recvMainMenuVFO.key4,"40dB",recvSetGainHysteresis40);
	return 0;
}
static void recvLevGainIsAutoButColor(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byRef == false)
		{
			recvMainMenu.button1->background_color_index = 5;
		}
		else
		{
			recvMainMenu.button1->background_color_index = 6;
//			recvMainMenu.button1->background_color_index_mask = 1;
		}

		if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == false)
		{
			recvMainMenu.button2->background_color_index = 5;
		}
		else
		{
			recvMainMenu.button2->background_color_index = 6;
//			recvMainMenu.button2->background_color_index_mask = 1;
		}

		if(apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef == false)
		{
			recvMainMenu.button3->background_color_index = 5;
		}
		else
		{
			recvMainMenu.button3->background_color_index = 6;
//			recvMainMenu.button3->background_color_index_mask = 1;
		}
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc == false)
		{
			recvMainMenu.button1->background_color_index = 5;
		}
		else
		{
			recvMainMenu.button1->background_color_index = 6;
//			recvMainMenu.button1->background_color_index_mask = 1;
		}

		if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == false)
		{
			recvMainMenu.button2->background_color_index = 5;

		}
		else
		{
			recvMainMenu.button2->background_color_index = 6;
//			recvMainMenu.button2->background_color_index_mask = 1;
		}

		if(apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc == false)
		{
			recvMainMenu.button3->background_color_index = 5;
		}
		else
		{
			recvMainMenu.button3->background_color_index = 6;
//			recvMainMenu.button3->background_color_index_mask = 1;
		}
	}
}

//static int recvSetGainALC_More(void *param)
//{
//	recv_init_str->LevAlcMore++;
//	if(recv_init_str->LevAlcMore == 2)
//	{
//		recv_init_str->LevAlcMore = 0;
//	}
//	switch(recv_init_str->LevAlcMore)
//	{
//		case 0:recvSetGainALC(param);break;
//		case 1:recvSetGainALC_MoreMenu2(param);break;
//		default:break;
//	}
//	return 0;
//}
//
//static int recvSetGainALC_MoreMenu2(void * param)
//{
//	recvReturnButtonColor();
//	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_menu);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_ALC_MaxAmp[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_ALC_MinATT[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_ALC_hysteresis[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCHysteresis);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_markerOther[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALC_More);
//	return 0;
//}


static int recvSetGainALC(void *param)
{
	apprecvSaveValue[apprecv_base_chan].use_ref_or_alc = 1;//alc
//	apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc = true;
	printf_str("ALC\n");
	recvGainFollowIconRefresh(appRecv_WinStyle);
	itfRecvSetFollow_REF_ALC(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc);
	recvGainRefATTAMPIFGainRefresh(4);
	recvLevGainIsAutoButColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_menu);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_ATT[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCATT);
//	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_AMP[str_recv.en_lan][APP_RECEIVER_NAME],recv_Amp_Manual);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_AMP[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCRFGain);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_IFGain[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCIFGain);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_markerOther[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALC_More);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_ALC_hysteresis[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCHysteresis);
	if(apprecvSaveValue[apprecv_base_chan].gain_limit_amp == 40)
	{
		apprecvSaveValue[apprecv_base_chan].gain_limit_amp = 20;
	}
	return 0;
}

static int recvSetGainREFATT(void * param)
{

	recvLevATTButColorRefresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainREF);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_AutoATT[str_recv.en_lan][APP_RECEIVER_NAME],recv_Att_Auto);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_ManualATT[str_recv.en_lan][APP_RECEIVER_NAME],recv_Att_Manual);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	return 0;
}

void recv_shift_amp_chg_port_but(void)
{

	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(recvMainMenuVFO.key2.shortdownfun == recvLevAmpManual20)
		{
			if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == true)
			{
				recv_Amp_Manual(NULL);
			}
			else
			{
				recvSetGainREFRFGain(NULL);
			}
		}
		if(recvMainMenuVFO.key1.shortdownfun == recv_Amp_Auto)
		{
			recvSetGainREFRFGain(NULL);
		}

		if(recvMainMenuVFO.key1.shortdownfun == recvSetGainREFATT)
		{
			recvSetGainREF(NULL);
		}
	}
	else
	{
		if(recvMainMenuVFO.key2.shortdownfun == recvLevAmpManual20)
		{
			if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == true)
			{
				recv_Amp_Manual(NULL);
			}
			else
			{
				recvSetGainALCRFGain(NULL);
			}
		}
		if(recvMainMenuVFO.key1.shortdownfun == recv_Amp_Auto)
		{
			recvSetGainALCRFGain(NULL);
		}

		if(recvMainMenuVFO.key1.shortdownfun == recvSetGainALCATT)
		{
			recvSetGainALC(NULL);
		}
	}
}

static int recvSetGainREFRFGain(void * param)
{
//	printf_str("recvSetGainREFRFGain\n");
	recvLevAmpButColorRefresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainREF);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_AMP_auto[str_recv.en_lan][APP_RECEIVER_NAME],recv_Amp_Auto);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_AMP_manual[str_recv.en_lan][APP_RECEIVER_NAME],recv_Amp_Manual);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	return 0;
}

static int recvSetGainREFIFGain(void * param)
{
	recvLevIFGainButColorRefresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainREF);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_IFGain_auto[str_recv.en_lan][APP_RECEIVER_NAME],recv_IFGain_Auto);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_IFGain_manual[str_recv.en_lan][APP_RECEIVER_NAME],recv_IFGain_Manual);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	return 0;
}

static int recvSetGainREF(void *param)
{
	printf_str("REF\n");
	apprecvSaveValue[apprecv_base_chan].use_ref_or_alc = 0;//ref
	recvGainFollowIconRefresh(appRecv_WinStyle);
	itfRecvSetFollow_REF_ALC(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc);
	recvGainRefATTAMPIFGainRefresh(4);
	recvLevGainIsAutoButColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_menu);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_ATT[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainREFATT);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_AMP[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainREFRFGain);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_IFGain[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainREFIFGain);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	return 0;
}

static void recvSetGainAttLimitButColor(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].gain_limit_att == 0)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].gain_limit_att == 10)
	{
		recvMainMenu.button2->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].gain_limit_att == 20)
	{
		recvMainMenu.button3->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].gain_limit_att == 30)
	{
		recvMainMenu.button4->background_color_index = 4;
	}
}
static int recvSetGainLimitAtt0(void * param)
{
	apprecvSaveValue[apprecv_base_chan].gain_limit_att = 0;
	itfRecvSetGetGAINLimitAtt(apprecvSaveValue[apprecv_base_chan].gain_limit_att);
	recvSetGainAttLimitButColor();
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static int recvSetGainLimitAtt10(void * param)
{
	apprecvSaveValue[apprecv_base_chan].gain_limit_att = 10;
	itfRecvSetGetGAINLimitAtt(apprecvSaveValue[apprecv_base_chan].gain_limit_att);
	recvSetGainAttLimitButColor();
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static int recvSetGainLimitAtt20(void * param)
{
	apprecvSaveValue[apprecv_base_chan].gain_limit_att = 20;
	itfRecvSetGetGAINLimitAtt(apprecvSaveValue[apprecv_base_chan].gain_limit_att);
	recvSetGainAttLimitButColor();
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static int recvSetGainLimitAtt30(void * param)
{
	apprecvSaveValue[apprecv_base_chan].gain_limit_att = 30;
	itfRecvSetGetGAINLimitAtt(apprecvSaveValue[apprecv_base_chan].gain_limit_att);
	recvSetGainAttLimitButColor();
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static int recvSetGainLimitAtt(void *param)
{
	recvGainLimitWinCreate(cp_recv_GainLimitAtt[str_recv.en_lan][APP_RECEIVER_NAME]);
	appRecvWinGainLimitStatus = 1;
	recvSetGainAttLimitButColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_limit);
	recvModifybutton(&recvMainMenuVFO.key1,"0",recvSetGainLimitAtt0);
	recvModifybutton(&recvMainMenuVFO.key2,"10",recvSetGainLimitAtt10);
	recvModifybutton(&recvMainMenuVFO.key3,"20",recvSetGainLimitAtt20);
	recvModifybutton(&recvMainMenuVFO.key4,"30",recvSetGainLimitAtt30);
	return 0;
}
static void recvSetGainAmpLimitButColor(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].gain_limit_amp == 0)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].gain_limit_amp == 20)
	{
		recvMainMenu.button2->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].gain_limit_amp == 40)
	{
		recvMainMenu.button3->background_color_index = 4;
	}
}
static int recvSetGainLimitAmp0(void * param)
{
	apprecvSaveValue[apprecv_base_chan].gain_limit_amp = 0;
	itfRecvSetGetGAINLimitAmp(apprecvSaveValue[apprecv_base_chan].gain_limit_amp);
	recvSetGainAmpLimitButColor();
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static int recvSetGainLimitAmp20(void * param)
{
	apprecvSaveValue[apprecv_base_chan].gain_limit_amp = 20;
	itfRecvSetGetGAINLimitAmp(apprecvSaveValue[apprecv_base_chan].gain_limit_amp);
	recvSetGainAmpLimitButColor();
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static int recvSetGainLimitAmp40(void * param)
{
	apprecvSaveValue[apprecv_base_chan].gain_limit_amp = 40;
	itfRecvSetGetGAINLimitAmp(apprecvSaveValue[apprecv_base_chan].gain_limit_amp);
	recvSetGainAmpLimitButColor();
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static int recvSetGainLimitAmp(void *param)
{
	recvGainLimitWinCreate(cp_recv_GainLimitAmp[str_recv.en_lan][APP_RECEIVER_NAME]);
	appRecvWinGainLimitStatus = 2;
	recvSetGainAmpLimitButColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_limit);
	recvModifybutton(&recvMainMenuVFO.key1,"0",recvSetGainLimitAmp0);
	recvModifybutton(&recvMainMenuVFO.key2,"20",recvSetGainLimitAmp20);
	recvModifybutton(&recvMainMenuVFO.key3,"40",recvSetGainLimitAmp40);
	recvModifybutton(&recvMainMenuVFO.key4,"--",NULL);
	return 0;
}
static int recvSetGainLimitAmp_byAlc(void *param)
{
	recvGainLimitWinCreate(cp_recv_GainLimitAmp[str_recv.en_lan][APP_RECEIVER_NAME]);
	appRecvWinGainLimitStatus = 2;
	recvSetGainAmpLimitButColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_limit);
	recvModifybutton(&recvMainMenuVFO.key1,"0",recvSetGainLimitAmp0);
	recvModifybutton(&recvMainMenuVFO.key2,"20",recvSetGainLimitAmp20);
	recvModifybutton(&recvMainMenuVFO.key3,"--",NULL);
	recvModifybutton(&recvMainMenuVFO.key4,"--",NULL);
	return 0;
}
static void recvSetGainIFGainLimitButColor(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain == 0)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain == 10)
	{
		recvMainMenu.button2->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain == 20)
	{
		recvMainMenu.button3->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain == 30)
	{
		recvMainMenu.button4->background_color_index = 4;
	}
}
static int recvSetGainLimitIFGain0(void * param)
{
	apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain = 0;
	itfRecvSetGetGAINLimitIFGain(apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain);
	recvSetGainIFGainLimitButColor();
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static int recvSetGainLimitIFGain10(void * param)
{
	apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain = 10;
	itfRecvSetGetGAINLimitIFGain(apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain);
	recvSetGainIFGainLimitButColor();
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static int recvSetGainLimitIFGain20(void * param)
{
	apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain = 20;
	itfRecvSetGetGAINLimitIFGain(apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain);
	recvSetGainIFGainLimitButColor();
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static int recvSetGainLimitIFGain30(void * param)
{
	apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain = 30;
	itfRecvSetGetGAINLimitIFGain(apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain);
	recvSetGainIFGainLimitButColor();
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static int recvSetGainLimitIFGain(void *param)
{
	recvGainLimitWinCreate(cp_recv_GainLimitIFGain[str_recv.en_lan][APP_RECEIVER_NAME]);
	appRecvWinGainLimitStatus = 3;
	recvSetGainIFGainLimitButColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_limit);
	recvModifybutton(&recvMainMenuVFO.key1,"0",recvSetGainLimitIFGain0);
	recvModifybutton(&recvMainMenuVFO.key2,"10",recvSetGainLimitIFGain10);
	recvModifybutton(&recvMainMenuVFO.key3,"20",recvSetGainLimitIFGain20);
	recvModifybutton(&recvMainMenuVFO.key4,"30",recvSetGainLimitIFGain30);
	return 0;
}
void recvReturnGainLimitWin(void)
{
	if(appRecvWinGainLimitStatus == 1)
	{
		recvGainLimitWinCreate(cp_recv_GainLimitAtt[str_recv.en_lan][APP_RECEIVER_NAME]);
	}
	else if(appRecvWinGainLimitStatus == 2)
	{
		recvGainLimitWinCreate(cp_recv_GainLimitAmp[str_recv.en_lan][APP_RECEIVER_NAME]);
	}
	else if(appRecvWinGainLimitStatus == 3)
	{
		recvGainLimitWinCreate(cp_recv_GainLimitIFGain[str_recv.en_lan][APP_RECEIVER_NAME]);
	}
}
static void recvSetGainLimitButColor(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].gain_limit_onoff == 1)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
}


static int recv_setGain_limit_onoff(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].gain_limit_onoff == 0)
	{
		apprecvSaveValue[apprecv_base_chan].gain_limit_onoff = 1;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].gain_limit_onoff = 0;
	}
	itfRecvSetGetGAINLimitOnOff(apprecvSaveValue[apprecv_base_chan].gain_limit_onoff);
	recvGainFollowIconRefresh(appRecv_WinStyle);
	recv_setGain_limit(param);
	recvGainRefATTAMPIFGainRefresh(4);
	return 0;
}
static int recv_setGain_limit(void * param)
{
	recvGainLimitWinDelete();
	recvSetGainLimitButColor();

	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainAdvance);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OnOff[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_limit_onoff);
	if(apprecvSaveValue[apprecv_base_chan].gain_limit_onoff == 1)
	{
		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_ATT[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainLimitAtt);
		if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
		{
			recvModifybutton(&recvMainMenuVFO.key3,cp_recv_AMP[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainLimitAmp);
		}
		else
		{
//			recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
			recvModifybutton(&recvMainMenuVFO.key3,cp_recv_AMP[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainLimitAmp_byAlc);
		}
		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_IFGain[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainLimitIFGain);
	}
	else
	{
		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	}
	return 0;
}
static void recvSetGainFollowButColor(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byRef == false &&
				apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == false&&
				apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef == false)
		{
			recvMainMenu.button2->background_color_index = 5;
		}
		else
		{
			recvMainMenu.button2->background_color_index = 6;
		}

	}
	else
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc == false &&
				apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == false&&
				apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc == false)
		{
			recvMainMenu.button1->background_color_index = 5;
		}
		else
		{
			recvMainMenu.button1->background_color_index = 6;
		}
	}

	if(apprecvSaveValue[apprecv_base_chan].gain_limit_onoff == 1)
	{
		recvMainMenu.button3->background_color_index = 4;
	}
}


//4299
int recv_setGain_menu(void * param)
{
	pubNumKey_enter_exit();
	recvInitButton();
	recvSetGainFollowButColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvLevMenu2_GainExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_ALC_follow[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALC);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_REF_follow[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainREF);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_REF_Limit[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_limit);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);

	extern void recvAmpEcdEnterInitBack(void);
	recvAmpEcdEnterInitBack();
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
	return 0;
}
static int recvSetGainAdvance(void * param)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].gain_limit_onoff == 1)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_menu1);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_REF_Limit[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_limit);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_ALC_hysteresis[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCHysteresis);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	return 0;
}
int recv_setGain_menu1(void * param)
{
	pubNumKey_enter_exit();
	recvInitButton();
	extern void recvAmpEcdEnterInitBack(void);
	recvAmpEcdEnterInitBack();
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
	apprecvSaveValue[apprecv_base_chan].use_ref_or_alc = 1;//alc
	printf_str("ALC\n");
	recvGainFollowIconRefresh(appRecv_WinStyle);
	itfRecvSetFollow_REF_ALC(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc);
	recvGainRefATTAMPIFGainRefresh(4);
	recvLevGainIsAutoButColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvLevMenu2_GainExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_ATT[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCATT);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_AMP[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCRFGain);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_IFGain[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainALCIFGain);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_advanced[str_recv.en_lan][APP_RECEIVER_NAME],recvSetGainAdvance);
	return 0;
}


static void apprecv_refresh_Ref(void)
{
	char buf_num[100];
	snprintf(buf_num,100,"%.1f",apprecvSaveValue[apprecv_base_chan].RefLev);
	lv_label_set_text(apprecv_bsc->st_obj[1].num_txt,buf_num);
	appRecv_refresh_levUnit();
	lv_label_set_text(apprecv_bsc->st_obj[1].obj_unit,apprecv_bsc->lev_unit);
	lv_obj_align(apprecv_bsc->st_obj[1].num_txt,apprecv_bsc->st_obj[1].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
}
static void recvGainInitItf(void)
{
	itfRecvSetGetGAINHyteresis(&apprecvSaveValue[apprecv_base_chan].Hyteresis_Gain);
	itfRecvSetGetGAINLimitOnOff(apprecvSaveValue[apprecv_base_chan].gain_limit_onoff);
	itfRecvSetGetGAINLimitAtt(apprecvSaveValue[apprecv_base_chan].gain_limit_att);
	itfRecvSetGetGAINLimitAmp(apprecvSaveValue[apprecv_base_chan].gain_limit_amp);
	itfRecvSetGetGAINLimitIFGain(apprecvSaveValue[apprecv_base_chan].gain_limit_ifgain);
}
void recvGainRefATTAMPIFGainRefresh(uint8_t is_onlyUI)
{
	if(is_onlyUI == 1)
	{
		apprecv_refresh_Ref();
		apprecv_refresh_att();
		apprecv_refresh_AMP();
		apprecv_refresh_IFGain();
	}
	else if(is_onlyUI == 2)
	{
		itfRecvSetFollow_REF_ALC(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc);
		float ref = recvRefToDBM(&apprecvSaveValue[apprecv_base_chan].RefLev,apprecvSaveValue[apprecv_base_chan].levUnit_mode);
		itfRecvSetGetRef(&ref);
		if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
		{
			itfRecvSetGetATT(&apprecvSaveValue[apprecv_base_chan].Att_byRef,apprecvSaveValue[apprecv_base_chan].Att_manual_byRef);
			if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == true)
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual,apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef);
			}
			else
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byRef,apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef);
			}

			itfRecvSetGetIFGAIN(&apprecvSaveValue[apprecv_base_chan].IFGain_byRef,apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef);
		}
		else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
		{
			itfRecvSetGetATT(&apprecvSaveValue[apprecv_base_chan].Att_byAlc,apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc);
			if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == true)
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual,apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc);
			}
			else
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byAlc,apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc);
			}
//			itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byAlc,apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc);
			itfRecvSetGetIFGAIN(&apprecvSaveValue[apprecv_base_chan].IFGain_byAlc,apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc);
		}
	}
	else if(is_onlyUI == 3)
	{
		recvGainInitItf();
	}
	else if(is_onlyUI == 4)//增益限制的时候，跟随ref 然后刷新该数据
	{
		if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
		{
			float ref = recvRefToDBM(&apprecvSaveValue[apprecv_base_chan].RefLev,apprecvSaveValue[apprecv_base_chan].levUnit_mode);
			itfRecvSetGetRef(&ref);
			apprecv_refresh_Ref();
			itfRecvSetGetATT(&apprecvSaveValue[apprecv_base_chan].Att_byRef,apprecvSaveValue[apprecv_base_chan].Att_manual_byRef);
			apprecv_refresh_att();
			if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == true)
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual,apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef);
			}
			else
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byRef,apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef);
			}

			apprecv_refresh_AMP();
			itfRecvSetGetIFGAIN(&apprecvSaveValue[apprecv_base_chan].IFGain_byRef,apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef);
			apprecv_refresh_IFGain();
		}
		else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
		{
			float ref = recvRefToDBM(&apprecvSaveValue[apprecv_base_chan].RefLev,apprecvSaveValue[apprecv_base_chan].levUnit_mode);
			itfRecvSetGetRef(&ref);
			apprecv_refresh_Ref();
			itfRecvSetGetATT(&apprecvSaveValue[apprecv_base_chan].Att_byAlc,apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc);
			apprecv_refresh_att();
			if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == true)
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual,apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc);
			}
			else
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byAlc,apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc);
			}

			apprecv_refresh_AMP();
			itfRecvSetGetIFGAIN(&apprecvSaveValue[apprecv_base_chan].IFGain_byAlc,apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc);
			apprecv_refresh_IFGain();
		}
	}
	else
	{
		itfRecvSetFollow_REF_ALC(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc);
		float ref = recvRefToDBM(&apprecvSaveValue[apprecv_base_chan].RefLev,apprecvSaveValue[apprecv_base_chan].levUnit_mode);
		itfRecvSetGetRef(&ref);
		apprecv_refresh_Ref();
		if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
		{
			itfRecvSetGetATT(&apprecvSaveValue[apprecv_base_chan].Att_byRef,apprecvSaveValue[apprecv_base_chan].Att_manual_byRef);
			if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == true)
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual,apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef);
			}
			else
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byRef,apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef);
			}
			itfRecvSetGetIFGAIN(&apprecvSaveValue[apprecv_base_chan].IFGain_byRef,apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef);
		}
		else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
		{
			itfRecvSetGetATT(&apprecvSaveValue[apprecv_base_chan].Att_byAlc,apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc);
			if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == true)
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual,apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc);
			}
			else
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byAlc,apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc);
			}
			itfRecvSetGetIFGAIN(&apprecvSaveValue[apprecv_base_chan].IFGain_byAlc,apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc);
		}
		apprecv_refresh_att();
		apprecv_refresh_AMP();
		apprecv_refresh_IFGain();
	}
}

static void recvGainRefresh(void)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc == false)
		{
			itfRecvSetGetATT(&apprecvSaveValue[apprecv_base_chan].Att_byAlc,apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc);
			apprecv_refresh_att();
		}

		if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == false)//频率大于6G不能设置amp为0 ，故切换center 需要刷新amp ,故不判断是否为手动。
		{
			itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byAlc,apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc);
			apprecv_refresh_AMP();
		}

		if(apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc == false)
		{
			itfRecvSetGetIFGAIN(&apprecvSaveValue[apprecv_base_chan].IFGain_byAlc,apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc);
			apprecv_refresh_IFGain();
		}
	}
	else
	{
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byRef == false)
		{
			itfRecvSetGetATT(&apprecvSaveValue[apprecv_base_chan].Att_byRef,apprecvSaveValue[apprecv_base_chan].Att_manual_byRef);
			apprecv_refresh_att();
		}

//		if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == false)
		{
			if(apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == true)
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual,apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef);
			}
			else
			{
				itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byRef,apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef);
			}
//			itfRecvSetGetAMP_temp(&apprecvSaveValue[apprecv_base_chan].Amp_byRef,apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef);
			apprecv_refresh_AMP();
		}
		if(apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef == false)
		{
			itfRecvSetGetIFGAIN(&apprecvSaveValue[apprecv_base_chan].IFGain_byRef,apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef);
			apprecv_refresh_IFGain();
		}
	}
}

void recvGainRefreshThread(void)
{
	static uint8_t wait_cnt = 0;
	if(wait_cnt >= 3)
	{
		wait_cnt = 0;
		recvGainRefresh();
	}
	else
	{
		wait_cnt++;
	}
}
