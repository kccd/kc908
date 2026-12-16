/*
 * statusBar.c
 *
 *  Created on: Sep 18, 2017
 *      Author: root
 */
//#define STATUS_DEBUG
#ifdef STATUS_DEBUG
#define STATUS_TRACE	printf
#else
#define NDEBUG
#define STATUS_TRACE(...)
#endif
#include "statusBar.h"
#include <stdio.h>
#include <time.h>
#include <assert.h>
#include <stdlib.h>

//#include "../../misc/misc.h"
#include "../../lvgl/lvgl.h"
#include "../../lvgl/lv_draw/lv_draw.h"
#include "../app_config/app_config.h"
#include "../app_config/app_cfg_sysset_basic.h"
#include "../app_receiver/app_recv_basic.h"
#include "list.h"
#include "common.h"

static char* githight(void); //获取高度
/**
 * @brief status theme
 */
typedef enum
{
	STATUS_OBJ_BAR,
	STATUS_OBJ_LOGO,
	STATUS_OBJ_MODEL,
	STATUS_OBJ_WORKMODE,
	STATUS_OBJ_RUNSTOP,
	STATUS_OBJ_WARN,
	STATUS_OBJ_VOLTAGE,
	STATUS_OBJ_HIGHT,
	STATUS_OBJ_TIME,
	STATUS_OBJ_SHIFT,
	STATUS_OBJ_LOCK,
	STATUS_OBJ_SYMBOL_BAT,
	STATUS_OBJ_SYMBOL_RUNSTOP,
	STATUS_OBJ_SYMBOL_PORT1,
	STATUS_OBJ_SYMBOL_PORT2,
	STATUS_OBJ_SYMBOL_MUTE,
	STATUS_OBJ_SYMBOL_HIGH,
	STATUS_OBJ_USERNAME,
	STATUS_OBJ_COUNT,
}statusObjIndexEnum;

static lv_style_t pstr_style[THEME_COUNT][STATUS_OBJ_COUNT];
/**
 * @brief status language
 */
typedef enum
{
	STATUS_WARN_TEST,
	STATUS_LAN_COUNT,
}statusLanIndexEnum_t;
static const char *cp_lan[LANGUAGE_COUNT][STATUS_LAN_COUNT] =
{
	/// English
	{"Test mode."},
	/// Chinese simplified
	{"测试模式"},              //娴嬭瘯妯″紡
	/// Chinese traditional
	{"测试模式"},
};
static const char *cp_logo[LANGUAGE_COUNT][STATUS_LAN_COUNT] =
{
	{"#"},
	{"#"},
	{"#"},
};
static const char *cp_model[LANGUAGE_COUNT][STATUS_LAN_COUNT] =
{
	{"KC908"},
	{"KC908"},
	{"KC908"},
};

//static warnStr str_warn_test =
//{
//	.str_dis.str_disBase.b_isDis = true,
//	.str_dis.str_disBase.i8_loopCount = LOOP_FOREVER,
//	.str_dis.str_disBase.u16_onCount = 20,
//	.str_dis.str_disBase.u16_offCount = 5,
//};

struct {
	const char *logo;
	const char *model;
	const char *mode;
	const char *runflag;
	const char *warn;
	const char *power;
	const char *hight;
}statusbartext;

/**
 * @brief time
 */
#define STATUS_TIME_BUFFER_SIZE	(32)

typedef struct
{
	char *pi8_disBuf;	//date
	char *disBuf_time;	//time
}timeStr;

typedef struct
{
	bool 			b_refreshAll;
	themeEnum		en_theme;
	languageEnum	en_lan;
	timeStr			str_time;
	lv_obj_t 		*pstr_statusBarUI;  //鐖跺璞★紝浠ヤ笅鍏ㄤ负瀛愬璞�
	lv_obj_t 		*pstr_timeUI;
	lv_obj_t 		*pstr_warnUI;
	lv_obj_t 		*pstr_userNameUI;
	lv_obj_t        *pstr_logoUI;
	lv_obj_t        *pstr_modelUI;
	lv_obj_t        *pstr_workmodeUI;
//	lv_obj_t        *pstr_runflagUI;
	lv_obj_t        *pstr_voltageUI;
	lv_obj_t        *pstr_heightUI;
	lv_obj_t        *pstr_shift;
	lv_obj_t        *pstr_shiftback;
	lv_obj_t        *pstr_keylock;
	lv_obj_t        *pstr_keylockback;
	lv_obj_t 		*pstr_symbol_bat;
	lv_obj_t 		*pstr_symbol_runstop;
	lv_obj_t 		*pstr_symbol_port1;
	lv_obj_t 		*pstr_symbol_port2;
	lv_obj_t  		*charge_symbol;
	lv_obj_t 		*pstr_temprHigh;

	lv_obj_t 		*pstr_symbol_mute;
	lv_obj_t 		*pstr_symbol_speaker;
}statusBarStr;
extern lv_font_t kcfont24equaldgt;
struct list_head str_warn_head;
static statusBarStr str_statusBar;
statusBarFuncStr strfunc_statusBar;
static uint8_t warning_obj_created = 0;
static lv_style_t style_charge_symbol;

static warnStr warn_Msg =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};
static void WarningMsg(char * txt)
{
	strfunc_statusBar.warn_on(&warn_Msg, txt);
	itf_beep_sound(1);
}

static void statusBar_themeInit(void)
{
	lv_style_copy(&pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR], &lv_style_plain);
	pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR].body.main_color = LV_COLOR_MAKE(0x36,0x36,0x36);
	pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR].body.grad_color = LV_COLOR_MAKE(0x36,0x36,0x36);
	pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR].body.opa = LV_OPA_COVER;
//	pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR].body.shadow.width = 2;
//	pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR].body.padding.hor = 2;
//	pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR].body.padding.ver = 2;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR].text.font = LV_FONT_DEFAULT;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR].text.color = LV_COLOR_WHITE;
	//logo
	pstr_style[FLAT_LIGHT][STATUS_OBJ_LOGO] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
    //model
	pstr_style[FLAT_LIGHT][STATUS_OBJ_MODEL] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
//	pstr_style[FLAT_LIGHT][STATUS_OBJ_MODEL].body.main_color = LV_COLOR_RED;	//FOR TEST
//	pstr_style[FLAT_LIGHT][STATUS_OBJ_MODEL].body.grad_color = LV_COLOR_RED;	//FOR TEST
	//workmode
	pstr_style[FLAT_LIGHT][STATUS_OBJ_WORKMODE] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
	//runstop
	pstr_style[FLAT_LIGHT][STATUS_OBJ_RUNSTOP] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
	//warning
	pstr_style[FLAT_LIGHT][STATUS_OBJ_WARN] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
