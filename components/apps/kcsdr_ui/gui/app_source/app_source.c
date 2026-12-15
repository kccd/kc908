/*
 * app_source.c
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */
#include "app_source.h"
#include "../app_config/app_config.h"
#include <stdio.h>
#include "app_source_basic.h"
#include "app_src_common.h"
#include "../common/num_key.h"
#include "./src_iq_read/src_iq_rd_extern.h"
extern int runstopfun(void *parm);//

sourceStr str_source ;
extern str_delresapp delresappfun;
__strdigitalbatton srcDgtBtn;
__configmenubar srcMainMenu;
configmenugroupnode Str_srcMainMenuVFO;
/*******定义RF/CF AF MODU LEV 四个按钮**************/
extern __modebasicparamset modebasicparamset;

/**
 * @brief app_config language
 */

static const char *cp_lan[LANGUAGE_COUNT][APP_SOURCE_LAN_COUNT] =
{
	/// English
	{"Source"},
	/// Chinese simplified
	{"信号源"},
	/// Chinese traditional
	{"--"},
};


src_init_str_t *src_init_str = NULL;
app_sourceFuncStr strfunc_app_source;
static menuStr str_modeMenu;

int source_init(void * param);
static bool source_exit(void *param);
static void srcbtnRamInit(__configmenubar* menu);
static void srcinitbutton_t(void);
static int srcMenuBar(void * param);


static void app_source_disInit(void)
{
	str_source.en_theme = strfunc_app_config.getTheme();
	str_source.en_lan = strfunc_app_config.getLanguage();
	userrunmode(cp_lan[str_source.en_lan][APP_SOURCE_NAME]);
}
static void app_source_menuInit(void)
{
	str_modeMenu.func = source_init;
	str_modeMenu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_modeMenu.pi8_text = cp_lan[str_source.en_lan][APP_SOURCE_NAME];
}

void app_src_top_menu_lan_update(void)
{
	str_source.en_theme = strfunc_app_config.getTheme();
	str_source.en_lan = strfunc_app_config.getLanguage();
	str_modeMenu.pi8_text = cp_lan[str_source.en_lan][APP_SOURCE_NAME];
}

static void app_src_father_bck_crt(void)
{
	src_init_str->app_src_father_obj=lv_obj_create(lv_scr_act(), NULL);//创建背景
	lv_obj_set_size(src_init_str->app_src_father_obj, 800, 420);
	lv_obj_set_pos(src_init_str->app_src_father_obj,0,30);

	lv_style_copy(&src_init_str->app_src_father_obj_style, &lv_style_plain);
	src_init_str->app_src_father_obj_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	src_init_str->app_src_father_obj_style.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	src_init_str->app_src_father_obj_style.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	lv_obj_set_style(src_init_str->app_src_father_obj, &src_init_str->app_src_father_obj_style);
}
static bool srcTaskFlag = false;
extern void srcInitItf(void);
static void app_source_main(void *parameter)
{
	srcMenuBar(NULL);
	RunFlag* flag = (RunFlag*)parameter;
	if(*flag == RUN)
	{
		if(srcTaskFlag == false)
		{
			srcTaskFlag = true;
			itf_src_runStop(1);
			srcInitItf();
		}
		if(srcSaveVal.demodMode == Src_Demod_IQ)
		src_iq_rd_send_disp_refresh();
	}
	else if(*flag == TIMEOUT)
	{
		if(srcTaskFlag == true)
		{
			srcTaskFlag = false;
			itf_src_runStop(0);
		}
	}
	else
	{
		appCfg_powerOff();
	}
}
extern str_status_port * status_port;
str_status_port src_status_port1={
		{
			false,
			true
		},
		{
			false,
			false
		},
	};
