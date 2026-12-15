/*
 * app_spec.h
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */

#ifndef GUI_APP_SPEC_APP_SPEC_H_
#define GUI_APP_SPEC_APP_SPEC_H_

#include <stdbool.h>
#include "../common/list.h"
#include "../common/menuBar.h"
#include "../app_config/app_config.h"
#include "spec_menuBar.h"
#include "spec_menuBar_top0_ys.h"

//#define SPEC_DEBUG
//#ifdef SPEC_DEBUG
//#define SPEC_TRACE	printf
//#else
//#define NDEBUG
//#define SPEC_TRACE(...)
//#endif

//#define MENU_NUMBER_OF_ONE_PAGE	(5)

typedef struct
{
    bool (*init)(void);
    menuStr *(*getModeMenu)(void);
}app_specFuncStr;

extern app_specFuncStr strfunc_app_spec;
extern uint8_t non_firstboot_flag;



extern void app_spec_strInit(void);
extern void app_spec_top_menu_lan_update(void);

typedef enum
{
	APP_SPEC_NAME,
	APP_SPEC_LAN_COUNT,
}specLanIndexEnum;

typedef struct
{
	themeEnum 	en_theme;
	languageEnum en_lan;
}specStr;

extern specStr str_lan_theme;

/**
 * @brief add the below content by hsc
 */

typedef struct
{
	menuStr* button1;
	menuStr* button2;
	menuStr* button3;
	menuStr* button4;
	menuStr* button5;
    struct list_head head;
	struct list_head* phead;
}__spec_menubar;

extern bool b_spec_sweep_single;
extern void spec_sweep_single_func(void);

#endif /* GUI_APP_SPEC_APP_SPEC_H_ */





