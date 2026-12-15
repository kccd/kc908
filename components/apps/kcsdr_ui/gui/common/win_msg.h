#ifndef WIN_MSG_H
#define WIN_MSG_H
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "../app_config/app_config.h"
#include "../app_config/app_cfg_common.h"

typedef struct {
	uint16_t y_pos;
	void (*back_fun)(void);
	void (*enter_fun)(void);
	bool not_disp_but;
	lv_obj_t * now_father_obj;
	__strdigitalbatton *pubdgtbtn;
	configmenugroupnode *Str_pubMainMenuVFO;
	__configmenubar *pubMainMenu;
}WinMsg_t;

extern WinMsg_t  WinMsg;
extern  void WinMsg_init(char *str_top,char * str_cnt);
extern void WinMsg_refresh(char *str_cnt);
extern void WinMsg_str_button(void);
#endif