void init_src_port_status(void)
{
	if(get_ct_ver_rf_status() == RB_V_4G  || get_ct_ver_rf_status() == RB_V_43G)
	{
		srcSaveVal.OutPort = PORT1;
	}

	if(srcSaveVal.OutPort == PORT1)
	{
		src_status_port1.P1.RX = false;
		src_status_port1.P1.TX = true;
		src_status_port1.P2.RX = false;
		src_status_port1.P2.TX = false;
	}
	else
	{
		src_status_port1.P1.RX = false;
		src_status_port1.P1.TX = false;
		src_status_port1.P2.RX = false;
		src_status_port1.P2.TX = true;
	}

//	if(get_ct_ver_rf_status() == RB_V_4G)
//	{
//		src_status_port1.P1.RX = false;
//		src_status_port1.P1.TX = true;
//		src_status_port1.P2.RX = false;
//		src_status_port1.P2.TX = false;
//	}

	status_port = &src_status_port1;
	itf_src_SwitchPort(srcSaveVal.OutPort);
}
void srcStopFun(void)
{
	int enum_data=0;
	runstopfun(&enum_data);
	itf_src_runStop(0);
}
void src_run_set(void)
{
	int enum_data=1;
	runstopfun(&enum_data);
	itf_src_runStop(1);
}
static void Src_mode_init(void);
extern void src_bsc_init(void);

extern void srcReturnButtonColor(void);
extern void srcEncodeUpCommonInit(void);
extern void srcEcdUpCommonClearStyle(void);
extern void srcReturnOldLeaveMode(void);
extern int encode_down_exit(void * param);
static bool srcNewOBJ = false;
extern uint8_t srcModuExitFlag;
int source_init(void * param)
{
	if(srcNewOBJ == true)
	{
		strfunc_menuBar.changeHead((struct list_head *)&srcMainMenu.phead,MENU_LEV3);
		pubNumKey_enter_exit();
		srcinitbutton_t();
		SrcMenuBasicSet();
		srcReturnButtonColor();
		srcEcdUpCommonClearStyle();
		srcEncodeUpCommonInit();
		srcModuExitFlag = 0;
		return 0;
	}
	if(src_load_IQ_flag == false)
	{
		itf_set_src_enter(true);
		src_load_IQ_status_flag = false;
	}

//	printf_str("enter src");
//	return 0;
#ifdef USE_FAST_EXIT
	if(CUR_UI_STATUS == SOURCE)
	{
		strfunc_menuBar.changeHead((struct list_head *)&srcMainMenu.phead,MENU_LEV3);
	   return 0;
	}
#endif

#ifdef USE_FAST_EXIT
	if((delresappfun.delappfun != NULL) && (delresappfun.delappfun != source_exit))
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
	srcNewOBJ = true;
	app_source_disInit();


	if(src_init_str == NULL)
	{
		src_init_str = (src_init_str_t *)malloc(sizeof(src_init_str_t));
		memset(src_init_str, 0, sizeof(src_init_str_t));
	}

	app_src_father_bck_crt();
	init_src_port_status();

	extern UI_STATUS CUR_UI_STATUS;
	CUR_UI_STATUS = SOURCE;
	delresappfun.delappfun = source_exit;
	delresappfun.restorefun = (void *)source_init;

	srcStopFun();

	srcbtnRamInit(&srcMainMenu);
	srcinitbutton_t();
	SrcMenuBasicSet();

	src_bsc_init();
	srcInitItf();

	Src_mode_init();
	encode_down_exit(NULL);
	extern int srcSwitchPort(void * param);
	extern void SetShiftModefun(int (*fun)(void*));
	SetShiftModefun(srcSwitchPort);
	strfunc_appBar.app_func_set((int(*)(void* par))app_source_main);

	srcReturnOldLeaveMode();
	cfg_userRefClockCal_display_init_fun();
	return 0;
}
void source_extern_use(void)
{
	source_init(NULL);
}
extern void appSrcExitSaveLeaveStatus(void);
static bool source_exit(void *param)//退出函数,清空内存
{
//	printf_str("exit source !!\n");
//	srcExitSaveValueAll();
//	src_iq_rd_recover_mem();
	return_runstop_func_baseFunction();
	srcStopFun();
	appSrcExitSaveLeaveStatus();
	pubNumKey_enter_exit();
	lv_obj_del(src_init_str->app_src_father_obj);
	if(srcMainMenu.button1 != NULL)
	{
		free(srcMainMenu.button1);
		free(srcMainMenu.button2);
		free(srcMainMenu.button3);
		free(srcMainMenu.button4);
		free(srcMainMenu.button5);
		srcMainMenu.button1 = NULL;
		srcMainMenu.button2 = NULL;
		srcMainMenu.button3 = NULL;
		srcMainMenu.button4 = NULL;
		srcMainMenu.button5 = NULL;
	}
	free(src_init_str);
	src_init_str = NULL;
//	exitBasic();
	srcNewOBJ = false;
	srcModuExitFlag = 0;
	cfg_userRefClockCal_display_exit_fun();
	if(src_load_IQ_flag == false)
	{
		itf_set_src_enter(false);
		src_load_IQ_status_flag = false;
	}

	return true;
}


