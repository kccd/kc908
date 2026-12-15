/*
 * app_interferometer.h
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */

#ifndef GUI_APP_INTERFEROMETER_APP_INTERFEROMETER_H_
#define GUI_APP_INTERFEROMETER_APP_INTERFEROMETER_H_


#include <stdbool.h>
#include "../common/list.h"
#include "../common/menuBar.h"
#include "../common/common.h"
#include "../common/appBar.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "../app_interface/app_interface_itfomt.h"
#include "../app_config/app_config.h"
//#include "../common/app_num_key.h"
#include "../common/num_key.h"
#include "app_itfomt_spec_basic.h"
typedef struct
{
	themeEnum 	en_theme;
	languageEnum en_lan;
}interferometerStr;
typedef enum
{
	APP_INTERFEROMETER_NAME,
	APP_INTERFEROMETER_LAN_COUNT,
}interferometerLanIndexEnum;
extern interferometerStr str_interferometer;
typedef struct
{
    bool (*init)(void);
    menuStr *(*getModeMenu)(void);
}app_interferometerFuncStr;
extern app_interferometerFuncStr strfunc_app_interferometer;
extern void app_interferometer_strInit(void);

typedef enum{
 itfomt_frequency,
 itfomt_amp_shift,
 itfomt_phase_shift,
 itfomt_PORT,
 itfomt_BW,
 itfomt_Gain1,
 itfomt_Gain2,
 itfomt_TriggerLev,
 itfomt_AverTimes,
 itfomt_ablen,
 itfomt_other
}itfomtIDenum;


typedef struct{
	lv_obj_t * app_itfomt_father_obj;
	lv_style_t app_itfomt_father_obj_style;

	pthread_t getBscValue_ps;
	bool runstop;
	bool thread_bsc_value_flag;
	bool is_running;

}itfomt_init_str_t;

extern itfomt_init_str_t *itfomt_init_str;
extern __configmenubar itfomtMainMenu;
extern __strdigitalbatton itfomtDgtBtn;
extern configmenugroupnode itfomtMainMenuVFO;

extern void itfomtModifybutton(configmenunode* node,char* chart,\
		int (*shortdownfun)(void* param));
extern void itfomtMenStrInitOnlyChgFun(menuStr* menu,uint16_t button,int (*fun)(void* param));
extern void itfomt_basic_init(void);
extern void itfomtEnter_flagFalse(void);
extern void itfomtInitButton(void);
extern void itfomtInitButton_spec(void);
extern int itfomtBackMainBtn(void * param);
extern void itfomtFindNowButton(itfomtIDenum itfomtID,bool enable);
extern void *appitfomt_bsc_get_value(void *arg);
#endif
