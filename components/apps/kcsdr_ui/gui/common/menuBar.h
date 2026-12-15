/*
 * menuBar.h
 *
 *  Created on: Sep 18, 2017
 *      Author: root
 */

#ifndef GUI_COMMON_MENUBAR_H_
#define GUI_COMMON_MENUBAR_H_

#include <stdbool.h>
#include <stdint.h>
//#include "app_receiver.h"
#include "list.h"
//#include "../app_receiver/app_receiver.h"
#define HX908_MENU_FONT		&kcfont30_genp
//#define HX908_MENU_FONT		&simsun30_genp
//#define HX908_MENU_FONT		&msyh30_genp
typedef enum
{
	MENU_LEV1,
	MENU_LEV2,
	MENU_LEV3,
}menuLevEnum;

typedef struct
{
	const char *pi8_text;
	uint16_t   u16_keyBind;
	int		(*func)(void *parameter);  //短按功能函数
	uint16_t   u16_longkeyBind;
	int     (*longfunc)(void *param);  //长按功能函数
	uint16_t u16_shiftkeyBind;
	int     (*shiftfunc)(void *param); //shift 复用功能函数
	uint16_t u16_continue;
	int      (*cfun)(void* param);
	struct list_head	str_node;
	int background_color_index;	//0->银色 1->暗绿色 2->石榴红(手动,记得要白字)
	//3-> 绿黄色(打开未选中) 4->深天蓝色(选中 或者 选中且打开) 5-> 亮绿色(自动)
	//6-> trace A  /7 trace B
	uint8_t background_color_index_mask;//0:默认黑字,1:白字
}menuStr;

typedef enum
{
	LOCK,
	SHIFTDOWN,
	UNLOCK
}KeyLock;

typedef struct
{
    bool (*init)(void);
    void (*refresh)(void);
    void (*add)(menuStr *pstr_menu, struct list_head *pstr_head);
    void (*changeHead)(struct list_head *pstr_head, menuLevEnum en_lev);
    void (*insert)(void);
}menuBarFuncStr;
/******** 数字键盘指针 *********/
typedef struct
{
	menuStr Digital0;
	menuStr Digital1;
	menuStr Digital2;
    menuStr Digital3;
	menuStr Digital4;
	menuStr Digital5;
	menuStr Digital6;
	menuStr Digital7;
	menuStr Digital8;
	menuStr Digital9;
	menuStr DigitalDot;
	menuStr Enter;
	menuStr Add;
	menuStr Sub;

	menuStr Add_up;
	menuStr Sub_up;
	menuStr Add_up_mid;
	menuStr Sub_up_mid;
	menuStr Add_up_fast;
	menuStr Sub_up_fast;
	menuStr enter_up;

	menuStr Add_front;
	menuStr Sub_front;
	menuStr enter_front;


	menuStr Add_down;
	menuStr Sub_down;
	menuStr Add_down_mid;
	menuStr Sub_down_mid;
	menuStr Add_down_fast;
	menuStr Sub_down_fast;

	menuStr enter_down;


	struct list_head head;
	struct list_head* temphead;

}__strdigitalbatton;

/********* 定义 RF/CF AF MODU LEV 按键****************/
typedef struct
{
	menuStr RFCF;
	menuStr AF;
	menuStr Modu;
	menuStr LEV;
	menuStr Span;
	menuStr Marker;
	menuStr User1;
	menuStr User2;
}__modebasicparamset;
/*************/
/********* 定义 MODE FUN RUN/STOP 按键****************/
typedef struct
{
	menuStr MODE;
	menuStr FUN;
	menuStr RUN_STOP;
}__mode_RS;

typedef enum
{
	GoShortcut = 1,
	GoList,
}entry;

typedef enum
{
	FreqType = 1,
	REFType,
	DigType,
	OtherType,
}menutype;

typedef struct
{
	void (*press_first)(struct list_head **);
	void (*press_second)(void *);
	void (*press_third)(void *);
}str_mode_function;
extern str_mode_function mode_function;

typedef struct
{
	double Data;
	bool changemenuflag;
	bool updatedparam;
	bool updateddatatext;
	bool enter;  //考虑
	menutype unit;
	bool diglock;
	entry gofun;
	char* text;
	//float magnification;
	float step;
}__strparam;

typedef struct
{
	struct list_head head;
	struct list_head* temphead;
}__strcommonmenuhead;
typedef struct
{
	//struct list_head modeHead;
	uint8_t num;
	menuStr batton;
}__strbatton;

extern menuBarFuncStr strfunc_menuBar;
extern struct list_head* digital_head;
extern __strbatton modebatton;
extern __strbatton funcbatton;
extern __strbatton runstopbatton;
extern struct list_head  str_menuHead;
extern __strcommonmenuhead str_commonmenuHead;


 extern void menuBar_strInit(void);
 extern bool GetShiftFlag(void);
 extern bool GetKeyLock(void);

extern void SetShiftFunfun(int (*fun)(void*));

/**************receiver模式下变量及函数*****************/
//变量


/*************** receiverbatton文件下变量及函数 *********************/
//变量
extern __strdigitalbatton digitalbatton;
//函数

//函数
//void ResetLableBackground(void);

/**************common文件变量及函数*****************/
//变量


/**************statusBar文件变量及函数*****************/
//变量

//函数
extern void userrunmode(const char *cp_char);


extern void ParamStepSet(void);
void menuBar_theme_lan_update(void);

extern bool ConfigGetScrTestFlag(void);
extern void ConfigScrTest(void);
extern void into_current_work_mode(uint8_t ui_state);
extern struct list_head * get_str_menubar_menuhead(void);
extern void program_generate_keyvalue(uint16_t key);

extern int runstopfun(void *parm);

extern void clear_mode_func_baseFunction(void);
extern void return_mode_func_baseFunction(void);
extern void clear_mode_func_baseFunction_notRunStop(void);
extern void return_mode_func_baseFunction_notRunStop(void);
extern void clear_runstop_func_baseFunction(void);
extern void return_runstop_func_baseFunction(void);

#endif /* GUI_COMMON_MENUBAR_H_ */



