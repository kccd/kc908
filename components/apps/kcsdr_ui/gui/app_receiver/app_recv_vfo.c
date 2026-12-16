#include "../common/ui_text_fit.h"
#include"app_recv_vfo.h"
#include "app_recv_encode_down.h"

extern recv_init_str_t *recv_init_str;
extern apprecvSaveValue_t * recvChanPar_ptr[1000];
static uint8_t chan_enter_status = 0;//0 default  1 vfo ->save
										//2 vfo ->read
										//3 chan ->list 4chan->save as
										//5 vfo ->peak list
										//6 peakList ->Save As
bool VfoChangeEnable = false;
int  recvCHNum = 0;
int  recvPeakListNum = 0;
apprecv_ch_t * apprecv_ch = NULL;


apprecv_peaklist_t apprecv_peaklist[PEAKLIST_NUM];

extern void recv_main(void);
static int appRecv_CH_SaveMenu(void * param);
static int appRecv_CH_ReadMenu(void * param);
static void appRecvMainSave_but(uint8_t style);
static void appRecvMainRead_but(uint8_t style);
static int appRecvCHMenu_exit(void * param);
static int MrToCH(void * param);
static int appRecvVFOSave(void * param);
static int appRecvChanBut(void * param);
static void recv_find_chan_clear(void);
static int appRecvGetStrExit(void * param);
static int appRecv_save(void * param);
static void appRecvCHMenu_initObj(uint8_t style);
static void create_page_bkrd(uint8_t style);//创建背景
static int recv_find_chan(void * param);
static void recvFreqDesPeakList_refresh_oth(uint16_t it ,char * buf_index);
extern int recv_set_save_config(void (*write_fun)( FILE *fp_Write_tp),uint8_t style);
extern void apprecvSyncAutoMarkerFlag(void);
extern void recvShutDownSave(FILE *tp);
static int appRecvPeakListBut(void * param);
extern void appRecvSetFreqBandD(double freq_center);
//#define RECV_USE_RUNSTOP
bool recv_chg_ch_flag = false;


static bool recv_list_save_as_flag = false;
static bool recv_Peaklist_save_as_flag = false;
extern lv_obj_t * recv_peaklist_bck_obj;
static void recvVFO_StrPrintf(apprecvSaveValue_t* str0,apprecvSaveValue_t* str1)
{
	int i = 2;
	apprecvSaveValue_t * str[i];
	str[0] = str0;
	str[1] = str1;

	for(i = 0; i < 2;i++)
	{
		printf_str("str[%d].data_name = %s\n",i,str[i]->data_name);
	}
}
void recvVFOChangedNotSavedRefresh(void)
{
	if(apprecv_base_chan == 0 || apprecv_base_chan == 1 || apprecv_base_chan == 3)
	{
		apprecv_bsc->menu_style_ob.body.main_color = LV_COLOR_BLUE;
		apprecv_bsc->menu_style_ob.body.grad_color = LV_COLOR_BLUE;
		lv_obj_set_style(apprecv_bsc->chan_obj,&apprecv_bsc->menu_style_ob);
	}
//	else if(apprecv_base_chan == 3)
//	{
//
//	}
	else
	{
		int index = atoi(apprecvSaveValue[2].data_ID);
		if(index>= 0 && index <=999)
		{
			if(recvChanPar_ptr[index] == NULL)
			{
				apprecv_bsc->menu_style_ob.body.main_color = LV_COLOR_MAKE(0xFF,0x8C,0x00);
				apprecv_bsc->menu_style_ob.body.grad_color = LV_COLOR_MAKE(0xFF,0x8C,0x00);
				lv_obj_set_style(apprecv_bsc->chan_obj,&apprecv_bsc->menu_style_ob);
			}
			else
			{
//				printf_str("index = %dis not NULL\n",index);

				apprecvSaveValue_t recvChanStrTemp;
				recvChanStrTemp = *recvChanPar_ptr[index];
//				snprintf(recvChanStrTemp.data_name,20,"%s",apprecvSaveValue[2].data_name);
				memcpy(recvChanStrTemp.data_name, apprecvSaveValue[2].data_name, 20);
				recvChanStrTemp.Vol_num = apprecvSaveValue[2].Vol_num;
				recvChanStrTemp.mute_flag = apprecvSaveValue[2].mute_flag;

				recvChanStrTemp.mrk_x[0] = apprecvSaveValue[2].mrk_x[0];
				recvChanStrTemp.mrk_x[1] = apprecvSaveValue[2].mrk_x[1];
				recvChanStrTemp.mrk_x[2] = apprecvSaveValue[2].mrk_x[2];
				recvChanStrTemp.mrk_x[3] = apprecvSaveValue[2].mrk_x[3];

				if(apprecvSaveValue[2].use_ref_or_alc == 1)
				{
					if(apprecvSaveValue[2].Att_manual_byAlc == false)
					{
						recvChanStrTemp.Att_byAlc = apprecvSaveValue[2].Att_byAlc;
					}

					if(apprecvSaveValue[2].Amp_manual_byAlc == false)
					{
						recvChanStrTemp.Amp_byAlc = apprecvSaveValue[2].Amp_byAlc;
					}

					if(apprecvSaveValue[2].IFGain_manual_byAlc == false)
					{
						recvChanStrTemp.IFGain_byAlc = apprecvSaveValue[2].IFGain_byAlc;
					}
				}

				if(apprecvSaveValue[2].RBW_manual == false)
				{
					recvChanStrTemp.rbw = apprecvSaveValue[2].rbw;
				}


				if(memcmp(&apprecvSaveValue[2],&recvChanStrTemp,sizeof(apprecvSaveValue_t)) == 0)
				{
					apprecv_bsc->menu_style_ob.body.main_color = LV_COLOR_BLUE;
					apprecv_bsc->menu_style_ob.body.grad_color = LV_COLOR_BLUE;
					lv_obj_set_style(apprecv_bsc->chan_obj,&apprecv_bsc->menu_style_ob);
				}
				else
				{
//					recvVFO_StrPrintf(&apprecvSaveValue[2],&recvChanStrTemp);
//					printf_str("id= %d ch = %d\n",atoi(apprecvSaveValue[2].data_ID),recvCHNum);
					apprecv_bsc->menu_style_ob.body.main_color = LV_COLOR_MAKE(0xFF,0x8C,0x00);
					apprecv_bsc->menu_style_ob.body.grad_color = LV_COLOR_MAKE(0xFF,0x8C,0x00);
					lv_obj_set_style(apprecv_bsc->chan_obj,&apprecv_bsc->menu_style_ob);
				}

			}
		}
	}
}

#include "../common/statusBar.h"
static warnStr warn_CHAN =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 40,
	.str_dis.str_disBase.u16_offCount = 10,
};

static void cfg_out_point(char * txt,int time,int beep_type)
{
	strfunc_statusBar.warn_on(&warn_CHAN, txt);
	itf_beep_sound(beep_type);
}

static int appRecvVfoExit(void * param)
{
	recvInitButton();
	return 0;
}
static int appRecvVfoA(void * param)
{
	if(apprecv_base_chan == 0)
	{
		return 0;
	}
	else
	{
		recvNewOBJ = false;
		VfoChangeEnable = true;
		recv_chg_ch_flag = true;
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;
		apprecv_base_chan = 0;
		recvVFOApply = true;
		recv_main();
		appRecvVFOSave(param);
		VfoChangeEnable = false;
		chan_enter_status = 0;
	}
	return 0;
}

static int appRecvVfoB(void * param)
{
	if(apprecv_base_chan == 1)
	{
		return 0;
	}
	else
	{
		recvNewOBJ = false;
		VfoChangeEnable = true;

		recv_chg_ch_flag = true;
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;
		apprecv_base_chan = 1;
		recvVFOApply = true;
		recv_main();
		appRecvVFOSave(param);
		VfoChangeEnable = false;
		chan_enter_status = 0;
	}
	return 0;
}

void recv_VFORefresh(void)
{
	recvNewOBJ = false;
	VfoChangeEnable = true;
	recv_chg_ch_flag = true;
	delresappfun.delappfun(NULL);
	delresappfun.delappfun = NULL;
	recvVFOApply = true;
	recv_main();
	VfoChangeEnable = false;
	chan_enter_status = 0;
}
static void recvDesPeakListDescrp_init(void)
{
	apprecv_ch->ch_Descrp_obj = lv_label_create(apprecv_ch->ch_father_obj, NULL);
	lv_obj_set_style(apprecv_ch->ch_Descrp_obj, &apprecv_ch->ch_pageTop_style);
	lv_label_set_long_mode(apprecv_ch->ch_Descrp_obj, LV_LABEL_LONG_BREAK);
    lv_obj_set_width(apprecv_ch->ch_Descrp_obj, 294);
    lv_label_set_text(apprecv_ch->ch_Descrp_obj,cp_recv_peakList_descrp_str[str_recv.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_pos(apprecv_ch->ch_Descrp_obj,485,80);
}
static int appRecvReadPeakList(void * param)
{
	recvReturnButtonColor();
	appRecvCHMenu_initObj(1);
	create_page_bkrd(1);
	appRecvMainRead_but(2);
	recv_find_chan(param);
	char buf_index[20];
	recvFreqDesPeakList_refresh_oth(recvPeakListNum,buf_index);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
	recvDesPeakListDescrp_init();
	chan_enter_status = 5;
	return 0;
}
static int appRecvVFOSave(void * param);
//static int appRecvVFOReadMenu(void * param)
//{
//	recvMainMenu.button1->background_color_index = 0;
//	recvMainMenu.button2->background_color_index = 0;
//	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvVFOSave);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_ChList[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_CH_ReadMenu);
//	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_PeakList[str_recv.en_lan][APP_RECEIVER_NAME],appRecvReadPeakList);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	return 0;
//}
static void AppRecvVFOButMenu(void)
{
	recvReturnButtonColor();
	switch(apprecv_base_chan)
	{
		case 0:
			recvMainMenu.button1->background_color_index = 4;
			break;
		case 1:
			recvMainMenu.button2->background_color_index = 4;
			break;
		default:break;
	}
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvVfoExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_vfoa[str_recv.en_lan][APP_RECEIVER_NAME],appRecvVfoA);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_vfob[str_recv.en_lan][APP_RECEIVER_NAME],appRecvVfoB);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_save[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_CH_SaveMenu);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_read[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_CH_ReadMenu);
}
void recvLeaveReturnVFOSave(void)
{
	appRecv_CH_SaveMenu(NULL);
}
void recvLeaveReturnVFOReadList(void)
{
//	appRecvVFOReadMenu(NULL);
	appRecv_CH_ReadMenu(NULL);
}
void recvLeaveReturnVFOReadPeakList(void)
{
//	appRecvVFOReadMenu(NULL);
	appRecvReadPeakList(NULL);
}
int appRecvChannelSave(void * param)
{

	if(apprecv_base_chan == 2 || apprecv_base_chan == 3)
	{
		appRecvVfoA(param);
	}
	AppRecvVFOButMenu();
	return 0;
}
static int appRecvVFOSave(void * param)
{
	AppRecvVFOButMenu();
	return 0;
}
extern lv_font_t kcfont30_genp;
static void appRecvCH_style(void)
{
	lv_style_copy(&apprecv_ch->top_style, &lv_style_btn_rel);
	apprecv_ch->top_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	apprecv_ch->top_style.body.grad_color = LV_COLOR_MAKE(0x10, 0x4E, 0x8B);
//	apprecv_ch->top_style.body.main_color = LV_COLOR_MAKE(0x6C, 0xA6, 0xCD);
	apprecv_ch->top_style.body.main_color = LV_COLOR_MAKE(0x10, 0x4E, 0x8B);
	apprecv_ch->top_style.body.radius = 0;
	apprecv_ch->top_style.body.border.color = LV_COLOR_MAKE(0x7F, 0x7F, 0x7F);

	//创建风格,文本背景,深青色
	lv_style_copy(&apprecv_ch->listbck_style, &lv_style_pretty);
//	apprecv_ch->listbck_style.body.border.width = 0;
//	apprecv_ch->listbck_style.body.padding.hor = 0;
//	apprecv_ch->listbck_style.body.padding.ver = 0;
//	apprecv_ch->listbck_style.body.main_color = LV_COLOR_MAKE(0xDE, 0xDE, 0xDE);
	apprecv_ch->listbck_style.body.grad_color = LV_COLOR_WHITE;
//	apprecv_ch->listbck_style.body.main_color = LV_COLOR_MAKE(0xDE, 0xDE, 0xDE);
//	apprecv_ch->listbck_style.body.grad_color = LV_COLOR_MAKE(0xDE, 0xDE, 0xDE);
	apprecv_ch->listbck_style.body.radius = 0;

#ifdef USE_OLD_DESCRP

#endif
	lv_style_copy(&apprecv_ch->ch_pageTop_style, &lv_style_pretty);
	apprecv_ch->ch_pageTop_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	apprecv_ch->ch_pageTop_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	apprecv_ch->ch_pageTop_style.text.letter_space = 2;
	apprecv_ch->ch_pageTop_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
//	apprecv_ch->ch_pageTop_style.line.width = 1;
//	apprecv_ch->ch_pageTop_style.body.empty = false;
	apprecv_ch->ch_pageTop_style.body.border.width = 0;
	apprecv_ch->ch_pageTop_style.body.padding.hor = 0;
	apprecv_ch->ch_pageTop_style.body.padding.ver = 0;
	apprecv_ch->ch_pageTop_style.body.radius = 0;


	//创建风格,文本背景,淡青色
	lv_style_copy(&apprecv_ch->txtbkrd_style, &lv_style_plain);
	apprecv_ch->txtbkrd_style.body.grad_color = LV_COLOR_TEAL;
	apprecv_ch->txtbkrd_style.body.main_color = LV_COLOR_TEAL;
	apprecv_ch->txtbkrd_style.text.color = LV_COLOR_MAKE(0xFF, 0x00, 0x00);
	apprecv_ch->txtbkrd_style.text.font = &kcfont30_genp;

	//创建风格,文本背景,淡青色
	lv_style_copy(&apprecv_ch->Find_style, &lv_style_plain);
	apprecv_ch->Find_style.body.grad_color = LV_COLOR_TEAL;
	apprecv_ch->Find_style.body.main_color = LV_COLOR_TEAL;
	apprecv_ch->Find_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	apprecv_ch->Find_style.text.font = &kcfont30_genp;


	//创建风格,背景,灰色
	lv_style_copy(&apprecv_ch->bck_style, &lv_style_plain);
	apprecv_ch->bck_style.body.grad_color = LV_COLOR_MAKE(0xC8, 0xC8, 0xC8);
	apprecv_ch->bck_style.body.main_color = LV_COLOR_MAKE(0xC8, 0xC8, 0xC8);
	apprecv_ch->bck_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);

	lv_style_copy(&apprecv_ch->pageBG_style, &lv_style_btn_pr);//设置页面未显示区域的风格
	apprecv_ch->pageBG_style.text.color = LV_COLOR_WHITE;
	apprecv_ch->pageBG_style.body.main_color = LV_COLOR_MAKE(0x10, 0x4E, 0x8B);
	apprecv_ch->pageBG_style.body.grad_color = LV_COLOR_MAKE(0x10, 0x4E, 0x8B);