void src_BindMenuOnly(menuStr* menu,uint16_t button,int (*fun)(void* param))
{
	menu->func = fun;
	menu->pi8_text = NULL;
	menu->u16_keyBind = button;
	if(button == KEY_NOR_ENTER_DOWN)
	{
		srcDgtBtn.enter_up.func = fun;
		srcDgtBtn.enter_up.u16_keyBind = KEY_NOR_ENCODER_UP_DOWN;

		srcDgtBtn.enter_front.func = fun;
		srcDgtBtn.enter_front.u16_keyBind = KEY_NOR_ENCODER_USER_DOWN;
	}

	if(button == KEY_ENCODER_UP_FORWARD)
	{
		srcDgtBtn.Add_front.func = fun;
		srcDgtBtn.Add_front.u16_keyBind = KEY_ENCODER_USER_FORWARD;
	}

	if(button == KEY_ENCODER_UP_BACKWARD)
	{
		srcDgtBtn.Sub_front.func = fun;
		srcDgtBtn.Sub_front.u16_keyBind = KEY_ENCODER_USER_BACKWARD;
	}
}
void srcReturnMenuMore(void)
{
	src_init_str->ModuMore = 0;
}

void src_BindMenuOnlyAddSub(menuStr* menu,uint16_t batton,int (*fun)(void* param))
{
	if(batton == KEY_NOR_ADD_DOWN)
	{
		menu->func = fun;menu->longfunc = fun;	menu->cfun = fun;	menu->shiftfunc = fun;
		menu->u16_keyBind = KEY_NOR_ADD_DOWN;	menu->u16_longkeyBind = KEY_NOR_ADD_LONG;
		menu->u16_continue = KEY_NOR_ADD_CONTINUE;	menu->u16_shiftkeyBind = KEY_MUX_ADD_DOWN;
	}
	else if(batton == KEY_NOR_SUB_DOWN)
	{
		menu->func = fun;menu->longfunc = fun;	menu->cfun = fun;	menu->shiftfunc = fun;
		menu->u16_keyBind = KEY_NOR_SUB_DOWN;	menu->u16_longkeyBind = KEY_NOR_SUB_LONG;
		menu->u16_continue = KEY_NOR_SUB_CONTINUE;	menu->u16_shiftkeyBind = KEY_MUX_SUB_DOWN;
	}
}

static void srcbtnRamInit(__configmenubar* menu)
{
	strfunc_list.head_init(&menu->head);
	if(menu->button1 != NULL) return ;

	if(menu->button1 == NULL) menu->button1 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button1,0,sizeof(menuStr));
	menu->button1->u16_keyBind = KEY_NOR_F1_DOWN;
	menu->button1->u16_longkeyBind = KEY_NOR_F1_LONG;
	menu->button1->u16_shiftkeyBind = KEY_MUX_F1_DOWN;
	strfunc_appBar.add(menu->button1,&menu->head);

	if(menu->button2 == NULL) menu->button2 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button2,0,sizeof(menuStr));
	menu->button2->u16_keyBind = KEY_NOR_F2_DOWN;
	menu->button2->u16_longkeyBind = KEY_NOR_F2_LONG;
	menu->button2->u16_shiftkeyBind = KEY_MUX_F2_DOWN;
	strfunc_appBar.add(menu->button2,&menu->head);

	if(menu->button3 == NULL) menu->button3 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button3,0,sizeof(menuStr));
	menu->button3->u16_keyBind = KEY_NOR_F3_DOWN;
	menu->button3->u16_longkeyBind = KEY_NOR_F3_LONG;
	menu->button3->u16_shiftkeyBind = KEY_MUX_F3_DOWN;
	strfunc_appBar.add(menu->button3,&menu->head);

	if(menu->button4 == NULL) menu->button4 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button4,0,sizeof(menuStr));
	menu->button4->u16_keyBind = KEY_NOR_F4_DOWN;
	menu->button4->u16_longkeyBind = KEY_NOR_F4_LONG;
	menu->button4->u16_shiftkeyBind = KEY_MUX_F4_DOWN;
	strfunc_appBar.add(menu->button4,&menu->head);

	if(menu->button5 == NULL) menu->button5 = (menuStr*)malloc(sizeof(menuStr));
	memset(menu->button5,0,sizeof(menuStr));
	menu->button5->u16_keyBind = KEY_NOR_F5_DOWN;
	menu->button5->u16_longkeyBind = KEY_NOR_F5_LONG;
	menu->button5->u16_shiftkeyBind = KEY_MUX_F5_DOWN;
	strfunc_appBar.add(menu->button5,&menu->head);

	menu->phead= menu->head.next;

}

