/*
 * menuBar.c
 *
 *  Created on: Sep 18, 2017
 *      Author: root
 */
#define MENU_DEBUG
#ifdef MENU_DEBUG
#define MENU_TRACE	printf_str
#else
#define NDEBUG
#define MENU_TRACE(...)
#endif
#include "menuBar.h"
#include "../../lvgl/lvgl.h"
#include "../../lvgl/lv_draw/lv_draw.h"
#include "../app_config/app_config.h"
#include "../app_config/app_cfg_iq_rd_edit_win.h"
#include "../app_config/app_cfg_sysset_basic.h"
#include "../app_config/app_cfg_common.h"
#include "../app_interferometer/app_interferometer.h"
#include "../app_receiver/app_receiver.h"
#include "../app_source/app_source.h"
#include "../app_spec/app_spec.h"
#include "../app_transceiver/app_transceiver.h"
#include "../app_vna/app_vna.h"
#include "../app_compass/app_compass.h"
#include "../app_transmitter/app_transmitter.h"
#include "common.h"
#include "list.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define MENU_NUMBER_OF_ONE_PAGE	(5)
struct list_head* digital_head;
static bool shiftflag = false;
static bool shiftflag_lock = false;
static bool shiftflag_lock_other = false;
static  bool lockflag = false;
static struct list_head* savelist_UI_current_menu = NULL;
static struct list_head* savelist_UI_top_menu = NULL;	//assign value by per function UI when into the UI.
static uint8_t modecontinuousdown = 0;
static uint8_t enter_win_flag = 0;
str_mode_function mode_function;
extern bool clear_shiftFlag(void);
extern bool spec_autoSet_flag;
typedef struct
{
	bool b_isEnable;
}appStr;

typedef struct
{
	bool 				b_refreshAll;
	themeEnum			en_theme;
	languageEnum 		en_lan;
	menuLevEnum			en_lev;
	struct list_head  	*pstr_menuHead;
	lv_obj_t 			*pstr_menuBarUI[MENU_NUMBER_OF_ONE_PAGE];
	lv_obj_t			*pstr_menu[MENU_NUMBER_OF_ONE_PAGE];
	appStr				str_config;
	appStr				str_spec;
	appStr				str_receiver;
//	appStr				str_transceiver;
	appStr				str_source;
//	appStr				str_vna;
	appStr				str_interferometer;
	appStr				str_compass;
	appStr				str_transmitter;
}menuBarStr;

/**
 * @brief menu language
 */
typedef enum
{
	MENU_NEXT,
	MENU_PREV,
	MENU_LAN_COUNT,
}menuLanIndexEnum;
static const char *cp_lan[LANGUAGE_COUNT][MENU_LAN_COUNT] =
{
	/// English
	{"next","prev"},
	/// Chinese simplified
	{"下一页","上一页"},       //
	/// Chinese traditional
	{"下一页","上一页"},
};

static menuBarStr str_menuBar;
struct list_head  str_menuHead;
menuBarFuncStr strfunc_menuBar;

menuBarStr * cfg_getMenuBarStr_fun(void)
{
	return &str_menuBar;
}


__strcommonmenuhead str_commonmenuHead;
__strcommonmenuhead str_modebasicparamset;
__modebasicparamset modebasicparamset;


__strbatton modebatton;
__strbatton funcbatton;
__strbatton runstopbatton;
__strbatton powerbatton;
__strbatton shiftbatton;


__strcommonmenuhead str_common_encodemenuHead;
__strbatton EncodeDownAddbatton;
__strbatton EncodeDownSubbatton;
__strbatton EncodeDownDownbatton;
/**
 * @brief menu theme
 */
typedef enum
{
	MENU_OBJ_BAR,
	MENU_OBJ_LEV1,
	MENU_OBJ_LEV2,
	MENU_OBJ_COUNT,
}menuObjIndexEnum;

//static lv_style_t pstr_style[THEME_COUNT][MENU_OBJ_COUNT];
static lv_style_t menubar_parent_style;
static lv_style_t menu_background_fix_style;
 lv_style_t menu_background_style[5];
//static lv_style_t menu_label_style[THEME_COUNT][MENU_OBJ_COUNT];
int runstopfun(void *parm);


static void menuBar_themeInit(void)
{
	//menu bar parent style
	lv_style_copy(&menubar_parent_style, &lv_style_plain);
	menubar_parent_style.body.main_color = LV_COLOR_BLACK;
	menubar_parent_style.body.grad_color = LV_COLOR_BLACK;
	menubar_parent_style.body.border.opa =  LV_OPA_COVER;
	menubar_parent_style.line.width = 1;
	// per menu key fix background
	lv_style_copy(&menu_background_fix_style, &lv_style_plain);
	menu_background_fix_style.body.main_color = LV_COLOR_WHITE;
	menu_background_fix_style.body.grad_color = LV_COLOR_WHITE;
	menu_background_fix_style.body.border.opa =  LV_OPA_COVER;
	menu_background_fix_style.line.width = 1;
	menu_background_fix_style.body.shadow.type = LV_SHADOW_FULL;
	menu_background_fix_style.body.shadow.width = 5;
	menu_background_fix_style.body.shadow.color = LV_COLOR_YELLOW;
//	menu_background_fix_style.body.padding.inner = 3;
//	menu_background_fix_style.body.padding.hor = 2;
//	menu_background_fix_style.body.padding.ver = 2;
	menu_background_fix_style.body.radius = 6;

	// per menu key background
	lv_style_copy(&menu_background_style[0], &lv_style_plain);
//	pstr_style[FLAT_LIGHT][MENU_OBJ_BAR].body.main_color = LV_COLOR_MAKE(0x87,0xce,0xfa);
//	pstr_style[FLAT_LIGHT][MENU_OBJ_BAR].body.grad_color = LV_COLOR_MAKE(0x4d, 0x91, 0xd5);
	menu_background_style[0].text.color = LV_COLOR_BLACK;
	menu_background_style[0].text.font = HX908_MENU_FONT;
	menu_background_style[0].text.line_space = 2 * 1;
	menu_background_style[0].text.letter_space = 1 * 1;
	menu_background_style[0].body.border.width = 1;
	menu_background_style[0].body.main_color = LV_COLOR_SILVER;
	menu_background_style[0].body.grad_color = LV_COLOR_SILVER;
	menu_background_style[0].body.border.opa =  LV_OPA_COVER;
	menu_background_style[0].line.width = 1 * 1;
	menu_background_style[0].body.radius = 1;
	lv_style_copy(&menu_background_style[1], &menu_background_style[0]);
	lv_style_copy(&menu_background_style[2], &menu_background_style[0]);
	lv_style_copy(&menu_background_style[3], &menu_background_style[0]);
	lv_style_copy(&menu_background_style[4], &menu_background_style[0]);

//	// lev1
//	lv_style_copy(&menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV1], &lv_style_plain);
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV1].text.color = LV_COLOR_BLACK;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV1].body.main_color = LV_COLOR_GRAY;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV1].body.grad_color = LV_COLOR_GRAY;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV1].body.empty = true;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV1].body.radius = 5;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV1].body.border.opa =  LV_OPA_COVER;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV1].body.border.width = 1;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV1].text.font = HX908_MENU_FONT;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV1].text.line_space = 2 * 1;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV1].text.letter_space = 1 * 1;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV1].line.width = 1 * 1;
//
//	// lev2
//	lv_style_copy(&menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV2], &lv_style_plain);
////	pstr_style[FLAT_LIGHT][MENU_OBJ_LEV2] = pstr_style[FLAT_LIGHT][MENU_OBJ_BAR];
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV2].text.color = LV_COLOR_BLACK;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV2].body.main_color = LV_COLOR_GRAY;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV2].body.grad_color = LV_COLOR_GRAY;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV2].body.radius = 5;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV2].body.border.opa =  LV_OPA_COVER;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV2].text.font = HX908_MENU_FONT;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV2].text.line_space = 2 * 1;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV2].text.letter_space = 1 * 1;
//	menu_label_style[FLAT_LIGHT][MENU_OBJ_LEV2].line.width = 1 * 1;

	/**
	 * @brief get current theme
	 */
	str_menuBar.en_theme = strfunc_app_config.getTheme();
	str_menuBar.en_lan = strfunc_app_config.getLanguage();
}

void menuBar_theme_lan_update(void)
{
	str_menuBar.en_theme = strfunc_app_config.getTheme();
	str_menuBar.en_lan = strfunc_app_config.getLanguage();
}

struct list_head * change_str_menuBar(struct list_head  *pstr_menuHead)
{
	struct list_head  *p1 = str_menuBar.pstr_menuHead;
	str_menuBar.pstr_menuHead = pstr_menuHead;
	return p1;
}
typedef enum
{
	ClrButDefault,
	ClrButALL,
	ClrButMode,
}but_change_index;
struct list_head* pstr_head_dgt = NULL;
struct list_head* pstr_head_com = NULL;
struct list_head* pstr_head_mod = NULL;
struct list_head* pstr_head_menu = NULL;
static uint8_t enter_clearbut_flag = 0;
static void all_but_change(uint8_t menu)
{
	if(menu == ClrButALL)
	{
		pstr_head_dgt = digital_head;
		digital_head = NULL;
		pstr_head_com = str_commonmenuHead.temphead;
		str_commonmenuHead.temphead = NULL;
		pstr_head_mod = str_modebasicparamset.temphead;
		str_modebasicparamset.temphead = NULL;
		pstr_head_menu = str_menuBar.pstr_menuHead;
		str_menuBar.pstr_menuHead = NULL;
	}
	else if(menu == ClrButMode)//mode fun
	{
		pstr_head_dgt = digital_head;
		digital_head = NULL;
		pstr_head_mod = str_modebasicparamset.temphead;
		str_modebasicparamset.temphead = NULL;
	}
	enter_clearbut_flag = menu;
}
static void all_but_change_return(uint8_t menu)
{
	if(menu == ClrButALL)
	{
		digital_head = pstr_head_dgt;
		pstr_head_dgt = NULL;
		str_commonmenuHead.temphead = pstr_head_com;
		pstr_head_com = NULL;
		str_modebasicparamset.temphead = pstr_head_mod;
		pstr_head_mod = NULL;
		str_menuBar.pstr_menuHead = pstr_head_menu;
		pstr_head_menu = NULL;
	}
	else if(menu == ClrButMode)//mode fun
	{
		digital_head = pstr_head_dgt;
		pstr_head_dgt = NULL;
		str_modebasicparamset.temphead = pstr_head_mod;
		pstr_head_mod = NULL;
	}
	enter_clearbut_flag = ClrButDefault;
}
void return_but_onlyFormodebasicparamset(void)
{
	str_modebasicparamset.temphead = pstr_head_mod;
}
void clear_but_onlyFormodebasicparamset(void)
{
	pstr_head_mod = str_modebasicparamset.temphead;
	str_modebasicparamset.temphead = NULL;
}