//	pstr_style[FLAT_LIGHT][STATUS_OBJ_WARN].body.empty = false;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_WARN].body.main_color = LV_COLOR_WHITE;	//FOR TEST
	pstr_style[FLAT_LIGHT][STATUS_OBJ_WARN].body.grad_color = LV_COLOR_WHITE;	//FOR TEST
	pstr_style[FLAT_LIGHT][STATUS_OBJ_WARN].text.color = LV_COLOR_RED;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_WARN].body.padding.hor = 3;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_WARN].body.padding.ver = 0;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_WARN].body.radius = 2;
	//battery symbol
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_BAT] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_BAT].text.color = LV_COLOR_WHITE;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_BAT].text.font = &lv_font_dejavu_30;
	//runstop symbol
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_RUNSTOP] = pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_BAT];
//	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_RUNSTOP].text.font = &lv_font_dejavu_20;
	//PORT 1/2 symbol
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_PORT1] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_PORT1].text.font = &lv_font_dejavu_30;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_PORT1].text.color = LV_COLOR_DARK_PORT;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_PORT2] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_PORT2].text.font = &lv_font_dejavu_30;
	//voltage
	pstr_style[FLAT_LIGHT][STATUS_OBJ_VOLTAGE] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
	pstr_style[FLAT_LIGHT][STATUS_OBJ_VOLTAGE].text.font = &kcfont24equaldgt;
	//hight
	pstr_style[FLAT_LIGHT][STATUS_OBJ_HIGHT] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
	pstr_style[FLAT_LIGHT][STATUS_OBJ_HIGHT].text.font = &kcfont24equaldgt;
	//time
	pstr_style[FLAT_LIGHT][STATUS_OBJ_TIME] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
	pstr_style[FLAT_LIGHT][STATUS_OBJ_TIME].text.font = &kcfont24equaldgt;
	//shift
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SHIFT] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SHIFT].body.padding.hor = 2;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SHIFT].body.padding.ver = 2;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SHIFT].text.color = LV_COLOR_RED;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SHIFT].body.border.width = 1;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SHIFT].body.border.color = LV_COLOR_MAKE(0xff, 0x20, 0x20);
	//mute
//	lv_style_copy(&pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_MUTE], &pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_RUNSTOP]);
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_MUTE] = pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_RUNSTOP];
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_HIGH] = pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_RUNSTOP];
	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_HIGH].text.color = LV_COLOR_RED;
//	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_MUTE].body.border.width = 1;
//	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_MUTE].text.color = LV_COLOR_WHITE;
//	pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_MUTE].body.border.color = LV_COLOR_MAKE(0xff, 0x20, 0x20);

	//lock
	pstr_style[FLAT_LIGHT][STATUS_OBJ_LOCK] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
	pstr_style[FLAT_LIGHT][STATUS_OBJ_LOCK].text.color = LV_COLOR_RED;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_LOCK].body.border.width = 1;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_LOCK].body.border.color = LV_COLOR_MAKE(0xff, 0x20, 0x20);

	//
	//username
	pstr_style[FLAT_LIGHT][STATUS_OBJ_USERNAME] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
	pstr_style[FLAT_LIGHT][STATUS_OBJ_USERNAME].text.color = LV_COLOR_WHITE;
	pstr_style[FLAT_LIGHT][STATUS_OBJ_USERNAME].text.font = &kcfont30_genp;

//	//	/**
//	//	 * @brief theme -> flat dark
//	//	 */
//	//	/// status bar
//	lv_style_copy(&pstr_style[FLAT_DARK][STATUS_OBJ_BAR], &lv_style_plain);
//	pstr_style[FLAT_DARK][STATUS_OBJ_BAR].text.color = LV_COLOR_MAKE(0x20, 0x20, 0x20);
//	pstr_style[FLAT_DARK][STATUS_OBJ_BAR].body.opa = LV_OPA_COVER;
//    //
//	pstr_style[FLAT_DARK][STATUS_OBJ_BAR].body.main_color = LV_COLOR_MAKE(0xc9, 0xdb, 0xee);
//	pstr_style[FLAT_DARK][STATUS_OBJ_BAR].body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
//	pstr_style[FLAT_DARK][STATUS_OBJ_BAR].body.opa = LV_OPA_COVER;
//	pstr_style[FLAT_DARK][STATUS_OBJ_BAR].text.font = LV_FONT_DEFAULT;
//	pstr_style[FLAT_DARK][STATUS_OBJ_BAR].text.line_space = 2 * LV_DOWNSCALE;
//	pstr_style[FLAT_DARK][STATUS_OBJ_BAR].text.letter_space = 1 * LV_DOWNSCALE;
//	pstr_style[FLAT_DARK][STATUS_OBJ_BAR].line.width = 1 * LV_DOWNSCALE;
//
//	//logo
//	pstr_style[FLAT_DARK][STATUS_OBJ_LOGO] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
//	//model
//	pstr_style[FLAT_DARK][STATUS_OBJ_MODEL] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
//    //workmode
//	pstr_style[FLAT_DARK][STATUS_OBJ_WORKMODE] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
//	//runstop
//	pstr_style[FLAT_DARK][STATUS_OBJ_RUNSTOP] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
//	/// warning
//	pstr_style[FLAT_DARK][STATUS_OBJ_WARN] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
//	pstr_style[FLAT_DARK][STATUS_OBJ_WARN].text.color = LV_COLOR_MAKE(0xff, 0x20, 0x20);
//	//voltage
//	pstr_style[FLAT_DARK][STATUS_OBJ_VOLTAGE] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
//	//hight
//	pstr_style[FLAT_DARK][STATUS_OBJ_HIGHT] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
//	/// time
//	pstr_style[FLAT_DARK][STATUS_OBJ_TIME] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
//	//shift
//	pstr_style[FLAT_DARK][STATUS_OBJ_SHIFT] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
//	pstr_style[FLAT_DARK][STATUS_OBJ_SHIFT].body.border.width = 1;
//	pstr_style[FLAT_DARK][STATUS_OBJ_SHIFT].text.color = LV_COLOR_MAKE(0xff, 0x20, 0x20);
//	pstr_style[FLAT_DARK][STATUS_OBJ_SHIFT].body.border.color = LV_COLOR_MAKE(0xff, 0x20, 0x20);
//	//lock
//	pstr_style[FLAT_DARK][STATUS_OBJ_LOCK] = pstr_style[FLAT_LIGHT][STATUS_OBJ_BAR];
//	pstr_style[FLAT_DARK][STATUS_OBJ_LOCK].body.border.width = 1;
//	pstr_style[FLAT_DARK][STATUS_OBJ_LOCK].text.color = LV_COLOR_MAKE(0xff, 0x20, 0x20);
//	pstr_style[FLAT_DARK][STATUS_OBJ_LOCK].body.border.color = LV_COLOR_MAKE(0xff, 0x20, 0x20);
//	//pstr_style[FLAT_DARK][STATUS_OBJ_SHIFT].body.grad_color =
//	//pstr_style[FLAT_DARK][STATUS_OBJ_SHIFT].body.main_color =
	/**
	 * @brief get current theme
	 */
	str_statusBar.en_theme = strfunc_app_config.getTheme();
	/**
	 * @brief get current language
	 */
	str_statusBar.en_lan = strfunc_app_config.getLanguage();
}
static void statusBar_warn_init(void)
{
	/// head of the list
	strfunc_list.head_init(&str_warn_head);

	/// this is only used for test
//	strfunc_statusBar.warn_on(&str_warn_test, statusbartext.warn);
}
static bool statusBar_warn_fsm(warBaseStr *pstr_base)
{
	bool ret = false;
	if(pstr_base->b_isOn == true)
	{
		switch(pstr_base->en_state)
		{
		case WARN_S_ON:
		{
			if(pstr_base->b_isDis == true)
			{
				warDisStr *pstr_dis = container_of(pstr_base, warDisStr, str_disBase);
				if(lv_obj_get_hidden(str_statusBar.pstr_warnUI) == true)
				{
					lv_obj_set_hidden(str_statusBar.pstr_warnUI, false);
					lv_obj_set_hidden(str_statusBar.pstr_userNameUI,true);
				}
				lv_label_set_text(str_statusBar.pstr_warnUI, pstr_dis->pi8_dis);
				lv_obj_align(str_statusBar.pstr_warnUI,NULL,LV_ALIGN_CENTER,0,0);
				//STATUS_TRACE("display warning : %s\n", pstr_dis->pi8_dis);
			}
			else
			{
				/// buzzer on

			}
			pstr_base->en_state = WARN_S_ON_WAIT;
		}break;
		case WARN_S_ON_WAIT:
		{
			if(++pstr_base->u16_curCount >= pstr_base->u16_onCount)
			{
				pstr_base->u16_curCount = 0;
				if(pstr_base->b_isDis == true)
				{
					lv_obj_set_hidden(str_statusBar.pstr_warnUI, true);
					lv_obj_set_hidden(str_statusBar.pstr_userNameUI,false);
					//STATUS_TRACE("hidden display!\n");
				}
				else
				{
					/// buzzer off
				}
				pstr_base->en_state = WARN_S_OFF_WAIT;
			}
		}break;
		case WARN_S_OFF_WAIT:
		{
			if(++pstr_base->u16_curCount >= pstr_base->u16_offCount)
			{
				pstr_base->u16_curCount = 0;
				pstr_base->en_state = WARN_S_ON;
				if((++pstr_base->u8_curloopCount >= pstr_base->i8_loopCount)&&
						(pstr_base->i8_loopCount != LOOP_FOREVER))
				{
					pstr_base->u8_curloopCount = 0;
					pstr_base->b_isOn = false;
					//STATUS_TRACE("exit loop!\n");
				}

				ret = true;
			}
		}break;
		}
	}
	else
	{
		ret = true;
	}

	return ret;
}

