/*
 * app_config.h
 *
 *  Created on: Sep 19, 2017
 *      Author: root
 */

#ifndef GUI_APP_CONFIG_APP_CONFIG_H_
#define GUI_APP_CONFIG_APP_CONFIG_H_

#include <stdbool.h>
#include "../common/list.h"
#include "../common/menuBar.h"
#include "../common/common.h"
#include "../common/appBar.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "../app_interface/app_interface_config.h"
#include "app_cfg_powerOff.h"
#include <time.h>
#include "inttypes.h"

#define KC_MHz 1000000
#define KC_kHz 1000
#define KC_GHz 1000000000

typedef struct
{
 double TX_PORT1_MAXFREQ;// = 22000.0;// 22000.0//MHz
 double TX_PORT1_MINFREQ;// = 0.0;// 0.0//MHz
 double TX_PORT2_MAXFREQ;// = 6000.0;// 6000.0//MHz
 double TX_PORT2_MINFREQ;// = 70.0;// 70.0//MHz

 double RX_PORT1_MAXFREQ;// = 22000.0;// 22000.0//MHz
 double RX_PORT1_MINFREQ;// = 0.0;// 0.0//MHz
 double RX_PORT2_MAXFREQ;// = 6000.0;// 6000.0//MHz
 double RX_PORT2_MINFREQ;// = 70.0;// 70.0//MHz

 double RX_PORT12_MAXFREQ;// = 22000.0;// 22000.0//MHz 干涉仪
 double RX_PORT12_MINFREQ;// = 0.0;// 0.0//MHz

}KC908FreqRange_str;

extern KC908FreqRange_str KC908FreqRange;


#define LV_COLOR_WHITE_908    LV_COLOR_MAKE(0x77,0x77,0x77)
extern lv_style_t app_cfg_pstr_bck_style;

#define   FILE_MIG  SYMBOL_DIRECTORY
#define   FILE_TXT SYMBOL_FILE

typedef enum
{
	PORT1 = 1,
	PORT2
}PORT;

typedef enum
{
	OFF0 = 0,
	ON1 =1,
}ONOFF_fg;

//#define  USE_SPEC_CFG
//#define  USE_SOURCE_CFG
//#define  USE_RECV_CFG

#if __SIZEOF_POINTER__ == 8
#define use_pc_linux
#define COFING_DEBUG
#endif

#define USE_SEC_NUM

#ifdef COFING_DEBUG
#define printf_str printf
#else
#define NDEBUG
#define printf_str(...)
#endif

typedef enum
{
	MENU_ABT_SET,
	MENU_SYS_SET,
	MENU_SEP_SET,
	MENU_RECV_SET,
	MENU_SOURCE_SET,
	MENU_DMT,//Document management
	MENU_UPDATE_SYS,
//	MENU_COMPASS,//
	MENU_REMOTE,//
	MENU_RESERVED,//
	MENU_TXCAL,//
	MENU_OTHER_SET,
}app_cfg_menuObjIndex_t;

typedef enum
{
  RB_V_Close_Beta1 = 0,
  RB_V_Close_Beta2 = 1,
  RB_V_10_8G = 2,
  RB_V_18_6G_TYPE1 = 3,
  RB_V_18_6G_TYPE2 = 4,
  RB_V_4G = 5,
  RB_V_4G_V = 6, // 6G
  RB_V_43G = 7,
  RB_V_10_8G_TYPE2 = 9, //18.6G阉割到10.8G版
}app_cfg_RB_VER;

///////////////////////////////////////////
typedef enum
{
	FLAT_LIGHT,
//	FLAT_DARK,
	THEME_COUNT,
}themeEnum;

typedef enum
{
	ENGLISH,
	CHINESE_SIMPLIFIED,
	CHIMESE_TRADITIONAL,
	LANGUAGE_COUNT,
}languageEnum;

typedef enum
{
	BACKGROUND,//background
	TXT_TOPIC,//txt topic
	TXT_MENU,//txt menu
	TXT_NUM_OTHER,
}app_cfg_menu_num;

typedef struct
{
	themeEnum 	en_theme;
	languageEnum en_lan;
}configStr;

extern configStr str_config;
/**
 * @brief app_config language
 */
typedef enum
{
	APP_CONFIG_NAME,
	APP_CONFIG_LAN_COUNT,
}statusLanIndexEnum;

//////////////////////////////////////////////////////
typedef struct
{
	const char* text;
	int (*shortdownfun)(void* param);
	int (*longdownfun)(void* param);
	int (*shiftfunc)(void *param); //shift 复用功能函数
	int (*continuefunc)(void *param); //continue 复用功能函数
	struct list_head str_leftsubtree;
	struct list_head str_node;
}configmenunode;

typedef struct
{
	configmenunode key1;
	configmenunode key2;
	configmenunode key3;
	configmenunode key4;
	configmenunode key5;
}configmenugroupnode;

