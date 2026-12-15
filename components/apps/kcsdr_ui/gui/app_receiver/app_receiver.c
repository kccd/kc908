
/*
 * app_receiver.c
 *
 *  Created on: Sep 21, 2017
 *      Author: root
 */
//#define RECEIVER_DEBUG
#ifdef RECEIVER_DEBUG
#define RECEIVER_TRACE	printf
#else
#define NDEBUG
#define RECEIVER_TRACE(...)
#endif

#include <assert.h>
#include <time.h>
#include "app_receiver.h"
#include "../app_config/app_config.h"
//#include "../app_config/app_cfg_itf.h"
#include "../common/appBar.h"
#include "../common/list.h"
#include "../common/common.h"
#include "../common/menuBar.h"
#include <stdio.h>
#include <stdlib.h>
///*******接收机风格和语言包结构*******/
static receiverStr str_receiver;

static const char *cp_lan[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	/// English
	{"Receiver"},
	/// Chinese simplified
	{"接收机"},
	/// Chinese traditional
	{""},
};
//
app_receiverFuncStr strfunc_app_receiver;

static menuStr str_modeMenu;
/**
 * 函数名： app_receiver_enterinit
 * 描述  ： 接收机模式初始化
 * 参数  ： 空参数
 * 返回值： 无返回值
**/
extern void recv_main(void);
static void app_receiver_enterInit(void* param)
{
#ifndef USE_LIYUN
	recv_main();
	return;
#endif
}

int app_receiver_enter(void *parameter)
{
	app_receiver_enterInit(NULL);

	return 0;
}

void app_receiver_top_menu_lan_update(void)
{
	str_receiver.en_theme = strfunc_app_config.getTheme();
	str_receiver.en_lan = strfunc_app_config.getLanguage();
	str_modeMenu.pi8_text = cp_lan[str_receiver.en_lan][APP_RECEIVER_NAME];
}

static void app_receiver_disInit(void)
{
	str_receiver.en_theme = strfunc_app_config.getTheme();
	str_receiver.en_lan = strfunc_app_config.getLanguage();
}

static void app_receiver_menuInit(void)
{
	str_modeMenu.func = app_receiver_enter;
	str_modeMenu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_modeMenu.pi8_text = cp_lan[str_receiver.en_lan][APP_RECEIVER_NAME];
}
extern void recvBootRead(void);
//extern void appRecvVFOABOldStatusInit(void);
#include "../common/statusBar.h"
//static warnStr warn_rcv =
//{
//	.str_dis.str_disBase.b_isDis = true,
//	.str_dis.str_disBase.i8_loopCount = LOOP_FOREVER,
//	.str_dis.str_disBase.u16_onCount = 20,
//	.str_dis.str_disBase.u16_offCount = 10,
//};
//static warnStr warn_rcv2 =
//{
//	.str_dis.str_disBase.b_isDis = true,
//	.str_dis.str_disBase.i8_loopCount = 1,
//	.str_dis.str_disBase.u16_onCount = 100,
//	.str_dis.str_disBase.u16_offCount = 5,
//};
//static warnStr warn_rcv3 =
//{
//	.str_dis.str_disBase.b_isDis = true,
//	.str_dis.str_disBase.i8_loopCount = 5,
//	.str_dis.str_disBase.u16_onCount = 10,
//	.str_dis.str_disBase.u16_offCount = 5,
//};

static bool app_receiver_init(void)
{
	app_receiver_disInit();
	app_receiver_menuInit();
	bool b_return = true;
	recvBootRead();
//	appRecvVFOABOldStatusInit();
//	strfunc_statusBar.warn_on(&warn_rcv, "recv warning1");
//	strfunc_statusBar.warn_on(&warn_rcv2, "recv warning2");
//	strfunc_statusBar.warn_on(&warn_rcv3, "recv warning3");
	return b_return;
}

static menuStr * app_receiver_getModeMenu(void)
{
	return &str_modeMenu;
}

void app_receiver_strInit(void)
{
	strfunc_app_receiver.init = app_receiver_init;
	strfunc_app_receiver.getModeMenu = app_receiver_getModeMenu;
}


