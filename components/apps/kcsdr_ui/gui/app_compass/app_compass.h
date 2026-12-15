/*
 * app_vna.h
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */

#ifndef GUI_APP_COMPASS_H_
#define GUI_APP_COMPASS_H_

#include <stdbool.h>
#include "../common/list.h"
#include "../common/menuBar.h"
#include "../app_config/app_config.h"


typedef enum
{
	APP_CPS_NM,
	APP_CPS_LG_CNT,
}cpsLanIndexEnum;

typedef struct
{
	themeEnum 	en_theme;
	languageEnum en_lan;
}cpsStr;

typedef struct
{
    bool (*init)(void);
    menuStr *(*getModeMenu)(void);
}app_cpsFuncStr;

extern cpsStr str_cps;

extern app_cpsFuncStr strfunc_app_cps;
extern void app_cps_strInit(void);
extern void app_cps_disInit(void);

#endif
