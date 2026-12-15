/*
 * app_transceiver.c
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */


#include "app_transceiver.h"
#include "../app_config/app_config.h"
#include <stdio.h>

typedef struct
{
	themeEnum 	en_theme;
	languageEnum en_lan;
}transceiverStr;

static transceiverStr str_transceiver;
/**
 * @brief app_config language
 */
typedef enum
{
	APP_TRANSCEIVER_NAME,
	APP_TRANSCEIVER_LAN_COUNT,
}transceiverLanIndexEnum;
static const char *cp_lan[LANGUAGE_COUNT][APP_TRANSCEIVER_LAN_COUNT] =
{
	/// English
	{"--"},
	/// Chinese simplified
	{"--"},
	/// Chinese traditional
	{"--"},
};

app_transceiverFuncStr strfunc_app_transceiver;

static menuStr str_modeMenu;

void app_transceiver_top_menu_lan_update(void)
{
	str_transceiver.en_theme = strfunc_app_config.getTheme();
	str_transceiver.en_lan = strfunc_app_config.getLanguage();
	str_modeMenu.pi8_text = cp_lan[str_transceiver.en_lan][APP_TRANSCEIVER_NAME];
}

static void app_transceiver_disInit(void)
{
	str_transceiver.en_theme = strfunc_app_config.getTheme();
	str_transceiver.en_lan = strfunc_app_config.getLanguage();
}
static void app_transceiver_menuInit(void)
{
	str_modeMenu.func = NULL;
	str_modeMenu.u16_keyBind = 0xffff;
	str_modeMenu.pi8_text = cp_lan[str_transceiver.en_lan][APP_TRANSCEIVER_NAME];
}

static bool app_transceiver_init(void)
{
	app_transceiver_disInit();
	app_transceiver_menuInit();
	bool b_return = true;

	return b_return;
}
static menuStr * app_transceiver_getModeMenu(void)
{
	return &str_modeMenu;
}

void app_transceiver_strInit(void)
{
	strfunc_app_transceiver.init = app_transceiver_init;
	strfunc_app_transceiver.getModeMenu = app_transceiver_getModeMenu;
}
