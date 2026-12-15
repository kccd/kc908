/*
 * app_spec.c
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */

#include <assert.h>
#include <stdio.h>
#include "app_spec.h"
#include "../common/appBar.h"
#include "../common/common.h"

#include "spec_digital_button.h"
#include "spec_display.h"
#include "spec_stitch.h"
#include "../app_interface/app_interface_spec.h"
#include "semi_transparent.h"

uint8_t non_firstboot_flag= 0;
RunFlag spec_run_flag = RUN;
specStr str_lan_theme;

/**
 * @brief app_config language
 */

static const char *cp_lan[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	/// English
	{"Spectrum"},
	/// Chinese simplified
	{"频谱仪"},
	/// Chinese traditional
	{""},
};


app_specFuncStr strfunc_app_spec;

static menuStr str_modeMenu;
//static spec_menuBarStr str_spec_menuBar;

/*******spec theme*******/
typedef enum
{
	SPEC_OBJ_MENU,
	SPEC_OBJ_SPEC,
	SPEC_OBJ_DPX,
	SPEC_OBJ_LABLE,
	SPEC_OBJ_ALL,
	SPEC_OBJ_CHECKED,
	SPEC_OBJ_COUNT,
}specObjIndexEnum;

//struct list_head  str_spec_menuHead;

/*******风格初始化*******/
static lv_style_t pstr_style[THEME_COUNT][SPEC_OBJ_COUNT];

static void SPEC_themeInit(void)
{
	/********菜单栏风格********/
	lv_style_copy(&pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU],&lv_style_plain);
	pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU].body.main_color = LV_COLOR_BLACK;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU].body.grad_color = LV_COLOR_BLACK;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU].body.border.color = LV_COLOR_BLUE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU].body.shadow.color = LV_COLOR_CYAN;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU].text.color = LV_COLOR_YELLOW;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU].text.font = LV_FONT_DEFAULT;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU].text.line_space = 2 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU].text.letter_space = 1 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU].line.width = 1 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU].body.radius = 5;

	/*******频谱风格*********/
	lv_style_copy(&pstr_style[FLAT_LIGHT][SPEC_OBJ_SPEC],&lv_style_plain);
	pstr_style[FLAT_LIGHT][SPEC_OBJ_SPEC].body.main_color = LV_COLOR_BLACK;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_SPEC].body.grad_color = LV_COLOR_BLACK;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_SPEC].body.border.color = LV_COLOR_BLUE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_SPEC].body.shadow.color = LV_COLOR_CYAN;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_SPEC].text.color = LV_COLOR_YELLOW;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_SPEC].text.font = LV_FONT_DEFAULT;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_SPEC].text.line_space = 2 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_SPEC].text.letter_space = 1 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_SPEC].line.width = 1 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_SPEC].body.radius = 5;

	/*******瀑布图风格*********/
	lv_style_copy(&pstr_style[FLAT_LIGHT][SPEC_OBJ_DPX],&lv_style_plain);
	pstr_style[FLAT_LIGHT][SPEC_OBJ_DPX].body.main_color = LV_COLOR_BLACK;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_DPX].body.grad_color = LV_COLOR_BLACK;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_DPX].body.border.color = LV_COLOR_BLUE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_DPX].body.shadow.color = LV_COLOR_CYAN;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_DPX].text.color = LV_COLOR_YELLOW;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_DPX].text.font = LV_FONT_DEFAULT;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_DPX].text.line_space = 2 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_DPX].text.letter_space = 1 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_DPX].line.width = 1 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_DPX].body.radius = 5;

	/*******标签风格*********/
	lv_style_copy(&pstr_style[FLAT_LIGHT][SPEC_OBJ_LABLE],&lv_style_plain);
	pstr_style[FLAT_LIGHT][SPEC_OBJ_LABLE].body.main_color = LV_COLOR_BLACK;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_LABLE].body.grad_color = LV_COLOR_BLACK;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_LABLE].body.border.color = LV_COLOR_BLUE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_LABLE].body.shadow.color = LV_COLOR_CYAN;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_LABLE].text.color = LV_COLOR_YELLOW;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_LABLE].text.font = LV_FONT_DEFAULT;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_LABLE].text.line_space = 2 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_LABLE].text.letter_space = 1 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_LABLE].line.width = 1 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_LABLE].body.radius = 5;


	/*******主区间风格*********/
	lv_style_copy(&pstr_style[FLAT_LIGHT][SPEC_OBJ_ALL],&lv_style_plain);
	pstr_style[FLAT_LIGHT][SPEC_OBJ_ALL].body.main_color = LV_COLOR_BLACK;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_ALL].body.grad_color = LV_COLOR_BLACK;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_ALL].body.border.color = LV_COLOR_BLUE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_ALL].body.shadow.color = LV_COLOR_CYAN;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_ALL].text.color = LV_COLOR_YELLOW;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_ALL].text.font = LV_FONT_DEFAULT;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_ALL].text.line_space = 2 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_ALL].text.letter_space = 1 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_ALL].line.width = 1 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_ALL].body.radius = 5;

	/*******标签选中风格*********/
	lv_style_copy(&pstr_style[FLAT_LIGHT][SPEC_OBJ_CHECKED],&lv_style_plain);
	pstr_style[FLAT_LIGHT][SPEC_OBJ_CHECKED].body.main_color = LV_COLOR_BLACK;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_CHECKED].body.grad_color = LV_COLOR_BLACK;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_CHECKED].body.border.color = LV_COLOR_BLUE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_CHECKED].body.shadow.color = LV_COLOR_CYAN;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_CHECKED].text.color = LV_COLOR_YELLOW;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_CHECKED].text.font = LV_FONT_DEFAULT;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_CHECKED].text.line_space = 2 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_CHECKED].text.letter_space = 1 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_CHECKED].line.width = 1 * LV_DOWNSCALE;
	pstr_style[FLAT_LIGHT][SPEC_OBJ_CHECKED].body.radius = 5;