///**
// * 函数名： statusBar_warn_Udpade
// * 描述  ： 设置 警告信息的显示或者隐藏
// * 参数  ： pstr_base 显示基础结构的指针
// * 返回值： 无返回值
// */
//static void statusBar_warn_Udpade(warBaseStr *pstr_base)
//{
//	if(pstr_base->b_isDis == true)
//	{
//		//lv_obj_set_hidden(str_statusBar.pstr_warnUI, true);
//		if(++pstr_base->u16_curCount >= pstr_base->u16_offCount)
//		{
//			if(lv_obj_get_hidden(str_statusBar.pstr_warnUI) == false)
//				lv_obj_set_hidden(str_statusBar.pstr_warnUI, true);
//			pstr_base->b_isDis = false;
//			pstr_base->u16_curCount = 0;
//		}
//	}
//}


//static int num = 0;
static void statusBar_warn_iterate(void)
{
#if 1
	if(!strfunc_list.is_empty(&str_warn_head))
	{
		static warnStr *pstr_warn = NULL;
		static int8_t loop_status = 0;

		if(loop_status == 0)
		{
			if((pstr_warn == NULL) ||
			   (pstr_warn->str_node.next == &str_warn_head))
			{
				pstr_warn = list_first_entry(&str_warn_head, warnStr, str_node);
			}
			else
			{
				pstr_warn = list_next_entry(pstr_warn, str_node);
			}

			loop_status = 1;
		}
		else
		{
			statusBar_warn_fsm(&pstr_warn->str_buz.str_buzBase);
			bool ret = statusBar_warn_fsm(&pstr_warn->str_dis.str_disBase);
			if((pstr_warn->str_dis.str_disBase.b_isOn == false) &&
			   (pstr_warn->str_buz.str_buzBase.b_isOn == false))
			{
				strfunc_list.del(&pstr_warn->str_node);
			}
			if(ret == true)
			{
				loop_status = 0;
			}
		}

//		list_for_each_entry(pstr_warn, &str_warn_head, str_node)
//		{
//			statusBar_warn_fsm(&pstr_warn->str_dis.str_disBase);
////			statusBar_warn_Udpade(&pstr_warn->str_dis.str_disBase);
//			statusBar_warn_fsm(&pstr_warn->str_buz.str_buzBase);
//			if((pstr_warn->str_dis.str_disBase.b_isOn == false) &&
//			   (pstr_warn->str_buz.str_buzBase.b_isOn == false))
//			{
//				strfunc_list.del(&pstr_warn->str_node);
//				STATUS_TRACE("delete warning node!\n");
//			}
//		}
	}
#else
	num ++;
	if(num == 20)
	{
		lv_label_set_text(str_statusBar.pstr_warnUI,"test mode");
		lv_obj_align(str_statusBar.pstr_warnUI,NULL,LV_ALIGN_CENTER,-60,0);
		//lv_label_set_body_draw(str_statusBar.pstr_warnUI,false);
		lv_obj_set_hidden(str_statusBar.pstr_warnUI, false);
	}
	else if (num == 40)
	{
		num = 0;
		//lv_label_set_body_draw(str_statusBar.pstr_warnUI,true);
		lv_obj_set_hidden(str_statusBar.pstr_warnUI, true);
	}
#endif
}
static void statusBar_timeGet(void)
{
	time_t t = time(NULL);
	struct tm *str_tm = localtime(&t);
	strftime(str_statusBar.str_time.pi8_disBuf, STATUS_TIME_BUFFER_SIZE,
			"%Y-%m-%d", str_tm);	//get date
	strftime(str_statusBar.str_time.disBuf_time, STATUS_TIME_BUFFER_SIZE,
				"%H:%M:%S", str_tm);//get time
}

static void status_init_cahrge_icon(void)
{
	lv_style_copy(&style_charge_symbol, &lv_style_plain);
	style_charge_symbol.text.color = LV_COLOR_MAKE(0x00,0xC0,0x00);
	style_charge_symbol.text.font = &lv_font_dejavu_30;
	str_statusBar.charge_symbol = lv_label_create(lv_scr_act(), NULL);
	lv_obj_set_pos(str_statusBar.charge_symbol, 768, 1);
	lv_obj_set_top(str_statusBar.charge_symbol,true);
	lv_label_set_style(str_statusBar.charge_symbol, &style_charge_symbol);
	lv_label_set_text(str_statusBar.charge_symbol, SYMBOL_BAT_CHARGE);
}
static void status_charge_icon_hidden(bool enable,lv_color_t sym_color)
{
	style_charge_symbol.text.color = sym_color;
	lv_obj_set_hidden(str_statusBar.charge_symbol,enable);
}

