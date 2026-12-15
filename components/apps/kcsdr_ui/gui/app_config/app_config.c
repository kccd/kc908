/*
 * app_config.c
 *
 *  Created on: Sep 19, 2017
 *      Author: root
 */
//#include "app_config.h"
#include <stdio.h>
#include "app_cfg_common.h"
#include "app_cfg_basic.h"
#include "app_cfg_sys_abt.h"
#include "app_cfg_update_basic.h"
#include "app_cfg_sysset_basic.h"
#include "app_cfg_iq_rd_edit_win.h"
//kc908的频率范围（默认值）
KC908FreqRange_str KC908FreqRange = {

		22000.0,//double TX_PORT1_MAXFREQ = 22000.0;// 22000.0//MHz
		0.0,//double TX_PORT1_MINFREQ = 0.0;// 0.0//MHz
		6000.0,//double TX_PORT2_MAXFREQ = 6000.0;// 6000.0//MHz
		70.0,//double TX_PORT2_MINFREQ = 70.0;// 70.0//MHz

		6000.0,//double RX_PORT1_MAXFREQ = 22000.0;// 22000.0//MHz
		0.0,//double RX_PORT1_MINFREQ = 0.0;// 0.0//MHz
		22000.0,//double RX_PORT2_MAXFREQ = 6000.0;// 6000.0//MHz
		0.0,//double RX_PORT2_MINFREQ = 70.0;// 70.0//MHz

		6000.0,//double RX_PORT12_MAXFREQ = 22000.0;// 22000.0//MHz 干涉仪
		0.0,//double RX_PORT12_MINFREQ = 0.0;// 0.0//MHz
};



cfg_fun_flag cfg_flag={
		false,//sysbat_flag
		false,//sysset_flag
		false,//sysspec_flag
		false,//sysrecv_flag
		false,//syssource_flag
		false,//sysupdate_flag
		false,//sysdcmt_flag
};

extern str_delresapp delresappfun;
struct tm str_tm;
extern int cfg_abt_menu_exit(void*param);
extern int cfg_set_menu_exit(void*param);
#ifdef USE_RECV_CFG
extern int cfg_recv_exit(void*param);
#endif
extern int cfg_update_menu_exit(void*param);

lv_obj_t * app_cfg_father_obj_lab = NULL;
cfg_sys_list * cfg_sys_list_now_ptr = NULL;
lv_style_t app_cfg_pstr_bck_style;

__strdigitalbatton configdigitalbutton;
app_configFuncStr strfunc_app_config;
__configmenubar configmainmenu;
//extern update_ct_ver_str update_ct_ver;

struct list_head* pstr_configfunc;
configmenugroupnode Str_configMainMenuVFO;
static menuStr str_modeMenu;
static lv_style_t app_cfg_father_obj_style;

static bool exit_fun_mode(void * param);
static void exit_cfg_fun_mode(void *param);
/*
 * sd卡的状态
 * 0-》无sd卡
 * 1-》有sd卡
 */
uint8_t sd_card_status = 0;

#include "../common/statusBar.h"
static warnStr warn_FindSD =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 40,
	.str_dis.str_disBase.u16_offCount = 10,
};

static void cfg_out_put(char * txt,int time,int beep_type)
{
	strfunc_statusBar.warn_on(&warn_FindSD, txt);
	itf_beep_sound(beep_type);
}

static warnStr warn_CFG_common =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 40,
	.str_dis.str_disBase.u16_offCount = 10,
};

void cfg_WarningCommon(char * txt)
{
	strfunc_statusBar.warn_on(&warn_CFG_common, txt);
	itf_beep_sound(1);
}
void sd_card_status_refresh(uint8_t status)
{
	if(status == 1)
	{
		cfg_out_put(config_cp_lan_in_sd_Card[str_config.en_lan][APP_CONFIG_NAME],40,1);
	}
	else
	{
		cfg_out_put(config_cp_lan_out_sd_Card[str_config.en_lan][APP_CONFIG_NAME],40,1);
	}
}

 configStr str_config =
{
	.en_theme = FLAT_LIGHT,
	.en_lan = ENGLISH,//CHINESE_SIMPLIFIED,//ENGLISH,
};
//extern void app_cfg_sys_set_init(void);

 void cfg_out_beep(void)
 {
 	cfg_out_put("saving param",40,1);
 	itf_beep_sound(1);
 }
 /////////////////////////////////////////////////////////////////////////////////
 //存储所有文件
 ///////////////////////////////////////////////////////
