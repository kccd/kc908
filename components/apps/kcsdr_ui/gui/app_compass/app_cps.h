
#ifndef GUI_APP_CPS_H_
#define GUI_APP_CPS_H_

#include "../app_config/app_config.h"
#include <stdio.h>
#include "../common/num_key.h"
#include "app_cps_common.h"
#include "../common/encodeDownVol.h"

typedef struct{
	lv_obj_t * father_obj;
	lv_style_t father_obj_style;
}cps_init_str_t;
extern void cpsMenuBasicSet(void);
extern cps_init_str_t *cps_init_str;
extern void cpsModifybutton(configmenunode* node,char* chart,\
		int (*shortdownfun)(void* param));
extern void cps_BindMenuOnly(menuStr* menu,uint16_t button,int (*fun)(void* param));
extern void cps_BindMenuOnlyAddSub(menuStr* menu,uint16_t batton,int (*fun)(void* param));
extern void cpsBsc_MainMenuButton(void);
extern void cpsBsc_DgtButton(void);
extern void cpsBsc_DgtAddSubBut(void);
extern void cpsInitButton(void);
extern void cpsMenuBasicSet(void);
extern void cpsReturnButtonColor(void);
extern int compass_obj_Exit(void* param);
#endif