extern const lv_img_dsc_t KC;
extern cfg_all_set_value cfg_set_value;
//extern const lv_img_dsc_t run;
//extern const lv_img_dsc_t stop;
extern bool recv_getRecvMute_Mode(void);
bool get_recvLevSqlIcon_flag(void);
static lv_style_t username_small, username_compact;

/* Keep the original centered name whenever it fits. Reposition it as the
 * visible port, temperature, Shift/Lock and pressure indicators change. */
static void statusBar_layout_name(void)
{
    statusBarStr *bar = &str_statusBar;
    lv_obj_t *name = bar->pstr_userNameUI;
    if (!name || !bar->pstr_shiftback || !bar->pstr_heightUI) return;
    lv_obj_t *icons[] = {bar->pstr_symbol_port2, bar->pstr_symbol_mute,
                         bar->pstr_symbol_speaker, bar->pstr_temprHigh};
    int left = 0;
    for (unsigned i = 0; i < sizeof(icons)/sizeof(icons[0]); ++i) {
        if (!icons[i] || lv_obj_get_hidden(icons[i])) continue;
        int edge = lv_obj_get_x(icons[i]) + lv_obj_get_width(icons[i]) + 5;
        if (edge > left) left = edge;
    }
    lv_obj_t *next = lv_obj_get_hidden(bar->pstr_shiftback) ?
                     bar->pstr_heightUI : bar->pstr_shiftback;
    int right = lv_obj_get_x(next) - 5;
    lv_style_t *style = &pstr_style[FLAT_LIGHT][STATUS_OBJ_USERNAME];
    const char *text = lv_label_get_text(name);
    size_t len = strlen(text);
    if (lv_txt_get_width(text, len, style->text.font,
                         style->text.letter_space, LV_TXT_FLAG_NONE) > right - left) {
        style = &username_small;
        if (lv_txt_get_width(text, len, style->text.font, 0, LV_TXT_FLAG_NONE) > right - left)
            style = &username_compact;
    }
    if (lv_obj_get_style(name) != style) lv_obj_set_style(name, style);
    int width = lv_obj_get_width(name);
    int x = (lv_obj_get_width(bar->pstr_statusBarUI) - width) / 2;
    if (x + width > right) x = right - width;
    if (x < left) x = left;
    lv_obj_set_pos(name, x, (lv_obj_get_height(bar->pstr_statusBarUI) - lv_obj_get_height(name))/2);
}

static void statusBar_disInit(void)
{
	/// status bar
	str_statusBar.pstr_statusBarUI = lv_obj_create(lv_scr_act(), NULL);
	lv_obj_set_style(str_statusBar.pstr_statusBarUI, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_BAR]);
	lv_obj_set_size(str_statusBar.pstr_statusBarUI, 800, 30);
	lv_obj_set_pos(str_statusBar.pstr_statusBarUI,0,0);

	/// time
	if(str_statusBar.str_time.pi8_disBuf != NULL)
	{
		free(str_statusBar.str_time.pi8_disBuf);
	}
	str_statusBar.str_time.pi8_disBuf = (char *)malloc(STATUS_TIME_BUFFER_SIZE);
	assert(str_statusBar.str_time.pi8_disBuf != NULL);
	if(str_statusBar.str_time.disBuf_time != NULL)
	{
		free(str_statusBar.str_time.disBuf_time);
	}
	str_statusBar.str_time.disBuf_time = (char *)malloc(STATUS_TIME_BUFFER_SIZE);
	assert(str_statusBar.str_time.disBuf_time != NULL);

	uint16_t obj_hight = 30;
	uint16_t logosizex=30;
	uint16_t lososizey=obj_hight;
//	uint16_t workmode_posx=40;
//	uint16_t workmode_posy = 3;
	uint16_t runflag_posx=148;
	uint16_t runflag_posy=0;
	uint16_t sym_port1_posx = 177;
	uint16_t sym_port2_posx = 214;
	uint16_t sym_port_posy = 0;
//	uint16_t warn_posx=240;
//	uint16_t warn_posy=3;
//	uint16_t hight_posx = 550;	//m=550 hPa=540
//	uint16_t hight_posy = 4;
	uint16_t time_posx = 615; /* 6 px before a two-digit battery voltage. */
	uint16_t time_posy = 4;
//	uint16_t voltage_posx=716;
//	uint16_t voltage_posy=4;

    /*****logo显示 ******/
	str_statusBar.pstr_logoUI = lv_img_create(str_statusBar.pstr_statusBarUI,NULL);
	lv_obj_set_pos(str_statusBar.pstr_logoUI,0,0);
	lv_obj_set_size(str_statusBar.pstr_logoUI,logosizex,lososizey);
	lv_obj_set_style(str_statusBar.pstr_logoUI,&pstr_style[str_statusBar.en_theme][STATUS_OBJ_LOGO]);
	lv_img_set_src(str_statusBar.pstr_logoUI,&KC);

    /****** 机型设置 ******/
//    str_statusBar.pstr_modelUI = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
//	lv_obj_set_style(str_statusBar.pstr_modelUI, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_MODEL]);
//	lv_label_set_text(str_statusBar.pstr_modelUI,statusbartext.model);
//  lv_obj_set_pos(str_statusBar.pstr_modelUI, model_posx, model_posy);

	/****** 工作模式设置 ******/
    str_statusBar.pstr_workmodeUI = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
	lv_obj_set_style(str_statusBar.pstr_workmodeUI, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_WORKMODE]);
	lv_label_set_text(str_statusBar.pstr_workmodeUI,statusbartext.mode);
//    lv_obj_set_pos(str_statusBar.pstr_workmodeUI, workmode_posx, workmode_posy);

    lv_obj_align(str_statusBar.pstr_workmodeUI,str_statusBar.pstr_logoUI,LV_ALIGN_OUT_RIGHT_MID,0,0);

	/*run stop symbols*/
	str_statusBar.pstr_symbol_runstop = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
	lv_obj_set_pos(str_statusBar.pstr_symbol_runstop, runflag_posx, runflag_posy);
	lv_label_set_style(str_statusBar.pstr_symbol_runstop, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_RUNSTOP]);
	lv_label_set_text(str_statusBar.pstr_symbol_runstop, SYMBOL_PLAY);

	/*port 1/2 symbols*/
	str_statusBar.pstr_symbol_port1 = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
	lv_obj_set_pos(str_statusBar.pstr_symbol_port1, sym_port1_posx, sym_port_posy);
	lv_label_set_style(str_statusBar.pstr_symbol_port1, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_PORT1]);
	lv_label_set_text(str_statusBar.pstr_symbol_port1, SYMBOL_PORT_RX);
	str_statusBar.pstr_symbol_port2 = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
	lv_obj_set_pos(str_statusBar.pstr_symbol_port2, sym_port2_posx, sym_port_posy);
	lv_label_set_style(str_statusBar.pstr_symbol_port2, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_PORT2]);
	lv_label_set_text(str_statusBar.pstr_symbol_port2, SYMBOL_PORT_RX);

    /****** 设置用户名窗口 ******/
	lv_style_copy(&username_small, &pstr_style[FLAT_LIGHT][STATUS_OBJ_USERNAME]);
    username_small.text.font = &kcfont24_genp;
    username_small.text.letter_space = 0;
    lv_style_copy(&username_compact, &username_small);
    username_compact.text.font = &kcfont16_genp;
    str_statusBar.pstr_userNameUI = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
	lv_obj_set_style(str_statusBar.pstr_userNameUI, &pstr_style[FLAT_LIGHT][STATUS_OBJ_USERNAME]);
	lv_label_set_text(str_statusBar.pstr_userNameUI,cfg_set_value.USER_NAME_buf);
	lv_obj_align(str_statusBar.pstr_userNameUI,NULL,LV_ALIGN_CENTER,0,0);
