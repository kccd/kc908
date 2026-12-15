/*
 * app_source.h
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */

#ifndef GUI_APP_SOURCE_APP_SOURCE_H_
#define GUI_APP_SOURCE_APP_SOURCE_H_

#include <stdbool.h>
#include "../common/list.h"
#include "../common/menuBar.h"
#include "../common/common.h"
#include "../common/appBar.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "../app_interface/app_interface_source.h"
#include "../app_config/app_config.h"


typedef enum
{
	APP_SOURCE_NAME,
	APP_SOURCE_LAN_COUNT,
}sourceLanIndexEnu;

typedef struct
{
	themeEnum 	en_theme;
	languageEnum en_lan;
}sourceStr;

extern sourceStr str_source;

//#define MIN_DEMOD_FREQ 0.0003
#define MIN_DEMOD_FREQ 0.000010





typedef struct{
	lv_obj_t * app_src_father_obj;
	lv_style_t app_src_father_obj_style;
	uint8_t ModuMore;
}src_init_str_t;
extern src_init_str_t *src_init_str;
typedef struct
{
    bool (*init)(void);
    menuStr *(*getModeMenu)(void);
}app_sourceFuncStr;
extern configmenugroupnode Str_srcMainMenuVFO;
extern app_sourceFuncStr strfunc_app_source;
extern __configmenubar srcMainMenu;
extern __strdigitalbatton srcDgtBtn;
extern void app_source_strInit(void);

extern void srcModifybutton(configmenunode* node,char* chart,\
		int (*shortdownfun)(void* param));
extern void init_src_port_status(void);
extern void src_BindMenuOnly(menuStr* menu,uint16_t button,int (*fun)(void* param));
extern void src_BindMenuOnlyAddSub(menuStr* menu,uint16_t batton,int (*fun)(void* param));
extern void srcReturnMenuMore(void);
//new
extern void SrcMenuBasicSet(void);
extern void srcBsc_MainMenuButton(void);
extern void srcBsc_DgtAddSubBut(void);
extern void srcBsc_DgtButton(void);
extern void srcInitButton(void);
extern void SrcOutMessage(char * txt,int beep_type);
extern void srcEncodeUpCommonRefresh(void);

#endif /* GUI_APP_SOURCE_APP_SOURCE_H_ */
