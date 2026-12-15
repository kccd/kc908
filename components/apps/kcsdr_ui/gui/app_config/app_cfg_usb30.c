//#include "app_cfg_sys_abt.h"

#include "../app_interface/app_interface_config.h"
#include "app_config.h"
#include "app_cfg_common.h"
#include "../common/statusBar.h"
typedef struct{
lv_style_t win_top_style;
lv_style_t win_cnt_style;

lv_obj_t * win_topBck_obj;
lv_obj_t * win_topLab_obj;

lv_obj_t * win_cntBck_obj;
lv_obj_t * win_cntLab_obj;
lv_obj_t * win_cnt_ip_addr_obj;
}Usb30_str_t;
static Usb30_str_t  *Usb30_str = NULL;
static void Usb30_WinCreate(lv_obj_t *father_obj,uint8_t style);

static uint16_t cfgGetUsb30WaitCnt = 0;
static uint8_t cfgUsb30WinStatus = 0;//0->默认无窗口，1->已经把窗口打开

static warnStr warn_cfgUsb30Status =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};
static void cfgUsb30OutMessage(char * txt,int beep_type)
{
	strfunc_statusBar.warn_on(&warn_cfgUsb30Status, txt);
	itf_beep_sound(beep_type);
}

static void Usb30win_exit(void)
{
	if(Usb30_str != NULL)
	{
		lv_obj_del(Usb30_str->win_topBck_obj);
		lv_obj_del(Usb30_str->win_cntBck_obj);
		free(Usb30_str);
		Usb30_str = NULL;
	}
}
extern void cfg_Usb30ChgAllBut(uint8_t style);
extern void cfg_Usb30ReturnAllBut(void);
//static uint8_t usb30_is_needWin = 0;
static void cfgUsb30DealFun(uint8_t style)
{
	if(style == 0)
	{
		if(cfgUsb30WinStatus == 1)//退出弹窗
		{
			cfgUsb30WinStatus = 0;
			itf_SetUsb30LocalMode();
			Usb30win_exit();
			cfg_Usb30ReturnAllBut();
			extern void cfg_return_shift_fun(void);
			cfg_return_shift_fun();
		}
	}
	else if(style == 1)
	{
		if(cfgUsb30WinStatus == 0)//进入弹窗
		{
			cfgUsb30WinStatus = 1;
			Usb30_WinCreate(lv_scr_act(),0);
			cfgUsb30OutMessage(config_cp_lan_remoteMode[str_config.en_lan][APP_CONFIG_NAME],1);
			cfg_Usb30ChgAllBut(0);
		}
	}
	else if(style == 3)
	{
		if(cfgUsb30WinStatus == 0)//进入弹窗
		{
			cfgUsb30WinStatus = 1;
			Usb30_WinCreate(lv_scr_act(),3);
//			cfgUsb30OutMessage(config_cp_lan_remoteMode[str_config.en_lan][APP_CONFIG_NAME],1);
			cfg_Usb30ChgAllBut(2);
		}
	}
}