//	lv_label_set_body_draw(str_statusBar.pstr_userNameUI,true);

//	lv_obj_set_hidden(str_statusBar.pstr_userNameUI,true);

    /****** 设置报警窗口 ******/
	str_statusBar.pstr_warnUI = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
	lv_obj_set_style(str_statusBar.pstr_warnUI, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_WARN]);
	lv_label_set_text(str_statusBar.pstr_warnUI,"");
	lv_label_set_body_draw(str_statusBar.pstr_warnUI,true);
	lv_obj_align(str_statusBar.pstr_warnUI,NULL,LV_ALIGN_CENTER,-60,0);
	lv_obj_set_hidden(str_statusBar.pstr_warnUI,true);



	/****** 设置系统电压 ******/
    str_statusBar.pstr_voltageUI = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
	lv_obj_set_style(str_statusBar.pstr_voltageUI, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_VOLTAGE]);
	lv_label_set_text(str_statusBar.pstr_voltageUI,gitpower());
//    lv_obj_set_pos(str_statusBar.pstr_voltageUI, voltage_posx, voltage_posy);
	/*BATTERY symbols*/
	str_statusBar.pstr_symbol_bat = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
	lv_obj_set_pos(str_statusBar.pstr_symbol_bat, 760, 1);
	lv_label_set_style(str_statusBar.pstr_symbol_bat, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_BAT]);
	lv_label_set_text(str_statusBar.pstr_symbol_bat, SYMBOL_BATTERY_FULL);
	status_init_cahrge_icon();
	status_charge_icon_hidden(true,LV_COLOR_MAKE(0x00,0xC0,0x00));

	/****** 设置高度窗口 ******/
	str_statusBar.pstr_heightUI = lv_label_create(str_statusBar.pstr_statusBarUI,NULL);
	lv_obj_set_style(str_statusBar.pstr_heightUI,&pstr_style[str_statusBar.en_theme][STATUS_OBJ_HIGHT]);
//	lv_obj_set_pos(str_statusBar.pstr_heightUI,hight_posx,hight_posy);

	lv_label_set_text(str_statusBar.pstr_heightUI,githight());

	/****** 设置时间窗口 ******/
	str_statusBar.pstr_timeUI = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
	lv_obj_set_style(str_statusBar.pstr_timeUI, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_TIME]);
	lv_obj_set_pos(str_statusBar.pstr_timeUI, time_posx, time_posy);
	strfunc_statusBar.time_get();
	lv_label_set_text(str_statusBar.pstr_timeUI, str_statusBar.str_time.disBuf_time);
	lv_obj_align(str_statusBar.pstr_heightUI,str_statusBar.pstr_timeUI,LV_ALIGN_OUT_LEFT_MID,-5,0);
	/****** 设置shift窗口 ******/
    str_statusBar.pstr_shiftback = lv_obj_create(str_statusBar.pstr_statusBarUI, NULL);
    str_statusBar.pstr_shift = lv_label_create(str_statusBar.pstr_shiftback, NULL);
	lv_obj_set_style(str_statusBar.pstr_shiftback, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SHIFT]);
	lv_obj_set_style(str_statusBar.pstr_shift,&pstr_style[str_statusBar.en_theme][STATUS_OBJ_SHIFT]);

//	lv_obj_set_pos(str_statusBar.pstr_shiftback, 490, 0);
	lv_obj_set_pos(str_statusBar.pstr_shift,0,0);
	lv_obj_set_size(str_statusBar.pstr_shiftback,60,30);
	lv_obj_align(str_statusBar.pstr_shift,NULL,LV_ALIGN_CENTER,0,0);
	lv_obj_set_hidden(str_statusBar.pstr_shiftback, true);

	lv_obj_align(str_statusBar.pstr_shiftback,str_statusBar.pstr_heightUI,LV_ALIGN_OUT_LEFT_BOTTOM,-1,2);


	str_statusBar.pstr_symbol_mute = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
//	lv_obj_set_pos(str_statusBar.pstr_symbol_mute, runflag_posx, runflag_posy);
	lv_label_set_style(str_statusBar.pstr_symbol_mute, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_MUTE]);
	lv_label_set_text(str_statusBar.pstr_symbol_mute, SYMBOL_Mute_OTHER);
	lv_obj_align(str_statusBar.pstr_symbol_mute,str_statusBar.pstr_symbol_port2,LV_ALIGN_OUT_RIGHT_MID,4,-3);
	lv_obj_set_hidden(str_statusBar.pstr_symbol_mute, true);


	str_statusBar.pstr_symbol_speaker = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
	lv_label_set_style(str_statusBar.pstr_symbol_speaker, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_MUTE]);
	lv_label_set_text(str_statusBar.pstr_symbol_speaker, SYMBOL_VOLUME_MAX);
	lv_obj_align(str_statusBar.pstr_symbol_speaker,str_statusBar.pstr_symbol_port2,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_set_hidden(str_statusBar.pstr_symbol_speaker, true);

	str_statusBar.pstr_temprHigh = lv_label_create(str_statusBar.pstr_statusBarUI, NULL);
	lv_label_set_style(str_statusBar.pstr_temprHigh, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_HIGH]);
	lv_label_set_text(str_statusBar.pstr_temprHigh, SYMBOL_HIGH);
	if(recv_getRecvMute_Mode() == true || get_recvLevSqlIcon_flag() == true)
	{
		lv_obj_align(str_statusBar.pstr_temprHigh,str_statusBar.pstr_symbol_mute,LV_ALIGN_OUT_RIGHT_MID,4,-3);
	}
	else
	{
		lv_obj_align(str_statusBar.pstr_temprHigh,str_statusBar.pstr_symbol_port2,LV_ALIGN_OUT_RIGHT_MID,4,-3);
	}

	lv_obj_set_hidden(str_statusBar.pstr_temprHigh, true);

	warning_obj_created = 1;

	lv_obj_align(str_statusBar.pstr_voltageUI,str_statusBar.pstr_symbol_bat,LV_ALIGN_OUT_LEFT_MID,-2,0);
    statusBar_layout_name();
}
void statusBarRefreshUserName(void)
{
    lv_label_set_text(str_statusBar.pstr_userNameUI,cfg_set_value.USER_NAME_buf);
    statusBar_layout_name();
}
extern void recvSetLevSqlSoundIconFirstFlag(bool flag);
static bool is_disp_speaker = false;
void refresh_Speaker_status(bool flag)
{
	is_disp_speaker = flag;
	if(flag == true)
	{
		lv_obj_set_hidden(str_statusBar.pstr_symbol_speaker, false);
	}
	else
	{
		lv_obj_set_hidden(str_statusBar.pstr_symbol_speaker, true);
	}
}

