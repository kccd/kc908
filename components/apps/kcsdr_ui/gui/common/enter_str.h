#ifndef ENTER_STR_H
#define ENTER_STR_H
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "../app_config/app_config.h"
#include "../app_config/app_cfg_common.h"

typedef struct {
	char enter_buf[30];//输出的缓存
	char *name;//功能名称+之前的名字
	uint8_t str_len;//整个输入的长度 最大19个字符
	uint16_t y_pos;//偏移(对话框的高度)
	void (*exit_refresh_button)(void);//退出该键盘的回调函数
	void (*set_value_fun)(uint8_t style);//设置时的回调函数(style->特殊定制功能的时候的参数,暂时未用该参数)
	__strdigitalbatton *pubdgtbtn;
	configmenugroupnode *Str_pubMainMenuVFO;
	__configmenubar *pubMainMenu;
	lv_obj_t * now_father_obj;//输入的父对象
	bool use_all_str;//启用全符号, true->启用 ,flase ->无符号输入
}PubEnterStr_t;

extern PubEnterStr_t * PubEnterStr;
extern int pubEnterStr_init(void * param);
//extern int pubTo_exit(void *param);
#endif
