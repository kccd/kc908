/*
 * app_cps.c
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */

#include "app_compass.h"
#include "../app_config/app_config.h"
#include <stdio.h>

cpsStr str_cps;
/**
 * @brief app_config language
 */

static const char *cp_lan[LANGUAGE_COUNT][APP_CPS_LG_CNT] =
{
//	/// English
	{"Compass"},
	/// Chinese simplified
	{"磁罗盘"},
	/// Chinese traditional
	{""},

//	/// English
//	{"--"},
//	/// Chinese simplified
//	{"--"},
//	/// Chinese traditional
//	{""},
};

app_cpsFuncStr strfunc_app_cps;
static menuStr str_modeMenu;
void app_cps_disInit(void)
{
	str_cps.en_theme = strfunc_app_config.getTheme();
	str_cps.en_lan = strfunc_app_config.getLanguage();
	userrunmode(cp_lan[str_cps.en_lan][APP_CPS_NM]);
}

void app_cps_top_menu_lan_update(void)
{
	str_cps.en_theme = strfunc_app_config.getTheme();
	str_cps.en_lan = strfunc_app_config.getLanguage();
	str_modeMenu.pi8_text = cp_lan[str_cps.en_lan][APP_CPS_NM];
}

extern int compass_init(void * param);
static void app_cps_menuInit(void)
{
	str_modeMenu.func = compass_init;
	str_modeMenu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_modeMenu.pi8_text = cp_lan[str_cps.en_lan][APP_CPS_NM];
}

static bool app_cps_init(void)
{
//	printf_str("****CPSINIT\n");
	app_cps_disInit();
	app_cps_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * app_cps_getModeMenu(void)
{
	return &str_modeMenu;
}

void app_cps_strInit(void)
{
	strfunc_app_cps.init = app_cps_init;
	strfunc_app_cps.getModeMenu = app_cps_getModeMenu;
}
