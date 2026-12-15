/*
 * app_tx.c
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */

#include "app_transmitter.h"
#include "../app_config/app_config.h"
#include <stdio.h>
#include "app_tx.h"
txStr str_tx;
/**
 * @brief app_config language
 */

static const char *cp_lan[LANGUAGE_COUNT][APP_TX_LG_CNT] =
{
//	/// English
//	{"TX"},
//	/// Chinese simplified
//	{"发射机"},
//	/// Chinese traditional
//	{""},
//
	/// English
	{"Back"},
	/// Chinese simplified
	{"返回"},
	/// Chinese traditional
	{""},
};

app_txFuncStr strfunc_app_tx;
static menuStr str_modeMenu;
void app_tx_disInit(void)
{
	str_tx.en_theme = strfunc_app_config.getTheme();
	str_tx.en_lan = strfunc_app_config.getLanguage();
	userrunmode(cp_lan[str_tx.en_lan][APP_TX_NM]);
}

void app_tx_top_menu_lan_update(void)
{
	str_tx.en_theme = strfunc_app_config.getTheme();
	str_tx.en_lan = strfunc_app_config.getLanguage();
	str_modeMenu.pi8_text = cp_lan[str_tx.en_lan][APP_TX_NM];
}

static void app_tx_menuInit(void)
{
	str_modeMenu.func = tx_init;
	str_modeMenu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_modeMenu.pi8_text = cp_lan[str_tx.en_lan][APP_TX_NM];
}

static bool app_tx_init(void)
{
	extern void txBootReadParam(void);
	app_tx_disInit();
	app_tx_menuInit();
	txBootReadParam();
	bool b_return = true;
	return b_return;
}
static menuStr * app_tx_getModeMenu(void)
{
	return &str_modeMenu;
}

void app_tx_strInit(void)
{
	strfunc_app_tx.init = app_tx_init;
	strfunc_app_tx.getModeMenu = app_tx_getModeMenu;
}