//	apprecv_ch->pageBG_style.body.main_color = LV_COLOR_WHITE;
//		apprecv_ch->pageBG_style.body.grad_color = LV_COLOR_WHITE;
	apprecv_ch->pageBG_style.text.letter_space = 2;
	apprecv_ch->pageBG_style.text.line_space = 1;
	apprecv_ch->pageBG_style.line.width = 1;
	apprecv_ch->pageBG_style.body.empty = false;
//	apprecv_ch->pageBG_style.body.border.opa = LV_OPA_100;
	apprecv_ch->pageBG_style.body.border.width = 0;
	apprecv_ch->pageBG_style.body.padding.hor = 0;
	apprecv_ch->pageBG_style.body.padding.ver = 0;
	apprecv_ch->pageBG_style.body.radius = 0;
	apprecv_ch->pageBG_style.body.border.part = LV_BORDER_BOTTOM;

	lv_style_copy(&apprecv_ch->pageSCRL_style, &lv_style_btn_pr);//设置页面显示区域的风格
	apprecv_ch->pageSCRL_style.text.color = LV_COLOR_WHITE;
	apprecv_ch->pageSCRL_style.body.main_color = LV_COLOR_MAKE(0x10, 0x4E, 0x8B);
	apprecv_ch->pageSCRL_style.body.grad_color = LV_COLOR_MAKE(0x10, 0x4E, 0x8B);
//	apprecv_ch->pageSCRL_style.body.main_color = LV_COLOR_WHITE;
//	apprecv_ch->pageSCRL_style.body.grad_color = LV_COLOR_WHITE;
	apprecv_ch->pageSCRL_style.text.letter_space = 2;
	apprecv_ch->pageSCRL_style.text.line_space = 1;
	apprecv_ch->pageSCRL_style.line.width = 1;
	apprecv_ch->pageSCRL_style.body.empty = false;
//	apprecv_ch->pageSCRL_style.body.border.opa = LV_OPA_100;
	apprecv_ch->pageSCRL_style.body.border.width = 0;
	apprecv_ch->pageSCRL_style.body.padding.hor = 0;
	apprecv_ch->pageSCRL_style.body.padding.ver = 0;
	apprecv_ch->pageSCRL_style.body.radius = 0;
	apprecv_ch->pageSCRL_style.body.border.part = LV_BORDER_BOTTOM;

	//创建风格,文本背景,淡青色
	lv_style_copy(&apprecv_ch->selnow_style, &lv_style_plain);
	apprecv_ch->selnow_style.text.color = LV_COLOR_BLACK;
	apprecv_ch->selnow_style.body.grad_color = LV_COLOR_MAKE(0x48, 0xD1, 0xCC);
	apprecv_ch->selnow_style.body.main_color = LV_COLOR_MAKE(0x48, 0xD1, 0xCC);
	//创建风格,背景,灰色
	lv_style_copy(&apprecv_ch->selnot_style, &lv_style_plain);
	apprecv_ch->selnot_style.text.color = LV_COLOR_BLACK;
	apprecv_ch->selnot_style.body.grad_color = LV_COLOR_MAKE(0xF8, 0xF8, 0xF8);
	apprecv_ch->selnot_style.body.main_color = LV_COLOR_MAKE(0xF8, 0xF8, 0xF8);


#ifndef USE_OLD_DESCRP
	/*表格的风格*/
	lv_style_copy(&apprecv_ch->ch_disBckTop_style,&lv_style_plain);
	apprecv_ch->ch_disBckTop_style.body.shadow.width = 0;
	apprecv_ch->ch_disBckTop_style.line.color = LV_COLOR_MAKE(0x36, 0x36, 0x36);//浅灰色
	apprecv_ch->ch_disBckTop_style.body.main_color = LV_COLOR_BLACK;
	apprecv_ch->ch_disBckTop_style.body.grad_color = LV_COLOR_BLACK;
	apprecv_ch->ch_disBckTop_style.body.border.color = LV_COLOR_SILVER;//银色
	apprecv_ch->ch_disBckTop_style.body.border.width = 1;
	apprecv_ch->ch_disBckTop_style.body.shadow.color = LV_COLOR_BLACK;
	apprecv_ch->ch_disBckTop_style.text.color = LV_COLOR_CYAN;
	apprecv_ch->ch_disBckTop_style.text.font = LV_FONT_DEFAULT;
	apprecv_ch->ch_disBckTop_style.text.line_space = 2 * LV_DOWNSCALE;
	apprecv_ch->ch_disBckTop_style.text.letter_space = 1 * LV_DOWNSCALE;
	apprecv_ch->ch_disBckTop_style.line.width = 1 ;
	apprecv_ch->ch_disBckTop_style.body.radius = 0;

	//ch_disCT_Num_style
	lv_style_copy(&apprecv_ch->ch_disCT_Num_style,&apprecv_ch->ch_disBckTop_style);
	apprecv_ch->ch_disCT_Num_style.text.color = LV_COLOR_WHITE;
#endif
}

