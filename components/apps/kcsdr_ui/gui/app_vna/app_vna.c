///*
// * app_vna.c
// *
// *  Created on: Sep 21, 2017
// *      Author: root
// */
//
//#include "app_vna.h"
//#include "../app_config/app_config.h"
//#include <stdio.h>
//
//typedef struct
//{
//	themeEnum 	en_theme;
//	languageEnum en_lan;
//}vnaStr;
//
//static vnaStr str_vna;
///**
// * @brief app_config language
// */
//typedef enum
//{
//	APP_VNA_NAME,
//	APP_VNA_LAN_COUNT,
//}vnaLanIndexEnum;
//static const char *cp_lan[LANGUAGE_COUNT][APP_VNA_LAN_COUNT] =
//{
//	/// English
//	{"VNA"},
//	/// Chinese simplified
//	{"矢量网络分析"},
//	/// Chinese traditional
//	{"矢量網絡分析"},
//};
//
//app_vnaFuncStr strfunc_app_vna;
//
//static menuStr str_modeMenu;
//static void app_vna_disInit(void)
//{
//	str_vna.en_theme = strfunc_app_config.getTheme();
//	str_vna.en_lan = strfunc_app_config.getLanguage();
//}
//static void app_vna_menuInit(void)
//{
//	str_modeMenu.func = NULL;
//	str_modeMenu.u16_keyBind = 0xffff;
//	str_modeMenu.pi8_text = cp_lan[str_vna.en_lan][APP_VNA_NAME];
//}
//
//static bool app_vna_init(void)
//{
//	app_vna_disInit();
//	app_vna_menuInit();
//	bool b_return = true;
//
//	return b_return;
//}
//static menuStr * app_vna_getModeMenu(void)
//{
//	return &str_modeMenu;
//}
//
//void app_vna_strInit(void)
//{
//	strfunc_app_vna.init = app_vna_init;
//	strfunc_app_vna.getModeMenu = app_vna_getModeMenu;
//}
