/*
 * app_transceiver.h
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */

#ifndef GUI_APP_TRANSCEIVER_APP_TRANSCEIVER_H_
#define GUI_APP_TRANSCEIVER_APP_TRANSCEIVER_H_

#include <stdbool.h>
#include "../common/list.h"
#include "../common/menuBar.h"


typedef struct
{
    bool (*init)(void);
    menuStr *(*getModeMenu)(void);
}app_transceiverFuncStr;
extern app_transceiverFuncStr strfunc_app_transceiver;
extern void app_transceiver_strInit(void);
extern void app_transceiver_top_menu_lan_update(void);

#endif /* GUI_APP_TRANSCEIVER_APP_TRANSCEIVER_H_ */