static void recvFreqDesPeakList_refresh_oth(uint16_t it ,char * buf_index)
{
	int i = 0;
	int base = PEAKLIST_NUM - 6;
	for(i = 0; i < 11;i++)
	{
		if((it >= 5) && (it < base))
		{
			snprintf(buf_index,20,"P%d",it - 5 + i);
			lv_label_set_text(apprecv_ch->ch_index_obj[i],buf_index);

			lv_obj_set_style(apprecv_ch->ch_bck_obj[i] , &apprecv_ch->selnot_style);
			lv_obj_set_style(apprecv_ch->ch_bck_obj[5] , &apprecv_ch->selnow_style);

			lv_obj_set_hidden(apprecv_ch->ch_freq_obj[i],false);
			lv_obj_set_hidden(apprecv_ch->ch_port_obj[i],false);
			lv_obj_set_hidden(apprecv_ch->ch_lev_obj[i],false);

			if(apprecv_peaklist[it - 5 + i].lev == -300.0)
			{
				snprintf(buf_index,20,"--.--");
				lv_label_set_text(apprecv_ch->ch_freq_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_freq_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-230,0);

				snprintf(buf_index,20,"--");
				lv_label_set_text(apprecv_ch->ch_port_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_port_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-175,0);

				snprintf(buf_index,20,"--.--");
				lv_label_set_text(apprecv_ch->ch_lev_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_lev_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-40,0);
			}
			else
			{
				snprintf(buf_index,20,"%.6f",apprecv_peaklist[it - 5 + i].center);
				lv_label_set_text(apprecv_ch->ch_freq_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_freq_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-230,0);

				snprintf(buf_index,20,"P%d",apprecv_peaklist[it - 5 + i].port);
				lv_label_set_text(apprecv_ch->ch_port_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_port_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-175,0);

				snprintf(buf_index,20,"%.2f",apprecv_peaklist[it - 5 + i].lev);
				lv_label_set_text(apprecv_ch->ch_lev_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_lev_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-40,0);
			}

		}
		else if(it < 5)
		{
			snprintf(buf_index,20,"P%d",i);
			lv_label_set_text(apprecv_ch->ch_index_obj[i],buf_index);

			lv_obj_set_style(apprecv_ch->ch_bck_obj[i] , &apprecv_ch->selnot_style);
			lv_obj_set_style(apprecv_ch->ch_bck_obj[it] , &apprecv_ch->selnow_style);

			lv_obj_set_hidden(apprecv_ch->ch_freq_obj[i],false);
			lv_obj_set_hidden(apprecv_ch->ch_port_obj[i],false);
			lv_obj_set_hidden(apprecv_ch->ch_lev_obj[i],false);

			if(apprecv_peaklist[i].lev == -300.0)
			{
				snprintf(buf_index,20,"--.--");
				lv_label_set_text(apprecv_ch->ch_freq_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_freq_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-230,0);

				snprintf(buf_index,20,"--");
				lv_label_set_text(apprecv_ch->ch_port_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_port_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-175,0);

				snprintf(buf_index,20,"--.--");
				lv_label_set_text(apprecv_ch->ch_lev_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_lev_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-40,0);
			}
			else
			{
				snprintf(buf_index,20,"%.6f",apprecv_peaklist[i].center);
				lv_label_set_text(apprecv_ch->ch_freq_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_freq_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-230,0);

				snprintf(buf_index,20,"P%d",apprecv_peaklist[i].port);
				lv_label_set_text(apprecv_ch->ch_port_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_port_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-175,0);

				snprintf(buf_index,20,"%.2f",apprecv_peaklist[i].lev);
				lv_label_set_text(apprecv_ch->ch_lev_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_lev_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-40,0);
			}
		}
		else if(it >= base)
		{
			snprintf(buf_index,20,"P%d",base - 5 + i);
			lv_label_set_text(apprecv_ch->ch_index_obj[i],buf_index);

			lv_obj_set_style(apprecv_ch->ch_bck_obj[i] , &apprecv_ch->selnot_style);
			lv_obj_set_style(apprecv_ch->ch_bck_obj[it - base + 5] , &apprecv_ch->selnow_style);

			lv_obj_set_hidden(apprecv_ch->ch_freq_obj[i],false);
			lv_obj_set_hidden(apprecv_ch->ch_port_obj[i],false);
			lv_obj_set_hidden(apprecv_ch->ch_lev_obj[i],false);

			if(apprecv_peaklist[base - 5 + i].lev == -300.0)
			{
				snprintf(buf_index,20,"--.--");
				lv_label_set_text(apprecv_ch->ch_freq_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_freq_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-230,0);

				snprintf(buf_index,20,"--.--");
				lv_label_set_text(apprecv_ch->ch_port_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_port_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-175,0);

				snprintf(buf_index,20,"--.--");
				lv_label_set_text(apprecv_ch->ch_lev_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_lev_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-40,0);
			}
			else
			{
				snprintf(buf_index,20,"%.6f",apprecv_peaklist[base - 5 + i].center);
				lv_label_set_text(apprecv_ch->ch_freq_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_freq_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-230,0);

				snprintf(buf_index,20,"P%d",apprecv_peaklist[base - 5 + i].port);
				lv_label_set_text(apprecv_ch->ch_port_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_port_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-175,0);

				snprintf(buf_index,20,"%.2f",apprecv_peaklist[base - 5 + i].lev);
				lv_label_set_text(apprecv_ch->ch_lev_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_lev_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-40,0);
			}
		}
	}
}
static void recvfreqdes_refresh_oth(uint16_t it ,char * buf_index)
{
	int i = 0;
	int base = 994;
	for(i = 0; i < 11;i++)
	{
		if((it >= 5) && (it < base))
		{
			snprintf(buf_index,20,"CH%d",it - 5 + i);
			lv_label_set_text(apprecv_ch->ch_index_obj[i],buf_index);

			lv_obj_set_style(apprecv_ch->ch_bck_obj[i] , &apprecv_ch->selnot_style);
			lv_obj_set_style(apprecv_ch->ch_bck_obj[5] , &apprecv_ch->selnow_style);


			if(recvChanPar_ptr[it - 5 + i] != NULL)
			{
				lv_obj_set_hidden(apprecv_ch->ch_freq_obj[i],false);
				lv_obj_set_hidden(apprecv_ch->ch_descrp_obj[i],false);

				snprintf(buf_index,20,"%.6f",recvChanPar_ptr[it - 5 + i]->center);
				lv_label_set_text(apprecv_ch->ch_freq_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_freq_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-170,0);

				snprintf(buf_index,20,"%s",recvChanPar_ptr[it - 5 + i]->data_name);
				lv_label_set_text(apprecv_ch->ch_descrp_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_descrp_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-10,0);
			}
			else
			{
				lv_obj_set_hidden(apprecv_ch->ch_freq_obj[i],true);
				lv_obj_set_hidden(apprecv_ch->ch_descrp_obj[i],true);
			}
		}
		else if(it < 5)
		{
			snprintf(buf_index,20,"CH%d",i);
			lv_label_set_text(apprecv_ch->ch_index_obj[i],buf_index);

			lv_obj_set_style(apprecv_ch->ch_bck_obj[i] , &apprecv_ch->selnot_style);
			lv_obj_set_style(apprecv_ch->ch_bck_obj[it] , &apprecv_ch->selnow_style);

			if(recvChanPar_ptr[i] != NULL)
			{
				lv_obj_set_hidden(apprecv_ch->ch_freq_obj[i],false);
				lv_obj_set_hidden(apprecv_ch->ch_descrp_obj[i],false);

				snprintf(buf_index,20,"%.6f",recvChanPar_ptr[i]->center);
				lv_label_set_text(apprecv_ch->ch_freq_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_freq_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-170,0);

				snprintf(buf_index,20,"%s",recvChanPar_ptr[i]->data_name);
				lv_label_set_text(apprecv_ch->ch_descrp_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_descrp_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-10,0);
			}
			else
			{
				lv_obj_set_hidden(apprecv_ch->ch_freq_obj[i],true);
				lv_obj_set_hidden(apprecv_ch->ch_descrp_obj[i],true);
			}
		}
		else if(it >= base)
		{
			snprintf(buf_index,20,"CH%d",base - 5 + i);
			lv_label_set_text(apprecv_ch->ch_index_obj[i],buf_index);

			lv_obj_set_style(apprecv_ch->ch_bck_obj[i] , &apprecv_ch->selnot_style);
			lv_obj_set_style(apprecv_ch->ch_bck_obj[it - base + 5] , &apprecv_ch->selnow_style);

			if(recvChanPar_ptr[base - 5 + i] != NULL)
			{
				lv_obj_set_hidden(apprecv_ch->ch_freq_obj[i],false);
				lv_obj_set_hidden(apprecv_ch->ch_descrp_obj[i],false);

				snprintf(buf_index,20,"%.6f",recvChanPar_ptr[base - 5 + i]->center);
				lv_label_set_text(apprecv_ch->ch_freq_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_freq_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-170,0);

				snprintf(buf_index,20,"%s",recvChanPar_ptr[base - 5 + i]->data_name);
				lv_label_set_text(apprecv_ch->ch_descrp_obj[i],buf_index);
				lv_obj_align(apprecv_ch->ch_descrp_obj[i],apprecv_ch->ch_bck_obj[i],LV_ALIGN_IN_RIGHT_MID,-10,0);
			}
			else
			{
				lv_obj_set_hidden(apprecv_ch->ch_freq_obj[i],true);
				lv_obj_set_hidden(apprecv_ch->ch_descrp_obj[i],true);
			}
		}

	}
}
static void cerate_page_cnt(char *buf_index,uint8_t style)
{
	if(style == 0)
	{
		recvfreqdes_refresh_oth(0,buf_index);
	}
	else
	{
		recvFreqDesPeakList_refresh_oth(0,buf_index);
	}
}
static void create_page_bkrd(uint8_t style)//创建背景 //0 -> ch list  1 -> peak list
{
	//创建列表背景头
	apprecv_ch->ch_pageTop_obj = lv_obj_create(apprecv_ch->ch_list_bckobj, NULL);
	if(style == 0)
	{
		lv_obj_set_size(apprecv_ch->ch_pageTop_obj, 394, 27);
		lv_obj_set_pos(apprecv_ch->ch_pageTop_obj,3,3);
	}
	else if(style == 1)
	{
		lv_obj_set_size(apprecv_ch->ch_pageTop_obj, 774, 27);
		lv_obj_set_pos(apprecv_ch->ch_pageTop_obj,3,3);
	}
	lv_obj_set_style(apprecv_ch->ch_pageTop_obj, &apprecv_ch->ch_pageTop_style);
	apprecv_ch->ch_pageTopLab_obj= lv_label_create(apprecv_ch->ch_pageTop_obj,NULL);
	if(style == 0)
	{
		lv_label_set_text(apprecv_ch->ch_pageTopLab_obj,cp_recv_memory_page_top[str_recv.en_lan][APP_CONFIG_NAME]);
	}
	else if(style == 1)
	{
		bool en = str_recv.en_lan == ENGLISH;
        lv_obj_t *bar = apprecv_ch->ch_pageTop_obj;
        lv_label_set_text(apprecv_ch->ch_pageTopLab_obj, en ? "Index" : "频道");
        ui_column(bar, NULL, en ? "Center[MHz]" : "中心频率[MHz]", 152);
        ui_column(bar, NULL, en ? "Port" : "端口", 272);
        ui_column(bar, NULL, en ? "Level[dBm]" : "幅度[dBm]", 383);
        ui_column(bar, NULL, en ? "Description" : "说明", 620);
	}
	lv_obj_align(apprecv_ch->ch_pageTopLab_obj,apprecv_ch->ch_pageTop_obj,LV_ALIGN_IN_LEFT_MID,5,0);

	apprecv_ch->ch_page_obj = lv_page_create(apprecv_ch->ch_list_bckobj, NULL);
	if(style == 0)
	{
		lv_obj_set_size(apprecv_ch->ch_page_obj, 394, 341);
	}
	else if(style == 1)
	{
		lv_obj_set_size(apprecv_ch->ch_page_obj, 774, 341);
	}
	lv_page_set_sb_mode(apprecv_ch->ch_page_obj, LV_SB_MODE_HIDE);                     /*Show scroll bars is scrolling is possible*/
	lv_page_set_style(apprecv_ch->ch_page_obj, LV_PAGE_STYLE_BG, &apprecv_ch->pageBG_style);
	lv_page_set_style(apprecv_ch->ch_page_obj, LV_PAGE_STYLE_SCRL, &apprecv_ch->pageSCRL_style);
//	lv_page_set_style(apprecv_ch->ch_page_obj, LV_PAGE_STYLE_SB, &apprecv_ch->pageSB_style);
	lv_obj_set_pos(apprecv_ch->ch_page_obj, 3,30);

	int i = 0;
	int base_y_pos_add = 31;//对象偏移位置
	char buf_index[20];
	for(i = 0;i<11;i++)
	{
		apprecv_ch->ch_bck_obj[i] = lv_obj_create(apprecv_ch->ch_page_obj, NULL);
		if(style == 0)
		{
			lv_obj_set_size(apprecv_ch->ch_bck_obj[i],400,30);
		}
		else if(style == 1)
		{
			lv_obj_set_size(apprecv_ch->ch_bck_obj[i],460,30);
		}
		lv_obj_set_style(apprecv_ch->ch_bck_obj[i], &apprecv_ch->selnot_style);
		lv_obj_set_pos(apprecv_ch->ch_bck_obj[i],0,i * base_y_pos_add);

		apprecv_ch->ch_index_obj[i] = lv_label_create(apprecv_ch->ch_bck_obj[i], NULL);
		lv_obj_set_pos(apprecv_ch->ch_index_obj[i],5,5);
		if(style == 0)
			snprintf(buf_index,20,"CH%d",i);
		else
			snprintf(buf_index,20,"D%d",i);
		lv_label_set_text(apprecv_ch->ch_index_obj[i],buf_index);

		if(style == 0)
		{
			apprecv_ch->ch_freq_obj[i] = lv_label_create(apprecv_ch->ch_bck_obj[i], NULL);
			lv_obj_set_style(apprecv_ch->ch_freq_obj[i], &apprecv_ch->selnot_style);
			apprecv_ch->ch_descrp_obj[i] = lv_label_create(apprecv_ch->ch_bck_obj[i], NULL);
			lv_obj_set_style(apprecv_ch->ch_descrp_obj[i], &apprecv_ch->selnot_style);

			lv_obj_set_hidden(apprecv_ch->ch_freq_obj[i],true);
			lv_obj_set_hidden(apprecv_ch->ch_descrp_obj[i],true);
		}
		else if(style == 1)
		{
			apprecv_ch->ch_freq_obj[i] = lv_label_create(apprecv_ch->ch_bck_obj[i], NULL);
			lv_obj_set_style(apprecv_ch->ch_freq_obj[i], &apprecv_ch->selnot_style);
			apprecv_ch->ch_port_obj[i] = lv_label_create(apprecv_ch->ch_bck_obj[i], NULL);
			lv_obj_set_style(apprecv_ch->ch_port_obj[i], &apprecv_ch->selnot_style);
			apprecv_ch->ch_lev_obj[i] = lv_label_create(apprecv_ch->ch_bck_obj[i], NULL);
			lv_obj_set_style(apprecv_ch->ch_lev_obj[i], &apprecv_ch->selnot_style);

			lv_obj_set_hidden(apprecv_ch->ch_freq_obj[i],true);
			lv_obj_set_hidden(apprecv_ch->ch_port_obj[i],true);
			lv_obj_set_hidden(apprecv_ch->ch_lev_obj[i],true);
		}
	}
	cerate_page_cnt(buf_index,style);
	lv_obj_set_style(apprecv_ch->ch_bck_obj[0] , &apprecv_ch->selnow_style);
}