void srcModifybutton(configmenunode* node,char* chart,\
		int (*shortdownfun)(void* param))
{
	node->text = chart;
	node->shortdownfun = shortdownfun;
	node->longdownfun = NULL;
}

static int srcMenuBar(void * param)
{
	menuStr* button;
	configmenunode* menunode;
	struct list_head *pstr_head = srcMainMenu.phead;
	struct list_head *pstr_menu = &Str_srcMainMenuVFO.key1.str_node;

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
		button->pi8_text = menunode->text;
		pstr_head = pstr_head->next;
		pstr_menu = pstr_menu->next;
	}
	return 0;
}

static void srcButListInit(void)
{
	strfunc_list.head_init(&Str_srcMainMenuVFO.key1.str_node);
	strfunc_list.add_tail(&Str_srcMainMenuVFO.key2.str_node,&Str_srcMainMenuVFO.key1.str_node);
	strfunc_list.add_tail(&Str_srcMainMenuVFO.key3.str_node,&Str_srcMainMenuVFO.key1.str_node);
	strfunc_list.add_tail(&Str_srcMainMenuVFO.key4.str_node,&Str_srcMainMenuVFO.key1.str_node);
	strfunc_list.add_tail(&Str_srcMainMenuVFO.key5.str_node,&Str_srcMainMenuVFO.key1.str_node);

	strfunc_list.head_init(&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Digital0,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Digital1,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Digital2,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Digital3,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Digital4,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Digital5,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Digital6,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Digital7,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Digital8,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Digital9,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.DigitalDot,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Add,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Sub,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Enter,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Add_up,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Sub_up,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.enter_up,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Add_front,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.Sub_front,&srcDgtBtn.head);
	strfunc_menuBar.add(&srcDgtBtn.enter_front,&srcDgtBtn.head);
	srcDgtBtn.temphead = srcDgtBtn.head.next;
	digital_head = srcDgtBtn.temphead;
	strfunc_menuBar.changeHead((struct list_head *)&srcMainMenu.phead,MENU_LEV3);
}
extern int srcFreqSet_enter(void * param);
extern int srcAmpSet_enter(void * param);
extern int srcModulation_enter(void * param);

extern int srcPort_enter(void * param);
extern int srcEncodeUpAddCommon(void * param);
extern int srcEncodeUpSubCommon(void * param);
extern int srcModuFun_Enter(void * param);
void SrcMenuBasicSet(void)
{
	modebasicparamset.AF.func = NULL;
	modebasicparamset.AF.longfunc = NULL;
	modebasicparamset.RFCF.func = srcFreqSet_enter;
	modebasicparamset.RFCF.longfunc = NULL;
	modebasicparamset.Modu.func = srcModuFun_Enter;
	modebasicparamset.Modu.longfunc = NULL;
	modebasicparamset.LEV.func = srcAmpSet_enter;
	modebasicparamset.LEV.longfunc = NULL;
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
}