//	pstr_style[FLAT_DARK][SPEC_OBJ_MENU] = pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU];
//	pstr_style[FLAT_DARK][SPEC_OBJ_SPEC] = pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU];
//	pstr_style[FLAT_DARK][SPEC_OBJ_DPX] = pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU];
//	pstr_style[FLAT_DARK][SPEC_OBJ_LABLE] = pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU];
//	pstr_style[FLAT_DARK][SPEC_OBJ_ALL] = pstr_style[FLAT_LIGHT][SPEC_OBJ_MENU];
}
static bool spec_ini_success = false;

extern void spec_autoSet_exit(void);

static int app_spec_main(void *parameter)
{
	spec_autoSet_exit();
	if(spec_ini_success == false)return 0;

	static uint8_t res_sus_flag = 1;
	spec_run_flag = *(RunFlag*)parameter;
	if(spec_run_flag == RUN)
	{
		spec_chart_marker_refresh();
		if(res_sus_flag == 1 || non_firstboot_flag == 1)
		{
			cal_seg_N();
			itf_set_spec_displaybuffer_onoff(true);
			srpthread_resume();
			debug("pth_resume\n");
			res_sus_flag = 0;
			non_firstboot_flag = 0;
		}
	}
	else if(spec_run_flag == TIMEOUT)
	{
		if(res_sus_flag == 0)
		{
			srpthread_suspend();
			res_sus_flag = 1;
			debug("pth_suspend\n");
		}
		spec_chart_marker_refresh();
	}
	else
	{
		appCfg_powerOff();
	}

	spec_semi_input_display_delay_off();



	return 0;
}

static void app_spec_disInit(void);


void app_spec_top_menu_lan_update(void)
{
	str_lan_theme.en_theme = strfunc_app_config.getTheme();
	str_lan_theme.en_lan = strfunc_app_config.getLanguage();
	str_modeMenu.pi8_text = cp_lan[str_lan_theme.en_lan][APP_SPEC_NAME];
}

static void app_spec_disInit(void)
{
	str_lan_theme.en_theme = strfunc_app_config.getTheme();
	str_lan_theme.en_lan = strfunc_app_config.getLanguage();
}
/**
 * @brief do something before enter this mode
 */

static void app_spec_enterInit(void)
{
	app_spec_disInit();
	spec_menuBarUIInit();
	SPEC_themeInit();
	spec_menuBar_listInit();
	spec_appUI_dispInit();
	spec_dig_btn_init();
	spec_ini_success = true;
}
void clear_ini_success_flag(void)
{
	spec_ini_success = false;
}
bool spec_get_ini_success_flag(void)
{
	return spec_ini_success;
}
int app_spec_enter(void *parameter)
{
	if(CUR_UI_STATUS == SPECTRUM)
		return 0;
	app_spec_enterInit();
	debug("spec down\n");
	strfunc_appBar.app_func_set(app_spec_main);
	return 0;
}

static void app_spec_menuInit(void)
{
	str_modeMenu.func = app_spec_enter;
	str_modeMenu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_modeMenu.pi8_text = cp_lan[str_lan_theme.en_lan][APP_SPEC_NAME];
}

static bool app_spec_init(void)
{
	app_spec_disInit();
	app_spec_menuInit();
	spec_param_load_poweron();
	bool b_return = true;
	return b_return;
}
static menuStr * app_spec_getModeMenu(void)
{
	return &str_modeMenu;
}

void app_spec_strInit(void)
{
	strfunc_app_spec.init = app_spec_init;
	strfunc_app_spec.getModeMenu = app_spec_getModeMenu;
}