#ifdef USE_OLD_DESCRP
#else
static void appRecvCHDescriRefresh(void)
{
	int i = 0;
	if(recvChanPar_ptr[recvCHNum] != NULL)
	{
		for(i =0; i < 11 ; i++)
		{
			lv_obj_set_hidden(apprecv_ch->ch_disCT_Num[i],false);
		}
		char buf[100];
		if(recvChanPar_ptr[recvCHNum]->input_port == PORT1)
		{
			snprintf(buf,100,"%s","PORT1");
		}
		else
		{
			snprintf(buf,100,"%s","PORT2");
		}
		lv_label_set_text(apprecv_ch->ch_disCT_Num[0],buf);


		snprintf(buf,100,"%.6fMHz",recvChanPar_ptr[recvCHNum]->span);
		lv_label_set_text(apprecv_ch->ch_disCT_Num[1],buf);

		if(recvChanPar_ptr[recvCHNum]->RBW_manual == false)
		{
			snprintf(buf,100,"#FFFF00 %.3fKHz#",recvChanPar_ptr[recvCHNum]->rbw);
		}
		else
		{
			snprintf(buf,100,"%.3fKHz",recvChanPar_ptr[recvCHNum]->rbw);
		}
		lv_label_set_text(apprecv_ch->ch_disCT_Num[2],buf);

		if(recvChanPar_ptr[recvCHNum]->use_ref_or_alc == 0)
		{
			switch(recvChanPar_ptr[recvCHNum]->levUnit_mode)
			{
				case 0:	snprintf(buf,100,"By REF: %.1fdBm",recvChanPar_ptr[recvCHNum]->RefLev);break;
				case 1:	snprintf(buf,100,"By REF: %.1fdBμV",recvChanPar_ptr[recvCHNum]->RefLev);break;
				case 2:	snprintf(buf,100,"By REF: %.1fdBμA",recvChanPar_ptr[recvCHNum]->RefLev);break;
				case 3:	snprintf(buf,100,"By REF: %.1fdBμV/m",recvChanPar_ptr[recvCHNum]->RefLev);break;
				case 4:	snprintf(buf,100,"By REF: %.1fdBW/m²",recvChanPar_ptr[recvCHNum]->RefLev);break;
				default:snprintf(buf,100,"By REF: %.1fdBm",recvChanPar_ptr[recvCHNum]->RefLev);break;
			}
		}
		else
			snprintf(buf,100,"ALC");
		lv_label_set_text(apprecv_ch->ch_disCT_Num[3],buf);

		if(recvChanPar_ptr[recvCHNum]->use_ref_or_alc == 0)
		{
			if(recvChanPar_ptr[recvCHNum]->Att_manual_byRef == false)
			{
				snprintf(buf,100,"#FFFF00 %.0fdB#",recvChanPar_ptr[recvCHNum]->Att_byRef);
			}
			else
			{
				snprintf(buf,100,"%.0fdB",recvChanPar_ptr[recvCHNum]->Att_byRef);
			}
		}
		else if(recvChanPar_ptr[recvCHNum]->use_ref_or_alc == 1)
		{
			if(recvChanPar_ptr[recvCHNum]->Att_manual_byAlc == false)
			{
				snprintf(buf,100,"#FFFF00 %.0fdB#",recvChanPar_ptr[recvCHNum]->Att_byAlc);
			}
			else
			{
				snprintf(buf,100,"%.0fdB",recvChanPar_ptr[recvCHNum]->Att_byAlc);
			}
		}

		lv_label_set_text(apprecv_ch->ch_disCT_Num[4],buf);

		if(recvChanPar_ptr[recvCHNum]->use_ref_or_alc == 0)
		{
			if(recvChanPar_ptr[recvCHNum]->Amp_manual_byRef == false)
			{
				snprintf(buf,100,"#FFFF00 %ddB#",recvChanPar_ptr[recvCHNum]->Amp_byRef);
			}
			else
			{
				snprintf(buf,100,"%ddB",recvChanPar_ptr[recvCHNum]->Amp_byRef_manual);
			}
		}
		else if(recvChanPar_ptr[recvCHNum]->use_ref_or_alc == 1)
		{
			if(recvChanPar_ptr[recvCHNum]->Amp_manual_byAlc == false)
			{
				snprintf(buf,100,"#FFFF00 %ddB#",recvChanPar_ptr[recvCHNum]->Amp_byAlc);
			}
			else
			{
				snprintf(buf,100,"%ddB",recvChanPar_ptr[recvCHNum]->Amp_byAlc_manual);
			}
		}

		lv_label_set_text(apprecv_ch->ch_disCT_Num[5],buf);
		if(recvChanPar_ptr[recvCHNum]->use_ref_or_alc == 0)
		{
			if(recvChanPar_ptr[recvCHNum]->IFGain_manual_byRef == false)
			{
				snprintf(buf,100,"#FFFF00 %ddB#",recvChanPar_ptr[recvCHNum]->IFGain_byRef);
			}
			else
			{
				snprintf(buf,100,"%ddB",recvChanPar_ptr[recvCHNum]->IFGain_byRef);
			}
		}
		else if(recvChanPar_ptr[recvCHNum]->use_ref_or_alc == 1)
		{
			if(recvChanPar_ptr[recvCHNum]->IFGain_manual_byAlc == false)
			{
				snprintf(buf,100,"#FFFF00 %ddB#",recvChanPar_ptr[recvCHNum]->IFGain_byAlc);
			}
			else
			{
				snprintf(buf,100,"%ddB",recvChanPar_ptr[recvCHNum]->IFGain_byAlc);
			}
		}

		lv_label_set_text(apprecv_ch->ch_disCT_Num[6],buf);

		switch(recvChanPar_ptr[recvCHNum]->demod_mode)
		{
			case DEMOD_OFF:	snprintf(buf,100,"%s","OFF");break;
			case DEMOD_AM:	snprintf(buf,100,"%s",cp_recv_demodulatorAM[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_FM:	snprintf(buf,100,"%s",cp_recv_demodulatorFM[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_USB:	snprintf(buf,100,"%s",cp_recv_demodulatorUsb[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_LSB:	snprintf(buf,100,"%s",cp_recv_demodulatorLsb[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_CW:	snprintf(buf,100,"%s",cp_recv_demodulatorCW[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_IQ:	snprintf(buf,100,"%s","IQ");break;
			default:break;
		}
		lv_label_set_text(apprecv_ch->ch_disCT_Num[7],buf);

		snprintf(buf,100,"%.3fkHz",recvChanPar_ptr[recvCHNum]->demodbw);
		lv_label_set_text(apprecv_ch->ch_disCT_Num[8],buf);

		if(recvChanPar_ptr[recvCHNum]->levsql_flag == false)
		{
			snprintf(buf,100,"OFF");
		}
		else
		{
			switch(recvChanPar_ptr[recvCHNum]->levUnit_mode)
			{
				case 0:	snprintf(buf,100,"%.1f%s",recvChanPar_ptr[recvCHNum]->levsql,"dBm");break;
				case 1:	snprintf(buf,100,"%.1f%s",recvChanPar_ptr[recvCHNum]->levsql,"dBμV");break;
				case 2:	snprintf(buf,100,"%.1f%s",recvChanPar_ptr[recvCHNum]->levsql,"dBμA");break;
				case 3:	snprintf(buf,100,"%.1f%s",recvChanPar_ptr[recvCHNum]->levsql,"dBμV/m");break;
				case 4:	snprintf(buf,100,"%.1f%s",recvChanPar_ptr[recvCHNum]->levsql,"dBW/m²");break;
				default:snprintf(buf,100,"%.1f%s",recvChanPar_ptr[recvCHNum]->levsql,"dBm");break;
			}
		}
		lv_label_set_text(apprecv_ch->ch_disCT_Num[9],buf);

		if(recvChanPar_ptr[recvCHNum]->tone_flag == false)
		{
			snprintf(buf,100,"OFF");
		}
		else
		{
			switch(recvChanPar_ptr[recvCHNum]->levUnit_mode)
			{
				case 0:	snprintf(buf,100,"%.1f%s",recvChanPar_ptr[recvCHNum]->tone,"dBm");break;
				case 1:	snprintf(buf,100,"%.1f%s",recvChanPar_ptr[recvCHNum]->tone,"dBμV");break;
				case 2:	snprintf(buf,100,"%.1f%s",recvChanPar_ptr[recvCHNum]->tone,"dBμA");break;
				case 3:	snprintf(buf,100,"%.1f%s",recvChanPar_ptr[recvCHNum]->tone,"dBμV/m");break;
				case 4:	snprintf(buf,100,"%.1f%s",recvChanPar_ptr[recvCHNum]->tone,"dBW/m²");break;
				default:snprintf(buf,100,"%.1f%s",recvChanPar_ptr[recvCHNum]->tone,"dBm");break;
			}
		}
		lv_label_set_text(apprecv_ch->ch_disCT_Num[10],buf);
	}
	else
	{

		for(i =0; i < 11 ; i++)
		{
			lv_obj_set_hidden(apprecv_ch->ch_disCT_Num[i],true);
		}
	}

}
static void appRecvCHDescription(void)
{
	char buf[100];
	int i = 0;
	for(i = 0; i < 5; i++)
	{
		apprecv_ch->ch_disBckTop[i] = lv_chart_create(apprecv_ch->ch_father_obj,NULL);
		lv_obj_set_style(apprecv_ch->ch_disBckTop[i], &apprecv_ch->ch_disBckTop_style);
	}
	lv_chart_set_div_line_count(apprecv_ch->ch_disBckTop[0], 0, 0);
	lv_chart_set_div_line_count(apprecv_ch->ch_disBckTop[1], 1, 0);
	lv_chart_set_div_line_count(apprecv_ch->ch_disBckTop[2], 3, 0);
	lv_chart_set_div_line_count(apprecv_ch->ch_disBckTop[3], 1, 0);
	lv_chart_set_div_line_count(apprecv_ch->ch_disBckTop[4], 1, 0);


	lv_obj_set_size(apprecv_ch->ch_disBckTop[0] , 370, 30);
	lv_obj_set_size(apprecv_ch->ch_disBckTop[1] , 370, 60);
	lv_obj_set_size(apprecv_ch->ch_disBckTop[2] , 370, 120);
	lv_obj_set_size(apprecv_ch->ch_disBckTop[3] , 370, 60);
	lv_obj_set_size(apprecv_ch->ch_disBckTop[4] , 370, 60);

	lv_obj_set_pos(apprecv_ch->ch_disBckTop[0] , 420, 38);
	lv_obj_set_pos(apprecv_ch->ch_disBckTop[1] , 420, 78);
	lv_obj_set_pos(apprecv_ch->ch_disBckTop[2] , 420, 148);
	lv_obj_set_pos(apprecv_ch->ch_disBckTop[3] , 420, 278);
	lv_obj_set_pos(apprecv_ch->ch_disBckTop[4] , 420, 348);


	apprecv_ch->ch_disCT_Top[0] = lv_label_create(apprecv_ch->ch_disBckTop[0],NULL);

	apprecv_ch->ch_disCT_Top[1] = lv_label_create(apprecv_ch->ch_disBckTop[1],NULL);
	apprecv_ch->ch_disCT_Top[2] = lv_label_create(apprecv_ch->ch_disBckTop[1],NULL);

	apprecv_ch->ch_disCT_Top[3] = lv_label_create(apprecv_ch->ch_disBckTop[2],NULL);
	apprecv_ch->ch_disCT_Top[4] = lv_label_create(apprecv_ch->ch_disBckTop[2],NULL);
	apprecv_ch->ch_disCT_Top[5] = lv_label_create(apprecv_ch->ch_disBckTop[2],NULL);
	apprecv_ch->ch_disCT_Top[6] = lv_label_create(apprecv_ch->ch_disBckTop[2],NULL);

	apprecv_ch->ch_disCT_Top[7] = lv_label_create(apprecv_ch->ch_disBckTop[3],NULL);
	apprecv_ch->ch_disCT_Top[8] = lv_label_create(apprecv_ch->ch_disBckTop[3],NULL);

	apprecv_ch->ch_disCT_Top[9] = lv_label_create(apprecv_ch->ch_disBckTop[4],NULL);
	apprecv_ch->ch_disCT_Top[10] = lv_label_create(apprecv_ch->ch_disBckTop[4],NULL);

	apprecv_ch->ch_disCT_Num[0] = lv_label_create(apprecv_ch->ch_disBckTop[0],NULL);

	apprecv_ch->ch_disCT_Num[1] = lv_label_create(apprecv_ch->ch_disBckTop[1],NULL);
	apprecv_ch->ch_disCT_Num[2] = lv_label_create(apprecv_ch->ch_disBckTop[1],NULL);

	apprecv_ch->ch_disCT_Num[3] = lv_label_create(apprecv_ch->ch_disBckTop[2],NULL);
	apprecv_ch->ch_disCT_Num[4] = lv_label_create(apprecv_ch->ch_disBckTop[2],NULL);
	apprecv_ch->ch_disCT_Num[5] = lv_label_create(apprecv_ch->ch_disBckTop[2],NULL);
	apprecv_ch->ch_disCT_Num[6] = lv_label_create(apprecv_ch->ch_disBckTop[2],NULL);

	apprecv_ch->ch_disCT_Num[7] = lv_label_create(apprecv_ch->ch_disBckTop[3],NULL);
	apprecv_ch->ch_disCT_Num[8] = lv_label_create(apprecv_ch->ch_disBckTop[3],NULL);

	apprecv_ch->ch_disCT_Num[9] = lv_label_create(apprecv_ch->ch_disBckTop[4],NULL);
	apprecv_ch->ch_disCT_Num[10] = lv_label_create(apprecv_ch->ch_disBckTop[4],NULL);

	for(i = 0; i < 11; i++)
	{
		lv_obj_set_style(apprecv_ch->ch_disCT_Top[i], &apprecv_ch->ch_disBckTop_style);

	}

	lv_obj_set_pos(apprecv_ch->ch_disCT_Top[0],5, 4);

	lv_obj_set_pos(apprecv_ch->ch_disCT_Top[1],5, 4);
	lv_obj_set_pos(apprecv_ch->ch_disCT_Top[2],5, 34);

	lv_obj_set_pos(apprecv_ch->ch_disCT_Top[3],5, 4);
	lv_obj_set_pos(apprecv_ch->ch_disCT_Top[4],5, 34);
	lv_obj_set_pos(apprecv_ch->ch_disCT_Top[5],5, 64);
	lv_obj_set_pos(apprecv_ch->ch_disCT_Top[6],5, 94);

	lv_obj_set_pos(apprecv_ch->ch_disCT_Top[7],5, 4);
	lv_obj_set_pos(apprecv_ch->ch_disCT_Top[8],5, 34);

	lv_obj_set_pos(apprecv_ch->ch_disCT_Top[9],5, 4);
	lv_obj_set_pos(apprecv_ch->ch_disCT_Top[10],5, 34);

	snprintf(buf,100,"%s:",cp_recv_Port[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_ch->ch_disCT_Top[0],buf);

	snprintf(buf,100,"%s:",cp_recv_Span[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_ch->ch_disCT_Top[1],buf);

	snprintf(buf,100,"%s:",cp_recv_RBW_en[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_ch->ch_disCT_Top[2],buf);

	snprintf(buf,100,"%s:",cp_recv_GainMode[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_ch->ch_disCT_Top[3],buf);

	snprintf(buf,100,"%s:",cp_recv_ATT[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_ch->ch_disCT_Top[4],buf);

	snprintf(buf,100,"%s:",cp_recv_AMP[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_ch->ch_disCT_Top[5],buf);

	snprintf(buf,100,"%s:",cp_recv_IFGain1[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_ch->ch_disCT_Top[6],buf);

	snprintf(buf,100,"%s:",cp_recv_Demod[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_ch->ch_disCT_Top[7],buf);

	snprintf(buf,100,"%s:",cp_recv_BW[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_ch->ch_disCT_Top[8],buf);

	snprintf(buf,100,"%s:",cp_recv_levSQL_demod[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_ch->ch_disCT_Top[9],buf);

	snprintf(buf,100,"%s:",cp_recv_Tone[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_ch->ch_disCT_Top[10],buf);

	for(i = 0; i < 11; i++)
	{
		lv_obj_set_style(apprecv_ch->ch_disCT_Num[i], &apprecv_ch->ch_disCT_Num_style);
		lv_obj_align(apprecv_ch->ch_disCT_Num[i],apprecv_ch->ch_disCT_Top[i],LV_ALIGN_OUT_RIGHT_MID,10,0);
		lv_label_set_recolor(apprecv_ch->ch_disCT_Num[i], true);
	}
	appRecvCHDescriRefresh();

}
#endif
static void appRecvCHMenu_initObj(uint8_t style)
{
	recvNewOBJ = false;
	if(apprecv_ch == NULL)
	apprecv_ch = (apprecv_ch_t *)malloc(sizeof(apprecv_ch_t));
	memset(apprecv_ch,0,sizeof(apprecv_ch_t));
	apprecv_ch->find_str_num = 0;
	apprecv_ch->ch_findBCK_obj = NULL;
//	recvCHNum = 0;
#ifdef RECV_USE_RUNSTOP
	if(recvTaskFlag == true)
	{
		apprecv_ch->runstop_flag = true;
		appRecv_RunStop(0);
	}
	else
	{
		apprecv_ch->runstop_flag = false;
	}
#endif
	apprecv_ch->CH_Enter_flag = false;

	appRecvCH_style();

	apprecv_ch->ch_father_obj=lv_obj_create(recv_init_str->app_recv_father_obj, NULL);
	lv_obj_set_size(apprecv_ch->ch_father_obj, 800, 420);
	lv_obj_set_pos(apprecv_ch->ch_father_obj,0,0);
	lv_obj_set_style(apprecv_ch->ch_father_obj, &lv_style_btn_tgl_pr);

	//创建头背景
	apprecv_ch->ch_top_obj = lv_obj_create(apprecv_ch->ch_father_obj, NULL);
	lv_obj_set_size(apprecv_ch->ch_top_obj, 800, 30);
	lv_obj_set_pos(apprecv_ch->ch_top_obj,0,0);
	lv_obj_set_style(apprecv_ch->ch_top_obj, &apprecv_ch->top_style);

	apprecv_ch->ch_toptxt_obj =  lv_label_create(apprecv_ch->ch_top_obj, NULL);
	lv_label_set_text(apprecv_ch->ch_toptxt_obj, cp_recv_memory_setup[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_obj_set_style(apprecv_ch->ch_toptxt_obj, &apprecv_ch->top_style);
	lv_obj_align(apprecv_ch->ch_toptxt_obj,apprecv_ch->ch_top_obj,LV_ALIGN_IN_LEFT_MID,8,0);

	//创建列表背景
	apprecv_ch->ch_list_bckobj = lv_obj_create(apprecv_ch->ch_father_obj, NULL);
	if(style == 0)
	{
		lv_obj_set_size(apprecv_ch->ch_list_bckobj, 400, 374);
		lv_obj_set_pos(apprecv_ch->ch_list_bckobj,10,37);
	}
	else if(style == 1)
	{
		lv_obj_set_size(apprecv_ch->ch_list_bckobj, 780, 374);
		lv_obj_set_pos(apprecv_ch->ch_list_bckobj,10,37);
	}
	lv_obj_set_style(apprecv_ch->ch_list_bckobj, &apprecv_ch->listbck_style);
}
static void appRecvCHMenu_init(void)
{
	appRecvCHMenu_initObj(0);
	create_page_bkrd(0);
	appRecvCHDescription();

}

static int cfg_CHMenu_add(void *param)
{
	if(apprecv_ch->find_str_num != 0)
	{
		appRecvGetStrExit(param);
	}
	char buf_index[20];
	if(recvCHNum < CHAN_NUM - 1 )
	{
		recvCHNum++;
		recvfreqdes_refresh_oth(recvCHNum,buf_index);
	}
	else
	{
		recvCHNum = 0;
		recvfreqdes_refresh_oth(recvCHNum,buf_index);
	}

	appRecvCHDescriRefresh();
	return 0;
}

static int cfg_CHMenu_add_peakList(void *param)
{
	if(apprecv_ch->find_str_num != 0)
	{
		appRecvGetStrExit(param);
	}
	char buf_index[20];
	if(recvPeakListNum < PEAKLIST_NUM - 1 )
	{
		recvPeakListNum++;
		recvFreqDesPeakList_refresh_oth(recvPeakListNum,buf_index);
	}
	else
	{
		recvPeakListNum = 0;
		recvFreqDesPeakList_refresh_oth(recvPeakListNum,buf_index);
	}
	return 0;
}
void recvPeakList_refresh(void)
{
	char buf_index[20];
	recvFreqDesPeakList_refresh_oth(recvPeakListNum,buf_index);
}

static int cfg_CHMenu_sub(void *param)//功能减
{
	if(apprecv_ch->find_str_num != 0)
	{
		appRecvGetStrExit(param);
	}

    char buf_index[20];

	if(recvCHNum > 0 )
	{
		recvCHNum--;
		recvfreqdes_refresh_oth(recvCHNum,buf_index);
//		printf_str("scrlable_y = %d\n",scrlable_y);
	}
	else
	{
		recvCHNum = CHAN_NUM - 1;
		recvfreqdes_refresh_oth(recvCHNum,buf_index);
//		printf_str("scrlable_y = %d\n",0 - scrlable_y);
	}
	appRecvCHDescriRefresh();
	return 0;
}
static int cfg_CHMenu_sub_peakList(void *param)//功能减
{
	if(apprecv_ch->find_str_num != 0)
	{
		appRecvGetStrExit(param);
	}

    char buf_index[20];

	if(recvPeakListNum > 0 )
	{
		recvPeakListNum--;
		recvFreqDesPeakList_refresh_oth(recvPeakListNum,buf_index);
//		printf_str("scrlable_y = %d\n",scrlable_y);
	}
	else
	{
		recvPeakListNum = PEAKLIST_NUM - 1;
		recvFreqDesPeakList_refresh_oth(recvPeakListNum,buf_index);
//		printf_str("scrlable_y = %d\n",0 - scrlable_y);
	}
	return 0;
}
static int recv_enter_str(void * param)
{
	if(apprecv_ch->ch_findBCK_obj != NULL)
	{
		lv_obj_del(apprecv_ch->ch_findBCK_obj);
		apprecv_ch->ch_findBCK_obj = NULL;
	}
	uint16_t num =atoi(apprecv_ch->buf_str);
	char buf_index[20];
	if(chan_enter_status != 5)
	{
		if(num >= 1000)
		{
			num = 999;
		}
		recvCHNum = num;
		recvfreqdes_refresh_oth(recvCHNum,buf_index);
		apprecv_ch->find_str_num = 0;
		appRecvCHDescriRefresh();
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvCHMenu_exit);
		if(chan_enter_status == 1 || chan_enter_status == 4)
		{
			recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,appRecv_save);//appRecv_save
		}
		else
		{
			recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,MrToCH);
		}
	}
	else
	{
		if(num >= PEAKLIST_NUM)
		{
			num = PEAKLIST_NUM - 1;
		}
		recvPeakListNum = num;
		recvFreqDesPeakList_refresh_oth(recvPeakListNum,buf_index);
		apprecv_ch->find_str_num = 0;
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvCHMenu_exit);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
	}

	return 0;
}
static int appRecvGetStrExit(void * param)
{
	if(apprecv_ch->ch_findBCK_obj != NULL)
	{
		lv_obj_del(apprecv_ch->ch_findBCK_obj);
		apprecv_ch->ch_findBCK_obj = NULL;
	}
	apprecv_ch->find_str_num = 0;
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvCHMenu_exit);
	return 0;
}
static void recv_get_str(char str)
{
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recv_enter_str);
	uint8_t max_str = 3;
	if(chan_enter_status == 5)
	{
		max_str = 2;
	}
	if(apprecv_ch->find_str_num < max_str)
	{
		if(apprecv_ch->find_str_num == 0)
		{
			memset(apprecv_ch->buf_str_temp,0,sizeof(char)*20);
			memset(apprecv_ch->buf_str,0,sizeof(char)*20);
//			snprintf(apprecv_ch->buf_str,20,"%s",cp_recv_findchan[str_recv.en_lan][APP_RECEIVER_NAME]);
		}
		apprecv_ch->find_str_num++;
		snprintf(apprecv_ch->buf_str_temp,10,"%s%c",apprecv_ch->buf_str,str);
		snprintf(apprecv_ch->buf_str,10,"%s",apprecv_ch->buf_str_temp);
		if(apprecv_ch->ch_findBCK_obj == NULL)
		{
			apprecv_ch->ch_findBCK_obj = lv_obj_create(apprecv_ch->ch_father_obj,NULL);
			lv_obj_set_style(apprecv_ch->ch_findBCK_obj, &apprecv_ch->txtbkrd_style);
			lv_obj_set_size(apprecv_ch->ch_findBCK_obj, 170, 40);
//			lv_obj_set_pos(apprecv_ch->ch_findBCK_obj,0,0);
			lv_obj_align(apprecv_ch->ch_findBCK_obj,apprecv_ch->ch_father_obj,LV_ALIGN_CENTER,0,0);

			apprecv_ch->ch_findlab_obj = lv_label_create(apprecv_ch->ch_findBCK_obj,NULL);
			lv_obj_set_style(apprecv_ch->ch_findlab_obj, &apprecv_ch->Find_style);
		}
		if(chan_enter_status != 5)
		{
			snprintf(apprecv_ch->buf_str_txt,20,"%s%s",cp_recv_findchan[str_recv.en_lan][APP_RECEIVER_NAME],apprecv_ch->buf_str);
		}
		else
		{
			snprintf(apprecv_ch->buf_str_txt,20,"%s%s",cp_recv_findPeakList[str_recv.en_lan][APP_RECEIVER_NAME],apprecv_ch->buf_str);
		}
		lv_label_set_text(apprecv_ch->ch_findlab_obj,apprecv_ch->buf_str_txt);
		lv_obj_align(apprecv_ch->ch_findlab_obj,apprecv_ch->ch_findBCK_obj,LV_ALIGN_IN_LEFT_MID,10,0);
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvGetStrExit);
	}
	else
	{
		void * param = NULL;
		recv_enter_str(param);
	}
}
static int dgt_0(void * param)
{
	recv_get_str('0');
	return 0;
}

static int dgt_1(void * param)
{
	recv_get_str('1');
	return 0;
}
static int dgt_2(void * param)
{
	recv_get_str('2');
	return 0;
}
static int dgt_3(void * param)
{
	recv_get_str('3');
	return 0;
}
static int dgt_4(void * param)
{
	recv_get_str('4');
	return 0;
}
static int dgt_5(void * param)
{
	recv_get_str('5');
	return 0;
}
static int dgt_6(void * param)
{
	recv_get_str('6');
	return 0;
}
static int dgt_7(void * param)
{
	recv_get_str('7');
	return 0;
}
static int dgt_8(void * param)
{
	recv_get_str('8');
	return 0;
}
static int dgt_9(void * param)
{
	recv_get_str('9');
	return 0;
}
static int recv_find_chan(void * param)
{
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,dgt_0);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital1,KEY_NOR_ONE_DOWN,dgt_1);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital2,KEY_NOR_TWO_DOWN,dgt_2);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital3,KEY_NOR_THREE_DOWN,dgt_3);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,dgt_4);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,dgt_5);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital6,KEY_NOR_SIX_DOWN,dgt_6);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,dgt_7);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,dgt_8);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Digital9,KEY_NOR_NINE_DOWN,dgt_9);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recv_enter_str);
	return 0;
}

static void recv_find_chan_clear(void)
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
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
}
static int appRecvCHMenu_exit(void * param)
{
	lv_obj_del(apprecv_ch->ch_father_obj);
	recv_peaklist_bck_obj = NULL;
	recvInitButton();
	if(apprecv_ch->CH_Enter_flag == false)
	{
//		recvCHNum = 0;
		if(recv_list_save_as_flag == true)
		{
			appRecvChanBut(param);
			recv_list_save_as_flag = false;
			apprecv_base_chan = 2;
			recvCHNum = atoi(apprecvSaveValue[apprecv_base_chan].data_ID);
		}
		else if(recv_Peaklist_save_as_flag == true)
		{
			appRecvPeakListBut(param);
			recv_Peaklist_save_as_flag = false;
			apprecv_base_chan = 3;
			recvPeakListNum = atoi(apprecvSaveValue[apprecv_base_chan].data_ID);
		}
		else
		{
			appRecvVFOSave(param);
		}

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
			recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvEncodeUpAddCommon);
		}

		if(apprecv_base_chan > 1)
		{
			recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_front,KEY_ENCODER_USER_FORWARD,recvEncodeUpSubCommon);
			recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_front,KEY_ENCODER_USER_BACKWARD,  recvEncodeUpAddCommon);
		}
	}
	else
	{
		appRecvChanBut(param);
	}
	recvMenuBasicSet();
#ifdef RECV_USE_RUNSTOP
	if(apprecv_ch->runstop_flag == true)
	{
		appRecv_RunStop(1);
	}
#endif
	if(apprecv_ch != NULL)
	{
		free(apprecv_ch);
		apprecv_ch = NULL;
	}
	chan_enter_status = 0;

	return 0;
}
static int appRecv_SaveMsg_exit(void * param)
{
	lv_obj_del(apprecv_ch->ch_msgbcktop_obj);
	lv_obj_del(apprecv_ch->ch_msgbck_obj);
	apprecv_ch->ch_msgbcktop_obj = NULL;
	apprecv_ch->ch_msgbck_obj = NULL;
	recv_find_chan(param);
	if(chan_enter_status == 3 || chan_enter_status == 5)
	{
		appRecvMainSave_but(1);
	}
	else
	{
		appRecvMainSave_but(0);
	}
	return 0;
}
static void appRecv_SaveValueRefresh(bool if_init)
{
	apprecvSyncAutoMarkerFlag();
	printf_str("recvChanPar_ptr[recvCHNum]->demod_freq = %ld\n",recvChanPar_ptr[recvCHNum]->demod_freq);
	*recvChanPar_ptr[recvCHNum] = apprecvSaveValue[apprecv_base_chan];
//	printf_str("*recvChanPar_ptr[%d]_ID=%s;apprecv_base_chan = %d\n",recvCHNum,recvChanPar_ptr[recvCHNum]->data_ID,apprecv_base_chan);
	snprintf(recvChanPar_ptr[recvCHNum]->data_ID,5,"%d",recvCHNum);
	char buf_index[20];
	if(apprecv_base_chan == 0)
		snprintf(recvChanPar_ptr[recvCHNum]->data_name,20,"M%.6f",(double)recvChanPar_ptr[recvCHNum]->demod_freq/1e6);
	else if(apprecv_base_chan == 1)
		snprintf(recvChanPar_ptr[recvCHNum]->data_name,20,"M%.6f",(double)recvChanPar_ptr[recvCHNum]->demod_freq/1e6);
	else if(apprecv_base_chan == 2)
		snprintf(recvChanPar_ptr[recvCHNum]->data_name,20,"M%.6f",(double)recvChanPar_ptr[recvCHNum]->demod_freq/1e6);
	else
		snprintf(recvChanPar_ptr[recvCHNum]->data_name,20,"M%.6f",(double)recvChanPar_ptr[recvCHNum]->demod_freq/1e6);

	recv_set_save_config(recvShutDownSave,0);//
//	recvfreqdes_refresh(recvCHNum,buf_index,-170,-30,if_init);
	recvfreqdes_refresh_oth(recvCHNum,buf_index);
	appRecvCHDescriRefresh();
}
//#define USE_MSG_CHECK
#ifdef USE_MSG_CHECK
static void appRecvMsgSaveAsCheck(void);
#endif
static int appRecv_SaveMsg_ok(void * param)
{
	appRecv_SaveValueRefresh(false);
	appRecv_SaveMsg_exit(param);
#ifdef USE_MSG_CHECK
	appRecvMsgSaveAsCheck();
#endif
	return 0;
}
static void appRecv_msg_obj_crt(uint8_t style)
{
	apprecv_ch->ch_msgbcktop_obj = lv_obj_create(apprecv_ch->ch_father_obj,NULL);
	lv_obj_set_style(apprecv_ch->ch_msgbcktop_obj, &apprecv_ch->ch_pageTop_style);
	lv_obj_set_size(apprecv_ch->ch_msgbcktop_obj, 800, 30);
	if(style == 1)
		lv_obj_set_pos(apprecv_ch->ch_msgbcktop_obj,0,290);
	else if(style == 2)
		lv_obj_set_pos(apprecv_ch->ch_msgbcktop_obj,0,290 - 50);

	apprecv_ch->ch_msgtoptxt_obj = lv_label_create(apprecv_ch->ch_msgbcktop_obj,NULL);
	lv_obj_set_style(apprecv_ch->ch_msgtoptxt_obj, &apprecv_ch->top_style);
	lv_obj_set_pos(apprecv_ch->ch_msgtoptxt_obj,10,3);
	lv_label_set_text(apprecv_ch->ch_msgtoptxt_obj,cp_recv_msg[str_recv.en_lan][APP_RECEIVER_NAME]);

	apprecv_ch->ch_msgbck_obj = lv_obj_create(apprecv_ch->ch_father_obj,NULL);
	lv_obj_set_style(apprecv_ch->ch_msgbck_obj, &lv_style_plain);
	if(style == 1)
	{
		lv_obj_set_size(apprecv_ch->ch_msgbck_obj, 800, 100);
		lv_obj_set_pos(apprecv_ch->ch_msgbck_obj,0,320);
	}
	else if(style == 2)
	{
		lv_obj_set_size(apprecv_ch->ch_msgbck_obj, 800, 100+50);
		lv_obj_set_pos(apprecv_ch->ch_msgbck_obj,0,320 - 50);
	}

}