void srcBsc_MainMenuButton(void)
{
	srcModifybutton(&Str_srcMainMenuVFO.key1,src_lang_freq[str_source.en_lan][APP_SOURCE_NAME],srcFreqSet_enter);
	srcModifybutton(&Str_srcMainMenuVFO.key2,src_lang_amp[str_source.en_lan][APP_SOURCE_NAME],srcAmpSet_enter);
	srcModifybutton(&Str_srcMainMenuVFO.key3,src_lang_outModulation[str_source.en_lan][APP_SOURCE_NAME],srcModulation_enter);
	srcModifybutton(&Str_srcMainMenuVFO.key4,src_lang_port[str_source.en_lan][APP_SOURCE_NAME],srcPort_enter);
//	srcModifybutton(&Str_srcMainMenuVFO.key5,"Load IQ",src_iq_rd_basic);
	srcModifybutton(&Str_srcMainMenuVFO.key5,"--",NULL);
}
void srcBsc_DgtAddSubBut(void)
{
	src_BindMenuOnlyAddSub(&srcDgtBtn.Add,KEY_NOR_ADD_DOWN,srcEncodeUpAddCommon);
	src_BindMenuOnlyAddSub(&srcDgtBtn.Sub,KEY_NOR_SUB_DOWN,srcEncodeUpSubCommon);
	src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
	src_BindMenuOnly(&srcDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,srcEncodeUpSubCommon);
	src_BindMenuOnly(&srcDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,srcEncodeUpAddCommon);
}
void srcBsc_DgtButton(void)
{
	src_BindMenuOnly(&srcDgtBtn.Digital0,KEY_NOR_ZERO_DOWN,NULL);
	src_BindMenuOnly(&srcDgtBtn.Digital1,KEY_NOR_ONE_DOWN,NULL);
	src_BindMenuOnly(&srcDgtBtn.Digital2,KEY_NOR_TWO_DOWN,NULL);
	src_BindMenuOnly(&srcDgtBtn.Digital3,KEY_NOR_THREE_DOWN,NULL);
	src_BindMenuOnly(&srcDgtBtn.Digital4,KEY_NOR_FOUR_DOWN,NULL);
	src_BindMenuOnly(&srcDgtBtn.Digital5,KEY_NOR_FIVE_DOWN,NULL);
	src_BindMenuOnly(&srcDgtBtn.Digital6,KEY_NOR_SIX_DOWN,NULL);
	src_BindMenuOnly(&srcDgtBtn.Digital7,KEY_NOR_SEVEN_DOWN,NULL);
	src_BindMenuOnly(&srcDgtBtn.Digital8,KEY_NOR_EIGHT_DOWN,NULL);
	src_BindMenuOnly(&srcDgtBtn.Digital9,KEY_NOR_NINE_DOWN,NULL);
	src_BindMenuOnly(&srcDgtBtn.DigitalDot,KEY_NOR_DOT_DOWN,NULL);
}
void srcInitButton(void)
{
	srcBsc_MainMenuButton();
	srcBsc_DgtButton();
	srcBsc_DgtAddSubBut();
	srcReturnMenuMore();
}
//init button
static void srcinitbutton_t(void)
{
	srcBsc_MainMenuButton();
	srcBsc_DgtButton();
	srcBsc_DgtAddSubBut();
	srcButListInit();
	srcReturnMenuMore();
}

static bool app_source_init(void)
{
	app_source_disInit();
	app_source_menuInit();
	bool b_return = true;
	extern void srcBootReadParam(void);
	srcBootReadParam();
	return b_return;
}
static menuStr * app_source_getModeMenu(void)
{
	return &str_modeMenu;
}
void app_source_strInit(void)
{
	strfunc_app_source.init = app_source_init;
	strfunc_app_source.getModeMenu = app_source_getModeMenu;
}
static void Src_mode_func_press_fisrt(struct list_head **par)
{
	*par = srcMainMenu.phead->prev;
}
static void SrcMode_fun(void * param)
{
//	Exit_chan_mode_fun();
//	recvCenterMenu_fun(2);
//	recvExitCentSet(NULL);
}
static void Src_mode_init(void)
{
	mode_function.press_first = Src_mode_func_press_fisrt;
	mode_function.press_second = SrcMode_fun;
	mode_function.press_third = NULL;
}