// void cfg_save_all_paramter(void)
// {
//	 cfg_out_beep();
//	 save_all_para();
// }
void cfg_creat_father_obj_lab(void)
{
	app_cfg_father_obj_lab=lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_size(app_cfg_father_obj_lab, 800, 420);
	lv_obj_set_pos(app_cfg_father_obj_lab,0,30);

	lv_style_copy(&app_cfg_pstr_bck_style, &lv_style_plain);
	app_cfg_pstr_bck_style.body.grad_color = LV_COLOR_MAKE(0x00,0x00,0x00);
	app_cfg_pstr_bck_style.body.main_color = LV_COLOR_MAKE(0x00,0x00,0x00);
	app_cfg_pstr_bck_style.text.color = LV_COLOR_MAKE(0xEF,0xEF,0xEF);

	lv_style_copy(&app_cfg_father_obj_style, &app_cfg_pstr_bck_style);
	app_cfg_father_obj_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	app_cfg_father_obj_style.body.grad_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	app_cfg_father_obj_style.body.main_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	lv_obj_set_style(app_cfg_father_obj_lab, &app_cfg_father_obj_style);
}

void config_Modifybutton(configmenunode* node,const char* chart,\
		int (*shortdownfun)(void* param),int (*longdownfun)(void* param))
{
	node->text = chart;
	node->shortdownfun = shortdownfun;
	node->longdownfun = longdownfun;
}
bool UdpatedconfigMenuBar(__configmenubar *configmainmenu,configmenugroupnode *Str_configMainMenuVFO)
{
	menuStr* button;
	configmenunode* menunode;
	struct list_head *pstr_head = configmainmenu->phead;
	struct list_head *pstr_menu = &Str_configMainMenuVFO->key1.str_node;

	 if(pstr_menu == NULL || pstr_head == NULL)
	 {
	 	return false;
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
	return true;
}

extern void reboot_delay_fun(void);
extern void cfg_abt_exportLogSdCard_refresh(void);
int configMenuBar(void* param)
{
	UdpatedconfigMenuBar(&configmainmenu,&Str_configMainMenuVFO);
	RunFlag* flag = (RunFlag*)param;
	if(*flag == RUN)
	{
		WavReplay_RunRefresh();
	}
	else if(*flag == TIMEOUT)
	{

	}
	else
	{
		appCfg_powerOff();
	}
	reboot_delay_fun();
	cfg_abt_exportLogSdCard_refresh();
	return 0;
}
void configbuttonRamInit(__configmenubar* menu)
{
	if(menu->button1 != NULL) return ;

	strfunc_list.head_init(&menu->head);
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
	strfunc_menuBar.changeHead((struct list_head *)&menu->phead,MENU_LEV3);
}

static bool fun_flag = false;
#ifdef USE_RECV_CFG
extern bool recv_enable_shift;
#endif
static void cfg_mode_init(void);
extern int modefun(void *parm);
extern uint8_t get_modecontinuousdown(void);
UI_STATUS CFG_OLD_CUR_UI_STATUS;
extern int encode_down_exit(void * param);
extern bool recv_is_func_flag;
int configinit(void *param)
{
	recv_is_func_flag = true;
	if(get_modecontinuousdown() == 1)
	{
		modefun(param);
		if(get_modecontinuousdown() != 0)
		{
//			printf_str("config error|=_=");
		}
	}
	if(fun_flag == false)
	{
		if((delresappfun.delappfun != NULL) && (delresappfun.delappfun != exit_fun_mode))
		{
			delresappfun.delappfun(param);
			delresappfun.delappfun = NULL;
		}
		extern UI_STATUS CUR_UI_STATUS;
		CFG_OLD_CUR_UI_STATUS = CUR_UI_STATUS;
		CUR_UI_STATUS = CONFIG;

		userrunmode(config_cp_lan_status_bar[str_config.en_lan][APP_CONFIG_NAME]);
		cfg_creat_father_obj_lab();
		app_cfg_basic();
		cfg_mode_init();
		delresappfun.delappfun = exit_fun_mode;
		fun_flag = true;
		encode_down_exit(NULL);
		extern void get_ctVer(void);
		get_ctVer();
		cfg_userRefClockCal_display_init_fun();

//		int enum_data=0;
//		runstopfun(&enum_data);

		clear_runstop_func_baseFunction();
	}
	else
	{
		if(delresappfun.restorefun != NULL) delresappfun.restorefun(NULL);
	}
	return 0;
}

int cfg_other_exit(void * param)
{
	if(delresappfun.restorefun != NULL) delresappfun.restorefun(NULL);
	return 0;
}

static void app_config_menuInit(void)
{
	str_modeMenu.func = configinit;
	str_modeMenu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_modeMenu.pi8_text = cp_lan_sys_set[str_config.en_lan][APP_CONFIG_NAME];
}

static bool app_config_init(void)
{
	app_config_menuInit();
	bool b_return = true;
	extern void cfgBootReadParam(void);
	cfgBootReadParam();
//	app_cfg_sys_set_init();
	return b_return;
}

static themeEnum app_config_getTheme(void)
{
	return str_config.en_theme;
}

static languageEnum app_config_getLan(void)
{
	return str_config.en_lan;
}
static menuStr * app_config_getModeMenu(void)
{
	return &str_modeMenu;
}

void app_config_strInit(void)
{

	strfunc_app_config.init = app_config_init;
	strfunc_app_config.getTheme = app_config_getTheme;
	strfunc_app_config.getLanguage = app_config_getLan;
	strfunc_app_config.getModeMenu = app_config_getModeMenu;
	strfunc_app_config.runtime = cfg_time_diff;
	strfunc_app_config.get_alt=cfg_ret_status_alt;



}

 void config_menustrinit(menuStr* menu,uint16_t button,int (*fun)(void* param))
{
	menu->func = fun;
	menu->u16_keyBind = button;
	if(button == KEY_NOR_ENTER_DOWN){
		configdigitalbutton.enter_up.func = fun;
		configdigitalbutton.enter_up.u16_keyBind = KEY_NOR_ENCODER_UP_DOWN;

		configdigitalbutton.enter_front.func = fun;
		configdigitalbutton.enter_front.u16_keyBind = KEY_NOR_ENCODER_USER_DOWN;
	}
}

 void config_menustrinit_any(__strdigitalbatton *cfg_but,menuStr* menu,uint16_t button,int (*fun)(void* param))
{
	menu->func = fun;
	menu->u16_keyBind = button;
	if(button == KEY_NOR_ENTER_DOWN){
		cfg_but->enter_up.func = fun;
		cfg_but->enter_up.u16_keyBind = KEY_NOR_ENCODER_UP_DOWN;

		cfg_but->enter_front.func = fun;
		cfg_but->enter_front.u16_keyBind = KEY_NOR_ENCODER_USER_DOWN;
	}
}

 menuStr* cfg_menustrinit(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,\
 		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param))
 {
		menu->func = fun;
		menu->longfunc = lfun;
		menu->cfun = cfun;
		menu->u16_continue = cbat;
		menu->shiftfunc = sfun;
		menu->u16_keyBind = batton;
		menu->u16_longkeyBind = longbat;
		menu->u16_shiftkeyBind = shiftbat;

		if(batton == KEY_NOR_SUB_DOWN ){
			configdigitalbutton.Add_up.func = fun;
			configdigitalbutton.Add_up.u16_keyBind = KEY_ENCODER_UP_FORWARD;

			configdigitalbutton.Add_front.func = fun;
			configdigitalbutton.Add_front.u16_keyBind = KEY_ENCODER_USER_FORWARD;

		}
		if(batton == KEY_NOR_ADD_DOWN ){
			configdigitalbutton.Sub_up.func = fun;
			configdigitalbutton.Sub_up.u16_keyBind = KEY_ENCODER_UP_BACKWARD;

			configdigitalbutton.Sub_front.func = fun;
			configdigitalbutton.Sub_front.u16_keyBind = KEY_ENCODER_USER_BACKWARD;
		}

		return menu;
 }

 menuStr* cfg_menustrinit_any(__strdigitalbatton *cfg_but,menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,\
 		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param))
 {
		menu->func = fun;
		menu->longfunc = lfun;
		menu->cfun = cfun;
		menu->u16_continue = cbat;
		menu->shiftfunc = sfun;
		menu->u16_keyBind = batton;
		menu->u16_longkeyBind = longbat;
		menu->u16_shiftkeyBind = shiftbat;

		if(batton == KEY_NOR_SUB_DOWN){
			cfg_but->Add_up.func = fun;
			cfg_but->Add_up.u16_keyBind = KEY_ENCODER_UP_FORWARD;

			cfg_but->Add_front.func = fun;
			cfg_but->Add_front.u16_keyBind = KEY_ENCODER_USER_FORWARD;
		}
		if(batton ==   KEY_NOR_ADD_DOWN  ){
			cfg_but->Sub_up.func = fun;
			cfg_but->Sub_up.u16_keyBind = KEY_ENCODER_UP_BACKWARD;

			cfg_but->Sub_front.func = fun;
			cfg_but->Sub_front.u16_keyBind = KEY_ENCODER_USER_BACKWARD;
		}

		return menu;
 }


 void config_menustrinit_fri(menuStr* menu,uint16_t button,int (*fun)(void* param))
{
	menu->func = fun;
	menu->pi8_text = NULL;
	menu->u16_keyBind = button;
	strfunc_menuBar.add(menu,&configdigitalbutton.head);
}

 menuStr* cfg_menustrinit_fri(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,\
 		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param))
 {
		menu->func = fun;
		menu->longfunc = lfun;
		menu->cfun = cfun;
		menu->u16_continue = cbat;
		menu->shiftfunc = sfun;
		menu->pi8_text = NULL;
		menu->u16_keyBind = batton;
		menu->u16_longkeyBind = longbat;
		menu->u16_shiftkeyBind = shiftbat;
		strfunc_menuBar.add(menu,&configdigitalbutton.head);
		return menu;
 }