static void appRecv_msg(void)
{
	appRecv_msg_obj_crt(1);

	apprecv_ch->ch_msgtxt_obj = lv_label_create(apprecv_ch->ch_msgbck_obj,NULL);
	lv_obj_set_style(apprecv_ch->ch_msgtxt_obj, &apprecv_ch->txtbkrd_style);
	lv_obj_set_pos(apprecv_ch->ch_msgtxt_obj,10,10);
	lv_label_set_text(apprecv_ch->ch_msgtxt_obj,cp_recv_save_msg[str_recv.en_lan][APP_RECEIVER_NAME]);

	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_SaveMsg_exit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OK[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_SaveMsg_ok);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			NULL,NULL,NULL,NULL);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			NULL,NULL,NULL,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,NULL);
	recv_find_chan_clear();
}
//#define USE_MSG_CHECK
#ifdef USE_MSG_CHECK
static int appRecv_msgSaveAs_BackCH(void * param)
{
	appRecv_SaveMsg_exit(param);
	appRecvCHMenu_exit(param);
	return 0;
}

static void appRecv_msg_saveAs(void)
{
	appRecv_msg_obj_crt(2);
	
	apprecv_ch->ch_msgtxt_obj = lv_label_create(apprecv_ch->ch_msgbck_obj,NULL);
	lv_obj_set_style(apprecv_ch->ch_msgtxt_obj, &apprecv_ch->bck_style);
	lv_obj_set_pos(apprecv_ch->ch_msgtxt_obj,10,10);
	lv_label_set_recolor(apprecv_ch->ch_msgtxt_obj, true);
	lv_label_set_text(apprecv_ch->ch_msgtxt_obj,cp_recv_save_saveAsMsg[str_recv.en_lan][APP_RECEIVER_NAME]);


	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_SaveMsg_exit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OK[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_SaveMsg_exit);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_msgBackCH[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_msgSaveAs_BackCH);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_msgToCH[str_recv.en_lan][APP_RECEIVER_NAME],MrToCH);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			NULL,NULL,NULL,NULL);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			NULL,NULL,NULL,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,NULL);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,NULL);


		recv_find_chan_clear();
}