extern configmenugroupnode Str_configMainMenuVFO;

typedef struct {
	bool sysabt_flag;
	bool sysset_flag;
	bool sysspec_flag;
	bool sysrecv_flag;
	bool syssource_flag;
	bool sysupdate_flag;
	bool sysdcmt_flag;
//	bool syscompass_flag;
	bool systxcal_flag;
	bool sysremote_flag;
}cfg_fun_flag;
extern cfg_fun_flag cfg_flag;

//////////////////////////////////////////////////////
 struct cfg_sys_list_menu
{
	int (*funok)(void* param);
	lv_obj_t * obj;
	lv_obj_t * obj_txt;
	struct cfg_sys_list_menu *next,*prev;
};

typedef struct cfg_sys_list_menu cfg_sys_list ;

/*******定义菜单栏按钮结构*********/
typedef struct
{
	menuStr* button1;
	menuStr* button2;
	menuStr* button3;
	menuStr* button4;
	menuStr* button5;
    struct list_head head;
	struct list_head* phead;
	struct list_head* menuhead;
	struct list_head* savehead;
	struct list_head* unit;
	bool saveflag;
	bool unitmenuflag;
}__configmenubar;

//////////////////////////////////////////////////////////
typedef struct
{
    bool (*init)(void);
    void (*runtime)(void);
    bool (*get_alt)(char * dis);
    themeEnum (*getTheme)(void);
    languageEnum (*getLanguage)(void);
    menuStr *(*getModeMenu)(void);
}app_configFuncStr;
extern struct tm str_tm;
extern lv_obj_t * app_cfg_father_obj_lab;
extern __strdigitalbatton configdigtalbutton;
extern __configmenubar configmainmenu;
extern app_configFuncStr strfunc_app_config;
extern __strdigitalbatton configdigitalbutton;
extern void cfgMenuBasicSet(void);
extern void cfg_WarningCommon(char * txt);
extern void app_config_strInit(void);
extern void congifMainMenuVFO(void);
extern void cfg_DigitalbuttonInit(__strdigitalbatton* button);
extern void cfg_return_NumKey(__strdigitalbatton* button);
extern int configinit(void *param);
extern void config_Modifybutton(configmenunode* node,const char* chart,\
		int (*shortdownfun)(void* param),int (*longdownfun)(void* param));

extern void config_menustrinit(menuStr* menu,uint16_t button,int (*fun)(void* param));
extern  void config_menustrinit_any(__strdigitalbatton *cfg_but,menuStr* menu,uint16_t button,int (*fun)(void* param));
extern  void config_menustrinit_fri(menuStr* menu,uint16_t button,int (*fun)(void* param));
extern  menuStr* cfg_menustrinit(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,\
 		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param));

extern  menuStr* cfg_menustrinit_fri(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,\
 		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param));

extern  menuStr* cfg_menustrinit_any(__strdigitalbatton *cfg_but,menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,\
 		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param));

extern void configbuttonRamInit(__configmenubar* menu);
extern int configMenuBar(void* param);

extern void app_cfg_sys_set_init(void);
extern void Fprintf_value(FILE *fp_Write_tp);
extern void cfg_save_all_paramter(void);

extern void cfg_time_diff(void);
extern bool cfg_ret_status_alt(char * dis);
extern int cfg_other_exit(void * param);

extern void sysSetFastChTftBright(void);
extern  void cfgBut_listInit(__configmenubar *public_menubar,configmenugroupnode *public_MainMenuVFO,__strdigitalbatton *public_DgtBtn);
extern bool UdpatedconfigMenuBar(__configmenubar *configmainmenu,configmenugroupnode *Str_configMainMenuVFO);
extern  void cfg_But_listFree(__configmenubar *configmainmenu);
extern void resetKC908(lv_obj_t *father_obj,uint8_t style);
extern void resetKC908_exit(void);
extern void resetKC908_remove(uint8_t style,lv_obj_t *father_obj);


extern int calculate_str(double str_data,uint8_t default_dec_len,char* strNum,char*strUnit,bool use_s);
extern int calculate_disbuf_len(char* strNum,uint8_t disp_len);

extern void itf_set_KC908Freq(KC908FreqRange_str *freqRange);
extern void itf_get_KC908Freq(KC908FreqRange_str* freqRange);

extern char *GetIniKeyString(char *title,char *key,char *filename);//
extern int PutIniKeyString(char *title,char *key,char *val,char *filename);

extern void cfg_userRefClockCal_display_init_fun(void);
extern void cfg_userRefClockCal_display_exit_fun(void);
extern void cfg_userRefClockCal_add_refresh(void);
extern void cfg_userRefClockCal_sub_refresh(void);

extern uint8_t get_ct_ver_rf_status(void);
extern uint8_t get_ct_ver_rf_status_real(void);
extern void app_itfomt_check_is_use(void);
#endif /* GUI_APP_CONFIG_APP_CONFIG_H_ */