static  void config_menustrinit_fri_other(menuStr* menu,uint16_t button,int (*fun)(void* param),
		 __strdigitalbatton *public_DgtBtn)
{
	menu->func = fun;
	menu->pi8_text = NULL;
	menu->u16_keyBind = button;
	strfunc_menuBar.add(menu,&public_DgtBtn->head);
}

static menuStr* cfg_menustrinit_fri_other(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,\
 		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param),
		__strdigitalbatton *public_DgtBtn)
 {
		menu->func = fun;
		menu->longfunc = lfun;
		menu->cfun = cfun;
		menu->u16_continue = cbat;
		menu->shiftfunc = sfun;
		menu->pi8_text = NULL;
		menu->u16_keyBind = batton;
		menu->u16_longkeyBind = longbat;
		menu->u16_shiftkeyBind = shiftbat;
		strfunc_menuBar.add(menu,&public_DgtBtn->head);
		return menu;
 }

 void cfgBut_listInit(__configmenubar *public_menubar,configmenugroupnode *public_MainMenuVFO,__strdigitalbatton *public_DgtBtn)
 {
		configbuttonRamInit(public_menubar);
		strfunc_list.head_init(&public_MainMenuVFO->key1.str_node);
		strfunc_list.add_tail(&public_MainMenuVFO->key2.str_node,&public_MainMenuVFO->key1.str_node);
		strfunc_list.add_tail(&public_MainMenuVFO->key3.str_node,&public_MainMenuVFO->key1.str_node);
		strfunc_list.add_tail(&public_MainMenuVFO->key4.str_node,&public_MainMenuVFO->key1.str_node);
		strfunc_list.add_tail(&public_MainMenuVFO->key5.str_node,&public_MainMenuVFO->key1.str_node);

		strfunc_list.head_init(&public_DgtBtn->head);
		config_menustrinit_fri_other(&public_DgtBtn->Digital0,KEY_NOR_ZERO_DOWN,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Digital1,KEY_NOR_ONE_DOWN,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Digital2,KEY_NOR_TWO_DOWN,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Digital3,KEY_NOR_THREE_DOWN,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Digital4,KEY_NOR_FOUR_DOWN,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Digital5,KEY_NOR_FIVE_DOWN,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Digital6,KEY_NOR_SIX_DOWN,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Digital7,KEY_NOR_SEVEN_DOWN,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Digital8,KEY_NOR_EIGHT_DOWN,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Digital9,KEY_NOR_NINE_DOWN,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->DigitalDot,KEY_NOR_DOT_DOWN,NULL,public_DgtBtn);


		cfg_menustrinit_fri_other(&public_DgtBtn->Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
				NULL,NULL,NULL,NULL,public_DgtBtn);
		cfg_menustrinit_fri_other(&public_DgtBtn->Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
				NULL,NULL,NULL,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Enter,KEY_NOR_ENTER_DOWN,NULL,public_DgtBtn);


		config_menustrinit_fri_other(&public_DgtBtn->Add_up,KEY_ENCODER_UP_FORWARD,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Sub_up,KEY_ENCODER_UP_BACKWARD,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->enter_up,KEY_NOR_ENCODER_UP_DOWN,NULL,public_DgtBtn);

		config_menustrinit_fri_other(&public_DgtBtn->Add_front,KEY_ENCODER_USER_FORWARD,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Sub_front,KEY_ENCODER_USER_BACKWARD,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->enter_front,KEY_NOR_ENCODER_USER_DOWN,NULL,public_DgtBtn);

//		config_menustrinit_fri_other(&public_DgtBtn->Add_up_mid,KEY_ENCODER_UP_FORWARD_MID,NULL,public_DgtBtn);
//		config_menustrinit_fri_other(&public_DgtBtn->Sub_up_mid,KEY_ENCODER_UP_BACKWARD_MID,NULL,public_DgtBtn);
//
//		config_menustrinit_fri_other(&public_DgtBtn->Add_up_fast,KEY_ENCODER_UP_FORWARD_FAST,NULL,public_DgtBtn);
//		config_menustrinit_fri_other(&public_DgtBtn->Sub_up_fast,KEY_ENCODER_UP_BACKWARD_FAST,NULL,public_DgtBtn);

		config_menustrinit_fri_other(&public_DgtBtn->Add_down,KEY_ENCODER_DOWN_FORWARD,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->Sub_down,KEY_ENCODER_DOWN_BACKWARD,NULL,public_DgtBtn);
		config_menustrinit_fri_other(&public_DgtBtn->enter_down,KEY_NOR_ENCODER_DOWN_DOWN,NULL,public_DgtBtn);

//		config_menustrinit_fri_other(&public_DgtBtn->Add_down_mid,KEY_ENCODER_DOWN_FORWARD_MID,NULL,public_DgtBtn);
//		config_menustrinit_fri_other(&public_DgtBtn->Sub_down_mid,KEY_ENCODER_DOWN_BACKWARD_MID,NULL,public_DgtBtn);
//
//		config_menustrinit_fri_other(&public_DgtBtn->Add_down_fast,KEY_ENCODER_DOWN_FORWARD_FAST,NULL,public_DgtBtn);
//		config_menustrinit_fri_other(&public_DgtBtn->Sub_down_fast,KEY_ENCODER_DOWN_BACKWARD_FAST,NULL,public_DgtBtn);


		public_DgtBtn->temphead = public_DgtBtn->head.next;
		digital_head = public_DgtBtn->temphead;
 }
 void cfg_But_listFree(__configmenubar *configmainmenu)
 {
	 if(configmainmenu->button1 != NULL)
		free(configmainmenu->button1);
	 if(configmainmenu->button2 != NULL)
		free(configmainmenu->button2);
	 if(configmainmenu->button3 != NULL)
		free(configmainmenu->button3);
	 if(configmainmenu->button4 != NULL)
		free(configmainmenu->button4);
	 if(configmainmenu->button5 != NULL)
		free(configmainmenu->button5);
		configmainmenu->button1 = NULL;
		configmainmenu->button2 = NULL;
		configmainmenu->button3 = NULL;
		configmainmenu->button4 = NULL;
		configmainmenu->button5 = NULL;
 }