static void Usb30WinTxtRefresh(uint8_t style)
{
	if(Usb30_str == NULL)return;



	if(style == 0)
	{
		lv_label_set_text(Usb30_str->win_topLab_obj,config_cp_lan_remoteMode[str_config.en_lan][APP_CONFIG_NAME]);
		lv_label_set_text(Usb30_str->win_cntLab_obj,config_cp_lan_remoteModeMsg[str_config.en_lan][APP_CONFIG_NAME]);
	}

//	else if(style == 1)
//	{
//		lv_label_set_text(Usb30_str->win_topLab_obj,"Open Usb3.0");
//		lv_label_set_text(Usb30_str->win_cntLab_obj,"Open Usb3.0");
//	}
//	else if(style == 2)
//	{
//		lv_label_set_text(Usb30_str->win_topLab_obj,"Open Usb3.0");
//		lv_label_set_text(Usb30_str->win_cntLab_obj,"Open Usb3.0 Failed!");
//	}

	else if(style == 3)
	{
		lv_label_set_text(Usb30_str->win_topLab_obj,config_cp_lan_remoteMode[str_config.en_lan][APP_CONFIG_NAME]);
		lv_label_set_text(Usb30_str->win_cntLab_obj,config_cp_lan_remoteWait[str_config.en_lan][APP_CONFIG_NAME]);
	}

//	char *ip_addr = itf_GetUsb30_IP_addr();
//
//	if(ip_addr != NULL)
//	{
//		lv_label_set_text(Usb30_str->win_cnt_ip_addr_obj,ip_addr);
//		lv_obj_set_pos(Usb30_str->win_cnt_ip_addr_obj,10,40);
//		lv_obj_set_hidden(Usb30_str->win_cnt_ip_addr_obj,false);
//	}
//	else
//	{
//		lv_obj_set_hidden(Usb30_str->win_cnt_ip_addr_obj,true);
//	}
//
//	lv_obj_set_pos(Usb30_str->win_topLab_obj,10,3);
//	lv_obj_set_pos(Usb30_str->win_cntLab_obj,10,10);
}

static void Usb30_WinCreate(lv_obj_t *father_obj ,uint8_t style)
{
	if(Usb30_str == NULL)
	{
		Usb30_str = (Usb30_str_t*)malloc(sizeof(Usb30_str_t));
		memset(Usb30_str, 0, sizeof(Usb30_str_t));
	}
	lv_style_copy(&Usb30_str->win_top_style, &lv_style_pretty);
	Usb30_str->win_top_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	Usb30_str->win_top_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	Usb30_str->win_top_style.text.letter_space = 2;
	Usb30_str->win_top_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	Usb30_str->win_top_style.body.border.width = 0;
	Usb30_str->win_top_style.body.padding.hor = 0;
	Usb30_str->win_top_style.body.padding.ver = 0;
	Usb30_str->win_top_style.body.radius = 0;

	lv_style_copy(&Usb30_str->win_cnt_style, &Usb30_str->win_top_style);
	Usb30_str->win_cnt_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);

	Usb30_str->win_topBck_obj = lv_obj_create(father_obj,NULL);
	lv_obj_set_style(Usb30_str->win_topBck_obj, &Usb30_str->win_top_style);
	lv_obj_set_size(Usb30_str->win_topBck_obj, 800, 30);
	lv_obj_set_pos(Usb30_str->win_topBck_obj,0,290);

	Usb30_str->win_cntBck_obj = lv_obj_create(father_obj,NULL);
	lv_obj_set_style(Usb30_str->win_cntBck_obj, &lv_style_plain);
	lv_obj_set_size(Usb30_str->win_cntBck_obj, 800, 420 - 260 -30);
	lv_obj_set_pos(Usb30_str->win_cntBck_obj,0,320);

	Usb30_str->win_topLab_obj = lv_label_create(Usb30_str->win_topBck_obj,NULL);
	lv_obj_set_style(Usb30_str->win_topLab_obj, &Usb30_str->win_top_style);

	Usb30_str->win_cntLab_obj = lv_label_create(Usb30_str->win_cntBck_obj,NULL);
	lv_obj_set_style(Usb30_str->win_cntLab_obj, &Usb30_str->win_cnt_style);

	Usb30_str->win_cnt_ip_addr_obj = lv_label_create(Usb30_str->win_topBck_obj,NULL);
	lv_obj_set_style(Usb30_str->win_cnt_ip_addr_obj, &Usb30_str->win_top_style);
	lv_obj_set_hidden(Usb30_str->win_cnt_ip_addr_obj,true);

	Usb30WinTxtRefresh(style);

	lv_obj_set_pos(Usb30_str->win_topLab_obj,10,3);
	lv_obj_set_pos(Usb30_str->win_cntLab_obj,10,10);
	lv_obj_align(Usb30_str->win_cnt_ip_addr_obj,Usb30_str->win_topLab_obj ,LV_ALIGN_OUT_RIGHT_MID,10,0);

	int enum_data=0;
	runstopfun(&enum_data);
}