static void appRecvMsgSaveAsCheck(void)
{
	if(chan_enter_status == 4)
	{
		appRecv_msg_saveAs();
	}
}
#endif

static int appRecv_save(void * param)
{
	if(apprecv_ch->find_str_num != 0)
	{
		appRecvGetStrExit(param);
	}

	if(recvChanPar_ptr[recvCHNum] == NULL)
	{
		recvChanPar_ptr[recvCHNum] = (apprecvSaveValue_t *)malloc(sizeof(apprecvSaveValue_t));
		memset(recvChanPar_ptr[recvCHNum],0,sizeof(apprecvSaveValue_t));
		appRecv_SaveValueRefresh(true);
//		appRecvMsgSaveAsCheck();
	}
	else
	{
		appRecv_msg();
	}
	return 0;
}
static int appRecv_delete(void * param)
{
	if(recvChanPar_ptr[recvCHNum] != NULL)
	{
//		if(memcmp(apprecvSaveValue[2].data_ID,recvChanPar_ptr[recvCHNum]->data_ID) == 0)
//		{
//			uint16_t i = 0;
//			for(i = 0;i<CHAN_NUM;i++)
//			{
//				if(recvCHNum < CHAN_NUM -1)
//				{
//					recvCHNum++;
//				}
//				else
//				{
//					recvCHNum = 0;
//				}
//				if(recvChanPar_ptr[recvCHNum] != NULL)
//				{
//					apprecvSaveValue[2] = recvChanPar_ptr[recvCHNum];
//					break;
//				}
//			}
//		}
		free(recvChanPar_ptr[recvCHNum]);
		recvChanPar_ptr[recvCHNum] = NULL;
//
//		lv_obj_del(apprecv_ch->ch_freq_obj[recvCHNum]);
//		lv_obj_del(apprecv_ch->ch_descrp_obj[recvCHNum]);
//		apprecv_ch->ch_freq_obj[recvCHNum] = NULL;
//		apprecv_ch->ch_descrp_obj[recvCHNum] = NULL;

		recv_find_chan(param);

		appRecv_SaveMsg_exit(param);
		char buf_index[20];
		recvfreqdes_refresh_oth(recvCHNum,buf_index);
		appRecvCHDescriRefresh();
		recv_set_save_config(recvShutDownSave,0);//
	}

	return 0;
}
static int appRecvDel_msg(void * param)
{
	if(apprecv_ch->find_str_num != 0)
	{
		appRecvGetStrExit(param);
	}

	if(recvChanPar_ptr[recvCHNum] != NULL)
	{
		apprecv_ch->ch_msgbcktop_obj = lv_obj_create(apprecv_ch->ch_father_obj,NULL);
		lv_obj_set_style(apprecv_ch->ch_msgbcktop_obj, &apprecv_ch->ch_pageTop_style);
		lv_obj_set_size(apprecv_ch->ch_msgbcktop_obj, 800, 30);
		lv_obj_set_pos(apprecv_ch->ch_msgbcktop_obj,0,290);

		apprecv_ch->ch_msgtoptxt_obj = lv_label_create(apprecv_ch->ch_msgbcktop_obj,NULL);
		lv_obj_set_style(apprecv_ch->ch_msgtoptxt_obj, &apprecv_ch->top_style);
		lv_obj_set_pos(apprecv_ch->ch_msgtoptxt_obj,10,3);
		lv_label_set_text(apprecv_ch->ch_msgtoptxt_obj,cp_recv_msg[str_recv.en_lan][APP_RECEIVER_NAME]);

		apprecv_ch->ch_msgbck_obj = lv_obj_create(apprecv_ch->ch_father_obj,NULL);
		lv_obj_set_style(apprecv_ch->ch_msgbck_obj, &lv_style_plain);
		lv_obj_set_size(apprecv_ch->ch_msgbck_obj, 800, 100);
		lv_obj_set_pos(apprecv_ch->ch_msgbck_obj,0,320);

		apprecv_ch->ch_msgtxt_obj = lv_label_create(apprecv_ch->ch_msgbck_obj,NULL);
		lv_obj_set_style(apprecv_ch->ch_msgtxt_obj, &apprecv_ch->txtbkrd_style);
		lv_obj_set_pos(apprecv_ch->ch_msgtxt_obj,10,10);
		lv_label_set_text(apprecv_ch->ch_msgtxt_obj,cp_recv_del_msg[str_recv.en_lan][APP_RECEIVER_NAME]);

		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_SaveMsg_exit);
		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OK[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_delete);
		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
		recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
				NULL,NULL,NULL,NULL);
		recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
				NULL,NULL,NULL,NULL);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,NULL);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,NULL);
		recv_find_chan_clear();
		recv_set_save_config(recvShutDownSave,0);//
	}
	return 0;
}
static void appRecvCHRenameExit(void)
{
	if(chan_enter_status == 3 || chan_enter_status == 5)
	{
		appRecvMainSave_but(1);
	}
	else
	{
		appRecvMainSave_but(0);
	}
	recv_find_chan(NULL);
//	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,MrToCH);
	if(chan_enter_status == 1 || chan_enter_status == 4)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,appRecv_save);//appRecv_save
	}
	else
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,MrToCH);
	}
	if(PubEnterStr != NULL)
	{
		free(PubEnterStr);
		PubEnterStr = NULL;
	}
}
static void appRecvCHRenameEnter(uint8_t style)
{
	snprintf(recvChanPar_ptr[recvCHNum]->data_name,20,"%s",PubEnterStr->enter_buf);
#ifdef USE_OLD_DESCRP
	lv_label_set_text(apprecv_ch->ch_disCtnt_obj[0], recvChanPar_ptr[recvCHNum]->data_name);
	lv_obj_align(apprecv_ch->ch_disCtnt_obj[0],apprecv_ch->ch_disCtntBck_obj[0],LV_ALIGN_IN_RIGHT_MID,-5,0);
#endif
	char buf_index[20];
//	recvfreqdes_refresh(recvCHNum,buf_index,-170,-30,false);
	recvfreqdes_refresh_oth(recvCHNum,buf_index);
	recv_set_save_config(recvShutDownSave,0);//
}
static int appRecvCHRename(void * param)
{
	if(apprecv_ch->find_str_num != 0)
	{
		appRecvGetStrExit(param);
	}

	if(recvChanPar_ptr[recvCHNum] != NULL)
	{
		char name[20];
		snprintf(name,20,"%s",cp_recv_rename[str_recv.en_lan][APP_RECEIVER_NAME]);
		if(PubEnterStr == NULL)
		PubEnterStr = (PubEnterStr_t*)malloc(sizeof(PubEnterStr_t));
		memset(PubEnterStr, 0, sizeof(PubEnterStr_t));
		PubEnterStr->name = name;
		PubEnterStr->y_pos = 290;
		PubEnterStr->str_len = 12;
		PubEnterStr->exit_refresh_button = appRecvCHRenameExit;
		PubEnterStr->set_value_fun = appRecvCHRenameEnter;
		PubEnterStr->now_father_obj = apprecv_ch->ch_father_obj;
		PubEnterStr->Str_pubMainMenuVFO = &recvMainMenuVFO;
		PubEnterStr->pubdgtbtn = &recvDgtBtn;
		PubEnterStr->pubMainMenu =&recvMainMenu;
		pubEnterStr_init(param);
	}
	return 0;

}
static void appRecvMainSave_but(uint8_t style)
{
	recvMenuBasicSet_NULL();

	if(style == 0)
	{
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvCHMenu_exit);
		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_save[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_save);
		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_delete[str_recv.en_lan][APP_RECEIVER_NAME],appRecvDel_msg);
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_rename[str_recv.en_lan][APP_RECEIVER_NAME],appRecvCHRename);
		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_MRTOCH[str_recv.en_lan][APP_RECEIVER_NAME],MrToCH);
	}
	else if(style == 1)
	{
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvCHMenu_exit);
		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_save[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_save);
		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_delete[str_recv.en_lan][APP_RECEIVER_NAME],appRecvDel_msg);
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_rename[str_recv.en_lan][APP_RECEIVER_NAME],appRecvCHRename);
		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_MRTOCH[str_recv.en_lan][APP_RECEIVER_NAME],MrToCH);
	}
//	if(apprecv_ch->CH_Enter_flag == false)
//	{
//		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	}
//	else
//	{

//	}
//	if(chan_enter_status == 4)
//	{
//		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_MRTOCH[str_recv.en_lan][APP_RECEIVER_NAME],MrToCH);
//	}
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_CHMenu_add,cfg_CHMenu_add,cfg_CHMenu_add,cfg_CHMenu_add);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_CHMenu_sub,cfg_CHMenu_sub,cfg_CHMenu_sub,cfg_CHMenu_sub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,cfg_CHMenu_sub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  cfg_CHMenu_add);
	if(chan_enter_status == 1 || chan_enter_status == 4)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,appRecv_save);//appRecv_save
	}
	else
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,MrToCH);
	}
}
static void appRecv_CH_Find_Empty(void)
{
	uint16_t index = 0;
	for(index = 0;index < 999;index++)
	{
		if(recvChanPar_ptr[index] == NULL)
		{
			recvCHNum = (int)index;
			char buf_index[20];
			recvfreqdes_refresh_oth(recvCHNum,buf_index);
			appRecvCHDescriRefresh();
			break;
		}
	}
	if(index==999)
	{
		recvCHNum = (int)index;
		char buf_index[20];
		recvfreqdes_refresh_oth(recvCHNum,buf_index);
		appRecvCHDescriRefresh();
	}
}
static int appRecv_CH_SaveMenu(void * param)
{
	recvReturnButtonColor();
	appRecvCHMenu_init();
	appRecvMainSave_but(0);
	recv_find_chan(param);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,appRecv_save);//appRecv_save
	appRecv_CH_Find_Empty();
	chan_enter_status = 1;
	return 0;
}

static int MrToVFOA(void * param)
{
	if(chan_enter_status != 5)
	{
		if(recvChanPar_ptr[recvCHNum] != NULL)
		{
			recvNewOBJ = false;
			VfoChangeEnable = true;
			recv_chg_ch_flag = true;


			delresappfun.delappfun(param);
			delresappfun.delappfun = NULL;

			apprecv_base_chan = 0;
			apprecvSaveValue[apprecv_base_chan] = *recvChanPar_ptr[recvCHNum];

			recvVFOApply = true;
			recv_main();
			appRecvVFOSave(param);
			VfoChangeEnable = false;
			chan_enter_status = 0;
		}
	}
	else if(apprecv_peaklist[recvPeakListNum].lev != -300.0)
	{
		recvNewOBJ = false;
		VfoChangeEnable = true;

		recv_chg_ch_flag = true;
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;

		apprecv_base_chan = 0;
		apprecvSaveValue[apprecv_base_chan].center = apprecv_peaklist[recvPeakListNum].center;
		apprecvSaveValue[apprecv_base_chan].input_port = apprecv_peaklist[recvPeakListNum].port;



		recvVFOApply = true;
		recv_main();
		appRecvVFOSave(param);
		VfoChangeEnable = false;
		chan_enter_status = 0;
	}

	return 0;
}

