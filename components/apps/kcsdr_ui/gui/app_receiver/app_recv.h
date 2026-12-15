#ifndef APP_RECV_H
#define APP_RECV_H

#include <stdbool.h>
#include "../common/list.h"
#include "../common/menuBar.h"
#include "../app_config/app_config.h"
#include "../common/common.h"
#include <stdlib.h>
#include "app_receiver.h"
#include "../app_interface/app_interface_receiver.h"
#include "app_recv_display.h"


typedef struct{
	lv_obj_t * app_recv_father_obj;
	lv_style_t app_recv_father_obj_style;
	uint8_t mainMenuMore;
	uint8_t detMenuMore;
	uint8_t levDetMenuMore;
	uint8_t AFMenuMore;
	uint8_t dBDivMore;
	uint8_t dpxMore;
	uint8_t wfScaleMore;
	uint8_t unitMore;
	uint8_t LevAlcMore;
	uint8_t moduUnitMore;
	uint8_t LevMenuMore;
}recv_init_str_t;
//extern enum lic_list;
extern recv_init_str_t *recv_init_str;
/*******定义菜单栏按钮结构*********/
extern receiverStr str_recv;
extern __strdigitalbatton recvDgtBtn;
extern __configmenubar recvMainMenu;
extern bool recvTaskFlag;
extern bool recvNewOBJ;
extern bool recvVFOApply;
extern void init_recv_port_status(void);
extern void recvInitButton(void);
extern void recvButtonClearDgt(void);
extern void recvAddSubEncodeFunSet(int (*add)(void* param),int (*sub)(void* param),int (*enter)(void* param));
extern void recvInitButton1(void);
extern void recvReturnMenuMore(void);
extern int recvInitButtonMore(void *param);
extern int recvBackMainBtn(void * param);
//extern void appRecv_RunStop(int enum_data);
extern void recvMenuBasicSet(void);
extern void recvMenuBasicSet_NULL(void);



extern void recvModifybutton_longfun(configmenunode* node,char* chart,
		int (*shortdownfun)(void* param));

extern void recvModifybutton(configmenunode* node,char* chart,int (*shortdownfun)(void* param));



extern void recvReturnButtonColor(void);
extern void recvMenuStrInit(menuStr* menu,uint16_t button,int (*fun)(void* param));
extern void recvMenStrInitOnlyChgFun(menuStr* menu,uint16_t button,int (*fun)(void* param));
extern menuStr* recv_menustrinit(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,
		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param));
extern void recv_menustrinitOnlyChgfun(menuStr* menu,uint16_t batton,uint16_t longbat,uint16_t cbat,uint16_t shiftbat,
		int (*fun)(void* param),int (*lfun)(void* param),int (*cfun)(void* par),int (*sfun)(void* param));
extern void *apprecv_bsc_get_value(void *arg);
extern void apprecv_pthread_bsc_exit(void);
extern void apprecv_bsc_thread_runStop(bool runstop);
extern int recvModuMenu_Enter(void * param);
extern uint16_t cfg_autoPeakDelayMax(void);
#endif