static void exit_cfg_fun_mode(void *param)
{
	fun_flag = false;
	cfg_But_listFree(&configmainmenu);
	cfg_basic_delect();
	return_runstop_func_baseFunction();
}

static bool exit_fun_mode(void * param)
{

//	int enum_data=0;
//	runstopfun(&enum_data);

	itf_WAV_playBack_runStop(0,NULL);

	if(cfg_flag.sysabt_flag == true)
	{
		cfg_abt_menu_exit(param);
	}
	if(cfg_flag.sysset_flag == true)
	{
		cfg_set_menu_exit(param);
	}
	if(cfg_flag.sysupdate_flag == true)
	{
		cfg_update_menu_exit(param);
	}

	if(cfg_flag.sysdcmt_flag == true)
	{
		extern int cfg_dcmt_exit(void *param);//退出按键;
		cfg_dcmt_exit(param);
	}

//	if(cfg_flag.syscompass_flag == true)
//	{
//		extern int app_cfg_compassExit(void* param);
//		app_cfg_compassExit(param);
//	}

	if(cfg_flag.systxcal_flag == true)
	{
		extern int app_cfg_TxCalExit(void * param);
		app_cfg_TxCalExit(param);
	}

	if(cfg_flag.sysremote_flag == true)
	{

	}
	exit_cfg_fun_mode(param);

	WavReplay_ClearEnterStyleFlag();

	extern bool recv_not_clear_stop_flag;
	extern bool recv_not_stop_flag;

	if(recv_not_clear_stop_flag == false && recv_not_stop_flag == true)
	{
		extern void  itf_recv_runStop(int menu);
		itf_recv_runStop(0);

		recv_not_stop_flag = false;
	}
	recv_is_func_flag = false;
	cfg_userRefClockCal_display_exit_fun();
	return true;
}
static void cfg_mode_func_press_fisrt(struct list_head **par)
{
	*par = configmainmenu.phead->prev;
}
static void cfg_mode_func_press_second(void * param)
{

}
static void cfg_mode_init(void)
{
	mode_function.press_first = cfg_mode_func_press_fisrt;
	mode_function.press_second = cfg_mode_func_press_second;
	mode_function.press_third = NULL;
}


