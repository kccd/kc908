/*
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */

#ifndef GUI_APP_TRANSMITTER_H_
#define GUI_APP_TRANSMITTER_H_

#include <stdbool.h>
#include "../common/list.h"
#include "../common/menuBar.h"
#include "../app_config/app_config.h"


typedef enum
{
	APP_TX_NM,
	APP_TX_LG_CNT,
}txLanIndexEnum;

typedef struct
{
	themeEnum 	en_theme;
	languageEnum en_lan;
}txStr;

typedef struct
{
    bool (*init)(void);
    menuStr *(*getModeMenu)(void);
}app_txFuncStr;

extern txStr str_tx;

extern app_txFuncStr strfunc_app_tx;

extern void app_tx_strInit(void);
extern void app_tx_disInit(void);

#endif
