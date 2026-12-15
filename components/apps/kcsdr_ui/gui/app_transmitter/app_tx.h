
#ifndef GUI_APP_TX_H_
#define GUI_APP_TX_H_

#include "../app_config/app_config.h"
#include <stdio.h>
#include "../common/num_key.h"
#include "app_tx_common.h"
#include "../common/encodeDownVol.h"

typedef struct{
	lv_obj_t * father_obj;
	lv_style_t father_obj_style;
	uint8_t ModuMore;
}tx_init_str_t;

extern __strdigitalbatton txDgtBtn;
extern __configmenubar txMainMenu;
extern configmenugroupnode Str_txMainMenuVFO;

extern void txMenuBasicSet(void);
extern tx_init_str_t *tx_init_str;
extern void txModifybutton(configmenunode* node,char* chart,\
		int (*shortdownfun)(void* param));
extern void tx_BindMenuOnly(menuStr* menu,uint16_t button,int (*fun)(void* param));
extern void tx_BindMenuOnlyAddSub(menuStr* menu,uint16_t batton,int (*fun)(void* param));
extern void txBsc_MainMenuButton(void);
extern void txBsc_DgtButton(void);
extern void txBsc_DgtAddSubBut(void);
extern void txInitButton(void);
extern void txMenuBasicSet(void);
extern void txReturnButtonColor(void);
extern int tx_obj_Exit(void* param);
extern int tx_init(void * param);
//other file
extern void txReturnOldLeaveMode(void);
extern int txAmpTrig_enter(void * param);
extern int txPort_enter(void * param);
extern int tx_ModuMenu(void * param);
#endif
