#ifndef NUM_KEY_H
#define NUM_KEY_H
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "../app_config/app_config.h"


typedef struct {
	uint8_t interger_long;  //整数的长度
	uint8_t decimal_long;   //小数的长度
	uint8_t bufsize_long;  //存储可输入数据的长度
}data_accuracy1;//返回数据的长度，不包含符号位

typedef struct {
	double set_max_value; //当前设定值的最大值
	double set_min_value; //当前设定值的最小值

//	double set_value_above;//上一次设定的值
	double set_value;//这是返回的值
	double set_step;//设定默认的步进值-->(step > 0)

	data_accuracy1 data_accuracy; //当前设置数据的精度
	bool data_symbol; //判断当前设定值是否有符号，true 是有符号，false是无符号
	bool data_redefine_uint;//判断是否重定义单位键盘，true 重定义单位键盘，false不重定义单位键盘
	void (*exit_refresh_button)(void);
	void (*set_value_fun)(uint8_t style);
	void (*dgt_other_set)(void);
	void (*dgt_refresh_step)(void);
	void (*dgt_stepBack_otherSet)(void);
	__strdigitalbatton *pubdgtbtn;
	configmenugroupnode *Str_pubMainMenuVFO;
	__configmenubar *pubMainMenu;
	lv_obj_t * topObjBck;
	lv_obj_t * numObj;
	lv_obj_t * unitObj;
	lv_font_t * font;
	lv_style_t * now_num_style;
	char unit[20];
	uint8_t align_style;//right = 1//left ==2;
	bool enableDisStr;
	uint8_t select_style;//align_style == 9 或者10 时专用
	bool enableNumUnitBck;
	lv_obj_t * numUnitBck_obj;
	lv_obj_t * numKeyBckObj;//干涉仪，单点模式使用
	int (*fullSpan)(void * param);//other  recv专用，定制的键盘

}PubNumkey_t;



extern PubNumkey_t * pubNumKey;
extern void pub_numkey_init(void);
extern int pubNumKey_enter(void);
extern void pubexitNumKey(void);//退出数字键盘
extern void pubFreedgtKey(void);
extern void pubfastFindMenuExit(void);
extern int pubNumKey_enter_exit(void);
extern void other_pubnumkey_enterinit(void);
extern uint8_t pubNumKey_isEnter_flag_get(void);
#endif