__configmenubar public_menubar;
configmenugroupnode public_MainMenuVFO;
__strdigitalbatton public_DgtBtn;

extern int find_sd_card(void);
extern   void itf_CutScr_Start_ui(void);
extern   void itf_CutScr_Save_ui(uint8_t saved,char * name,char * file_name);
extern void CutScrKC908(lv_obj_t *father_obj,char * file_name);
extern char * CutScr_CulName(void);
static void shiftCutScrButInit(void);
static char * CutScrName_ptr = NULL;
extern UI_STATUS CUR_UI_STATUS;
#include "enter_str.h"

static void public_but_init(void)
{
	cfgBut_listInit(&public_menubar,&public_MainMenuVFO,&public_DgtBtn);
}

static void shiftRstNoChannalButFree(void)
{
	cfg_But_listFree(&public_menubar);
}
static int shiftRstNoChannalButexit(void * param)
{
	all_but_change_return(ClrButALL);
	resetKC908_exit();
	shiftRstNoChannalButFree();
	enter_win_flag = 0;
	return 0;
}
static int shif_rst_enter(void * param)
{
	resetKC908_remove(1,lv_scr_act());
	itf_reboot_system(true);
	return 0;
}
static void shiftRstNoChannalButInit(void)
{
	public_but_init();
	config_Modifybutton(&public_MainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],shif_rst_enter,NULL);
	config_Modifybutton(&public_MainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&public_MainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&public_MainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&public_MainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],shiftRstNoChannalButexit,NULL);
	UdpatedconfigMenuBar(&public_menubar,&public_MainMenuVFO);
}//

extern void CutScr_exit(void);
extern char * CutScr_CulFileName(void);
bool getrunstop_flagFun(void);
static int now_runstop_flag = 0;
static int shiftCutScrButexit(void * param)
{
	itf_CutScr_Save_ui(0,NULL,NULL);
	all_but_change_return(ClrButALL);
	CutScr_exit();
	shiftRstNoChannalButFree();
	runstopfun(&now_runstop_flag);
	enter_win_flag = 0;
	return 0;
}
static int shiftCutScrButSave(void * param)
{

	itf_CutScr_Save_ui(1,CutScrName_ptr,CutScr_CulFileName());
	all_but_change_return(ClrButALL);
	CutScr_exit();
	shiftRstNoChannalButFree();
	runstopfun(&now_runstop_flag);
	enter_win_flag = 0;
	return 0;
}
extern void CutScrRefresh_CntTxt(char * file_name);
static bool enter_save_flag = false;
/**************************************CutScr*rename********************************************************************/
 static void appCutScrRenameExit(void)
 {
	shiftCutScrButInit();
	if(PubEnterStr != NULL)
	{
		free(PubEnterStr);
		PubEnterStr = NULL;
	}
	if(enter_save_flag == true)
	{
		shiftCutScrButSave(NULL);
		enter_save_flag = false;
	}
 }
 static void appCutScrRenameEnter(uint8_t style)
 {
	if(PubEnterStr->enter_buf[0] != '\0')
	snprintf(CutScrName_ptr,100,"%s",PubEnterStr->enter_buf);
	CutScrRefresh_CntTxt(CutScrName_ptr);
	enter_save_flag = true;
 }
static int cfg_CutScrName(void * param)
{
	enter_save_flag = false;
	char name[100];
	snprintf(name,100,"%s %s:%s.png",config_cp_lan_screenShot[str_config.en_lan][APP_CONFIG_NAME],
				config_cp_lan_sys_rename[str_config.en_lan][APP_CONFIG_NAME],CutScrName_ptr);
	if(PubEnterStr == NULL)
	PubEnterStr = (PubEnterStr_t*)malloc(sizeof(PubEnterStr_t));
	memset(PubEnterStr, 0, sizeof(PubEnterStr_t));
	PubEnterStr->name = name;
	PubEnterStr->y_pos = 290;
	PubEnterStr->str_len = 19;
	PubEnterStr->exit_refresh_button = appCutScrRenameExit;
	PubEnterStr->set_value_fun = appCutScrRenameEnter;
	PubEnterStr->now_father_obj = lv_scr_act();
	PubEnterStr->Str_pubMainMenuVFO = &public_MainMenuVFO;
	PubEnterStr->pubdgtbtn = &public_DgtBtn;
	PubEnterStr->pubMainMenu =&public_menubar;
	pubEnterStr_init(param);
	UdpatedconfigMenuBar(&public_menubar,&public_MainMenuVFO);
	return 0;
}
static int shiftCutScrRename(void * param)
{
	cfg_CutScrName(param);
	return 0;
}
static void shiftCutScrButInit(void)
{
	public_but_init();
	config_Modifybutton(&public_MainMenuVFO.key1,config_cp_lan_sys_set_save[str_config.en_lan][APP_CONFIG_NAME],shiftCutScrButSave,NULL);
	config_Modifybutton(&public_MainMenuVFO.key2,config_cp_lan_sys_rename[str_config.en_lan][APP_CONFIG_NAME],shiftCutScrRename,NULL);
	config_Modifybutton(&public_MainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&public_MainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&public_MainMenuVFO.key5,config_cp_lan_notSave[str_config.en_lan][APP_CONFIG_NAME],shiftCutScrButexit,NULL);
	UdpatedconfigMenuBar(&public_menubar,&public_MainMenuVFO);
}
bool isUsb30LocalMode = true;
static void public_shiftfun(uint16_t u16Temp)
{
	if(CUR_UI_STATUS == SPECTRUM)
	{
		if(spec_autoSet_flag == true)return;
	}

	if(isUsb30LocalMode != true)//只有在本地模式才允许使用快捷操作
	{
		return;
	}
	switch(u16Temp)
	{
		case KEY_MUX_FUNC_DOWN://快捷复位908
		{
			if(enter_win_flag == 0)
			{
				enter_win_flag = 1;
				all_but_change(ClrButALL);
				resetKC908(lv_scr_act(),2);
				shiftRstNoChannalButInit();
			}
			break;
		}
		case KEY_MUX_ONE_DOWN://截图
		{
			if(enter_win_flag == 0)
			{
				enter_win_flag = 2;
				if(find_sd_card() == 1)
				{
					enter_win_flag = 0;
					return;
				}
				now_runstop_flag = (int)getrunstop_flagFun();

				if(now_runstop_flag == 1)
				{
					int  runstop_flag = 0;
					runstopfun(&runstop_flag);
				}
				extern void statusBarHiddinShiftIcon(void);
				statusBarHiddinShiftIcon();

				itf_CutScr_Start_ui();

				all_but_change(ClrButALL);
				CutScrName_ptr = CutScr_CulName();
				CutScrKC908(lv_scr_act(),CutScrName_ptr);
				shiftCutScrButInit();
			}

			break;
		}
		case KEY_MUX_FOUR_DOWN://快捷调节亮度
		{
//			printf_str("4->shift fun\n");
			sysSetFastChTftBright();
			break;
		}
	}
}
static void clear_mode_press_cnt(void)
{
	if(modecontinuousdown == 1)
		strfunc_menuBar.changeHead(savelist_UI_current_menu, MENU_LEV3);
	modecontinuousdown = 0;
}
void cfg_Usb30ChgAllButOnlyChg(uint8_t style)
{
	extern int cfg_Usb30ButFunDisconnect(void * param);
	extern int cfg_Usb30ButFunOpen(void * param);
	extern int cfg_usb30BufFunOpenBack(void * param);
	extern int cfg_Usb30ButFunClose(void * param);
	if(style == 0)
	{
		config_Modifybutton(&public_MainMenuVFO.key1,config_cp_lan_sys_disconnect[str_config.en_lan][APP_CONFIG_NAME],cfg_Usb30ButFunDisconnect,NULL);
	}
//	else if(style == 1)
//	{
//		config_Modifybutton(&public_MainMenuVFO.key1,config_cp_lan_sys_connect[str_config.en_lan][APP_CONFIG_NAME],cfg_Usb30ButFunOpen,NULL);
//	}
//	else if(style == 2)
//	{
//		config_Modifybutton(&public_MainMenuVFO.key1,config_cp_lan_sys_Open[str_config.en_lan][APP_CONFIG_NAME],cfg_Usb30ButFunOpen,NULL);
//	}
	else if(style == 3)
	{
//		config_Modifybutton(&public_MainMenuVFO.key1,config_cp_lan_sys_Close[str_config.en_lan][APP_CONFIG_NAME],cfg_Usb30ButFunClose,NULL);
		config_Modifybutton(&public_MainMenuVFO.key1,"--",NULL,NULL);
	}

	config_Modifybutton(&public_MainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&public_MainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&public_MainMenuVFO.key4,"--",NULL,NULL);

	if(style == 3)
	{
		config_Modifybutton(&public_MainMenuVFO.key5,config_cp_lan_back[str_config.en_lan][APP_CONFIG_NAME],cfg_usb30BufFunOpenBack,NULL);
	}
	else
	{
		config_Modifybutton(&public_MainMenuVFO.key5,"--",NULL,NULL);
	}
	UdpatedconfigMenuBar(&public_menubar,&public_MainMenuVFO);
}
void cfg_Usb30ChgAllBut(uint8_t style)
{
	if(enter_win_flag == 1)
	{
		shiftRstNoChannalButexit(NULL);
	}
	else if(enter_win_flag == 2)
	{
		shiftCutScrButexit(NULL);
	}
	all_but_change(ClrButALL);
	public_but_init();
	cfg_Usb30ChgAllButOnlyChg(style);


	now_runstop_flag = (int)getrunstop_flagFun();

	if(now_runstop_flag == 1)
	{
		int  runstop_flag = 0;
		runstopfun(&runstop_flag);
	}
	isUsb30LocalMode = false;
}
void cfg_Usb30ReturnAllBut(void)
{
	all_but_change_return(ClrButALL);
	shiftRstNoChannalButFree();
	runstopfun(&now_runstop_flag);
	enter_win_flag = 0;
	isUsb30LocalMode = true;
}
/**
 * 函数名： digitalbatton_refresh
 * 描述  ： 数字键盘扫描
 * 参数  ： 空参数
 * 返回值： 无返回值
**/
#include "encodeDownVol.h"
extern int recv_shift_mute(void * param);
static void digitalbatton_refresh(uint16_t Temp)
{
	if(CUR_UI_STATUS == SPECTRUM)
	{
		if(spec_autoSet_flag == true)return;
	}

	menuStr* pstr_menu;
	struct list_head* pstr_head = digital_head;
	struct list_head* list_tmp = pstr_head;
	uint16_t u16Temp = Temp;
	if(pstr_head == NULL) return;

	do
	//for(uint8_t num=0;num<20;num++)
	{
		pstr_menu = list_entry(pstr_head,typeof(*pstr_menu),str_node);


		if(cfg_set_value.cal_vco_tune_onoff == 1)
		{
			extern UI_STATUS CUR_UI_STATUS;
			if((CUR_UI_STATUS == CONFIG) || (CUR_UI_STATUS == RECEIVER) || (CUR_UI_STATUS == SOURCE))
			{
				if(u16Temp == KEY_ENCODER_DOWN_FORWARD)
				{
					cfg_userRefClockCal_sub_refresh();
					break;
				}
				if(u16Temp == KEY_ENCODER_DOWN_BACKWARD)
				{
					cfg_userRefClockCal_add_refresh();
					break;
				}
				if(u16Temp == KEY_NOR_ENCODER_DOWN_DOWN)
				{
					break;
				}
			}
		}


		if(u16Temp == KEY_ENCODER_DOWN_FORWARD)
		{
			encode_down_sub(NULL);
			shiftflag = clear_shiftFlag();
			break;
		}
		else if(u16Temp == KEY_ENCODER_DOWN_BACKWARD)
		{
			encode_down_add(NULL);
			shiftflag = clear_shiftFlag();
			break;
		}
		else if(u16Temp == KEY_NOR_ENCODER_DOWN_DOWN)
		{
			encode_down_down(NULL);
			shiftflag = clear_shiftFlag();
			break;
		}
		else if(u16Temp == KEY_MUX_SIX_DOWN)
		{
			recv_shift_mute(NULL);
			break;
		}

//		if(u16Temp == KEY_ENCODER_USER_FORWARD)
//		printf_str("KEY_ENCODER_USER_FORWARD\n");
//

		if(u16Temp == pstr_menu->u16_keyBind)
		{
//			printf_str("key = %x\n",u16Temp);
			if(pstr_menu->func != NULL)
			{
//				printf_str("key = %x\n",u16Temp);
				clear_mode_press_cnt();
				pstr_menu->func(NULL);
			}
			shiftflag = clear_shiftFlag();
			break;
		}
		else if(u16Temp == pstr_menu->u16_longkeyBind)
		{
			if(pstr_menu->longfunc != NULL)
			{
				clear_mode_press_cnt();
				pstr_menu->longfunc(NULL);
			}
			shiftflag = clear_shiftFlag();
			break;
		}
		else if(u16Temp == pstr_menu->u16_shiftkeyBind)
		{
			if(pstr_menu->shiftfunc != NULL)
			{
				clear_mode_press_cnt();
				pstr_menu->shiftfunc(NULL);
			}
			shiftflag = false;
			break;
		}
		else if(u16Temp == pstr_menu->u16_continue)
		{
			if(pstr_menu->cfun != NULL)
			{
				clear_mode_press_cnt();
				pstr_menu->cfun(NULL);
			}
			shiftflag = clear_shiftFlag();
		}
		pstr_head = pstr_head->next;

	}
	while(pstr_head->next != list_tmp);
}