bool get_recvLevSqlIcon_flag(void)
{
	return is_disp_speaker;
}
void refresh_mute_status(bool flag)
{
	if(flag == true)
	{
		lv_obj_set_hidden(str_statusBar.pstr_symbol_mute, false);
		recvSetLevSqlSoundIconFirstFlag(false);
		refresh_Speaker_status(false);
	}
	else
	{
		lv_obj_set_hidden(str_statusBar.pstr_symbol_mute, true);
		recvSetLevSqlSoundIconFirstFlag(true);
	}
}



static void DisCalStatus(void)
{
	if((CUR_UI_STATUS == SPECTRUM) || (CUR_UI_STATUS == RECEIVER))
	{

	}
	else
	{
		return;
	}
	static uint8_t cnt = 0;
	if(cnt < 40)
	{
		cnt++;
		return;
	}
	else
	{
		cnt = 0;
	}
	uint8_t status = itf_GetCalStatus();
	if(status!=0)
	{
//		WarningMsg("未校准");
		strfunc_statusBar.warn_on(&warn_Msg, config_cp_lan_sys_NotCal[str_config.en_lan][APP_CONFIG_NAME]);
	}
}
//extern bool spec_is_check_rssi;
//bool spec_is_rssi_high = false;
static void statusBar_rssi_check_warn(void)
{
	static uint8_t rssi_warn_delay_cnt = 0;
//	bool rssi_high_flag = ; //spec_is_check_rssi
	if(itf_get_rssi_flag() == true)
	{
//		if(CUR_UI_STATUS == SPECTRUM)
//		{
//			if(spec_is_check_rssi == true && rssi_high_flag == true)
//			{
//				spec_is_rssi_high = true;
//			}
//		}

		if(rssi_warn_delay_cnt > 20)
		{
			rssi_warn_delay_cnt = 0;
		}

		if(rssi_warn_delay_cnt == 0)
		{
			if(CUR_UI_STATUS == SPECTRUM)
			{
				extern float spec_reflev_send;
				extern warnStr spec_warn_warning;
				extern void statueBar_spec_warn_Set_real(warnStr *pstr_warn, char * txt, int loop_times, int beep_type);
					if(spec_reflev_send >= 20)
						statueBar_spec_warn_Set_real(&spec_warn_warning, config_cp_lan_sys_Overload_decinput[str_config.en_lan][APP_CONFIG_NAME], 2, 1);
					else
						statueBar_spec_warn_Set_real(&spec_warn_warning, config_cp_lan_sys_Overload_incref[str_config.en_lan][APP_CONFIG_NAME], 2, 1);
			}
			else if(CUR_UI_STATUS == RECEIVER)
			{
				if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
				{
		//				if(apprecvSaveValue[apprecv_base_chan].RefLev >= 20)
		//					WarningMsg(config_cp_lan_sys_Overload_decinput[str_config.en_lan][APP_CONFIG_NAME]);
		//				else
		//					WarningMsg(config_cp_lan_sys_Overload_incref[str_config.en_lan][APP_CONFIG_NAME]);
					WarningMsg(config_cp_lan_sys_Overload_decinput[str_config.en_lan][APP_CONFIG_NAME]);
				}
				else
				{
					if(apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc == true && apprecvSaveValue[apprecv_base_chan].Att_byAlc < 40)
					{

					}
					WarningMsg(config_cp_lan_sys_Overload_decinput[str_config.en_lan][APP_CONFIG_NAME]);
				}
			}
		}
		rssi_warn_delay_cnt++;
	}
	else
	{
		rssi_warn_delay_cnt = 0;
	}
}
static bool statusBar_init(void)
{
	bool b_return = true;

	str_statusBar.b_refreshAll = true;
	statusBar_themeInit();
	statusBar_warn_init();
	statusBar_disInit();

	return b_return;
}
uint8_t battery_capacity = 0;
float battery_v = 0.0;
extern bool RF_OR_CB_temprHigh(void);
static void statusBar_refresh_dis(void)
{
	static bool shiftflag = false;
	static bool lock = false;
	static bool shiftflaglock = false;
	static bool shiftflaglock_other = false;
	//refresh time
	lv_label_set_text(str_statusBar.pstr_timeUI, str_statusBar.str_time.disBuf_time);
	lv_obj_align(str_statusBar.pstr_heightUI,str_statusBar.pstr_timeUI,LV_ALIGN_OUT_LEFT_MID,-5,0);

	//refresh battery capacity
	lv_label_set_text(str_statusBar.pstr_voltageUI,gitpower());
//	if(battery_capacity == 100)
//		lv_obj_set_x(str_statusBar.pstr_voltageUI, 716);
//	else
//		lv_obj_set_x(str_statusBar.pstr_voltageUI, 722);

	if(battery_capacity == 100){
		lv_label_set_text(str_statusBar.pstr_symbol_bat, SYMBOL_BATTERY_FULL);	}
	else if(battery_capacity >= 90){
		lv_label_set_text(str_statusBar.pstr_symbol_bat, SYMBOL_BATTERY_90);	}
	else if(battery_capacity >= 80){
		lv_label_set_text(str_statusBar.pstr_symbol_bat, SYMBOL_BATTERY_80);	}
	else if(battery_capacity >= 70){
		lv_label_set_text(str_statusBar.pstr_symbol_bat, SYMBOL_BATTERY_70);	}
	else if(battery_capacity >= 60){
		lv_label_set_text(str_statusBar.pstr_symbol_bat, SYMBOL_BATTERY_60);	}
	else if(battery_capacity >= 50){
		lv_label_set_text(str_statusBar.pstr_symbol_bat, SYMBOL_BATTERY_50);	}
	else if(battery_capacity >= 40){
		lv_label_set_text(str_statusBar.pstr_symbol_bat, SYMBOL_BATTERY_40);	}
	else if(battery_capacity >= 30){
		lv_label_set_text(str_statusBar.pstr_symbol_bat, SYMBOL_BATTERY_30);	}
	else if(battery_capacity >= 20){
		lv_label_set_text(str_statusBar.pstr_symbol_bat, SYMBOL_BATTERY_20);	}
	else if(battery_capacity >= 10){
		lv_label_set_text(str_statusBar.pstr_symbol_bat, SYMBOL_BATTERY_10);	}
	else if(battery_capacity >= 0){
		lv_label_set_text(str_statusBar.pstr_symbol_bat, SYMBOL_BATTERY_EMPTY);	}
	if(battery_capacity > 20)
	{
		pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_BAT].text.color = LV_COLOR_WHITE;
	}
	else
	{
		pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_BAT].text.color = LV_COLOR_RED;
	}

	if(itf_get_charge_status() == 2)
		status_charge_icon_hidden(false,LV_COLOR_YELLOW);
	else if(itf_get_charge_status() == 1)
		status_charge_icon_hidden(false,LV_COLOR_MAKE(0x00,0xC0,0x00));
	else
		status_charge_icon_hidden(true,LV_COLOR_MAKE(0x00,0xC0,0x00));


	//refresh
	lv_label_set_text(str_statusBar.pstr_workmodeUI, statusbartext.mode);
	lv_obj_align(str_statusBar.pstr_workmodeUI,str_statusBar.pstr_logoUI,LV_ALIGN_OUT_RIGHT_MID,0,0);

	lv_obj_align(str_statusBar.pstr_voltageUI,str_statusBar.pstr_symbol_bat,LV_ALIGN_OUT_LEFT_MID,-2,0);

	//refresh