/**
 * @brief  insert comma symbol in the string
 * *是否显示频率的间隔，比如1.0001G = 1.000 1G
 * @param
 */
static void insert_s_symbol(char *str, uint8_t num)
{
	int str_len = strlen(str);
	int pos1 = 0,pos2 = 0,pos3 = 0;
	int i = 0;
	if(num > 3 && num <= 6)
	{
		pos1 = str_len - (num - 3);
		for(i = 0;i < num - 3;i ++)
		{
			*(str + str_len - i) = *(str + str_len - i - 1);
		}
		*(str + pos1) = ' ';
		*(str + str_len + 1) = '\0';
	}
	else if(num > 6 && num <= 9)
	{
		pos1 = str_len - (num - 6);
		pos2 = str_len - (num - 3);
		for(i = 0;i < num - 3;i ++)
		{
			*(str + str_len - i) = *(str + str_len - i - 1);
		}
		*(str + pos2) = ' ';
		for(i = 0;i < num - 6;i ++)
		{
			*(str + str_len - i + 1) = *(str + str_len - i);
		}
		*(str + pos1 + 1) = ' ';
		*(str + str_len + 2) = '\0';
	}
	else if(num > 9)
	{
		pos1 = str_len - (num - 9);
		pos2 = str_len - (num - 6);
		pos3 = str_len - (num - 3);
		for(i = 0;i < num - 3;i ++)
		{
			*(str + str_len - i) = *(str + str_len - i - 1);
		}
		*(str + pos3) = ' ';
		for(i = 0;i < num - 6;i ++)
		{
			*(str + str_len - i + 1) = *(str + str_len - i);
		}
		*(str + pos2 + 1) = ' ';
		for(i = 0;i < num - 9;i ++)
		{
			*(str + str_len - i + 2) = *(str + str_len - i + 1);
		}
		*(str + pos1 + 2) = ' ';
		*(str + str_len + 3) = '\0';
	}
//	printf_str("str_len = %d",str_len);
//	printf_str("pos1 = %d",pos1);
//	printf_str("pos2 = %d",pos2);
//	printf_str("pos3 = %d\n",pos3);
//	printf_str("str--> = %s",str);
//	printf_str(" num = %d\n",num);
}
/*
 * 计算频率的单位和显示位置的长度
 * example:calculate_str(itfomtSaveValue.rbw_spec/1000.0,6,buf_num,buf_unit,false);
 */