static void menuBar_listInit(void)
{
	/// app switch
	str_menuBar.str_config.b_isEnable = false;
	str_menuBar.str_spec.b_isEnable = true;
	str_menuBar.str_receiver.b_isEnable = true;
//	str_menuBar.str_transceiver.b_isEnable = true;
	str_menuBar.str_source.b_isEnable = true;
//	str_menuBar.str_vna.b_isEnable = false;
	str_menuBar.str_interferometer.b_isEnable = true;
	str_menuBar.str_compass.b_isEnable = false;
	str_menuBar.str_transmitter.b_isEnable = true;

	strfunc_list.head_init(&str_menuHead);
	/// add mode menu

	if(str_menuBar.str_receiver.b_isEnable == true)
	{
		strfunc_menuBar.add(strfunc_app_receiver.getModeMenu(), &str_menuHead);
	}
	if(str_menuBar.str_spec.b_isEnable == true)
	{
		strfunc_menuBar.add(strfunc_app_spec.getModeMenu(), &str_menuHead);
	}
	if(str_menuBar.str_source.b_isEnable == true)
	{
		strfunc_menuBar.add(strfunc_app_source.getModeMenu(), &str_menuHead);
	}

	if(str_menuBar.str_interferometer.b_isEnable == true)
	{
		strfunc_menuBar.add(strfunc_app_interferometer.getModeMenu(), &str_menuHead);
	}
	if(str_menuBar.str_compass.b_isEnable == true)
	{
		strfunc_menuBar.add(strfunc_app_cps.getModeMenu(), &str_menuHead);
	}

	if(str_menuBar.str_config.b_isEnable == true)
	{
		strfunc_menuBar.add(strfunc_app_config.getModeMenu(), &str_menuHead);
	}
	if(str_menuBar.str_transmitter.b_isEnable == true)
	{
		strfunc_menuBar.add(strfunc_app_tx.getModeMenu(), &str_menuHead);
	}
//	if(str_menuBar.str_transceiver.b_isEnable == true)
//	{
//		strfunc_menuBar.add(strfunc_app_transceiver.getModeMenu(), &str_menuHead);
//	}
//	if(str_menuBar.str_vna.b_isEnable == true)
//	{
//		strfunc_menuBar.add(strfunc_app_vna.getModeMenu(), &str_menuHead);
//	}




	/// initialize and insert all menu
//	strfunc_menuBar.changeHead(str_menuBar.pstr_menuHead, MENU_LEV1);//if use insert(),uncomment this line.
//	strfunc_menuBar.insert();

	str_menuBar.pstr_menuHead = &str_menuHead;	//if nonuse insert(),comment this line.
	str_menuBar.en_lev = MENU_LEV1;				//if nonuse insert(),comment this line.
	str_menuBar.pstr_menuHead = str_menuBar.pstr_menuHead->next;	//if nonuse insert(),comment this line.
}

