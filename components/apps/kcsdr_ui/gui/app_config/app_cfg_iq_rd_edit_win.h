#ifndef WIN_MSG_IQRD_H
#define WIN_MSG_IQRD_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "../app_config/app_config.h"
#include "../app_config/app_cfg_common.h"
#include "app_cfg_dcmt.h"
typedef struct {
	uint16_t y_pos;
	void (*back_fun)(void);
	void (*enter_fun)(void);
	bool not_disp_but;
	lv_obj_t * now_father_obj;
	__strdigitalbatton *pubdgtbtn;
	configmenugroupnode *Str_pubMainMenuVFO;
	__configmenubar *pubMainMenu;
	float max_time;
	float file_time;
	float start_time;
	float stop_time;
}WinMsg_iqrd_t;

#define USE_LARGE_ICON
extern WinMsg_iqrd_t  WinMsg_iqrd;
extern void WinMsg_iqrd_init(char *str_top,char * str_cnt,uint8_t style,cfg_dcmt_struct *cfg_dcmt);
extern void WinMsg_iqrd_refresh(char *str_cnt);
extern void WinMsg_iqrd_str_button(uint8_t style);
//extern uint8_t WavReplay_GetEnterStyleFlag(void);
extern void WavReplay_RunStopSet(bool runStop);
extern void WavReplay_ClearEnterStyleFlag(void);
extern void WavReplay_RunRefresh(void);
#endif