int calculate_str(double str_data,uint8_t default_dec_len,char* strNum,char*strUnit,bool use_s)
{
	int pos = 0;
	char buf_t[100];
	char buf_num[100];
	memset(buf_t,0,sizeof(char)*100);
	memset(buf_num,0,sizeof(char)*100);
	snprintf(buf_t,100,"%%.%df",default_dec_len);
	snprintf(buf_num,100,buf_t,str_data);
//	printf_str("buf_num = %s \n",buf_num);
	str_data = atof(buf_num);
	memset(buf_t,0,sizeof(char)*100);
	memset(buf_num,0,sizeof(char)*100);
	uint64_t data = (uint64_t)(str_data * 1e7+0.5);
//	printf_str("data = %lf\n",str_data);
	while(data%10 == 0)
	{
		data = data / 10;
		pos++;
		if(pos >7)break;
	};
	if(pos > 7)pos = 0;
	else pos = 7 - pos;
//	printf_str("-->pos = %d\n",pos);
//	printf_str("kHz->>> %f\n",str_data);
	if(str_data >= 1000)
	{
		pos = 0;
		str_data = str_data / 1000.0;
		data = (uint64_t)(str_data * 1e10 +0.5);
		while(data % 10 == 0)
		{
			data = data / 10;
			pos++;
			if(pos > 10)break;
		};
		pos = 10 - pos;
		if(pos < 0)pos = 0;
		snprintf(buf_t,100,"%%.%df",pos);
//		printf_str("pos = %d\n",pos);
//		printf_str("str_len = %lf\n",str_data);
		snprintf(strNum,100,buf_t,str_data);
		snprintf(strUnit,100,"GHz");
//		return strlen(strNum)*12;
	}
	else if(str_data < 1 && str_data >= 0.001)
	{
		str_data = str_data * 1000;
		if(pos >= 3)pos = pos - 3;
		else pos = 0;
		snprintf(buf_t,100,"%%.%df",pos);
		snprintf(strNum,100,buf_t,str_data);
		snprintf(strUnit,100,"kHz");
//		return strlen(strNum)*12;
	}
	else if(str_data < 0.001)
	{
		str_data = str_data * 1000000;
		if(pos >= 6)pos = pos - 6;
		else pos = 0;
		snprintf(buf_t,100,"%%.%df",pos);
		snprintf(strNum,100,buf_t,str_data);
		snprintf(strUnit,100,"Hz");
//		return strlen(strNum)*12;

	}
	else
	{
		if(pos < 0)pos = 0;
		snprintf(buf_t,100,"%%.%df",pos);
		snprintf(strNum,100,buf_t,str_data);
		snprintf(strUnit,100,"MHz");
//		return strlen(strNum)*12;
	}
//	printf_str("strNum = %s \n",strNum);
	if(use_s == true)
	insert_s_symbol(strNum,pos);
	return 0;
}
/*
 * 频率收整功能 输入是需要收整的字符串，以下功能是计算首个小数点的位置，并加上输入小数点后的位数并返回
 * 假如没有找到小数点，则返回0
 * disp_len 需要保留小数点后的几位
 * strNum 输入的字符串
 */
int calculate_disbuf_len(char* strNum,uint8_t disp_len)
{
	char buf[100];
	snprintf(buf,100,"%s",strNum);
	uint8_t i = 0;
	bool find = false;
	while(strNum[i] != '\0')
	{
		if(i >= 50) break;
		if(strNum[i] == '.')
		{
			find = true;
			break;
		}
		i++;
	}
	if(find == true)
	{
		return i + disp_len + 1;
	}
	else
	{
		return 0;
	}
}