static int MrToVFOB(void * param)
{
	if(chan_enter_status != 5)
	{
		if(recvChanPar_ptr[recvCHNum] != NULL)
		{
			recvNewOBJ = false;
			VfoChangeEnable = true;

			recv_chg_ch_flag = true;
			delresappfun.delappfun(param);
			delresappfun.delappfun = NULL;

			apprecv_base_chan = 1;
			apprecvSaveValue[apprecv_base_chan] = *recvChanPar_ptr[recvCHNum];

			recvVFOApply = true;
			recv_main();
			appRecvVFOSave(param);
			VfoChangeEnable = false;
			chan_enter_status = 0;
		}
	}
	else if(apprecv_peaklist[recvPeakListNum].lev != -300.0)
	{
		recvNewOBJ = false;
		VfoChangeEnable = true;

		recv_chg_ch_flag = true;
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;

		apprecv_base_chan = 1;
		apprecvSaveValue[apprecv_base_chan].center = apprecv_peaklist[recvPeakListNum].center;
		apprecvSaveValue[apprecv_base_chan].input_port = apprecv_peaklist[recvPeakListNum].port;

		recvVFOApply = true;
		recv_main();
		appRecvVFOSave(param);
		VfoChangeEnable = false;
		chan_enter_status = 0;
	}
	return 0;
}
void recvPeaklist_load_refreshCenterPort(void)
{
	if(apprecv_base_chan == 3)
	{
		apprecvSaveValue[apprecv_base_chan].center = apprecv_peaklist[recvPeakListNum].center;
//		appRecvSetFreqBandD(apprecvSaveValue[apprecv_base_chan].center);
		apprecvSaveValue[apprecv_base_chan].input_port = apprecv_peaklist[recvPeakListNum].port;
	}
}
static int MrToPeakList(void * param)
{
	if(apprecv_peaklist[recvPeakListNum].lev != -300.0)
	{
		recvNewOBJ = false;
		VfoChangeEnable = true;

		recv_chg_ch_flag = true;
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;

		apprecv_base_chan = 3;
		apprecvSaveValue[apprecv_base_chan].center = apprecv_peaklist[recvPeakListNum].center;
		appRecvSetFreqBandD(apprecvSaveValue[apprecv_base_chan].center);
		apprecvSaveValue[apprecv_base_chan].input_port = apprecv_peaklist[recvPeakListNum].port;
		snprintf(apprecvSaveValue[apprecv_base_chan].data_ID,5,"%d",recvPeakListNum);


		recvVFOApply = true;
		recv_main();
//		appRecvVFOSave(param);
		appRecvPeakListBut(param);
		VfoChangeEnable = false;
		chan_enter_status = 0;
	}
	return 0;
}
static int appRecvMainReadExit(void * param)
{
	appRecvCHMenu_exit(NULL);
//	appRecvVFOReadMenu(NULL);
	appRecvVFOSave(param);
	return 0;
}


static int appRecvMainReadPeakListExit(void * param)
{
	appRecvCHMenu_exit(NULL);
	recvMainMenu.button1->background_color_index = 0;
	recvMainMenu.button2->background_color_index = 0;
	appRecvPeakListBut(param);
	return 0;
}
static int appRecvPeakListLoad(void* param)
{
	recv_peaklist_load_init(apprecv_ch->ch_father_obj);
	return 0;
}
void appRecvPeakListLoad_backBut(void)
{
	appRecvMainRead_but(2);
}
static void appRecvMainRead_but(uint8_t style)
{
	recvMenuBasicSet_NULL();
	if(style == 2)
	{
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvMainReadPeakListExit);
		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_MRTOPeakList[str_recv.en_lan][APP_RECEIVER_NAME],MrToPeakList);
		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_MRTOVFOA[str_recv.en_lan][APP_RECEIVER_NAME],MrToVFOA);
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_MRTOVFOB[str_recv.en_lan][APP_RECEIVER_NAME],MrToVFOB);
		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_PeakListLoad[str_recv.en_lan][APP_RECEIVER_NAME],appRecvPeakListLoad);
//		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);

	}
	else
	{
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvMainReadExit);
		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_MRTOVFOA[str_recv.en_lan][APP_RECEIVER_NAME],MrToVFOA);
		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_MRTOVFOB[str_recv.en_lan][APP_RECEIVER_NAME],MrToVFOB);
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	}

	if(style == 0)
	{
		recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
				cfg_CHMenu_add,cfg_CHMenu_add,cfg_CHMenu_add,cfg_CHMenu_add);
		recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
				cfg_CHMenu_sub,cfg_CHMenu_sub,cfg_CHMenu_sub,cfg_CHMenu_sub);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,cfg_CHMenu_sub);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  cfg_CHMenu_add);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,MrToCH);
	}
	else if(style == 1 || style == 2)
	{
		recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
				cfg_CHMenu_add_peakList,cfg_CHMenu_add_peakList,cfg_CHMenu_add_peakList,cfg_CHMenu_add_peakList);
		recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
				cfg_CHMenu_sub_peakList,cfg_CHMenu_sub_peakList,cfg_CHMenu_sub_peakList,cfg_CHMenu_sub_peakList);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD, cfg_CHMenu_sub_peakList);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD, cfg_CHMenu_add_peakList );
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
	}

}
static int appRecv_CH_ReadMenu(void * param)
{
	recvReturnButtonColor();
	appRecvCHMenu_init();
	appRecvMainRead_but(0);
	recv_find_chan(param);
    char buf_index[20];
	recvfreqdes_refresh_oth(recvCHNum,buf_index);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,MrToCH);
	chan_enter_status = 2;
	return 0;
}
/************************************************************************
 *
 *
 *
 ****************************************************************************/
static int MrToCH(void * param)
{
	if(recvChanPar_ptr[recvCHNum] != NULL)
	{
		recvNewOBJ = false;
		VfoChangeEnable = true;

		recv_chg_ch_flag = true;
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;

		apprecv_base_chan = 2;
		apprecvSaveValue[apprecv_base_chan] = *recvChanPar_ptr[recvCHNum];

		recvVFOApply = true;
		recv_main();
		appRecvChanBut(param);
		VfoChangeEnable = false;
		chan_enter_status = 0;
	}
	return 0;
}



static void appRecvToCHMode(void)
{
	if(apprecv_base_chan == 2)
	{
		return;
	}
	void * param = NULL;
	recvNewOBJ = false;
	VfoChangeEnable = true;

	recv_chg_ch_flag = true;
	delresappfun.delappfun(param);
	delresappfun.delappfun = NULL;

	apprecv_base_chan = 2;
	recvCHNum = atoi(apprecvSaveValue[apprecv_base_chan].data_ID);


	recvVFOApply = true;
	recv_main();
	appRecvChanBut(param);
	VfoChangeEnable = false;
	chan_enter_status = 0;
}
int AppRecvCHAdd(void * param)
{
	static int  recvCHNum_temp;
	recvCHNum_temp = recvCHNum;
	uint16_t i = 0;
	for(i = 0;i<CHAN_NUM;i++)
	{
		if(recvCHNum < CHAN_NUM -1)
		{
			recvCHNum++;
		}
		else
		{
			recvCHNum = 0;
		}
		if(recvChanPar_ptr[recvCHNum] != NULL)
		{
			break;
		}
	}
	if( recvCHNum_temp == recvCHNum)
	{
		return 0;
	}
	recvCHNum_temp = recvCHNum;
	if(recvChanPar_ptr[recvCHNum] != NULL)
	{
		recvNewOBJ = false;
		VfoChangeEnable = true;

		recv_chg_ch_flag = true;
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;

		apprecv_base_chan = 2;
		apprecvSaveValue[apprecv_base_chan] = *recvChanPar_ptr[recvCHNum];

		recvVFOApply = true;
		recv_main();
		appRecvChanBut(param);
		VfoChangeEnable = false;
		chan_enter_status = 0;
	}
	return 0;
}
int AppRecvCHSub(void * param)
{
	static int  recvCHNum_temp;
	recvCHNum_temp = recvCHNum;
	uint16_t i = 0;
	for(i = 0;i<CHAN_NUM;i++)
	{
		if(recvCHNum > 0)
		{
			recvCHNum--;
		}
		else
		{
			recvCHNum = CHAN_NUM -1;
		}
		if(recvChanPar_ptr[recvCHNum] != NULL)
		{
			break;
		}
	}
	if( recvCHNum_temp == recvCHNum)
	{
		return 0;
	}
	recvCHNum_temp = recvCHNum;
	if(recvChanPar_ptr[recvCHNum] != NULL)
	{
		recvNewOBJ = false;
		VfoChangeEnable = true;

		recv_chg_ch_flag = true;
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;

		apprecv_base_chan = 2;
		apprecvSaveValue[apprecv_base_chan] = *recvChanPar_ptr[recvCHNum];


		recvVFOApply = true;
		recv_main();
		appRecvChanBut(param);
		VfoChangeEnable = false;
		chan_enter_status = 0;
	}
	return 0;
}
static int appRecvmainListExit(void * param)
{
	appRecvCHMenu_exit(param);
	return 0;
}

static void appRecvMainList_but(void)
{
	recvMenuBasicSet_NULL();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvmainListExit);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_save[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_save);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_delete[str_recv.en_lan][APP_RECEIVER_NAME],appRecvDel_msg);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_rename[str_recv.en_lan][APP_RECEIVER_NAME],appRecvCHRename);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_MRTOCH[str_recv.en_lan][APP_RECEIVER_NAME],MrToCH);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_CHMenu_add,cfg_CHMenu_add,cfg_CHMenu_add,cfg_CHMenu_add);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_CHMenu_sub,cfg_CHMenu_sub,cfg_CHMenu_sub,cfg_CHMenu_sub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,cfg_CHMenu_sub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  cfg_CHMenu_add);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,MrToCH);
}
static int appRecvChList(void * param)
{
	int now_num = recvCHNum;
	appRecvCHMenu_init();
	appRecvMainList_but();
	recv_find_chan(param);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,MrToCH);
	apprecv_ch->CH_Enter_flag = true;
	recvCHNum = now_num;
	char buf_index[20];
	recvfreqdes_refresh_oth(recvCHNum,buf_index);
	appRecvCHDescriRefresh();
	chan_enter_status = 3;
	return 0;
}
static int CHToVFOA(void * param)
{
	if(recvChanPar_ptr[recvCHNum] != NULL)
	{
		recvNewOBJ = false;
		VfoChangeEnable = true;

		recv_chg_ch_flag = true;
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;

		apprecv_base_chan = 0;
		apprecvSaveValue[apprecv_base_chan] = apprecvSaveValue[2];

		recvVFOApply = true;
		recv_main();
		appRecvChanBut(param);
		VfoChangeEnable = false;
		AppRecvVFOButMenu();
		chan_enter_status = 0;
	}
	else
	{
		cfg_out_point(cp_recv_Invalid[str_recv.en_lan][APP_RECEIVER_NAME],40,1);
	}
	return 0;
}

static int CHToVFOB(void * param)
{
	if(recvChanPar_ptr[recvCHNum] != NULL)
	{
		recvNewOBJ = false;
		VfoChangeEnable = true;

		recv_chg_ch_flag = true;
		delresappfun.delappfun(param);
		delresappfun.delappfun = NULL;

		apprecv_base_chan = 1;
		apprecvSaveValue[apprecv_base_chan] = apprecvSaveValue[2];

		recvVFOApply = true;
		recv_main();
		appRecvChanBut(param);
		VfoChangeEnable = false;
		AppRecvVFOButMenu();
		chan_enter_status = 0;
	}
	else
	{
		cfg_out_point(cp_recv_Invalid[str_recv.en_lan][APP_RECEIVER_NAME],40,1);
	}
	return 0;
}

typedef struct{
lv_obj_t * ch_msgbcktop_obj;
lv_obj_t * ch_msgtoptxt_obj;
lv_obj_t * ch_msgbck_obj;
lv_obj_t * ch_msgtxt_obj;
lv_style_t top_style;
lv_style_t ch_pageTop_style;
lv_style_t txtbkrd_style;
}apprecv_CHToSave_t;

apprecv_CHToSave_t * apprecv_CHToSave = NULL;

int RecvVFOCHToSave_Exit(void * param)
{
	if(apprecv_CHToSave != NULL)
	{
		lv_obj_del(apprecv_CHToSave->ch_msgbcktop_obj);
		lv_obj_del(apprecv_CHToSave->ch_msgbck_obj);
		apprecv_CHToSave->ch_msgbcktop_obj = NULL;
		apprecv_CHToSave->ch_msgbck_obj = NULL;
		free(apprecv_CHToSave);
		apprecv_CHToSave = NULL;
		appRecvChanBut(param);
	}
	return 0;
}
static int CHTosave_OK(void * param)
{
	apprecvSyncAutoMarkerFlag();
	int ID = atoi(apprecvSaveValue[2].data_ID);
	if(recvChanPar_ptr[ID] != NULL)
	{
		*recvChanPar_ptr[ID] = apprecvSaveValue[apprecv_base_chan];
//		snprintf(recvChanPar_ptr[ID]->data_ID,5,"%d",ID);
	}
	else
	{
		recvChanPar_ptr[ID] = (apprecvSaveValue_t *)malloc(sizeof(apprecvSaveValue_t));
		memset(recvChanPar_ptr[ID],0,sizeof(apprecvSaveValue_t));
		*recvChanPar_ptr[ID] = apprecvSaveValue[apprecv_base_chan];
//		snprintf(recvChanPar_ptr[ID]->data_ID,5,"%d",ID);
	}
	recv_set_save_config(recvShutDownSave,0);//
	cfg_out_point(cp_recv_savemsg[str_recv.en_lan][APP_RECEIVER_NAME],20,1);
	RecvVFOCHToSave_Exit(param);
	return 0;
}


