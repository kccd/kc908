/*
 * app_receiver.h
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */

#ifndef GUI_APP_RECEIVER_APP_RECEIVER_H_
#define GUI_APP_RECEIVER_APP_RECEIVER_H_

#include <stdbool.h>
#include "../common/list.h"
#include "../common/menuBar.h"
#include "../app_config/app_config.h"
#include "../common/common.h"
#include <stdlib.h>

typedef enum
{
	APP_RECEIVER_NAME,
	APP_RECEIVER_LAN_COUNT,
}receiverLanIndexEnum;

///*******接收机风格和语言包结构*******/
typedef struct
{
	themeEnum 	en_theme;
	languageEnum en_lan;
}receiverStr;

typedef struct
{
    bool (*init)(void);
    menuStr *(*getModeMenu)(void);
}app_receiverFuncStr;

extern app_receiverFuncStr strfunc_app_receiver;
extern void app_receiver_strInit(void);
#endif /* GUI_APP_RECEIVER_APP_RECEIVER_H_ */