//	lv_label_set_text(str_statusBar.pstr_userNameUI,cfg_set_value.USER_NAME_buf);
//	lv_obj_align(str_statusBar.pstr_userNameUI,NULL,LV_ALIGN_CENTER,0,0);

	//refresh  barometer
	extern cfg_all_set_value cfg_set_value;
	if(cfg_set_value.pressure_unit == 0)
	{
//		lv_obj_set_pos(str_statusBar.pstr_heightUI,545,3);	//hight_posx,hight_posy
		lv_label_set_text(str_statusBar.pstr_heightUI,githight());
	}
	else
	{
//		lv_obj_set_pos(str_statusBar.pstr_heightUI,535,3);	//hight_posx-10,hight_posy
		lv_label_set_text(str_statusBar.pstr_heightUI,githight());
	}

	if(RF_OR_CB_temprHigh() == true)
	{
		lv_obj_set_hidden(str_statusBar.pstr_temprHigh, false);
//		strfunc_statusBar.warn_on(&warn_Msg, "温度过高");
	}
	else
	{
		lv_obj_set_hidden(str_statusBar.pstr_temprHigh, true);
	}

	//refresh run stop icon
    if(GetRunflag() == RUN)
    {
    	lv_label_set_text(str_statusBar.pstr_symbol_runstop, SYMBOL_PLAY);
    }
    else if(GetRunflag() == TIMEOUT)
    {
    	lv_label_set_text(str_statusBar.pstr_symbol_runstop, SYMBOL_STOP);
    }
    //refresh port status
    if(status_port != NULL)
    {
    	if(status_port->P1.RX == true)
    	{
    		pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_PORT1].text.color = LV_COLOR_LIGHT_PORT;
    		lv_label_set_style(str_statusBar.pstr_symbol_port1, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_PORT1]);
			lv_label_set_text(str_statusBar.pstr_symbol_port1, SYMBOL_PORT_RX);
//			lv_label_set_text(str_statusBar.pstr_symbol_port1, SYMBOL_PORT_RT);
    	}
    	else if(status_port->P1.TX == true)
    	{
    		pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_PORT1].text.color = LV_COLOR_LIGHT_PORT;
			lv_label_set_style(str_statusBar.pstr_symbol_port1, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_PORT1]);
			lv_label_set_text(str_statusBar.pstr_symbol_port1, SYMBOL_PORT_TX);
    	}
    	else
    	{
    		pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_PORT1].text.color = LV_COLOR_DARK_PORT;
			lv_label_set_style(str_statusBar.pstr_symbol_port1, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_PORT1]);
			if(get_ct_ver_rf_status() == RB_V_4G  || get_ct_ver_rf_status() == RB_V_43G)
			{
				lv_label_set_text(str_statusBar.pstr_symbol_port1, SYMBOL_PORT_TX);
			}
			else
			{
				if(CUR_UI_STATUS == SOURCE || CUR_UI_STATUS == TRANSMITTER)
				{
					lv_label_set_text(str_statusBar.pstr_symbol_port1, SYMBOL_PORT_TX);
				}
				else
				{
					lv_label_set_text(str_statusBar.pstr_symbol_port1, SYMBOL_PORT_RX);
				}
			}

    	}
    	if(status_port->P2.RX == true)
		{
			pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_PORT2].text.color = LV_COLOR_LIGHT_PORT;
			lv_label_set_style(str_statusBar.pstr_symbol_port2, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_PORT2]);
			lv_label_set_text(str_statusBar.pstr_symbol_port2, SYMBOL_PORT_RX);
		}
		else if(status_port->P2.TX == true)
		{
			pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_PORT2].text.color = LV_COLOR_LIGHT_PORT;
			lv_label_set_style(str_statusBar.pstr_symbol_port2, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_PORT2]);
			lv_label_set_text(str_statusBar.pstr_symbol_port2, SYMBOL_PORT_TX);
		}
		else
		{
			pstr_style[FLAT_LIGHT][STATUS_OBJ_SYMBOL_PORT2].text.color = LV_COLOR_DARK_PORT;
			lv_label_set_style(str_statusBar.pstr_symbol_port2, &pstr_style[str_statusBar.en_theme][STATUS_OBJ_SYMBOL_PORT2]);
			if(get_ct_ver_rf_status() == RB_V_4G  || get_ct_ver_rf_status() == RB_V_43G)
			{
				lv_label_set_text(str_statusBar.pstr_symbol_port2, SYMBOL_PORT_RX);
			}
			else
			{
				if(CUR_UI_STATUS == SOURCE || CUR_UI_STATUS == TRANSMITTER)
				{
					lv_label_set_text(str_statusBar.pstr_symbol_port2, SYMBOL_PORT_TX);
				}
				else
				{
					lv_label_set_text(str_statusBar.pstr_symbol_port2, SYMBOL_PORT_RX);
				}
			}
		}
    }

    lv_obj_align(str_statusBar.pstr_symbol_mute,str_statusBar.pstr_symbol_port2,LV_ALIGN_OUT_RIGHT_MID,4,-3);
    lv_obj_align(str_statusBar.pstr_symbol_speaker,str_statusBar.pstr_symbol_port2,LV_ALIGN_OUT_RIGHT_MID,4,0);

	if(recv_getRecvMute_Mode() == true || get_recvLevSqlIcon_flag() == true)
	{
		lv_obj_align(str_statusBar.pstr_temprHigh,str_statusBar.pstr_symbol_mute,LV_ALIGN_OUT_RIGHT_MID,4,3);
	}
	else
	{
		lv_obj_align(str_statusBar.pstr_temprHigh,str_statusBar.pstr_symbol_port2,LV_ALIGN_OUT_RIGHT_MID,4,1);
	}