static int CHToSaveAs(void * param)
{
	recv_list_save_as_flag = true;
	RecvVFOCHToSave_Exit(param);
	appRecv_CH_SaveMenu(param);
	chan_enter_status = 4;
	return 0;
}
static void intCHToSave_Msg(void)
{
	if(apprecv_CHToSave == NULL)
	{
		apprecv_CHToSave = (apprecv_CHToSave_t *)malloc(sizeof(apprecv_CHToSave_t));
		memset(apprecv_CHToSave,0,sizeof(apprecv_CHToSave_t));

		lv_style_copy(&apprecv_CHToSave->ch_pageTop_style, &lv_style_pretty);
		apprecv_CHToSave->ch_pageTop_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
		apprecv_CHToSave->ch_pageTop_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
		apprecv_CHToSave->ch_pageTop_style.text.letter_space = 2;
		apprecv_CHToSave->ch_pageTop_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	//	apprecv_CHToSave->ch_pageTop_style.line.width = 1;
	//	apprecv_CHToSave->ch_pageTop_style.body.empty = false;
		apprecv_CHToSave->ch_pageTop_style.body.border.width = 0;
		apprecv_CHToSave->ch_pageTop_style.body.padding.hor = 0;
		apprecv_CHToSave->ch_pageTop_style.body.padding.ver = 0;
		apprecv_CHToSave->ch_pageTop_style.body.radius = 0;

		lv_style_copy(&apprecv_CHToSave->top_style, &lv_style_btn_rel);
		apprecv_CHToSave->top_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
		apprecv_CHToSave->top_style.body.grad_color = LV_COLOR_MAKE(0x10, 0x4E, 0x8B);
		apprecv_CHToSave->top_style.body.main_color = LV_COLOR_MAKE(0x6C, 0xA6, 0xCD);

		//创建风格,文本背景,淡青色
		lv_style_copy(&apprecv_CHToSave->txtbkrd_style, &lv_style_plain);
		apprecv_CHToSave->txtbkrd_style.body.grad_color = LV_COLOR_TEAL;
		apprecv_CHToSave->txtbkrd_style.body.main_color = LV_COLOR_TEAL;
		apprecv_CHToSave->txtbkrd_style.text.color = LV_COLOR_MAKE(0xFF, 0x00, 0x00);
		apprecv_CHToSave->txtbkrd_style.text.font = &kcfont30_genp;

		apprecv_CHToSave->ch_msgbcktop_obj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
		lv_obj_set_style(apprecv_CHToSave->ch_msgbcktop_obj, &apprecv_CHToSave->ch_pageTop_style);
		lv_obj_set_size(apprecv_CHToSave->ch_msgbcktop_obj, 800, 30);
		lv_obj_set_pos(apprecv_CHToSave->ch_msgbcktop_obj,0,290);

		apprecv_CHToSave->ch_msgtoptxt_obj = lv_label_create(apprecv_CHToSave->ch_msgbcktop_obj,NULL);
		lv_obj_set_style(apprecv_CHToSave->ch_msgtoptxt_obj, &apprecv_CHToSave->top_style);
		lv_obj_set_pos(apprecv_CHToSave->ch_msgtoptxt_obj,10,3);
		lv_label_set_text(apprecv_CHToSave->ch_msgtoptxt_obj,cp_recv_msg[str_recv.en_lan][APP_RECEIVER_NAME]);

		apprecv_CHToSave->ch_msgbck_obj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
		lv_obj_set_style(apprecv_CHToSave->ch_msgbck_obj, &lv_style_plain);
		lv_obj_set_size(apprecv_CHToSave->ch_msgbck_obj, 800, 100);
		lv_obj_set_pos(apprecv_CHToSave->ch_msgbck_obj,0,320);

		apprecv_CHToSave->ch_msgtxt_obj = lv_label_create(apprecv_CHToSave->ch_msgbck_obj,NULL);
		lv_obj_set_style(apprecv_CHToSave->ch_msgtxt_obj, &apprecv_CHToSave->txtbkrd_style);
		lv_obj_set_pos(apprecv_CHToSave->ch_msgtxt_obj,10,10);
		lv_label_set_text(apprecv_CHToSave->ch_msgtxt_obj,cp_recv_save_msg[str_recv.en_lan][APP_RECEIVER_NAME]);
	}

	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],RecvVFOCHToSave_Exit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OK[str_recv.en_lan][APP_RECEIVER_NAME],CHTosave_OK);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_SaveAs[str_recv.en_lan][APP_RECEIVER_NAME],CHToSaveAs);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
}


static int CHToSave(void * param)
{
	int ID = atoi(apprecvSaveValue[2].data_ID);
	if(recvChanPar_ptr[ID] == NULL)
	{
		CHTosave_OK(param);
		return 0;
	}
	intCHToSave_Msg();

	return 0;
}
extern int recvEncodeUpAddCommon(void * param);
extern int recvEncodeUpSubCommon(void * param);
static int appRecvChanBut(void * param)
{
	recvReturnButtonColor();
	recvMenuBasicSet();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvVfoExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_chanList[str_recv.en_lan][APP_RECEIVER_NAME],appRecvChList);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_CHTOVFOA[str_recv.en_lan][APP_RECEIVER_NAME],CHToVFOA);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_CHTOVFOB[str_recv.en_lan][APP_RECEIVER_NAME],CHToVFOB);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_save[str_recv.en_lan][APP_RECEIVER_NAME],CHToSave);

	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvEncodeUpAddCommon,recvEncodeUpAddCommon,recvEncodeUpAddCommon,recvEncodeUpAddCommon);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvEncodeUpSubCommon,recvEncodeUpSubCommon,recvEncodeUpSubCommon,recvEncodeUpSubCommon);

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
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvEncodeUpAddCommon);
	}

	if(apprecv_base_chan > 1)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_front,KEY_ENCODER_USER_FORWARD,recvEncodeUpSubCommon);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_front,KEY_ENCODER_USER_BACKWARD,  recvEncodeUpAddCommon);
	}

	return 0;
}
void recvLeaveReturnVFOlist(void)
{
	appRecvChList(NULL);
}

void recvLeaveReturnVFOlistCHSaveAs(void)
{
	CHToSave(NULL);
	CHToSaveAs(NULL);
}
int appRecvChannel(void * param)
{
	appRecvToCHMode();
	appRecvChanBut(param);
	return 0;
}


void Exit_Chan(void)
{
	if(apprecv_ch != NULL)
	{
		lv_obj_del(apprecv_ch->ch_father_obj);
		recv_peaklist_bck_obj = NULL;
		free(apprecv_ch);
		apprecv_ch = NULL;
		apprecv_leaveStr.vfo_status = 0;//清空保存的界面(VFO)
	}
	if(PubEnterStr != NULL)
	{
		free(PubEnterStr);
		PubEnterStr = NULL;
	}
}

void Exit_chan_mode_fun(void)
{
	if(apprecv_ch != NULL)
	{
		recvMenuBasicSet();
	}
	Exit_Chan();
}


uint8_t apprecv_getVFOchanEnterMode(void)
{
	return chan_enter_status;
}
void apprecv_ClearVFOchanEnterMode(void)
{
	chan_enter_status = 0;
}
void apprecv_VFO_GotoTheIndex(void)
{
	char buf_index[20];
	recvfreqdes_refresh_oth(recvCHNum,buf_index);
	appRecvCHDescriRefresh();
}

/*********************************
 *
 *
 * 峰值列表快速切换
 ************************************/
extern int recvInitButtonMore(void *param);
static int appRecvPeakListExit(void * param)
{
	recvInitButton();
//	recvInitButtonMore(param);
//	recvInitButtonMore(param);
	return 0;
}
static void PeakListToVFO(uint8_t chan)
{
	void * param = NULL;
	recvNewOBJ = false;
	VfoChangeEnable = true;
	apprecv_base_chan = chan;

	delresappfun.delappfun(param);
	delresappfun.delappfun = NULL;

	apprecvSaveValue[apprecv_base_chan] = apprecvSaveValue[3];
	recv_chg_ch_flag = true;

	recvVFOApply = true;
	recv_main();
	appRecvChanBut(param);
	VfoChangeEnable = false;
	AppRecvVFOButMenu();
	chan_enter_status = 0;
}
static int PeakListToVFOA(void * param)
{
	PeakListToVFO(0);
	return 0;
}
static int PeakListToVFOB(void * param)
{
	PeakListToVFO(1);
	return 0;
}
static int PeakListReadList(void * param)
{
	recvReturnButtonColor();
	appRecvCHMenu_initObj(1);
	create_page_bkrd(1);
	appRecvMainRead_but(2);
	recv_find_chan(param);
	char buf_index[20];
	recvFreqDesPeakList_refresh_oth(recvPeakListNum,buf_index);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
	recvDesPeakListDescrp_init();
	chan_enter_status = 5;
	return 0;
}

static int appRecvPeakListSaveAs(void * param)
{
	recv_Peaklist_save_as_flag = true;
	appRecv_CH_SaveMenu(param);
	chan_enter_status = 6;
	return 0;
}

static int appRecvPeakListBut(void * param)
{
	recvReturnButtonColor();
	recvMenuBasicSet();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvPeakListExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_ReadPeakList[str_recv.en_lan][APP_RECEIVER_NAME],PeakListReadList);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_CHTOVFOA[str_recv.en_lan][APP_RECEIVER_NAME],PeakListToVFOA);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_CHTOVFOB[str_recv.en_lan][APP_RECEIVER_NAME],PeakListToVFOB);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_SaveAs[str_recv.en_lan][APP_RECEIVER_NAME],appRecvPeakListSaveAs);

	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvEncodeUpAddCommon,recvEncodeUpAddCommon,recvEncodeUpAddCommon,recvEncodeUpAddCommon);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvEncodeUpSubCommon,recvEncodeUpSubCommon,recvEncodeUpSubCommon,recvEncodeUpSubCommon);
//	printf_str("apprecv_base_chan = %d\n",apprecv_base_chan);
	if(apprecv_base_chan == 2)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,AppRecvCHSub);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  AppRecvCHAdd);
	}
	else if(apprecv_base_chan == 3)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,AppRecvPeakListSub);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,AppRecvPeakListAdd);
	}
	else
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvEncodeUpSubCommon);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvEncodeUpAddCommon);
	}

	if(apprecv_base_chan > 1)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_front,KEY_ENCODER_USER_FORWARD,recvEncodeUpSubCommon);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_front,KEY_ENCODER_USER_BACKWARD,  recvEncodeUpAddCommon);
	}
	return 0;
}
void recvRefreshPeakListChanDPram(void)
{
	if(apprecv_base_chan == 3)
	{
//		printf_str("recvPeakListNum = %d\n",recvPeakListNum);
		if(apprecv_peaklist[recvPeakListNum].lev != -300.0)
		{
			apprecvSaveValue[apprecv_base_chan].center = apprecv_peaklist[recvPeakListNum].center;
	//		printf_str("apprecv_peaklist[i].center = %f\n",apprecvSaveValue[apprecv_base_chan].center);
			extern void appRecvOldChan2_init(double freq_center);
			appRecvOldChan2_init(apprecvSaveValue[apprecv_base_chan].center);
			appRecvSetFreqBandD(apprecvSaveValue[apprecv_base_chan].center);

			apprecvSaveValue[apprecv_base_chan].input_port = apprecv_peaklist[recvPeakListNum].port;
		}
//		printf_str("recvPeakListNum = %d\n",recvPeakListNum);
	}
}

static void appRecvToPeakListMode(void)
{
	if(apprecv_base_chan == 3)
	{
		return;
	}
	void * param = NULL;
	recvNewOBJ = false;
	VfoChangeEnable = true;

	recv_chg_ch_flag = true;
	delresappfun.delappfun(param);
	delresappfun.delappfun = NULL;

	apprecv_base_chan = 3;
//	extern const apprecvSaveValue_t recvStrDefaultPara;
//	apprecvSaveValue[apprecv_base_chan] = recvStrDefaultPara;
	recvPeakListNum = atoi(apprecvSaveValue[apprecv_base_chan].data_ID);
//	printf_str("apprecvSaveValue[apprecv_base_chan] = %s\n",apprecvSaveValue[apprecv_base_chan].data_name);
	if(apprecv_peaklist[recvPeakListNum].lev != -300.0)
	{
		apprecvSaveValue[apprecv_base_chan].center = apprecv_peaklist[recvPeakListNum].center;
//		printf_str("apprecv_peaklist[i].center = %f\n",apprecvSaveValue[apprecv_base_chan].center);
		appRecvSetFreqBandD(apprecvSaveValue[apprecv_base_chan].center);
		apprecvSaveValue[apprecv_base_chan].input_port = apprecv_peaklist[recvPeakListNum].port;
	}


	recvVFOApply = true;
	recv_main();
	appRecvPeakListBut(param);
	VfoChangeEnable = false;
	chan_enter_status = 0;
}
int appRecvReturnNumPeakList(void)
{
	return recvPeakListNum;
}
int appRecvPeakList(void * param)
{
	appRecvToPeakListMode();

	appRecvPeakListBut(param);
	return 0;
}
extern bool recv_change_peakList_not_use_old_demod_freq;
int AppRecvPeakListAdd(void * param)
{
//	printf_str("enter peakLIstAdd...\n");
	static int  recvPeakListNum_temp;
	recvPeakListNum_temp = recvPeakListNum;
	uint16_t i = 0;
	for(i = 0;i<PEAKLIST_NUM;i++)
	{
		if(recvPeakListNum < PEAKLIST_NUM -1)
		{
			recvPeakListNum++;
		}
		else
		{
			recvPeakListNum = 0;
		}
		if(apprecv_peaklist[recvPeakListNum].lev != -300.0)
		{
			break;
		}
	}
	if(recvPeakListNum_temp == recvPeakListNum)
	{
		return 0;
	}
	recvPeakListNum_temp = recvPeakListNum;
	MrToPeakList(param);
	recv_change_peakList_not_use_old_demod_freq = true;
	//appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);
	return 0;
}
int AppRecvPeakListSub(void * param)
{
//	printf_str("enter peakListSub...\n");
	static int  recvPeakListNum_temp;
	recvPeakListNum_temp = recvPeakListNum;
	uint16_t i = 0;
	for(i = 0;i<PEAKLIST_NUM;i++)
	{
		if(recvPeakListNum > 0)
		{
			recvPeakListNum--;
		}
		else
		{
			recvPeakListNum = PEAKLIST_NUM -1;
		}
		if(apprecv_peaklist[recvPeakListNum].lev != -300.0)
		{
			break;
		}
	}
	if( recvPeakListNum_temp == recvPeakListNum)
	{
		return 0;
	}
	recvPeakListNum_temp = recvPeakListNum;
	MrToPeakList(param);
	recv_change_peakList_not_use_old_demod_freq = true;
	//appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);
	return 0;
}

void recvLeaveReturnPeaklistSaveAs(void)
{
	appRecvPeakListSaveAs(NULL);
}