extern void cfg_Usb30ChgAllButOnlyChg(uint8_t style);
int cfg_Usb30ButFunOpen(void * param)
{
	itf_SetUsb30RemoteOpen();
	cfg_Usb30ChgAllButOnlyChg(3);
	Usb30WinTxtRefresh(3);
	return 0;
}


static bool EnterConnetFalse = false;
static void cfg_usb30ChgShiftFunClear(void)
{
	extern __modebasicparamset modebasicparamset;
	modebasicparamset.Modu.shiftfunc = NULL;
}
int cfg_Usb30ButFunDisconnect(void * param)
{
	extern void clear_but_onlyFormodebasicparamset(void);
	clear_but_onlyFormodebasicparamset();
	itf_SetUsb30LocalMode();
	EnterConnetFalse = false;
	cfgUsb30DealFun(0);
	itf_SetUsb30RemoteClose();
	cfg_usb30ChgShiftFunClear();
	return 0;
}
int cfg_usb30BufFunOpenBack(void * param)
{
	extern void clear_but_onlyFormodebasicparamset(void);
	clear_but_onlyFormodebasicparamset();
	cfgUsb30DealFun(0);
	itf_SetUsb30RemoteClose();
	cfg_usb30ChgShiftFunClear();
	return 0;
}

int cfg_usb30ButFunReturnLocalForShift(void * param)
{
//	printf_str("enter usb30 shift fun \n");
	if(EnterConnetFalse == true)
	{
		cfg_Usb30ButFunDisconnect(param);
	}
	else
	{
		cfg_usb30BufFunOpenBack(param);
	}
	return 0;
}
static void cfg_usb30ChgShiftFun(void)
{
//	printf_str("enter usb30 shift fun \n");
	extern void return_but_onlyFormodebasicparamset(void);
	return_but_onlyFormodebasicparamset();
	extern __modebasicparamset modebasicparamset;
	modebasicparamset.Modu.shiftfunc = cfg_usb30ButFunReturnLocalForShift;
}

void cfg_sys_remote(void)
{
	cfgUsb30DealFun(3);
	cfg_Usb30ButFunOpen(NULL);
	cfg_usb30ChgShiftFun();
}

void cfgGetUsb30Status(void)
{
	if(Usb30_str == NULL)return;
	if(cfgGetUsb30WaitCnt < 10)//0.5秒
	{
		cfgGetUsb30WaitCnt++;
	}
	else
	{
		uint8_t style = itf_GetUsb30Status();
		if(style == 1)
		{
			if(Usb30_str == NULL)return;
			EnterConnetFalse = true;
			cfg_Usb30ChgAllButOnlyChg(0);
			Usb30WinTxtRefresh(0);
		}
		else
		{
			if(EnterConnetFalse == true)
			{
				EnterConnetFalse = false;
				cfg_Usb30ChgAllButOnlyChg(3);
				Usb30WinTxtRefresh(3);
//				cfgUsb30DealFun(0);
			}
		}
		char *ip_addr = itf_GetUsb30_IP_addr();

		if(ip_addr != NULL)
		{
			lv_label_set_text(Usb30_str->win_cnt_ip_addr_obj,ip_addr);
//			lv_obj_set_pos(Usb30_str->win_cnt_ip_addr_obj,10,40);
			lv_obj_align(Usb30_str->win_cnt_ip_addr_obj,Usb30_str->win_topLab_obj ,LV_ALIGN_OUT_RIGHT_MID,10,0);
			lv_obj_set_hidden(Usb30_str->win_cnt_ip_addr_obj,false);
		}
		else
		{
			lv_obj_set_hidden(Usb30_str->win_cnt_ip_addr_obj,true);
		}

		lv_obj_set_pos(Usb30_str->win_topLab_obj,10,3);
		lv_obj_set_pos(Usb30_str->win_cntLab_obj,10,10);

		cfgGetUsb30WaitCnt = 0;
	}
}