//
//	if(GetKeyLock() != lock)
//	{
//		lv_label_set_text(str_statusBar.pstr_shift,"LOCK");
//		lv_obj_set_hidden(str_statusBar.pstr_shiftback, !GetKeyLock());
//	}
//	else if(shiftflag != GetShiftFlag())
//	{
//		lv_label_set_text(str_statusBar.pstr_shift,"shift");
//		lv_obj_set_hidden(str_statusBar.pstr_shiftback, !GetShiftFlag());
//	}
	if(lock == true)
	{
		if(shiftflaglock != GetShiftFlagLock())
		{
			lv_label_set_text(str_statusBar.pstr_shift,"shift");
			lv_obj_set_hidden(str_statusBar.pstr_shiftback, !GetShiftFlagLock());

			if(!GetShiftFlagLock() == true)
			{
				lv_label_set_text(str_statusBar.pstr_shift,"LOCK");
				lv_obj_set_hidden(str_statusBar.pstr_shiftback, false);
			}
		}
		else if(shiftflaglock_other != GetShiftFlagLock_other())
		{
			lv_label_set_text(str_statusBar.pstr_shift,"LOCK");
			lv_obj_set_hidden(str_statusBar.pstr_shiftback, false);
		}
	}

	if(GetKeyLock() != lock)
	{
		lv_label_set_text(str_statusBar.pstr_shift,"LOCK");
		lv_obj_set_hidden(str_statusBar.pstr_shiftback, !GetKeyLock());
	}
	else if(shiftflag != GetShiftFlag())
	{
		lv_label_set_text(str_statusBar.pstr_shift,"shift");
		lv_obj_set_hidden(str_statusBar.pstr_shiftback, !GetShiftFlag());
	}
	lv_obj_align(str_statusBar.pstr_heightUI,str_statusBar.pstr_timeUI,LV_ALIGN_OUT_LEFT_MID,-5,0);
    lv_obj_align(str_statusBar.pstr_shift,NULL,LV_ALIGN_CENTER,0,0);
    lv_obj_align(str_statusBar.pstr_shiftback,str_statusBar.pstr_heightUI,LV_ALIGN_OUT_LEFT_BOTTOM,-1,2);
    statusBar_layout_name();




	shiftflag = GetShiftFlag();
	lock = GetKeyLock();
	shiftflaglock = GetShiftFlagLock();
	shiftflaglock_other = GetShiftFlagLock_other();

	/// refresh warning
	statusBar_warn_iterate();

	statusBar_rssi_check_warn();

	DisCalStatus();
}
bool clear_shiftFlag(void)
{
	if(GetShiftFlag() == true)
	{
		lv_label_set_text(str_statusBar.pstr_shift,"shift");
		lv_obj_set_hidden(str_statusBar.pstr_shiftback, true);
		WarningMsg("InvalidKey");
	}
	return false;
}
void statusBarHiddinShiftIcon(void)
{
	lv_obj_set_hidden(str_statusBar.pstr_shiftback, true);
	extern void lv_refr_task_ys(void);
	lv_refr_task_ys();
}

static void statusBar_refresh(void)
{
	if(str_statusBar.b_refreshAll == true)
	{
		str_statusBar.b_refreshAll = false;
	}
	statusBar_refresh_dis();
}
static void statusBar_warn_on(warnStr *pstr_warn, const char *str)
{
	if(str)
	{
		pstr_warn->str_dis.pi8_dis = str;
	}
	if((pstr_warn->str_buz.str_buzBase.b_isOn == false) &&
	   (pstr_warn->str_dis.str_disBase.b_isOn == false))
	{
		strfunc_list.add(&pstr_warn->str_node, &str_warn_head);
		//STATUS_TRACE("add a warning\n");
	}
	pstr_warn->str_buz.str_buzBase.u16_curCount = 0;
	pstr_warn->str_buz.str_buzBase.u8_curloopCount = 0;

	if(pstr_warn->str_buz.str_buzBase.i8_loopCount &&
			pstr_warn->str_buz.str_buzBase.u16_onCount)
	{
		pstr_warn->str_buz.str_buzBase.b_isOn = true;
	}
	pstr_warn->str_dis.str_disBase.u16_curCount = 0;
	pstr_warn->str_dis.str_disBase.u8_curloopCount = 0;

	if(pstr_warn->str_dis.str_disBase.i8_loopCount &&
			pstr_warn->str_dis.str_disBase.u16_onCount)
	{
		pstr_warn->str_dis.str_disBase.b_isOn = true;
	}
}
static void statusBar_warn_off(warnStr *pstr_warn)
{
	if(pstr_warn->str_dis.str_disBase.i8_loopCount == LOOP_FOREVER)
	{
		pstr_warn->str_dis.str_disBase.i8_loopCount = 1;
	}
	pstr_warn->str_buz.str_buzBase.u16_curCount =
			pstr_warn->str_buz.str_buzBase.u16_offCount;
	pstr_warn->str_dis.str_disBase.u8_curloopCount =
			pstr_warn->str_dis.str_disBase.i8_loopCount;
}
void statusBar_strInit(void)
{
	strfunc_statusBar.init = statusBar_init;
	strfunc_statusBar.time_get = statusBar_timeGet;
	strfunc_statusBar.refresh = statusBar_refresh;
	strfunc_statusBar.warn_on = statusBar_warn_on;
	strfunc_statusBar.warn_off = statusBar_warn_off;

	/**********/
	statusbartext.logo = cp_logo[str_statusBar.en_lan][STATUS_WARN_TEST];
	statusbartext.model = cp_model[str_statusBar.en_lan][STATUS_WARN_TEST];
	statusbartext.warn = cp_lan[str_statusBar.en_lan][STATUS_WARN_TEST];
	statusbartext.mode = NULL;
	statusbartext.runflag = NULL;
	statusbartext.power = NULL;
}

/**
 * 函数名： userrunmode
 * 描述  ：获取当前用户应用模式
 * 参数  ： cp_char 当前用户模式文本的额指针
 * 无返回值
**/
void userrunmode(const char *cp_char)
{
	statusbartext.mode = cp_char;
}

/**
 * 函数名： gitpower
 * 描述  ： 获取系统电压
 * 参数  ： 空参数
 * 返回值： 返回当前文本指针
**/
const char* gitpower(void)
{
	cfg_voltage voltage;
	static char text[10];
	memset(text,0,10);
	itf_get_vlg(&voltage);
	battery_capacity = (uint8_t)(voltage.battery_capacity + 0.5);
	battery_v = voltage.battery_voltage;
	snprintf(text,10,"%.1f",battery_v);
	strcat(text,"V");
	statusbartext.power = text;
    return  statusbartext.power;
}

/**
 * 函数名： githight
 * 描述  ： 获取当前高度
 * 参数  ： 空参数
 * 返回值： 返回经转换后的文本指针
 */
static char* githight(void)
{
	static char text[20];
	char temp[20];
	memset(temp,0,20);
	strcpy(temp,text);
	memset(text,0,20);
	if(!strfunc_app_config.get_alt(text))
	{
		strcpy(text,temp);
	}
	statusbartext.hight = text;
	return (char*)statusbartext.hight;
}