static void menuBar_disInit(void)
{
	static lv_obj_t * menubar_parent;
	uint8_t u8_BarHeight  = 30;
	uint8_t lab_Width = 140;
	uint8_t	bg_width = lab_Width + 6;
	uint8_t u8_Height = 26;
	uint8_t dis_edge = 1;
	uint16_t menu_interval_step = (800 - bg_width*5 - dis_edge*2)/4 + bg_width;	//make sure the result is an integer(exact division)

	// menu bar parent
	menubar_parent = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_style(menubar_parent, &menubar_parent_style);
	lv_obj_set_size(menubar_parent, 800, u8_BarHeight);
	lv_obj_set_pos(menubar_parent, 0, LCD_Y_MAXIMUM - u8_BarHeight + 1);

	// menu bar background 0
	str_menuBar.pstr_menuBarUI[0] = lv_obj_create(menubar_parent, NULL);
	lv_obj_set_style(str_menuBar.pstr_menuBarUI[0], &menu_background_style[0]);
	lv_obj_set_size(str_menuBar.pstr_menuBarUI[0], bg_width, u8_BarHeight);
//	lv_obj_align(str_menuBar.pstr_menuBarUI[0], NULL , LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_pos(str_menuBar.pstr_menuBarUI[0], dis_edge + menu_interval_step*0, 0);
	//menu bar label 0
	str_menuBar.pstr_menu[0] = lv_label_create(str_menuBar.pstr_menuBarUI[0], NULL);
	lv_label_set_style(str_menuBar.pstr_menu[0], &menu_background_style[0]);
//	lv_obj_set_pos(str_menuBar.pstr_menu[0],u8_startpos,0);
	lv_obj_align(str_menuBar.pstr_menu[0], NULL , LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_size(str_menuBar.pstr_menu[0],lab_Width,u8_Height);
	lv_label_set_align(str_menuBar.pstr_menu[0],LV_LABEL_ALIGN_CENTER);
//	lv_label_set_body_draw(str_menuBar.pstr_menu[0],true);

	// menu bar background 1
	str_menuBar.pstr_menuBarUI[1] = lv_obj_create(menubar_parent, NULL);
	lv_obj_set_style(str_menuBar.pstr_menuBarUI[1], &menu_background_style[1]);
	lv_obj_set_size(str_menuBar.pstr_menuBarUI[1], bg_width, u8_BarHeight);
//	lv_obj_align(str_menuBar.pstr_menuBarUI[1], NULL , LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_pos(str_menuBar.pstr_menuBarUI[1], dis_edge + menu_interval_step*1, 0);
	//menu bar label 1
	str_menuBar.pstr_menu[1] = lv_label_create(str_menuBar.pstr_menuBarUI[1], NULL);
	lv_label_set_style(str_menuBar.pstr_menu[1], &menu_background_style[0]);
//	lv_obj_set_pos(str_menuBar.pstr_menu[1],u8_startpos + u8_step * 1,0);
	lv_obj_align(str_menuBar.pstr_menu[1], NULL , LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_size(str_menuBar.pstr_menu[1],lab_Width,u8_Height);
	lv_label_set_align(str_menuBar.pstr_menu[1],LV_LABEL_ALIGN_CENTER);
//	lv_label_set_body_draw(str_menuBar.pstr_menu[1],true);

	// menu bar background 2
	str_menuBar.pstr_menuBarUI[2] = lv_obj_create(menubar_parent, NULL);
	lv_obj_set_style(str_menuBar.pstr_menuBarUI[2], &menu_background_style[2]);
	lv_obj_set_size(str_menuBar.pstr_menuBarUI[2], bg_width, u8_BarHeight);
//	lv_obj_align(str_menuBar.pstr_menuBarUI[2], NULL , LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_pos(str_menuBar.pstr_menuBarUI[2], dis_edge + menu_interval_step*2, 0);
	//menu bar label 2
	str_menuBar.pstr_menu[2] = lv_label_create(str_menuBar.pstr_menuBarUI[2], NULL);
	lv_label_set_style(str_menuBar.pstr_menu[2], &menu_background_style[0]);
//	lv_obj_set_pos(str_menuBar.pstr_menu[2],u8_startpos + u8_step * 2,0);
	lv_obj_align(str_menuBar.pstr_menu[2], NULL , LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_size(str_menuBar.pstr_menu[2],lab_Width,u8_Height);
	lv_label_set_align(str_menuBar.pstr_menu[2],LV_LABEL_ALIGN_CENTER);
//	lv_label_set_body_draw(str_menuBar.pstr_menu[2],false);

	// menu bar background 3
	str_menuBar.pstr_menuBarUI[3] = lv_obj_create(menubar_parent, NULL);
	lv_obj_set_style(str_menuBar.pstr_menuBarUI[3], &menu_background_style[3]);
	lv_obj_set_size(str_menuBar.pstr_menuBarUI[3], bg_width, u8_BarHeight);
//	lv_obj_align(str_menuBar.pstr_menuBarUI[3], NULL , LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_pos(str_menuBar.pstr_menuBarUI[3], dis_edge + menu_interval_step*3, 0);
	//menu bar label 3
	str_menuBar.pstr_menu[3] = lv_label_create(str_menuBar.pstr_menuBarUI[3], NULL);
	lv_label_set_style(str_menuBar.pstr_menu[3], &menu_background_style[0]);
//	lv_obj_set_pos(str_menuBar.pstr_menu[3],u8_startpos + u8_step * 3,0);
	lv_obj_align(str_menuBar.pstr_menu[3], NULL , LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_size(str_menuBar.pstr_menu[3],lab_Width,u8_Height);
	lv_label_set_align(str_menuBar.pstr_menu[3],LV_LABEL_ALIGN_CENTER);
//	lv_label_set_body_draw(str_menuBar.pstr_menu[3],false);

	// menu bar background 4
	str_menuBar.pstr_menuBarUI[4] = lv_obj_create(menubar_parent, NULL);
	lv_obj_set_style(str_menuBar.pstr_menuBarUI[4], &menu_background_style[4]);
	lv_obj_set_size(str_menuBar.pstr_menuBarUI[4], bg_width, u8_BarHeight);
//	lv_obj_align(str_menuBar.pstr_menuBarUI[4], NULL , LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_pos(str_menuBar.pstr_menuBarUI[4], dis_edge + menu_interval_step*4, 0);
	//menu bar label 4
	str_menuBar.pstr_menu[4] = lv_label_create(str_menuBar.pstr_menuBarUI[4], NULL);
	lv_label_set_style(str_menuBar.pstr_menu[4], &menu_background_style[0]);
//	lv_obj_set_pos(str_menuBar.pstr_menu[4],u8_startpos + u8_step * 4,0);
	lv_obj_align(str_menuBar.pstr_menu[4], NULL , LV_ALIGN_CENTER, 0, 0);
	lv_obj_set_size(str_menuBar.pstr_menu[4],lab_Width,u8_Height);
	lv_label_set_align(str_menuBar.pstr_menu[4],LV_LABEL_ALIGN_CENTER);
//	lv_label_set_body_draw(str_menuBar.pstr_menu[4],false);
}

/**
 * 函数名： modefun
 * 描述  ： 模式功能函数
 * 参数  ： 空类型参数指针
 * 返回值： 整形
**/
int modefun(void *parm)
{
//printf_str("11-->");
	modecontinuousdown++;
	if(modecontinuousdown == 1)
	{
//		MENU_TRACE("mode= % d\n",modecontinuousdown);
		savelist_UI_current_menu = str_menuBar.pstr_menuHead->prev;
		mode_function.press_first(&savelist_UI_top_menu);
		strfunc_menuBar.changeHead(&str_menuHead, MENU_LEV3);
	}
	else if (modecontinuousdown == 2)
	{
//		MENU_TRACE("mode= % d\n",modecontinuousdown);
		mode_function.press_second(NULL);
		strfunc_menuBar.changeHead(savelist_UI_top_menu, MENU_LEV3);
		modecontinuousdown = 0;	//if use press_third,and comment this line
	}
//	else if (modecontinuousdown == 3)
//	{
//		MENU_TRACE("mode= % d\n",modecontinuousdown);
//		mode_function.press_third(NULL);
//		strfunc_menuBar.changeHead(savelist_UI_current_menu, MENU_LEV3);
//		modecontinuousdown = 0;
//	}
//	MENU_TRACE("mode= % d\n",modecontinuousdown);

	return 0;
}
uint8_t get_modecontinuousdown(void)
{
	return modecontinuousdown;
}

/**
 * 函数名： funfun
 * 描述  ： 系统配置
 * 参数  ： 空类型参数指针
 * 返回值： 整形值0
 */
static int funfun(void *param)
{
	configinit(NULL);
	return 0;
}

/**
 * 函数名： runstopfun
 * 描述  ：启动停止功能函数
 * 参数  ： 空类型参数指针
 * 返回值： 整形值
**/
static bool runstop_flag = false;
int runstopfun(void *parm)
{
	uint32_t* temp = (uint32_t*)parm;

	if(temp != NULL)
	{
		if(*temp != 0)
			runstop_flag = true;
		else
			runstop_flag = false;
	}
	if(runstop_flag)
		Setunflag(RUN);
	else
		Setunflag(TIMEOUT);

	if(CUR_UI_STATUS == SPECTRUM)
	{
		if(b_spec_sweep_single == true && runstop_flag == true)
		{
			spec_sweep_single_func();
		}
	}

	if(CUR_UI_STATUS == CONFIG)
	{
		WavReplay_RunStopSet(runstop_flag);
	}
	runstop_flag = !runstop_flag;
	return 0;
}
int runstop_shiftfun(void *parm)
{
	static bool shift_single_state = false;
	if(CUR_UI_STATUS == SPECTRUM)
	{
		shift_single_state = !shift_single_state;
		if(shift_single_state == true)
		{
			spec_sweep_single_enterInit();
		}
		else
		{
			spec_sweep_continue_enterInit();
		}
	}
	return 0;
}
/*
 * 返回此时运行或停止的状态，
 * return  0-->停止
 * return  1-->运行
 */
bool getrunstop_flagFun(void)
{
	return (!runstop_flag);
}

/**
 * 函数名： powerfun
 * 描述  ： 电源键按下功能函数
 * 参数  ： 空类型参数指针
 * 返回值： 整形值
 */
static int powerfun(void* param)
{
	MENU_TRACE("power \n");
	Setunflag(EXIT);
	return 0;
}

/**
 * 函数名：shiftfun
 * 描述  ： shift 按下功能函数
 * 参数  ： 空类型参数指针
 * 返回值： 整形值
 */
static int shiftfun(void* param)
{

//	MENU_TRACE("shift \n");

	if(lockflag == false)
	{
		shiftflag = !shiftflag;
	}
	else
	{
		shiftflag_lock = !shiftflag_lock;
	}

	return 0;
}


extern int shift_fun_init(void* par);

/**
 * 函数名： SetShiftFunfun
 * 描述  ： 设置 shift + fun 复用功能
 * 参数  ： fun 功能函数指针
 * 返回值： 无返回值
 */
void SetShiftFunfun(int (*fun)(void*))
{
	funcbatton.batton.shiftfunc = fun;
}


/**
 * 函数名： SetShiftModefun
 * 描述  ： 设置 shift + Mode 复用功能
 * 参数  ： fun 功能函数指针
 * 返回值： 无返回值
 */
void SetShiftModefun(int (*fun)(void*))
{
	modebatton.batton.shiftfunc = fun;
}

void clear_mode_func_baseFunction(void)
{
	modebatton.batton.func = NULL;
	funcbatton.batton.func = NULL;//configinit;
	runstopbatton.batton.func = NULL;
}

void return_mode_func_baseFunction(void)
{
	modebatton.batton.func = modefun;
	funcbatton.batton.func = funfun;//configinit;
	runstopbatton.batton.func = runstopfun;
}

void clear_mode_func_baseFunction_notRunStop(void)
{
	modebatton.batton.func = NULL;
	funcbatton.batton.func = NULL;//configinit;
//	runstopbatton.batton.func = NULL;
}

void return_mode_func_baseFunction_notRunStop(void)
{
	modebatton.batton.func = modefun;
	funcbatton.batton.func = funfun;//configinit;
//	runstopbatton.batton.func = runstopfun;
}

void clear_runstop_func_baseFunction(void)
{
	runstopbatton.batton.func = NULL;
}
void return_runstop_func_baseFunction(void)
{
	runstopbatton.batton.func = runstopfun;
}
/**
 * 函数名： menubarcommonbattoninit
 * 描述  ： 初始化 mode func run/stop power shift
 * 参数  ： head 指向list_head 类型的指针
 * 返回值： 无返回值
**/
static void menubarcommonbattoninit(void)
{
	strfunc_list.head_init(&str_commonmenuHead.head);

	modebatton.batton.func = modefun;
	modebatton.batton.u16_keyBind = KEY_NOR_MODE_DOWN;
	modebatton.batton.u16_longkeyBind = KEY_NOR_MODE_LONG;
	modebatton.batton.u16_shiftkeyBind = KEY_MUX_MODE_DOWN;
	modebatton.batton.pi8_text = NULL;
	strfunc_menuBar.add(&modebatton.batton,&str_commonmenuHead.head);

	funcbatton.batton.func = funfun;//configinit;
	funcbatton.batton.u16_keyBind = KEY_NOR_FUNC_DOWN;
	funcbatton.batton.u16_longkeyBind = KEY_NOR_FUNC_LONG;
	funcbatton.batton.u16_shiftkeyBind = KEY_MUX_FUNC_DOWN;
	funcbatton.batton.pi8_text = NULL;
	strfunc_menuBar.add(&funcbatton.batton,&str_commonmenuHead.head);

	SetShiftFunfun(shift_fun_init);

	runstopbatton.batton.func = runstopfun;
	runstopbatton.batton.shiftfunc = runstop_shiftfun;
	runstopbatton.batton.u16_keyBind = KEY_NOR_RUN_DOWN;
	runstopbatton.batton.u16_longkeyBind = KEY_NOR_RUN_LONG;
	runstopbatton.batton.u16_shiftkeyBind = KEY_MUX_RUN_DOWN;
	runstopbatton.batton.pi8_text = NULL;
	strfunc_menuBar.add(&runstopbatton.batton,&str_commonmenuHead.head);

	powerbatton.batton.func = powerfun;
	powerbatton.batton.u16_keyBind = KEY_NOR_POWER_DOWN;
	powerbatton.batton.u16_longkeyBind = KEY_NOR_POWER_LONG;
	powerbatton.batton.u16_shiftkeyBind = KEY_MUX_POWER_DOWN;
	powerbatton.batton.pi8_text = NULL;
	strfunc_menuBar.add(&powerbatton.batton,&str_commonmenuHead.head);

	shiftbatton.batton.func = shiftfun;
	shiftbatton.batton.longfunc = shiftfun;
	shiftbatton.batton.u16_keyBind = 0;// //KEY_NOR_SHIFT_DOWN;
	shiftbatton.batton.u16_longkeyBind = KEY_NOR_SHIFT_LONG;
	shiftbatton.batton.u16_shiftkeyBind = KEY_MUX_SHIFT_DOWN;
	shiftbatton.batton.pi8_text = NULL;
	strfunc_menuBar.add(&shiftbatton.batton,&str_commonmenuHead.head);

	str_commonmenuHead.temphead = str_commonmenuHead.head.next;
}



/**
 * 函数名： MenuBarModeBasicParamSetInit
 * 描述  ： 初始化 RF/CF AF MODU LEV span marker 6个按键
 * 参数  ： 空参数
 * 返回值： 无返回值
**/
static void MenuBarModeBasicParamSetInit(void)
{
	strfunc_list.head_init(&str_modebasicparamset.head);
	modebasicparamset.RFCF.func = NULL;
	modebasicparamset.RFCF.longfunc = NULL;
	modebasicparamset.RFCF.shiftfunc = NULL;
	modebasicparamset.RFCF.pi8_text = NULL;
	modebasicparamset.RFCF.u16_keyBind = KEY_NOR_RFCF_DOWN;
	modebasicparamset.RFCF.u16_longkeyBind = KEY_NOR_RFCF_LONG;
	modebasicparamset.RFCF.u16_shiftkeyBind = KEY_MUX_RFCF_DOWN;
	strfunc_menuBar.add(&modebasicparamset.RFCF,&str_modebasicparamset.head);

	modebasicparamset.AF.func = NULL;
	modebasicparamset.AF.longfunc = NULL;
	modebasicparamset.AF.shiftfunc = NULL;
	modebasicparamset.AF.pi8_text = NULL;
	modebasicparamset.AF.u16_keyBind = KEY_NOR_AF_DOWN;
	modebasicparamset.AF.u16_longkeyBind = KEY_NOR_AF_LONG;
	modebasicparamset.AF.u16_shiftkeyBind = KEY_MUX_AF_DOWN;
	strfunc_menuBar.add(&modebasicparamset.AF,&str_modebasicparamset.head);

	modebasicparamset.Modu.func = NULL;
	modebasicparamset.Modu.longfunc = NULL;
	modebasicparamset.Modu.shiftfunc = NULL;
	modebasicparamset.Modu.pi8_text = NULL;
	modebasicparamset.Modu.u16_keyBind = KEY_NOR_MODU_DOWN;
	modebasicparamset.Modu.u16_longkeyBind = KEY_NOR_MODU_LONG;
	modebasicparamset.Modu.u16_shiftkeyBind = KEY_MUX_MODU_DOWN;
	strfunc_menuBar.add(&modebasicparamset.Modu,&str_modebasicparamset.head);

	modebasicparamset.LEV.func = NULL;
	modebasicparamset.LEV.longfunc = NULL;
	modebasicparamset.LEV.shiftfunc = NULL;
	modebasicparamset.LEV.pi8_text = NULL;
	modebasicparamset.LEV.u16_keyBind = KEY_NOR_LEV_DOWN;
	modebasicparamset.LEV.u16_longkeyBind = KEY_NOR_LEV_LONG;
	modebasicparamset.LEV.u16_shiftkeyBind = KEY_MUX_LEV_DOWN;
	strfunc_menuBar.add(&modebasicparamset.LEV,&str_modebasicparamset.head);

	modebasicparamset.Span.func = NULL;
	modebasicparamset.Span.longfunc = NULL;
	modebasicparamset.Span.shiftfunc = NULL;
	modebasicparamset.Span.pi8_text = NULL;
	modebasicparamset.Span.u16_keyBind = KEY_NOR_SPAN_DOWN;
	modebasicparamset.Span.u16_longkeyBind = KEY_NOR_SPAN_LONG;
	modebasicparamset.Span.u16_shiftkeyBind = KEY_MUX_SPAN_DOWN;
	strfunc_menuBar.add(&modebasicparamset.Span,&str_modebasicparamset.head);

	modebasicparamset.Marker.func = NULL;
	modebasicparamset.Marker.longfunc = NULL;
	modebasicparamset.Marker.shiftfunc = NULL;
	modebasicparamset.Marker.pi8_text = NULL;
	modebasicparamset.Marker.u16_keyBind = KEY_NOR_MARK_DOWN;
	modebasicparamset.Marker.u16_longkeyBind = KEY_NOR_MARK_LONG;
	modebasicparamset.Marker.u16_shiftkeyBind = KEY_MUX_MARK_DOWN;
	strfunc_menuBar.add(&modebasicparamset.Marker,&str_modebasicparamset.head);

	modebasicparamset.User1.func = NULL;
	modebasicparamset.User1.longfunc = NULL;
	modebasicparamset.User1.shiftfunc = NULL;
	modebasicparamset.User1.pi8_text = NULL;
	modebasicparamset.User1.cfun = NULL;
	modebasicparamset.User1.u16_keyBind = KEY_NOR_USER1_DOWN;
	modebasicparamset.User1.u16_longkeyBind = KEY_NOR_USER1_LONG;
	modebasicparamset.User1.u16_shiftkeyBind = KEY_MUX_USER1_DOWN;
	modebasicparamset.User1.u16_continue = KEY_NOR_USER1_CONTINUE;
	strfunc_menuBar.add(&modebasicparamset.User1,&str_modebasicparamset.head);

	modebasicparamset.User2.func = NULL;
	modebasicparamset.User2.longfunc = NULL;
	modebasicparamset.User2.shiftfunc = NULL;
	modebasicparamset.User2.pi8_text = NULL;
	modebasicparamset.User2.cfun = NULL;
	modebasicparamset.User2.u16_keyBind = KEY_NOR_USER2_DOWN;
	modebasicparamset.User2.u16_longkeyBind = KEY_NOR_USER2_LONG;
	modebasicparamset.User2.u16_shiftkeyBind = KEY_MUX_USER2_DOWN;
	modebasicparamset.User2.u16_continue = KEY_NOR_USER2_CONTINUE;
	strfunc_menuBar.add(&modebasicparamset.User2,&str_modebasicparamset.head);

	str_modebasicparamset.temphead = str_modebasicparamset.head.next;
}

static bool menuBar_init(void)
{
	bool b_return = true;
	str_menuBar.b_refreshAll = true;
	menuBar_themeInit();
	menuBar_listInit();
	menuBar_disInit();
    menubarcommonbattoninit();
	MenuBarModeBasicParamSetInit();

	return b_return;
}

static void menuBar_dis(menuStr *pstr_menu, uint8_t index)
{
	switch(pstr_menu->background_color_index)
	{
		case 0:	{
			menu_background_style[index].body.grad_color = LV_COLOR_SILVER; menu_background_style[index].body.main_color = LV_COLOR_SILVER;break;
		}
		case 1:	{
			menu_background_style[index].body.grad_color = LV_COLOR_GREEN; 	menu_background_style[index].body.main_color = LV_COLOR_GREEN; break;
		}
		case 2:	{
			menu_background_style[index].body.grad_color = LV_COLOR_ORAGNERED;   	menu_background_style[index].body.main_color = LV_COLOR_ORAGNERED; break;
		}
		case 3:	{
			menu_background_style[index].body.grad_color = LV_COLOR_ORANGE_Q;   	menu_background_style[index].body.main_color = LV_COLOR_ORANGE_Q; break;
		}
		case 4:	{
			menu_background_style[index].body.grad_color = LV_COLOR_SKY_BLUE;   	menu_background_style[index].body.main_color = LV_COLOR_SKY_BLUE; break;
		}

		case 5:	{
			menu_background_style[index].body.grad_color = LV_COLOR_LIME;   	menu_background_style[index].body.main_color = LV_COLOR_LIME; break;
		}
		case 6:	{
				menu_background_style[index].body.grad_color = LV_COLOR_TOMATO;   	menu_background_style[index].body.main_color = LV_COLOR_TOMATO; break;
			}
		case 7:	{
				menu_background_style[index].body.grad_color = LV_COLOR_YELLOW;   	menu_background_style[index].body.main_color = LV_COLOR_YELLOW; break;
			}
		case 8:	{
				menu_background_style[index].body.grad_color = LV_COLOR_SG;   	menu_background_style[index].body.main_color = LV_COLOR_SG; break;
			}
		default:break;
	}
	// 显示黑色字体
	if(pstr_menu->background_color_index == 0 ||
			pstr_menu->background_color_index == 3 ||
			pstr_menu->background_color_index == 4 ||
			pstr_menu->background_color_index == 5 ||
			pstr_menu->background_color_index == 7 ||
			pstr_menu->background_color_index == 8)
	{

		if(pstr_menu->background_color_index == 0)
		{
			if(pstr_menu->background_color_index_mask == 1)
			{
				menu_background_style[index].text.color = LV_COLOR_WHITE;
			}
			else
			{
				menu_background_style[index].text.color = LV_COLOR_BLACK;
			}
		}
		else
		{
			menu_background_style[index].text.color = LV_COLOR_BLACK;
		}

	}
	else
	{
		menu_background_style[index].text.color = LV_COLOR_WHITE;
	}



	switch(str_menuBar.en_lev)
	{
		case MENU_LEV1:
		{
			lv_obj_set_style(str_menuBar.pstr_menuBarUI[index], &menu_background_style[index]);
			lv_label_set_style(str_menuBar.pstr_menu[index],  &menu_background_style[index]);
			lv_label_set_text(str_menuBar.pstr_menu[index], pstr_menu->pi8_text);
			lv_obj_align(str_menuBar.pstr_menu[index],NULL,LV_ALIGN_CENTER, 0, 0);
		}break;
		case MENU_LEV2:
		{
			lv_obj_set_style(str_menuBar.pstr_menuBarUI[index], &menu_background_style[index]);
			lv_label_set_style(str_menuBar.pstr_menu[index],  &menu_background_style[index]);
			lv_label_set_text(str_menuBar.pstr_menu[index], pstr_menu->pi8_text);
			lv_obj_align(str_menuBar.pstr_menu[index],NULL,LV_ALIGN_CENTER, 0, 0);
		}break;
		case MENU_LEV3:
		{
			lv_obj_set_style(str_menuBar.pstr_menuBarUI[index], &menu_background_style[index]);
			lv_label_set_style(str_menuBar.pstr_menu[index],  &menu_background_style[index]);
			lv_label_set_text(str_menuBar.pstr_menu[index], pstr_menu->pi8_text);
			lv_obj_align(str_menuBar.pstr_menu[index],NULL,LV_ALIGN_CENTER, 0, 0);
		}break;
		default:break;
	}
}

/**
 * 函数名： ModeBasicParamSet_Refrsh
 * 描述  ： RF/CF AF MODU LEV 的按键扫描
 * 参数  ： 空参数
 * 返回值： 无返回值
**/
static void modebasicparamset_Refresh(uint16_t u16Temp)
{
	if(CUR_UI_STATUS == SPECTRUM)
	{
		if(spec_autoSet_flag == true)return;
	}
	menuStr* pstr_menu;
	struct list_head* pstr_head = str_modebasicparamset.temphead;
	if(pstr_head == NULL)return;
	do
	{
		pstr_menu = list_entry(pstr_head,typeof(*pstr_menu),str_node);
		if(u16Temp == pstr_menu->u16_keyBind)
		{
			if(pstr_menu->func != NULL)
			{
				clear_mode_press_cnt();
				pstr_menu->func(NULL);
			}
			shiftflag = clear_shiftFlag();
			break ;
		}
		else if(u16Temp == pstr_menu->u16_longkeyBind)
		{
			if(pstr_menu->longfunc != NULL)
			{
				clear_mode_press_cnt();
				pstr_menu->longfunc(NULL);
			}
			shiftflag = clear_shiftFlag();
			break;
		}
		else if(u16Temp == pstr_menu->u16_shiftkeyBind)
		{
			if(pstr_menu->shiftfunc != NULL)
			{
				clear_mode_press_cnt();
				pstr_menu->shiftfunc(NULL);
			}
			shiftflag = false;
			break;
		}
		else if(u16Temp == pstr_menu->u16_continue)
		{
			if(pstr_menu->cfun != NULL)
			{
				clear_mode_press_cnt();
				pstr_menu->cfun(NULL);
			}
			shiftflag = false;
			break;
		}
		pstr_head = pstr_head->next;
		if(pstr_head == &str_modebasicparamset.head) pstr_head = pstr_head->next;
	}while(pstr_head != str_modebasicparamset.temphead);
//	printf_str("KEY = %x\n",u16Temp);
}

/**
 * 函数名： commonbatton_refresh
 * 描述  ： 公共按键扫描 mode fun str/stop shift power
 * 参数  ： 空参数
 * 返回值： 无返回值
**/
static void commonbatton_refresh(uint16_t u16Temp)
{
	if(CUR_UI_STATUS == SPECTRUM)
	{
		if(spec_autoSet_flag == true)return;
	}
	menuStr* pstr_menu;
	struct list_head* pstr_head = str_commonmenuHead.temphead;
	if(pstr_head == NULL)return;
	do
	{
		pstr_menu = list_entry(pstr_head,typeof(*pstr_menu),str_node);

		if(u16Temp == pstr_menu->u16_keyBind)
		{
			if(pstr_menu->func != NULL)
			{
//				return_modefun(mode_fun);
				pstr_menu->func(NULL);
			}
			shiftflag = clear_shiftFlag();
			break;
		}
		else if(u16Temp == pstr_menu->u16_longkeyBind)
		{
			if(pstr_menu->longfunc != NULL)
			{
//				return_modefun(mode_fun);
				pstr_menu->longfunc(NULL);
			}
			shiftflag = clear_shiftFlag();
			break;
		}
		else if(u16Temp == pstr_menu->u16_shiftkeyBind)
		{
			if(pstr_menu->shiftfunc != NULL)
			{
//				return_modefun(mode_fun);
				pstr_menu->shiftfunc(NULL);
			}
			shiftflag = false;
			break;
		}
		pstr_head = pstr_head->next;
		if(pstr_head == &str_commonmenuHead.head) pstr_head = pstr_head->next;
	}while(pstr_head != str_commonmenuHead.temphead);
}
#include "../common/statusBar.h"
static warnStr warn_invKey =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};

static void cfg_out_put(char * txt,int time)
{
	strfunc_statusBar.warn_on(&warn_invKey, txt);
}
uint8_t menu_lock_mode = 2;
static bool menuBarLockFun(uint16_t key,bool lock_flag)
{

	if(lock_flag == false)
	{
//		printf_str("key = %d\n",key);
		return false;
	}
	else
	{
	    if(menu_lock_mode == 1)//(MOST)锁定所有一级功能和旋钮
		{
			if(GetKeyLock() && (
					   (key == KEY_NOR_NULL)  || (key == KEY_MUX_ENTER_DOWN) || (key == KEY_NOR_SHIFT_DOWN)
					|| (key == KEY_NOR_POWER_DOWN)  || (key == KEY_MUX_POWER_DOWN)
					|| (key == KEY_MUX_MODE_DOWN)||(key == KEY_NOR_RUN_DOWN)||(key == KEY_NOR_LEV_DOWN)
					|| (key == KEY_MUX_TWO_DOWN)|| (key == KEY_MUX_THREE_DOWN)|| (key == KEY_MUX_FOUR_DOWN)
					|| (key == KEY_MUX_FIVE_DOWN) || (key == KEY_MUX_SIX_DOWN) || (key == KEY_MUX_EIGHT_DOWN)
					|| (key == KEY_MUX_NINE_DOWN)
					|| (key == KEY_NOR_ENCODER_DOWN_DOWN) || (key == KEY_ENCODER_DOWN_FORWARD) || (key == KEY_ENCODER_DOWN_BACKWARD)
//					|| (key == KEY_NOR_ENCODER_UP_DOWN)   || (key == KEY_ENCODER_UP_FORWARD)   || (key == KEY_ENCODER_UP_BACKWARD)
					))
			{
				return false;
			}
			else
			{
				cfg_out_put(config_cp_lan_invkey[str_config.en_lan][APP_CONFIG_NAME],40);
				return true;
			}
		}
		else if(menu_lock_mode == 2)//(MODERATE)锁定一级功能和功能旋钮
		{
			if(GetKeyLock() && (
					   (key == KEY_NOR_NULL)  || (key == KEY_MUX_ENTER_DOWN) || (key == KEY_NOR_SHIFT_DOWN)
					|| (key == KEY_NOR_POWER_DOWN)  || (key == KEY_MUX_POWER_DOWN)
//					||(key == KEY_NOR_RUN_DOWN)
					|| (key == KEY_MUX_MODE_DOWN)||(key == KEY_NOR_LEV_DOWN)
					|| (key == KEY_MUX_TWO_DOWN)|| (key == KEY_MUX_THREE_DOWN)|| (key == KEY_MUX_FOUR_DOWN)
					|| (key == KEY_MUX_FIVE_DOWN) || (key == KEY_MUX_SIX_DOWN) || (key == KEY_MUX_EIGHT_DOWN)
					|| (key == KEY_MUX_NINE_DOWN)
					|| (key == KEY_NOR_ENCODER_DOWN_DOWN) || (key == KEY_ENCODER_DOWN_FORWARD) || (key == KEY_ENCODER_DOWN_BACKWARD)
					|| (key == KEY_NOR_ENCODER_UP_DOWN)   || (key == KEY_ENCODER_UP_FORWARD)   || (key == KEY_ENCODER_UP_BACKWARD)
			))
			{
				return false;
			}
			else
			{
				cfg_out_put(config_cp_lan_invkey[str_config.en_lan][APP_CONFIG_NAME],40);
				return true;
			}
		}
		else if(menu_lock_mode == 3)//(LIGHT)只锁定一级功能
		{
			if(GetKeyLock() && (
					   key == KEY_NOR_NULL  || key == KEY_MUX_ENTER_DOWN || key == KEY_NOR_SHIFT_DOWN
					|| key == KEY_NOR_POWER_DOWN  || key == KEY_MUX_POWER_DOWN
//					|| (key == KEY_MUX_MODE_DOWN) || (key == KEY_MUX_FOUR_DOWN) || (key == KEY_MUX_SIX_DOWN) || (key == KEY_MUX_EIGHT_DOWN)
					|| key == KEY_NOR_ENCODER_DOWN_DOWN || key == KEY_ENCODER_DOWN_FORWARD || key == KEY_ENCODER_DOWN_BACKWARD
					|| key == KEY_NOR_ENCODER_UP_DOWN   || key == KEY_ENCODER_UP_FORWARD   || key == KEY_ENCODER_UP_BACKWARD
					|| key == KEY_NOR_ENCODER_USER_DOWN   || key == KEY_ENCODER_USER_FORWARD   || key == KEY_ENCODER_USER_BACKWARD
//					||(key == KEY_NOR_RUN_DOWN)
			))
			{
				return false;
			}
			else
			{
				cfg_out_put(config_cp_lan_invkey[str_config.en_lan][APP_CONFIG_NAME],40);
				return true;
			}
		}
		else if(menu_lock_mode == 4)//(Knob)只锁定旋钮
		{
			if(GetKeyLock() && ((key == KEY_NOR_ENCODER_DOWN_DOWN || key == KEY_ENCODER_DOWN_FORWARD || key == KEY_ENCODER_DOWN_BACKWARD
					        || key == KEY_NOR_ENCODER_UP_DOWN   || key == KEY_ENCODER_UP_FORWARD   || key == KEY_ENCODER_UP_BACKWARD
							|| key == KEY_NOR_ENCODER_USER_DOWN   || key == KEY_ENCODER_USER_FORWARD   || key == KEY_ENCODER_USER_BACKWARD
							) && key != KEY_NOR_NULL ))
			{
				cfg_out_put(config_cp_lan_invkey[str_config.en_lan][APP_CONFIG_NAME],40);
				return true;
			}
		}
		else//ALL完全锁定
		{
			if(GetKeyLock() && key != KEY_NOR_NULL  && key != KEY_MUX_ENTER_DOWN  && key != KEY_NOR_POWER_DOWN
					&& key != KEY_MUX_POWER_DOWN && key != KEY_NOR_POWER_CONTINUE)
			{
				cfg_out_put(config_cp_lan_invkey[str_config.en_lan][APP_CONFIG_NAME],40);
				return true;
			}
		}
		return false;
	}

}
/**
 * 函数名： GetKeyBordLockFlag
 * 描述  ： 检测键盘是否锁定
 * 参数  ： key 当前键值
 * 返回值： 锁定返回真，未锁定返回假
 */

static bool GetKeyBordLockFlag(uint16_t key)
{
#if 0
	if(key == KEY_NOR_SHIFT_DOWN) shiftfun(NULL);
	if(GetShiftFlag())
	{
		if(key == KEY_NOR_ENTER_DOWN)
		{
			lockflag = !lockflag;
			shiftflag = false;
		}
	}
#else
	if(key == KEY_NOR_SHIFT_DOWN || key == KEY_MUX_SHIFT_DOWN)
	{
		shiftfun(NULL);
		shiftflag_lock_other = false;
	}
	else if(GetKeyLock() && key != KEY_NOR_NULL  && key != KEY_MUX_ENTER_DOWN  && key != KEY_NOR_POWER_DOWN  && key != KEY_MUX_POWER_DOWN)
	{
		shiftflag_lock = false;
		shiftflag_lock_other = true;
		shiftflag = false;
	}
	else if(GetKeyLock() && key != KEY_NOR_NULL  && key != KEY_MUX_ENTER_DOWN && (key == KEY_NOR_POWER_DOWN || key == KEY_MUX_POWER_DOWN))
	{
		lockflag = !lockflag;
		shiftflag = false;
		shiftflag_lock = false;
		shiftflag_lock_other = false;
	}
	else if(key >= 0x8021 && key <= 0x803e)
	{
		shiftfun(NULL);
		shiftflag_lock_other = false;
	}

	if(key == KEY_MUX_ENTER_DOWN)
	{
		lockflag = !lockflag;
		shiftflag = false;
		shiftflag_lock = false;
		shiftflag_lock_other = false;
	}
#endif
	return menuBarLockFun(key,lockflag);
//	return lockflag;
}

/**
 * 函数名： GetKeyLock
 * 描述  ： 获取键盘锁定标记
 * 参数  ： 空参数
 * 返回值： 返回锁定标记
 */
bool GetKeyLock(void)
{
	return lockflag;
}

/**
 * 函数名： GetScrTestFlag
 * 描述  ： 获取屏幕测试的功能函数
 * 参数  ： 空参数
 * 返回值： 使能测试返回真，否则返回假
 */
static bool GetScrTestFlag(void)
{
	bool flag = false;
	flag = ConfigGetScrTestFlag();
	return flag;
}

/**
 * 函数名： ScrTest
 * 描述  ： 执行屏幕测试功能
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void ScrTest(void)
{
	ConfigScrTest();
}
extern int source_init(void * param);
extern int interferometer_init(void * param);
extern int app_receiver_enter(void *parameter);
extern int app_spec_enter(void *parameter);
//刷新mode 按键按下后对应按键的高亮.
static void refresh_modeBut_color(menuStr *pstr_menu,struct list_head *pstr_head)
{
	if(pstr_head->prev != &str_menuHead)
	{
		return;
	}
	switch(CUR_UI_STATUS)
	{
		case(RECEIVER):{
			if(pstr_menu->func == app_receiver_enter)
			{
				pstr_menu->background_color_index = 4;
			}
			else
			{
				pstr_menu->background_color_index = 0;
			}
			break;
		}
		case(SPECTRUM):{
			if(pstr_menu->func == app_spec_enter)
			{
				pstr_menu->background_color_index = 4;
			}
			else
			{
				pstr_menu->background_color_index = 0;
			}
			break;
		}
		case(SOURCE):{
			if(pstr_menu->func == source_init)
			{
				pstr_menu->background_color_index = 4;
			}
			else
			{
				pstr_menu->background_color_index = 0;
			}
			break;
		}
		case(INTERFEROMETER):{
			if(pstr_menu->func == interferometer_init)
			{
				pstr_menu->background_color_index = 4;
			}
			else
			{
				pstr_menu->background_color_index = 0;
			}
			break;
		}
		default:{
			pstr_menu->background_color_index = 0;
			break;
		}
	}

}
static void menuBarBut_refresh(uint16_t u16Temp)
{
//	if(u16Temp != 3840)
//	printf_str("u16Temp = 0x%x\n",u16Temp);
	menuStr *pstr_menu;
	struct list_head *pstr_head = str_menuBar.pstr_menuHead;
	if(pstr_head == NULL) return;
	for(uint8_t i = 0; i < MENU_NUMBER_OF_ONE_PAGE; i++)
	{
		pstr_menu = list_entry(pstr_head, typeof(*pstr_menu), str_node);  //获取此条目结构g

		refresh_modeBut_color(pstr_menu,str_menuBar.pstr_menuHead);

		// display this menu
		menuBar_dis(pstr_menu, i);

		if(u16Temp == KEY_NOR_POWER_DOWN)
		{
			appCfg_powerOff();
		}

//		printf_str("u16Temp = %x\n",u16Temp);
		if(u16Temp == pstr_menu->u16_keyBind)
		{
//			printf_str("u16Temp = %x\n",u16Temp);
			if(pstr_menu->func != NULL)
			{
//				printf_str("u16Temp = %x\n",u16Temp);
				clear_mode_press_cnt();
				pstr_menu->func(NULL);
			}

			shiftflag = clear_shiftFlag();
			break;
		}
		else if(u16Temp == pstr_menu->u16_longkeyBind)
		{
			if(pstr_menu->longfunc != NULL)
			{
				clear_mode_press_cnt();
				pstr_menu->longfunc(NULL);
			}
			shiftflag = clear_shiftFlag();
			break;
		}
		else if(u16Temp == pstr_menu->u16_shiftkeyBind)
		{
			if(pstr_menu->shiftfunc != NULL)
			{
				clear_mode_press_cnt();
				pstr_menu->shiftfunc(NULL);
			}
			shiftflag = false;
			break;
		}
		else if(u16Temp == pstr_menu->u16_continue)
		{
//			printf_str("u16_continue = 0x%x\n",pstr_menu->u16_continue);
			if(pstr_menu->cfun != NULL)
			{
//				printf_str("pstr_menu->cfun = 0x%p\n",pstr_menu->cfun);
				clear_mode_press_cnt();
				pstr_menu->cfun(NULL);
			}
			shiftflag = clear_shiftFlag();
			break;
		}
//		printf_str("u16_continue = 0x%x\n",pstr_menu->u16_continue);
		pstr_head = pstr_head->next;
	}
}
/**
 * 函数名： menuBar_scanning
 * 描述  ： 正常功能扫描键盘
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static uint64_t OneMinCnt = 0;
static uint32_t LowOneMinCnt = 0;
static uint32_t LowFirstMinCnt = 0;
extern void AutoPowerOFF(uint8_t style);
extern void PowerLowAutoOFF(uint8_t style);
extern void sd_card_status_refresh(uint8_t status);
extern void recvDealRecordStatus(void);
cfg_voltage * getpower_lev(void)
{
	static cfg_voltage voltage;
	itf_get_vlg(&voltage);

    return  &voltage;
}
static void FindSdCard_flag(void)
{
	static uint8_t index = 0;
	if(index < 4) //4*50ms = 200ms
	{
		index++;
		return;
	}
	else
	{
		index = 0;
	}
	uint8_t flag = itf_sdCard_status();
	extern uint8_t sd_card_status;
	if(sd_card_status != flag)
	{
		sd_card_status_refresh(flag);
		recvDealRecordStatus();
	}
	sd_card_status = flag;
}
#include "fpga_picker.inc"
static void menuBar_scanning(uint16_t u16Temp)
{
    if (picker_handle(u16Temp)) u16Temp = KEY_NOR_NULL;
	menuBarBut_refresh(u16Temp);
	commonbatton_refresh(u16Temp);
	digitalbatton_refresh(u16Temp);
	modebasicparamset_Refresh(u16Temp);
	public_shiftfun(u16Temp);
    if(OneMinCnt < 1200)
    {
    	OneMinCnt++;
    }
    else
    {
    	OneMinCnt = 0;
    	AutoPowerOFF(0);
    }

    if(LowFirstMinCnt < 200)
    {
    	LowFirstMinCnt++;
    }
    else
    {
//    	printf_str("LowFirstMinCnt");
    	LowFirstMinCnt = 0;
    	cfg_voltage *voltage = getpower_lev();
        if(voltage->battery_voltage < 6.4 && voltage->charge_voltage < 8.0)
        {
//        	printf_str("LowFirstMinCnt");
            if(LowOneMinCnt < 6)
            {
            	LowOneMinCnt++;
            	PowerLowAutoOFF(1);
            }
            else
            {
            	LowOneMinCnt = 0;
//            	AutoPowerOFF(0);
            	PowerLowAutoOFF(0);
            }
        }
    }
    FindSdCard_flag();
}
void into_modeFun(void)
{
	menuBar_scanning(KEY_NOR_MODE_DOWN);
}
void Auto_powerOff_clear_cnt(void)
{
	OneMinCnt = 0;
}

/**
 * @brief iterate menu list
 */
extern void AutoPowerOFF(uint8_t style);
#include "recover.inc"
static void menuBar_refresh(void)
{

	static uint16_t key = 0;
	uint16_t key_temp = key;
	key = strfunc_common.key_val();
    kc_recover_tick(key);
	if(key_temp != key)
	{
		AutoPowerOFF(1);
	}
	if(GetKeyBordLockFlag(key))
	{
		return;
	}
	else if(GetScrTestFlag() && key != 0x0f00)
	{
		ScrTest();
		return ;
	}

	else menuBar_scanning(key);
}


void into_current_work_mode(uint8_t ui_state)
{
	switch(ui_state)
	{
		case RECEIVER:	menuBar_scanning(KEY_NOR_F1_DOWN); break;	//receiver
		case SPECTRUM:	menuBar_scanning(KEY_NOR_F2_DOWN); break;	//spectrum
		case SOURCE:	menuBar_scanning(KEY_NOR_F3_DOWN); break;	//source
		case INTERFEROMETER: menuBar_scanning(KEY_NOR_F4_DOWN);	break;	//interferometer// menuBar_scanning(KEY_NOR_F3_DOWN);
		case COMPASS:   menuBar_scanning(KEY_NOR_F5_DOWN); break;	//compass
//		case VNA:	menuBar_scanning(KEY_NOR_F5_DOWN); 	break;	//vna//menuBar_scanning(KEY_NOR_F2_DOWN);
//		case TRANSMITTER: menuBar_scanning(KEY_NOR_F5_DOWN); break;	//transmitter
		case CONFIG:menuBar_scanning(KEY_NOR_FUNC_DOWN); break;	//config
		default:	menuBar_scanning(KEY_NOR_F1_DOWN); break;
	}
}

/**
 * @brief add a node at head tail
 */
static void menuBar_add(menuStr *pstr_menu, struct list_head *pstr_head)
{
	strfunc_list.add_tail(&pstr_menu->str_node, pstr_head);
}

extern void centerspan_setting_fault_handler(void);
static int menuBar_checkout2Next(void *parameter)
{
	if(CUR_UI_STATUS == SPECTRUM)
	{
		centerspan_setting_fault_handler();
	}
//	MENU_TRACE("check out 2 next page\n");
	for(uint8_t i = 0; i < MENU_NUMBER_OF_ONE_PAGE; i++)
	{
		str_menuBar.pstr_menuHead = str_menuBar.pstr_menuHead->next;
	}
	return 0;
}
static int menuBar_checkout2Prev(void *parameter)
{
	if(CUR_UI_STATUS == SPECTRUM)
	{
		centerspan_setting_fault_handler();
	}
//	MENU_TRACE("check out 2 prev page\n");
	for(uint8_t i = 0; i < MENU_NUMBER_OF_ONE_PAGE; i++)
	{
		str_menuBar.pstr_menuHead = str_menuBar.pstr_menuHead->prev;
	}
	return 0;
}
/**
 * @brief insert "next" and "prev" node automatically
 */
static void menuBar_insert(void)
{
	struct list_head *pstr_head = str_menuBar.pstr_menuHead;
	bool b_out = false;
	uint8_t u8_menuCount = 0;
	do
	{
		pstr_head = pstr_head->next;
		if(str_menuBar.pstr_menuHead != pstr_head)
		{
			u8_menuCount++;
			//MENU_TRACE("u8_menuCount=%d\n",u8_menuCount);
			if(u8_menuCount % MENU_NUMBER_OF_ONE_PAGE == 0)
			{
				if(str_menuBar.pstr_menuHead != pstr_head->next)
				{
					/// insert next and prev
					//MENU_TRACE("insert next and prev menu at %d\n", u8_menuCount);
					menuStr *pstr_menuNext = (menuStr *)malloc(sizeof(menuStr));
					pstr_menuNext->func = menuBar_checkout2Next;
					pstr_menuNext->pi8_text = cp_lan[str_menuBar.en_lan][MENU_NEXT];
					pstr_menuNext->u16_keyBind = KEY_NOR_F5_DOWN;
					strfunc_list.add_tail(&pstr_menuNext->str_node, pstr_head);

					menuStr *pstr_menuPrev = (menuStr *)malloc(sizeof(menuStr));
					pstr_menuPrev->func = menuBar_checkout2Prev;
					pstr_menuPrev->pi8_text = cp_lan[str_menuBar.en_lan][MENU_PREV];
					pstr_menuPrev->u16_keyBind = KEY_NOR_F1_DOWN;
					strfunc_list.add_tail(&pstr_menuPrev->str_node, pstr_head);

					u8_menuCount += 2;
				}
				else
				{
					/// out of there
					b_out = true;
				}
			}
			else
			{

			}
		}
		else
		{
			b_out = true;
		}

	}while(b_out == false);
	/// insert blank
	uint8_t u8_blank = MENU_NUMBER_OF_ONE_PAGE - (u8_menuCount % MENU_NUMBER_OF_ONE_PAGE);
	//MENU_TRACE("insert blank menu number is %d\n", u8_blank);
	for(uint8_t i = 0; i < u8_blank; i++)
	{
		menuStr *pstr_menu = (menuStr *)malloc(sizeof(menuStr));
		pstr_menu->func = NULL;
		pstr_menu->pi8_text = "----";
		pstr_menu->u16_keyBind = 0xffff;
		strfunc_list.add_tail(&pstr_menu->str_node, str_menuBar.pstr_menuHead);   //strfunc_list.add_tail(&pstr_menu->str_node, pstr_head);
	}

	/// get the first node
	str_menuBar.pstr_menuHead = str_menuBar.pstr_menuHead->next;
}

//extern struct list_head  str_specmenuHead;
static void menuBar_changeHead(struct list_head *pstr_head, menuLevEnum en_lev)
{
	str_menuBar.pstr_menuHead = pstr_head; //(str_menuBar.pstr_menuHead, MENU_LEV1);
	str_menuBar.en_lev = en_lev;
	if(str_menuBar.en_lev == MENU_LEV1)
	{
		str_menuBar.pstr_menuHead = &str_menuHead;
	}
	if(str_menuBar.en_lev==MENU_LEV3)
	{
		str_menuBar.pstr_menuHead = str_menuBar.pstr_menuHead->next;
	}
	assert(!strfunc_list.is_empty(str_menuBar.pstr_menuHead));
}

void menuBar_strInit(void)
{
	strfunc_menuBar.init = menuBar_init;
	strfunc_menuBar.refresh = menuBar_refresh;
	strfunc_menuBar.add = menuBar_add;  //在指定的条目之前插入一个新条目
	strfunc_menuBar.changeHead = menuBar_changeHead;
	strfunc_menuBar.insert = menuBar_insert;
}
/**
 * 函数名：MenuBar_StrRest
 * 描述  ：将外部改变过的菜单栏链表表头复位，以便于重新设置其他模式
 * 参数  ：无参数
 * 返回值：无返回值
**/
void MenuBar_StrRest(void)
{
	strfunc_menuBar.changeHead(str_menuBar.pstr_menuHead, MENU_LEV1);
	str_menuBar.pstr_menuHead = str_menuBar.pstr_menuHead->next;
}

/**
 * 函数名： GetShiftFlag
 * 描述  ： 获取 shift 状态
 * 参数  ： 空参数
 * 返回值： 返回 shift 状态
 */
bool GetShiftFlag(void)
{
	return shiftflag;
}

bool GetShiftFlagLock(void)
{
	return shiftflag_lock;
}

bool GetShiftFlagLock_other(void)
{
	return shiftflag_lock_other;
}

struct list_head * get_str_menubar_menuhead(void)
{
	return str_menuBar.pstr_menuHead;
}

void program_generate_keyvalue(uint16_t key)
{
	menuBar_scanning(key);
}






