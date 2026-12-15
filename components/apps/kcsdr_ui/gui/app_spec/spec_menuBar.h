
/*
 * spec_menuBar.h
 *  Created on: 5 18, 2018
 *  Author:
 */

#ifndef SPEC_MENUBAR_H_
#define SPEC_MENUBAR_H_

#include "../app_config/app_config.h"
#include "../common/statusBar.h"

#define MENU_NUMBER_OF_ONE_PAGE	(5)

#define TA_CURRENT_ISNULL	if(ta_current == NULL)	return
#define TA_CURRENT_NONNULL	if(ta_current != NULL)	return 0

//chart xpos relative LV_ALIGN_CENTER offset
#define CHART_XPOS_CENTER_OFFSET	0
#define CHART_HEIGHT	360		//must be: CHART_HEIGHT % (CHART_HDIV_LINES+1) == 0
#define	CHART_WIDTH		800
#define DB_CHART_WIDTH 	1600
#define CHART_HDIV_LINES			7
#define CHART_SCALE_LAB_FONTS_OFFSET 6	//&arial_18 = 6

#define	ENABLE_ZERO_SPAN 1

//1467*15MHz = 22GHz
#define SEG_N_MAX	5000
//4096*3/4 = 3072
#define FFT_DOT_ON_SEG_N_MAX	4096

#if __SIZEOF_POINTER__ == 8 //64位操作系统. 如果等于4->32位
#define SPEC_DEBUG
#endif
//-----------------------------------------------
#ifdef SPEC_DEBUG
#define _DEBUG	1
#else
#define _DEBUG	0
#endif

#ifndef pr_fmt
#define pr_fmt(fmt) fmt
#endif

#define debug_cond(cond, fmt, args...)			\
	do {						\
		if (cond)				\
			printf(pr_fmt(fmt), ##args);	\
	} while (0)

#define debug(fmt, args...)			\
	debug_cond(_DEBUG, fmt, ##args)
//-----------------------------------------------

typedef struct
{
	bool 	b_isEnable;
}paramStr;

typedef struct
{
	bool 				b_refreshAll;
	themeEnum			en_theme;
	languageEnum 		en_lan;
	menuLevEnum			en_lev;
	struct list_head  	*pstr_menuHead;
	lv_obj_t 			*pstr_menuBarUI;
	lv_obj_t			*pstr_menu[MENU_NUMBER_OF_ONE_PAGE];

}spec_basic_menuBarStr;

extern struct list_head *str_spec_backup_menuHead;

extern lv_obj_t * app_father_obj_lab;
extern lv_obj_t * spec_chart;
extern menuStr str_m1_Menu;
extern menuStr str_m2_Menu;
extern menuStr str_m3_Menu;
extern menuStr str_m4_Menu;
extern menuStr str_delta_Menu;
extern menuStr str_delta_ref_m1_Menu;
extern menuStr str_delta_ref_m2_Menu;
extern menuStr str_delta_ref_m3_Menu;
extern menuStr str_delta_ref_m4_Menu;
extern menuStr str_attmanual_0dB_Menu;
extern menuStr str_attmanual_10dB_Menu;
extern menuStr str_attmanual_20dB_Menu;
extern menuStr str_attmanual_30dB_Menu;
extern menuStr str_attamp_attauto_Menu;
extern menuStr str_attamp_attmanual_Menu;
extern menuStr str_attamp_ampauto_Menu;
extern menuStr str_attamp_ampmanual_Menu;
extern menuStr str_ampmanual_on_Menu;
extern menuStr str_ampmanual_off_Menu;
extern menuStr str_ampmanual_40dB_Menu;
extern menuStr str_mrkx_mrk_autopeak_Menu;
extern menuStr str_span_zero_Menu;
extern menuStr str_peakrecord_onoff_Menu;
extern menuStr str_peakrecord_hidden_Menu;
extern menuStr str_step_sub_center_10_Menu;
extern menuStr str_step_sub_center_20_Menu;
extern menuStr str_step_sub_center_50_Menu;
extern menuStr str_step_sub_cetner_custom_Menu;
extern menuStr str_sweep_manual_Menu;
extern menuStr str_sweep_auto_Menu;
extern menuStr str_trig_ifpower_Menu;
extern menuStr str_trig_freerun_Menu;
extern menuStr str_trig_video_Menu;
extern menuStr str_bw_rbwmanual_Menu;
extern menuStr str_bw_rbwauto_Menu;

extern spec_basic_menuBarStr str_amp_menuBar;
extern spec_basic_menuBarStr str_freq_span_menuBar;
extern spec_basic_menuBarStr str_span_menuBar;
extern spec_basic_menuBarStr str_bw_sweep_menuBar;
extern spec_basic_menuBarStr str_spec_menuBar;
extern spec_basic_menuBarStr str_peakset_menuBar;
extern spec_basic_menuBarStr str_spec_menu_more1_menuBar;
extern spec_basic_menuBarStr str_spec_menu_Advanced_menuBar;
extern spec_basic_menuBarStr str_bw_menuBar;
extern spec_basic_menuBarStr str_spec_rbw_step_menuBar;
extern spec_basic_menuBarStr str_spec_peak_freqgap_menuBar;
extern spec_basic_menuBarStr str_spec_center_step_menuBar;
extern spec_basic_menuBarStr str_spec_step_sub_menuBar;
extern spec_basic_menuBarStr str_trig_menuBar;
extern spec_basic_menuBarStr str_marker_menuBar;
extern spec_basic_menuBarStr str_freqround_menuBar;
extern menuStr str_occufilter_filtermid_Menu;
extern menuStr str_occufilter_filterside_Menu;
extern menuStr str_freqround_on_off_Menu;



void spec_menuBarUIInit(void);
void spec_menuBar_listInit(void);
void spec_appUI_dispInit(void);
void spec_param_load_poweron(void);

void spec_stop_enterInit(void);

void spec_center_step_menu_enterInit(uint8_t step_flag);
void spec_rbw_manual_enterInit(void);
void spec_trig_ifpower_enterInit(void);
void spec_trig_video_enterInit(void);
void spec_peakset_threshold_enterInit(void);
void spec_trigger_enterInit(void);
void spec_sweep_single_enterInit(void);
void spec_sweep_continue_enterInit(void);




#endif /* SPEC_MENUBAR_H_ */
