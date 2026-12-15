/*
 *  spec_menuBar.c
 *  Created on: 5 18, 2018
 *  Author:kchsc
 *  @brief main implement display about out the spec_chart area
 *  for example:menu bar/param bar/other bar...
 */




#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include "app_spec.h"
#include "spec_menuBar.h"
#include "../common/common.h"
#include "spec_display.h"
#include "spec_stitch.h"
#include "spec_ini.h"
#include "../app_interface/app_interface_spec.h"
#include "spec_field.h"
#include "dotted_line.h"
#include "spec_obw.h"
#include "spec_peak_record.h"
#include "spec_trigger.h"
#include "semi_transparent.h"
#include "spec_constant_string.h"

uint8_t spec_menu_lev = 0;

lv_obj_t * app_father_obj_lab = NULL;
lv_obj_t * spec_chart = NULL;

spec_basic_menuBarStr str_spec_menuBar;
struct list_head  str_spec_menuHead;

struct list_head *str_spec_backup_menuHead = NULL;

spec_basic_menuBarStr str_freq_span_menuBar;
struct list_head str_freq_span_menuHead;

spec_basic_menuBarStr str_span_menuBar;
struct list_head str_span_menuHead;

spec_basic_menuBarStr str_amp_menuBar;
struct list_head str_amp_menuHead;

spec_basic_menuBarStr str_bw_sweep_menuBar;
struct list_head str_bw_sweep_menuHead;

spec_basic_menuBarStr str_sweep_menuBar;
struct list_head str_sweep_menuHead;

spec_basic_menuBarStr str_bw_menuBar;
struct list_head str_bw_menuHead;

spec_basic_menuBarStr str_marker_menuBar;
struct list_head str_marker_menuHead;
static spec_basic_menuBarStr str_marker_more_menuBar;
struct list_head str_marker_more_menuHead;

static spec_basic_menuBarStr str_marker_delta_menuBar;
struct list_head str_marker_delta_menuHead;
//spec_basic_menuBarStr str_marker_delta_more_menuBar;
//struct list_head str_marker_delta_more_menuHead;

static spec_basic_menuBarStr str_trace_menuBar;
struct list_head str_trace_menuHead;

static spec_basic_menuBarStr str_center_menuBar;
struct list_head str_center_menuHead;

//static center_span_menuBarStr str_span_menuBar;
//struct list_head str_span_menuHead;

static spec_basic_menuBarStr str_mrkx_sub_menuBar;
struct list_head str_mrkx_sub_menuHead;
static spec_basic_menuBarStr str_mrkx_sub_more_menuBar;
struct list_head str_mrkx_sub_more_menuHead;
static spec_basic_menuBarStr str_mrkx_sub_more1_menuBar;
struct list_head str_mrkx_sub_more1_menuHead;

static spec_basic_menuBarStr str_scale_menuBar;
struct list_head str_scale_menuHead;
static spec_basic_menuBarStr str_scale_more_menuBar;
struct list_head str_scale_more_menuHead;

 spec_basic_menuBarStr str_attamp_menuBar;
struct list_head str_attamp_menuHead;

 spec_basic_menuBarStr str_attmanual_menuBar;
struct list_head str_attmanual_menuHead;

spec_basic_menuBarStr str_ampmanual_menuBar;
struct list_head str_ampmanual_menuHead;

static spec_basic_menuBarStr str_refoffset_menuBar;
struct list_head str_refoffset_menuHead;

static spec_basic_menuBarStr str_gant_menuBar;
struct list_head str_gant_menuHead;

static spec_basic_menuBarStr str_peakthreshold_menuBar;
struct list_head str_peakthreshold_menuHead;

static spec_basic_menuBarStr str_trig_video_menuBar;
struct list_head str_trig_video_menuHead;

static spec_basic_menuBarStr str_unit_menuBar;
struct list_head str_unit_menuHead;
static spec_basic_menuBarStr str_unit_more_menuBar;
struct list_head str_unit_more_menuHead;

static spec_basic_menuBarStr str_detect_menuBar;
struct list_head str_detect_menuHead;
static spec_basic_menuBarStr str_detect_more_menuBar;
struct list_head str_detect_more_menuHead;

spec_basic_menuBarStr str_trig_menuBar;
struct list_head str_trig_menuHead;

static spec_basic_menuBarStr str_meas_menuBar;
struct list_head str_meas_menuHead;
/*
 *
 *
 */
spec_basic_menuBarStr str_spec_menu_Advanced_menuBar;
struct list_head str_spec_menu_Advanced_menuHead;

 spec_basic_menuBarStr str_spec_menu_more1_menuBar;
struct list_head str_spec_menu_more1_menuHead;
 spec_basic_menuBarStr str_spec_menu_more2_menuBar;
struct list_head str_spec_menu_more2_menuHead;

static spec_basic_menuBarStr str_reflev_menuBar;
struct list_head str_reflev_menuHead;
static spec_basic_menuBarStr str_reflev_menuBar_volt;
struct list_head str_reflev_menuHead_volt;
static spec_basic_menuBarStr str_reflev_menuBar_watt;
struct list_head str_reflev_menuHead_watt;
static spec_basic_menuBarStr str_reflev_menuBar_watt_more;
struct list_head str_reflev_menuHead_watt_more;

 spec_basic_menuBarStr str_field_menuBar;
struct list_head str_field_menuHead;
static spec_basic_menuBarStr str_field_more_menuBar;
struct list_head str_field_more_menuHead;

static spec_basic_menuBarStr str_peakrecord_menuBar;
struct list_head str_peakrecord_menuHead;

static spec_basic_menuBarStr str_peakrecord_clear_menuBar;
struct list_head str_peakrecord_clear_menuHead;

static spec_basic_menuBarStr str_peakrecord_more_menuBar;
struct list_head str_peakrecord_more_menuHead;

spec_basic_menuBarStr str_peakset_menuBar;
struct list_head str_peakset_menuHead;
spec_basic_menuBarStr str_peakset_more_menuBar;
struct list_head str_peakset_more_menuHead;
spec_basic_menuBarStr str_occufilter_menuBar;
struct list_head str_occufilter_menuHead;
spec_basic_menuBarStr str_freqround_menuBar;
struct list_head str_freqround_menuHead;

spec_basic_menuBarStr str_peak_VppdB_menuBar;
struct list_head str_peak_VppdB_menuHead;
spec_basic_menuBarStr str_peak_VppdB_more_menuBar;
struct list_head str_peak_VppdB_more_menuHead;

spec_basic_menuBarStr str_peak_toreceiver_menuBar;
struct list_head str_peak_toreceiver_menuHead;
spec_basic_menuBarStr str_peak_readlist_menuBar;
struct list_head str_peak_readlist_menuHead;

spec_basic_menuBarStr str_spec_center_step_menuBar;
struct list_head str_spec_center_step_menuHead;

spec_basic_menuBarStr str_spec_center_round_menuBar;
struct list_head str_spec_center_round_menuHead;

spec_basic_menuBarStr str_spec_step_sub_menuBar;
struct list_head str_spec_step_sub_menuHead;

spec_basic_menuBarStr str_spec_rbw_step_menuBar;
struct list_head str_spec_rbw_step_menuHead;

spec_basic_menuBarStr str_spec_peak_freqgap_menuBar;
struct list_head str_spec_peak_freqgap_menuHead;

/*
 * the first-level menu
	paramStr				freq_span;
	paramStr				amplitude;
	paramStr				bw_sweep;
	paramStr				marker;
	paramStr				trace;
	paramStr				meas;
	paramStr				dpx;
	paramStr				other;
*/
app_specFuncStr strfunc_spec_freq_span;
app_specFuncStr strfunc_spec_amp;
app_specFuncStr strfunc_spec_bw_sweep;
app_specFuncStr strfunc_spec_marker;
app_specFuncStr strfunc_spec_trace;
app_specFuncStr strfunc_spec_meas;
app_specFuncStr strfunc_spec_menu_more1;
app_specFuncStr strfunc_spec_menu_more2;
app_specFuncStr strfunc_spec_other;
/*
 *
 */
app_specFuncStr strfunc_spec_AutoSet;
app_specFuncStr strfunc_spec_Advanced;
app_specFuncStr strfunc_spec_AdvancedBack;
app_specFuncStr strfunc_spec_AdvancedMenuBack;//子层菜单返回的按键

//	back to the first-level menu
app_specFuncStr strfunc_spec_back;
app_specFuncStr strfunc_spec_shortline0;
app_specFuncStr strfunc_spec_shortline1;
app_specFuncStr strfunc_spec_shortline2;
app_specFuncStr strfunc_spec_shortline3;
app_specFuncStr strfunc_spec_shortline4;
//	freq/span sub-menu
app_specFuncStr strfunc_spec_center;
app_specFuncStr strfunc_spec_span;
app_specFuncStr strfunc_spec_center_step;
app_specFuncStr strfunc_spec_start;
app_specFuncStr strfunc_spec_stop;
//	step menu
app_specFuncStr strfunc_spec_center_step_mult10;
app_specFuncStr strfunc_spec_center_step_div10;
app_specFuncStr strfunc_spec_center_step_step;
app_specFuncStr strfunc_spec_center_round;
app_specFuncStr strfunc_spec_center_step_back;
app_specFuncStr strfunc_spec_center_G_round;
app_specFuncStr strfunc_spec_center_M_round;
app_specFuncStr strfunc_spec_center_K_round;
app_specFuncStr strfunc_spec_center_step_round;
app_specFuncStr strfunc_spec_center_round_back;

app_specFuncStr strfunc_spec_step_sub_span10;
app_specFuncStr strfunc_spec_step_sub_span20;
app_specFuncStr strfunc_spec_step_sub_span50;
app_specFuncStr strfunc_spec_step_sub_custom;
app_specFuncStr strfunc_spec_step_sub_back;

app_specFuncStr strfunc_spec_rbw_step_mult10;
app_specFuncStr strfunc_spec_rbw_step_div10;
app_specFuncStr strfunc_spec_rbw_step_custom;
app_specFuncStr strfunc_spec_rbw_step_round;
app_specFuncStr strfunc_spec_rbw_step_back;

app_specFuncStr strfunc_spec_peak_freqgap_mult10;
app_specFuncStr strfunc_spec_peak_freqgap_div10;
app_specFuncStr strfunc_spec_peak_freqgap_custom;
app_specFuncStr strfunc_spec_peak_freqgap_round;
app_specFuncStr strfunc_spec_peak_freqgap_back;
//	amp sub-menu
app_specFuncStr strfunc_spec_reflev;
app_specFuncStr strfunc_spec_scale;
app_specFuncStr strfunc_spec_att_amp;
app_specFuncStr strfunc_spec_refoffset;

//	bw/sweep sub-menu
app_specFuncStr strfunc_spec_bw;
app_specFuncStr strfunc_spec_sweep;
app_specFuncStr strfunc_spec_hold;
app_specFuncStr strfunc_spec_detect;
app_specFuncStr strfunc_spec_trigger;
//	marker sub-menu
app_specFuncStr strfunc_spec_m1;
app_specFuncStr strfunc_spec_m2;
app_specFuncStr strfunc_spec_m3;
app_specFuncStr strfunc_spec_m4;
app_specFuncStr strfunc_spec_alloff;
app_specFuncStr strfunc_spec_more;
app_specFuncStr strfunc_spec_delta;
app_specFuncStr strfunc_spec_delta_m2_m1;
app_specFuncStr strfunc_spec_delta_m3_m1;
app_specFuncStr strfunc_spec_delta_m4_m1;
app_specFuncStr strfunc_spec_delta_more;
app_specFuncStr strfunc_spec_delta_back;
app_specFuncStr strfunc_spec_delta_m3_m2;
app_specFuncStr strfunc_spec_delta_m4_m2;
app_specFuncStr strfunc_spec_delta_m4_m3;
app_specFuncStr strfunc_spec_delta_alloff;
app_specFuncStr strfunc_spec_delta_more_back;
app_specFuncStr strfunc_spec_mrk_more_back;
//	trace sub-menu
app_specFuncStr strfunc_spec_traceAB;
app_specFuncStr strfunc_spec_maxhold;
app_specFuncStr strfunc_spec_view;
app_specFuncStr strfunc_spec_minhold;
app_specFuncStr strfunc_spec_clear;
app_specFuncStr strfunc_spec_AaddB;
//	meas sub-menu
app_specFuncStr strfunc_spec_field;
app_specFuncStr strfunc_spec_obw;
app_specFuncStr strfunc_spec_chpower;
app_specFuncStr strfunc_spec_acpr;
// config sub-menu
app_specFuncStr strfunc_spec_port;
app_specFuncStr strfunc_spec_unit;
app_specFuncStr strfunc_spec_peakrecord;
//	center sub-menu
app_specFuncStr strfunc_spec_center_kHz;
app_specFuncStr strfunc_spec_center_MHz;
app_specFuncStr strfunc_spec_center_GHz;
app_specFuncStr strfunc_spec_center_Hz;
app_specFuncStr strfunc_spec_center_delete;
app_specFuncStr strfunc_spec_marker_GHz;

app_specFuncStr strfunc_spec_char_delete_f4;
//	span sub-menu
app_specFuncStr strfunc_spec_span_full;
app_specFuncStr strfunc_spec_span_zero;
app_specFuncStr strfunc_spec_span_last;
//app_specFuncStr strfunc_spec_span_stepset;
app_specFuncStr strfunc_spec_span_round;
app_specFuncStr strfunc_spec_span_back;
//	m1 m2 m3 m4 sub-menu
app_specFuncStr strfunc_spec_mrkx_back;
app_specFuncStr strfunc_spec_mrkx_func_more_back;
app_specFuncStr strfunc_spec_mrkx_func_more1_back;
app_specFuncStr strfunc_spec_mrkx_on_off;
app_specFuncStr strfunc_spec_mrkx_mrktocenter;
app_specFuncStr strfunc_spec_mrkx_mrktopeak;
app_specFuncStr strfunc_spec_mrkx_mrktonextpeak;
app_specFuncStr strfunc_spec_mrkx_more;
app_specFuncStr strfunc_spec_mrkx_more1;
app_specFuncStr strfunc_spec_mrkx_mrktoother;
app_specFuncStr strfunc_spec_mrkx_mrk_autopeak;
app_specFuncStr strfunc_spec_mrkx_mrktoreceiver;
app_specFuncStr strfunc_spec_mrkx_field;
app_specFuncStr strfunc_spec_mrkx_fieldantgain;
//	scale sub-menu
app_specFuncStr strfunc_spec_scale_1dB;
app_specFuncStr strfunc_spec_scale_2dB;
app_specFuncStr strfunc_spec_scale_5dB;
app_specFuncStr strfunc_spec_scale_10dB;
app_specFuncStr strfunc_spec_scale_15dB;
app_specFuncStr strfunc_spec_scale_more;
app_specFuncStr strfunc_spec_scale_back;
app_specFuncStr strfunc_spec_scale_more_back;
//	peak VppdB sub-menu
app_specFuncStr strfunc_spec_VppdB_1dB;
app_specFuncStr strfunc_spec_VppdB_2dB;
app_specFuncStr strfunc_spec_VppdB_5dB;
app_specFuncStr strfunc_spec_VppdB_8dB;
app_specFuncStr strfunc_spec_VppdB_10dB;
app_specFuncStr strfunc_spec_VppdB_15dB;
app_specFuncStr strfunc_spec_VppdB_20dB;
app_specFuncStr strfunc_spec_VppdB_more;
app_specFuncStr strfunc_spec_VppdB_back;
app_specFuncStr strfunc_spec_VppdB_more_back;
//	attamp sub-menu
app_specFuncStr strfunc_spec_attamp_attauto;
app_specFuncStr strfunc_spec_attamp_attmanual;
app_specFuncStr strfunc_spec_attamp_ampauto;
app_specFuncStr strfunc_spec_attamp_ampmanual;
app_specFuncStr strfunc_spec_attamp_back;
//	amp sub-menu
app_specFuncStr strfunc_spec_ampmanual_on;
app_specFuncStr strfunc_spec_ampmanual_off;
app_specFuncStr strfunc_spec_ampmanual_40dB;
app_specFuncStr strfunc_spec_ampmanual_back;
//	att sub-menu
app_specFuncStr strfunc_spec_attmanual_0dB;
app_specFuncStr strfunc_spec_attmanual_10dB;
app_specFuncStr strfunc_spec_attmanual_20dB;
app_specFuncStr strfunc_spec_attmanual_30dB;
app_specFuncStr strfunc_spec_attmanual_back;
//	refoffset sub-menu
app_specFuncStr strfunc_spec_refoffset_dB;
app_specFuncStr strfunc_spec_refoffset_NdB;
app_specFuncStr strfunc_spec_refoffset_back;
//	gant sub-menu
app_specFuncStr strfunc_spec_gant_dB;
app_specFuncStr strfunc_spec_gant_NdB;
app_specFuncStr strfunc_spec_gant_back;
//	peakthreshold sub-menu
app_specFuncStr strfunc_spec_peakthreshold_dBm;
app_specFuncStr strfunc_spec_peakthreshold_NdBm;
app_specFuncStr strfunc_spec_peakthreshold_back;
//	video sub-menu
app_specFuncStr strfunc_spec_trig_video_dBm;
app_specFuncStr strfunc_spec_trig_video_NdBm;
app_specFuncStr strfunc_spec_trig_video_back;
// uint sub-menu
app_specFuncStr strfunc_spec_unit_dBm;
app_specFuncStr strfunc_spec_unit_dBuV;
app_specFuncStr strfunc_spec_unit_dBuA;
app_specFuncStr strfunc_spec_unit_volt;
app_specFuncStr strfunc_spec_unit_watt;
app_specFuncStr strfunc_spec_unit_dBuV_m;
app_specFuncStr strfunc_spec_unit_dBW_mm;
app_specFuncStr strfunc_spec_unit_more;
app_specFuncStr strfunc_spec_unit_back;
app_specFuncStr strfunc_spec_unit_more_back;
//	detect sub-menu
app_specFuncStr strfunc_spec_detect_apeak;
app_specFuncStr strfunc_spec_detect_peak;
app_specFuncStr strfunc_spec_detect_npeak;
app_specFuncStr strfunc_spec_detect_more;
app_specFuncStr strfunc_spec_detect_back;
app_specFuncStr strfunc_spec_detect_average;
app_specFuncStr strfunc_spec_detect_rms;
app_specFuncStr strfunc_spec_detect_sample;
app_specFuncStr strfunc_spec_detect_more_back;
//	trigger sub-menu
app_specFuncStr strfunc_spec_trig_video;
app_specFuncStr strfunc_spec_trig_ifpower;
app_specFuncStr strfunc_spec_trig_freerun;
app_specFuncStr strfunc_spec_trig_back;
//  meas sub-menu
//app_specFuncStr strfunc_spec_meas_portswitch;
//reflev sub-menu
app_specFuncStr strfunc_spec_reflev_dBm;
app_specFuncStr strfunc_spec_reflev_NdBm;
app_specFuncStr strfunc_spec_reflev_V;
app_specFuncStr strfunc_spec_reflev_mV;
app_specFuncStr strfunc_spec_reflev_uV;
app_specFuncStr strfunc_spec_reflev_nV;
app_specFuncStr strfunc_spec_reflev_mW;
app_specFuncStr strfunc_spec_reflev_uW;
app_specFuncStr strfunc_spec_reflev_nW;
app_specFuncStr strfunc_spec_reflev_watt_more;
app_specFuncStr strfunc_spec_reflev_pW;
app_specFuncStr strfunc_spec_reflev_fW;
app_specFuncStr strfunc_spec_reflev_W;
app_specFuncStr strfunc_spec_reflev_watt_more_back;
app_specFuncStr strfunc_spec_reflev_back;
//sweep sub-menu
app_specFuncStr strfunc_spec_sweep_back;
app_specFuncStr strfunc_spec_sweep_manual;
app_specFuncStr strfunc_spec_sweep_auto;
app_specFuncStr strfunc_spec_sweep_continue;
app_specFuncStr strfunc_spec_sweep_single;
//bw sub-menu
app_specFuncStr strfunc_spec_bw_back;
app_specFuncStr strfunc_spec_bw_rbwmanual;
app_specFuncStr strfunc_spec_bw_rbwauto;
app_specFuncStr strfunc_spec_bw_vbwmanual;
app_specFuncStr strfunc_spec_bw_vbwauto;
//field sub-menu
app_specFuncStr strfunc_spec_field_field1;
app_specFuncStr strfunc_spec_field_field2;
app_specFuncStr strfunc_spec_field_more;
app_specFuncStr strfunc_spec_field_gant;
app_specFuncStr strfunc_spec_field_back;
//field more sub-menu
app_specFuncStr strfunc_spec_field_field3;
app_specFuncStr strfunc_spec_field_field4;
app_specFuncStr strfunc_spec_field_alloff;
app_specFuncStr strfunc_spec_field_moreback;
//peakrecord sub-menu
app_specFuncStr strfunc_spec_peakrecord_onoff;
app_specFuncStr strfunc_spec_peakrecord_hidden;
app_specFuncStr strfunc_spec_peakrecord_toreceiver;
app_specFuncStr strfunc_spec_peakrecord_more;
app_specFuncStr strfunc_spec_peakrecord_clear;

app_specFuncStr strfunc_spec_peakrecord_clearSure;
app_specFuncStr strfunc_spec_peakrecord_clearN2;
app_specFuncStr strfunc_spec_peakrecord_clearN3;
app_specFuncStr strfunc_spec_peakrecord_clearN4;
app_specFuncStr strfunc_spec_peakrecord_clearBack;


app_specFuncStr strfunc_spec_peakrecord_listsave;
app_specFuncStr strfunc_spec_peakrecord_listread;
app_specFuncStr strfunc_spec_peakrecord_peakset;
app_specFuncStr strfunc_spec_peakrecord_back;
app_specFuncStr strfunc_spec_peakrecord_more_back;
//peakset sub-menu
app_specFuncStr strfunc_spec_peakset_freqgap;
app_specFuncStr strfunc_spec_peakset_VppdB;
app_specFuncStr strfunc_spec_peakset_threshold;
app_specFuncStr strfunc_spec_peakset_more;
app_specFuncStr strfunc_spec_peakset_back;
//peakset more sub-menu
app_specFuncStr strfunc_spec_peakset_occufilter;
app_specFuncStr strfunc_spec_peakset_freqround;
app_specFuncStr strfunc_spec_peakset_submore;
app_specFuncStr strfunc_spec_peakset_submore1;
app_specFuncStr strfunc_spec_peakset_more_back;
//peakset occufilter sub-menu
app_specFuncStr strfunc_spec_occufilter_filtermid;
app_specFuncStr strfunc_spec_occufilter_filterside;
app_specFuncStr strfunc_spec_occufilter_highoccuset;
app_specFuncStr strfunc_spec_occufilter_lowoccuset;
app_specFuncStr strfunc_spec_occufilter_back;
//peakset freqround sub-menu
app_specFuncStr strfunc_spec_freqround_on_off;
app_specFuncStr strfunc_spec_freqround_startfreq;
app_specFuncStr strfunc_spec_freqround_freqspace;
app_specFuncStr strfunc_spec_freqround_f4;
app_specFuncStr strfunc_spec_freqround_back;
//peak toreceiver sub-menu
app_specFuncStr strfunc_spec_peak_toreceiver_confirm;
app_specFuncStr strfunc_spec_peak_toreceiver_no1;
app_specFuncStr strfunc_spec_peak_toreceiver_no2;
app_specFuncStr strfunc_spec_peak_toreceiver_no3;
app_specFuncStr strfunc_spec_peak_toreceiver_back;
//peak readlist sub-menu
app_specFuncStr strfunc_spec_peak_readlist_confirm;
app_specFuncStr strfunc_spec_peak_readlist_no1;
app_specFuncStr strfunc_spec_peak_readlist_no2;
app_specFuncStr strfunc_spec_peak_readlist_no3;
app_specFuncStr strfunc_spec_peak_readlist_back;


// 	the first-level menu
static menuStr str_freq_span_Menu;
static menuStr str_amp_Menu;
static menuStr str_bw_sweep_Menu;
static menuStr str_marker_Menu;
static menuStr str_trace_Menu;
//static menuStr str_meas_Menu;
static menuStr str_spec_menu_more1_Menu;
static menuStr str_spec_menu_more2_Menu;
static menuStr str_other_Menu;
/*
 *
 */
static menuStr str_AutoSet_Menu;
static menuStr str_Advanced_Menu;
static menuStr str_AdvancedBack_Menu;
static menuStr str_AdvancedMenuBack_Menu;



static menuStr str_back_Menu;
static menuStr str_shortline0_Menu;	//reserved button
static menuStr str_shortline1_Menu;	//reserved button
static menuStr str_shortline2_Menu;	//reserved button
static menuStr str_shortline3_Menu;	//reserved button
static menuStr str_shortline4_Menu;	//reserved button
//	freq/span sub-menu
 menuStr str_center_Menu;
 menuStr str_span_Menu;
static menuStr str_start_Menu;
static menuStr str_stop_Menu;
//	step menu
static menuStr str_center_step_mult10_Menu;
static menuStr str_center_step_div10_Menu;
static menuStr str_center_step_Menu;
static menuStr str_center_round_Menu;
static menuStr str_step_back_Menu;
static menuStr str_center_G_round_Menu;
static menuStr str_center_M_round_Menu;
static menuStr str_center_K_round_Menu;
static menuStr str_center_step_round_Menu;
static menuStr str_center_round_back_Menu;
 menuStr str_step_sub_center_10_Menu;
 menuStr str_step_sub_center_20_Menu;
 menuStr str_step_sub_center_50_Menu;
 menuStr str_step_sub_cetner_custom_Menu;
static menuStr str_step_sub_back_Menu;

static menuStr str_rbw_step_mult10_Menu;
static menuStr str_rbw_step_div10_Menu;
static menuStr str_rbw_step_custom_Menu;
static menuStr str_rbw_step_round_Menu;
static menuStr str_rbw_step_back_Menu;

static menuStr str_peak_freqgap_mult10_Menu;
static menuStr str_peak_freqgap_div10_Menu;
static menuStr str_peak_freqgap_custom_Menu;
static menuStr str_peak_freqgap_round_Menu;
static menuStr str_peak_freqgap_back_Menu;

//	amp sub-menu
static menuStr str_reflev_Menu;
static menuStr str_scale_Menu;
static menuStr str_att_amp_Menu;
static menuStr str_refoffset_Menu;
//	bw/sweep sub-menu
static menuStr str_bw_Menu;
static menuStr str_sweep_Menu;
static menuStr str_hold_Menu;
static menuStr str_detect_Menu;
static menuStr str_trigger_Menu;
//	marker sub-menu
 menuStr str_m1_Menu;
 menuStr str_m2_Menu;
 static menuStr str_more_Menu;
 menuStr str_m3_Menu;
 menuStr str_m4_Menu;
static menuStr str_alloff_Menu;
static menuStr str_mrk_more_back_Menu;

menuStr str_delta_Menu;
menuStr str_delta_ref_m1_Menu;
menuStr str_delta_ref_m2_Menu;
menuStr str_delta_ref_m3_Menu;
//menuStr str_delta_more_Menu;
menuStr str_delta_back_Menu;
menuStr str_delta_ref_m4_Menu;
//menuStr str_delta_m4_m2_Menu;
//menuStr str_delta_m4_m3_Menu;
//menuStr str_delta_alloff_Menu;
//menuStr str_delta_more_back_Menu;
//	trace sub-menu
static menuStr str_traceAB_Menu;
 menuStr str_maxhold_Menu;
 menuStr str_view_Menu;
 menuStr str_minhold_Menu;
static menuStr str_clear_Menu;
static menuStr str_AaddB_Menu;
//	meas sub-menu
static menuStr str_field_Menu;
static menuStr str_obw_Menu;
static menuStr str_chpower_Menu;
static menuStr str_acpr_Menu;
// config sub-menu
static menuStr str_port_Menu;
static menuStr str_unit_Menu;
static menuStr str_peakrecord_Menu;
//	center sub-menu
static menuStr str_center_kHz_Menu;
static menuStr str_center_MHz_Menu;
static menuStr str_center_GHz_Menu;
static menuStr str_center_Hz_Menu;
static menuStr str_center_delete_Menu;
static menuStr str_marker_GHz_Menu;

static menuStr str_char_delete_f4_Menu;
//	span sub-menu
static menuStr str_span_full_Menu;
 menuStr str_span_zero_Menu;
static menuStr str_span_last_Menu;
//static menuStr str_span_stepset_Menu;
static menuStr str_span_round_Menu;
//static menuStr str_center_step_Menu;
static menuStr str_span_back_Menu;
//	mrkx sub-menu
static menuStr str_mrkx_back_Menu;
static menuStr str_mrkx_func_more_back_Menu;
//static menuStr str_mrkx_func_more1_back_Menu;
static menuStr str_mrkx_on_off_Menu;
static menuStr str_mrkx_mrktocenter_Menu;
static menuStr str_mrkx_mrktopeak_Menu;
static menuStr str_mrkx_mrktonextpeak_Menu;
static menuStr str_mrkx_mrktoother_Menu;
menuStr str_mrkx_mrk_autopeak_Menu;
static menuStr str_mrkx_mrktoreceiver_Menu;
static menuStr str_mrkx_more_Menu;
//static menuStr str_mrkx_more1_Menu;
 menuStr str_mrkx_field_Menu;
//	scale sub-menu
static menuStr str_scale_1dB_Menu;
static menuStr str_scale_2dB_Menu;
static menuStr str_scale_5dB_Menu;
static menuStr str_scale_10dB_Menu;
static menuStr str_scale_15dB_Menu;
static menuStr str_scale_more_Menu;
static menuStr str_scale_back_Menu;
static menuStr str_scale_more_back_Menu;
//	peak VppdB sub-menu
static menuStr str_VppdB_6dB_Menu;
static menuStr str_VppdB_10dB_Menu;
static menuStr str_VppdB_15dB_Menu;
static menuStr str_VppdB_20dB_Menu;
static menuStr str_VppdB_25dB_Menu;
static menuStr str_VppdB_30dB_Menu;
static menuStr str_VppdB_35dB_Menu;
static menuStr str_VppdB_more_Menu;
static menuStr str_VppdB_back_Menu;
static menuStr str_VppdB_more_back_Menu;
//	attamp sub-menu
menuStr str_attamp_attauto_Menu;
menuStr str_attamp_attmanual_Menu;
 menuStr str_attamp_ampauto_Menu;
 menuStr str_attamp_ampmanual_Menu;
static menuStr str_attamp_back_Menu;
//	amp sub-menu
menuStr str_ampmanual_on_Menu;
menuStr str_ampmanual_off_Menu;
menuStr str_ampmanual_40dB_Menu;
static menuStr str_ampmanual_back_Menu;
//	att sub-menu
menuStr str_attmanual_0dB_Menu;
 menuStr str_attmanual_10dB_Menu;
 menuStr str_attmanual_20dB_Menu;
 menuStr str_attmanual_30dB_Menu;
static menuStr str_attmanual_back_Menu;
//	refoffset sub-menu
 static menuStr str_refoffset_dB_Menu;
 static menuStr str_refoffset_NdB_Menu;
 static menuStr str_refoffset_back_Menu;
 //	gant sub-menu
  static menuStr str_gant_dB_Menu;
  static menuStr str_gant_NdB_Menu;
  static menuStr str_gant_back_Menu;
 //	peak threshold sub-menu
  static menuStr str_peakthreshold_dBm_Menu;
  static menuStr str_peakthreshold_NdBm_Menu;
  static menuStr str_peakthreshold_back_Menu;
 //	trigger video sub-menu
  static menuStr str_trig_video_dBm_Menu;
  static menuStr str_trig_video_NdBm_Menu;
  static menuStr str_trig_video_back_Menu;
//	unit sub-menu
static menuStr str_unit_dBm_Menu;
static menuStr str_unit_dBuV_Menu;
static menuStr str_unit_dBuA_Menu;
static menuStr str_unit_volt_Menu;
static menuStr str_unit_watt_Menu;
static menuStr str_unit_dBuV_m_Menu;
static menuStr str_unit_dBW_mm_Menu;
static menuStr str_unit_more_Menu;
static menuStr str_unit_back_Menu;
static menuStr str_unit_more_back_Menu;
//	detect sub-menu
static menuStr str_detect_apeak_Menu;
static menuStr str_detect_peak_Menu;
static menuStr str_detect_npeak_Menu;
static menuStr str_detect_more_Menu;
static menuStr str_detect_back_Menu;
static menuStr str_detect_average_Menu;
static menuStr str_detect_rms_Menu;
static menuStr str_detect_sample_Menu;
static menuStr str_detect_more_back_Menu;
//	trgger sub-menu
menuStr str_trig_video_Menu;
 menuStr str_trig_ifpower_Menu;
 menuStr str_trig_freerun_Menu;
static menuStr str_trig_back_Menu;
//	other sub-menu
// menuStr str_meas_portswitch_Menu;
// reflev sub-menu
 static menuStr str_reflev_dBm_Menu;
 static menuStr str_reflev_NdBm_Menu;
 static menuStr str_reflev_V_Menu;
 static menuStr str_reflev_mV_Menu;
 static menuStr str_reflev_uV_Menu;
 static menuStr str_reflev_nV_Menu;
 static menuStr str_reflev_mW_Menu;
 static menuStr str_reflev_uW_Menu;
 static menuStr str_reflev_nW_Menu;
 static menuStr str_reflev_watt_more_Menu;
 static menuStr str_reflev_pW_Menu;
 static menuStr str_reflev_fW_Menu;
 static menuStr str_reflev_W_Menu;
 static menuStr str_reflev_watt_more_back_Menu;
 static menuStr str_reflev_back_Menu;
 //	sweep sub-menu
  menuStr str_sweep_manual_Menu;
  menuStr str_sweep_auto_Menu;
 static menuStr str_sweep_continue_Menu;
 static menuStr str_sweep_single_Menu;
 static menuStr str_sweep_back_Menu;
 //	bw sub-menu
  menuStr str_bw_rbwmanual_Menu;
  menuStr str_bw_rbwauto_Menu;
 static menuStr str_bw_vbwmanual_Menu;
 static menuStr str_bw_vbwauto_Menu;
 static menuStr str_bw_back_Menu;
 // field sub-menu
 static menuStr str_field_field1_Menu;
 static menuStr str_field_field2_Menu;
 static menuStr str_field_more_Menu;
 static menuStr str_field_gant_Menu;
 static menuStr str_field_back_Menu;
 // field more sub-menu
 static menuStr str_field_field3_Menu;
 static menuStr str_field_field4_Menu;
 static menuStr str_field_alloff_Menu;
 static menuStr str_field_moreback_Menu;
// peak record sub-menu
  menuStr str_peakrecord_onoff_Menu;
  menuStr str_peakrecord_hidden_Menu;
  static menuStr str_peakrecord_toreceiver_Menu;
  static menuStr str_peakrecord_more_Menu;
 static menuStr str_peakrecord_clear_Menu;
 static menuStr str_peakrecord_clearSure_Menu;
 static menuStr str_peakrecord_clearN2_Menu;
 static menuStr str_peakrecord_clearN3_Menu;
 static menuStr str_peakrecord_clearN4_Menu;
 static menuStr str_peakrecord_clearBack_Menu;


 static menuStr str_peakrecord_listsave_Menu;
 static menuStr str_peakrecord_listread_Menu;
 static menuStr str_peakrecord_peakset_Menu;
// static menuStr str_peakrecord_back_Menu;
 static menuStr str_peakrecord_more_back_Menu;
 //peakrecord sub-menu
 static menuStr str_peakset_freqgap_Menu;
 static menuStr str_peakset_VppdB_Menu;
 static menuStr str_peakset_threshold_Menu;
 static menuStr str_peakset_more_Menu;
 static menuStr str_peakset_back_Menu;
 //peakset sub-menu
 static menuStr str_peakset_occufilter_Menu;
 static menuStr str_peakset_freqround_Menu;
 static menuStr str_peakset_submore_Menu;
 static menuStr str_peakset_submore1_Menu;
 static menuStr str_peakset_more_back_Menu;
 //peakset occufilter sub-menu
  menuStr str_occufilter_filtermid_Menu;
  menuStr str_occufilter_filterside_Menu;
 static menuStr str_occufilter_highoccuset_Menu;
 static menuStr str_occufilter_lowoccuset_Menu;
 static menuStr str_occufilter_back_Menu;
 //peakset freqround sub-menu
 menuStr str_freqround_on_off_Menu;
 static menuStr str_freqround_startfreq_Menu;
 static menuStr str_freqround_freqspace_Menu;
 static menuStr str_freqround_f4_Menu;
 static menuStr str_freqround_back_Menu;
 //peak toreceiver sub-menu
 static menuStr str_peak_toreceiver_confirm_Menu;
 static menuStr str_peak_toreceiver_no1_Menu;
 static menuStr str_peak_toreceiver_no2_Menu;
 static menuStr str_peak_toreceiver_no3_Menu;
 static menuStr str_peak_toreceiver_back_Menu;
 //peak readlist sub-menu
 static menuStr str_peak_readlist_confirm_Menu;
 static menuStr str_peak_readlist_no1_Menu;
 static menuStr str_peak_readlist_no2_Menu;
 static menuStr str_peak_readlist_no3_Menu;
 static menuStr str_peak_readlist_back_Menu;

//*******************************************************************


 static const char *cp_spec[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
 {
 	{"Spectrum"},
 	{"频谱分析"},
 	{"頻譜分析"},
 };
//********************spec's toplayer menu***************************
static const char *cp_freq_span[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"FREQ/SPAN"},
	{"频 率"},
	{"頻 率"},
};
static const char *cp_amp[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"AMP"},
	{"幅 度"},
	{"幅 度"},
};
static const char *cp_bw_sweep[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"BW/Sweep"},
	{"带宽/扫描"},
	{"帶寬/掃描"},
};
static const char *cp_AutoSet[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Auto Set"},
	{"自动设置"},
	{""},
};
static const char *cp_Advanced[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Advanced"},
	{"高级"},
	{""},
};
static const char *cp_marker[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Marker"},
	{"光 标"},
	{"光 標"},
};
static const char *cp_trace[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Trace"},
	{"轨 迹"},
	{"軌 跡"},
};
/*static const char *cp_meas[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Meas"},
	{"测 量"},
	{"測 量"},
};*/
static const char *cp_menu_more1[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"More 1/2"},
	{"更多 1/2"},
	{"更多 1/2"},
};
static const char *cp_menu_more2[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"More 2/2"},
	{"更多 2/2"},
	{"更多 2/2"},
};
static const char *cp_other[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Other"},
	{"其 他"},
	{"其 他"},
};
//***************the end of the toplayer menu *******************
static const char *cp_confirm[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Comfirm"},
	{"确 认"},
	{"確 認"},
};
static const char *cp_back[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Back"},
	{"返 回"},
	{"返 回"},
};
static const char *cp_cancel[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Cancel"},
	{"取 消"},
	{"取 消"},
};

static const char *cp_auto[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Auto"},
	{"自 动"},
	{"自 動"},
};
const char *cp_shortline[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"--"},
	{"--"},
	{"--"},
};

//*************** freq/span's submenu  ***************
 const char *cp_center[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Center"},
	{"中心"},
	{"中心"},
};
 const char *cp_span[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Span"},
	{"扫宽"},
	{"掃寬"},
};
 const char *cp_start[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Start"},
	{"开始"},
	{"開始"},
};
 const char *cp_stop[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Stop"},
	{"结束"},
	{"結束"},
};

static const char *cp_mult10[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"×10"},
	{"×10"},
	{"×10"},
};
static const char *cp_div10[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"÷10"},
	{"÷10"},
	{"÷10"},
};
static const char *cp_step[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Step"},
	{"步 进"},
	{"步 進"},
};
static const char *cp_byStep[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"By Step"},
	{"按步进"},
	{"步進"},
};
//static const char *cp_step_set[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
//{
//	{"Step Set"},
//	{"步进设置"},
//	{"步進設置"},
//};
static const char *cp_round[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Round"},
	{"取 整"},
	{"取 整"},
};
const char *cp_custom[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Custom"},
	{"手动输入"},
	{"手動輸入"},
};
const char *cp_center10[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Center/10"},
	{"中心/10"},
	{"中心/10"},
};
const char *cp_span10[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Span/10"},
	{"扫宽/10"},
	{"掃寬/10"},
};
const char *cp_span20[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Span/20"},
	{"扫宽/20"},
	{"掃寬/20"},
};
const char *cp_span50[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Span/50"},
	{"扫宽/50"},
	{"掃寬/50"},
};
const char *cp_start10[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Start/10"},
	{"开始/10"},
	{"開始/10"},
};
const char *cp_stop10[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Stop/10"},
	{"停止/10"},
	{"停止/10"},
};
//*************** span's submenu  ***************
static const char *cp_fullspan[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Full Span"},
	{"全扫宽"},
	{"全掃寬"},
};
static const char *cp_zerospan[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
#if ENABLE_ZERO_SPAN
	{"ZeroSpan"},
	{"零扫宽"},
	{"零掃寬"},
#else
	{"--"},
	{"--"},
	{"--"},
#endif
};
static const char *cp_lastspan[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Last Span"},
	{"上次扫宽"},
	{"上次掃寬"},
};
//*************** amp's submenu  ***************
static const char *cp_reflev[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"REF Level"},//Ref Level
	{"参考电平"},
	{"參考電平"},
};
static const char *cp_scale[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"dB/Div"},
	{"dB/格"},
	{"dB/格"},
};
static const char *cp_att_amp[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"ATT/AMP"},//Pre-Attenuation/Pre-amplifier
	{"衰减/放大"},
	{"衰減/放大"},
};
static const char *cp_refoffset[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Offset"},//Ref Level Offset
	{"偏 移"},
	{"偏 移"},
};
//*************** bw/sweep's submenu  ***************
static const char *cp_bw[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"RBW"},//band width modify resolution band width
	{"分辨率带宽"},
	{"分辨率帶寬"},
};
static const char *cp_sweep[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Sweep"},//sweep time
	{"扫描时间"},
	{"掃描時間"},
};
static const char *cp_hold[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Hold"},//max hold or Min hold
	{"保 持"},
	{"保 持"},
};
static const char *cp_detect[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Detect"},//detection
	{"检波方式"},
	{"檢波方式"},
};
static const char *cp_trigger[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Trigger"},
	{"触 发"},
	{"觸 發"},
};
//*************** marker's submenu  ***************
static const char *cp_m1[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"M1"},
	{"光标1"},
	{"光標1"},
};
static const char *cp_m2[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"M2"},
	{"光标2"},
	{"光標2"},
};
static const char *cp_m3[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"M3"},
	{"光标3"},
	{"光標3"},
};
static const char *cp_m4[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"M4"},
	{"光标4"},
	{"光標4"},
};
static const char *cp_alloff[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"All OFF"},
	{"全 关"},
	{"全 關"},
};
static const char *cp_more[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"More"},
	{"更 多"},
	{"更 多"},
};
static const char *cp_delta[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Delta"},
	{"光标相对值"},
	{"光標相對值"},
};
static const char *cp_m2_m1[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"REF M1"},
	{"REF M1"},
	{"REF M1"},
};
static const char *cp_m3_m1[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"REF M2"},
	{"REF M2"},
	{"REF M2"},
};
static const char *cp_m4_m1[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"REF M3"},
	{"REF M3"},
	{"REF M3"},
};
static const char *cp_m3_m2[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"REF M4"},
	{"REF M4"},
	{"REF M4"},
};
//static const char *cp_m4_m2[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
//{
//	{"M4-M2"},
//	{"M4-M2"},
//	{"M4-M2"},
//};
//static const char *cp_m4_m3[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
//{
//	{"M4-M3"},
//	{"M4-M3"},
//	{"M4-M3"},
//};
//*************** trace's submenu  ***************
static const char *cp_traceAB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Trace A/B"},	//Normal modify to A/B
	{"迹线A/B"},
	{"跡線A/B"},
};
static const char *cp_maxhold[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Max Hold"},	//TraceA modify to maxhold
	{"最大值保持"},
	{"最大值保持"},
};
static const char *cp_view[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"View"},	//TraceB modify to view
	{"瞬时保持"},
	{"瞬時保持"},
};
static const char *cp_minhold[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Min Hold"},	//AtoB(A->B) modify to minhold
	{"最小值保持"},
	{"最小值保持"},
};
static const char *cp_clear[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Clear"},	//AsubB(A-B->A) modify to clear
	{"清 除"},
	{"清 除"},
};

static const char *cp_clearlist[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Clear List"},	//AsubB(A-B->A) modify to clear
	{"清空列表"},
	{""},
};
static const char *cp_AaddB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"A+B->A"},	//traceA add traceB into traceA
	{"A+B->A"},
	{"A+B->A"},
};
//*************** meas's submenu  ***************
static const char *cp_field[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Field"},
	{"场 强"},
	{"場 強"},
};
static const char *cp_obw[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"OBW"},	//occupied bandwidth
	{"占用带宽"},
	{"佔用帶寬"},
};
static const char *cp_chpower[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"ChPower"},	//channel power
	{"通道功率"},
	{"通道功率"},
};
static const char *cp_acpr[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"ACPR"},	//adjacent channel power ratio
	{"邻道功率比"},
	{"鄰道功率比"},
};
//********************config's submenu******************
static const char *cp_P1_P2[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Port"},
	{"端口切换"},
	{"端口切換"},
};
static const char *cp_unit[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Unit"},
	{"单 位"},
	{"單 位"},
};
static const char *cp_peakrecord[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Peak List"},
	{"峰值表"},
	{"峯值表"},
};
static const char *cp_onoff[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"ON/OFF"},
	{"开/关"},
	{"開/關"},
};
static const char *cp_hidden[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Hidden"},
	{"后台运行"},
	{""},
};
static const char *cp_peakset[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Search Set"},
	{"寻峰设置"},
	{"寻峰設置"},
};
static const char *cp_freqgap[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Freq Gap"},
	{"频率间隙"},
	{"頻率間隙"},
};
static const char *cp_VppdB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"PkExcursion"},
	{"幅度间隙"},
	{"幅度間隙"},
};
const char *cp_threshold[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Threshold"},
	{"峰值门限"},
	{"峰值門限"},
};
const char *cp_occufilter[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"OccupFilter"},
	{"占用度筛选"},
	{"占用度筛选"},
};
const char *cp_freqround[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"FreqRound"},
	{"频率取整"},
	{"頻率取整"},
};
const char *cp_startfreq[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"StartFreq"},
	{"开始频率"},
	{"開始頻率"},
};
const char *cp_freqspace[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"RoundSpace"},
	{"取整间隔"},
	{"取整間隔"},
};
const char *cp_filterside[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Middle/Side"},
	{"开/闭区间"},
	{"開/閉區間"},
};
const char *cp_highoccuset[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Upper Limit"},
	{"上限设置"},
	{"上限設置"},
};
const char *cp_lowoccuset[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Lower Limit"},
	{"下限设置"},
	{"下限設置"},
};
static const char *cp_listsave[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"List Save"},
	{"列表保存"},
	{"列表保存"},
};
static const char *cp_listread[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"List Read"},
	{"列表读取"},
	{"列表讀取"},
};
static const char *cp_no1[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"---"},
	{"---"},
	{"---"},
};
static const char *cp_no2[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"---"},
	{"---"},
	{"---"},
};
static const char *cp_no3[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"---"},
	{"---"},
	{"---"},
};
static const char *cp_no4[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"---"},
	{"---"},
	{"---"},
};
//*************** center's and span's submenu  ***************
static const char *cp_kHz[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"kHz"},
	{"kHz"},
	{"kHz"},
};
static const char *cp_MHz[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"MHz"},
	{"MHz"},
	{"MHz"},
};
static const char *cp_GHz[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"GHz"},
	{"GHz"},
	{"GHz"},
};
static const char *cp_Hz[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Hz"},
	{"Hz"},
	{"Hz"},
};
static const char *cp_delete[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Delete"},
	{"删 除"},
	{"刪 除"},
};
//*************** marker_x's submenu  ***************
static const char *cp_off[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"OFF"},
	{"关 闭"},
	{"關 閉"},
};
static const char *cp_mrktocenter[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"To Center"},
	{"中心=光标"},
	{"中心=光標"},
};
static const char *cp_mrktopeak[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"To Peak"},
	{"光标=最大"},
	{"光標=最大"},
};
static const char *cp_mrktonextpeak[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Next Peak"},
	{"下一个峰值"},
	{"下一个峯值"},
};
static const char *cp_mrktoother[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Jump Trace"},	//delta_m1 modify to mrktoother
	{"到其他迹线"},
	{"到其他跡線"},
};
static const char *cp_mrkautopeak[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Auto Peak"},	//delta_m1 modify to mrktoother
	{"自动寻峰"},
	{"自動尋峯"},
};
static const char *cp_toreceiver[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"To Receiver"},	//delta_m1 modify to mrktoother
	{"转到接收机"},
	{"轉到接收機"},
};
static const char *cp_mrk_func[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Marker Func"},	//delta_m1 modify to mrktoother
	{"标记功能"},
	{"標記功能"},
};
//*************** scale's submenu  ***************
static const char *cp_0dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"0dB"},
	{"0dB"},
	{"0dB"},
};
static const char *cp_1dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"1dB"},
	{"1dB"},
	{"1dB"},
};
static const char *cp_2dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"2dB"},
	{"2dB"},
	{"2dB"},
};
//static const char *cp_3dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
//{
//	{"3dB"},
//	{"3dB"},
//	{"3dB"},
//};
static const char *cp_5dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"5dB"},
	{"5dB"},
	{"5dB"},
};
static const char *cp_6dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"6dB"},
	{"6dB"},
	{"6dB"},
};
//static const char *cp_8dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
//{
//	{"8dB"},
//	{"8dB"},
//	{"8dB"},
//};
static const char *cp_10dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"10dB"},
	{"10dB"},
	{"10dB"},
};
static const char *cp_15dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"15dB"},
	{"15dB"},
	{"15dB"},
};
static const char *cp_20dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"20dB"},
	{"20dB"},
	{"20dB"},
};
static const char *cp_25dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"25dB"},
	{"25dB"},
	{"25dB"},
};
static const char *cp_30dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"30dB"},
	{"30dB"},
	{"30dB"},
};
static const char *cp_35dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"35dB"},
	{"35dB"},
	{"35dB"},
};
//*************** ATT/AMP's submenu  ***************
static const char *cp_attauto[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Auto ATT"},
	{"自动衰减"},
	{"自動衰減"},
};
static const char *cp_attmanual[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Manual ATT"},
	{"手动衰减"},
	{"手動衰減"},
};
static const char *cp_ampauto[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Auto AMP"},
	{"自动前放"},
	{"自動前放"},
};
static const char *cp_ampmanual[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Manual AMP"},
	{"手动前放"},
	{"手動前放"},
};
static const char *cp_ampoff[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"20dB"},
	{"20dB"},
	{"20dB"},
};
static const char *cp_ampon[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"0dB"},
	{"0dB"},
	{"0dB"},
};
static const char *cp_40dB[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"40dB"},
	{"40dB"},
	{"40dB"},
};
//*************** unit's submenu  ***************
static const char *cp_dBuV[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"dBμV"},
	{"dBμV"},
	{"dBμV"},
};
static const char *cp_dBuA[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"dBμA"},
	{"dBμA"},
	{"dBμA"},
};
static const char *cp_volt[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Volt"},
	{"Volt"},
	{"Vlot"},
};
static const char *cp_watt[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Watt"},
	{"Watt"},
	{"Watt"},
};
static const char *cp_dBuV_m[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"dBμV/m"},
	{"dBμV/m"},
	{"dBμV/m"},
};
static const char *cp_dBW_mm[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"dBW/m²"},
	{"dBW/m²"},
	{"dBW/m²"},
};
//*************** detect's submenu  ***************
static const char *cp_apeak[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"APeak"},	//automatic peak detection
	{"自动峰值"},
	{"自動峯值"},
};
static const char *cp_peak[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Peak"},
	{"正峰值"},
	{"正峯值"},
};
static const char *cp_npeak[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"NPeak"},	//neegative peak detection
	{"负峰值"},
	{"負峯值"},
};
static const char *cp_average[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Average"},
	{"平均值"},
	{"平均值"},
};
static const char *cp_rms[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"RMS"},
	{"均方根值"},
	{"均方根值"},
};
static const char *cp_sample[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"sample"},
	{"采样检波"},
	{"採樣檢波"},
};
 const char *cp_port1[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Port1"},
	{"端口1"},
	{"端口1"},
};
 //*************** trigger's submenu  ***************
 static const char *cp_video[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
 {
 	{"Video"},
 	{"视频触发"},
 	{"視頻觸發"},
 };
 static const char *cp_ifpower[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
 {
 	{"IF Power"},
 	{"IF功率触发"},
 	{"IF功率觸發"},
//	{"--"},
//	{"--"},
//	{"--"},
 };
 static const char *cp_freerun[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
 {
 	{"Free Run"},
 	{"自由运行"},
 	{"自由運行"},
 };

 const char *cp_port2[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Port2"},
	{"端口2"},
	{"端口2"},
};
 //*************** reflev's submenu  ***************
 const char *cp_dBm[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"dBm"},
	{"dBm"},
	{"dBm"},
};
 const char *cp_minus[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"-"},
	{"-"},
	{"-"},
};
 const char *cp_plus[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"+"},
	{"+"},
	{"+"},
};
 const char *cp_sign[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"+/-"},
	{"+/-"},
	{"+/-"},
};
 const char *cp_V[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"V"},
	{"V"},
	{"V"},
};
 const char *cp_mV[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"mV"},
	{"mV"},
	{"mV"},
};
 const char *cp_uV[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"μV"},
	{"μV"},
	{"μV"},
};
 const char *cp_nV[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"nV"},
	{"nV"},
	{"nV"},
};
 const char *cp_mW[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"mW"},
	{"mW"},
	{"mW"},
};
 const char *cp_uW[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"μW"},
	{"μW"},
	{"μW"},
};
 const char *cp_nW[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"nW"},
	{"nW"},
	{"nW"},
};
 const char *cp_pW[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"pW"},
	{"pW"},
	{"pW"},
};
 const char *cp_fW[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"fW"},
	{"fW"},
	{"fW"},
};
 const char *cp_W[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"W"},
	{"W"},
	{"W"},
};
 //*************** sweep's submenu  ***************
 const char *cp_manual[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Manual"},
	{"手 动"},
	{"手 動"},
};
 const char *cp_single[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Single"},
	{"单 次"},
	{"單 次"},
};
 const char *cp_continue[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Continue"},
	{"连 续"},
	{"連 續"},
};
 //*************** bw's submenu  ***************
 const char *cp_rbwmanual[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Manual RBW"},
	{"手动RBW"},
	{"手動RBW"},
};
 const char *cp_rbwauto[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Auto RBW"},
	{"自动RBW"},
	{"自動RBW"},
};
 const char *cp_vbwmanual[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
//	{"ManualVBW"},
//	{"手动VBW"},
//	{"手動VBW"},
	{"--"},
	{"--"},
	{"--"},
};
 const char *cp_vbwauto[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
//	{"AutoVBW"},
//	{"自动VBW"},
//	{"自動VBW"},
	{"--"},
	{"--"},
	{"--"},
};
 //*************** field's submenu  ***************
 const char *cp_field1[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
 {
 	{"Field1"},
 	{"场强1"},
 	{"場強1"},
 };
 const char *cp_field2[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
 {
 	{"Field2"},
 	{"场强2"},
 	{"場強2"},
 };
 const char *cp_field3[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
  {
  	{"Field3"},
 	{"场强3"},
 	{"場強3"},
  };
const char *cp_field4[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Field4"},
 	{"场强4"},
 	{"場強4"},
};
const char *cp_gant[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"ANT Gain"},
	{"天线增益"},
	{"天線增益"},
};




//***************the end of the secend-level menu ******************
 void spec_menuBar_listInit(void)
{
	 spec_menu_lev = 1;
	 strfunc_list.head_init(&str_spec_menuHead);
	strfunc_menuBar.add(strfunc_spec_bw_sweep.getModeMenu(), &str_spec_menuHead);
	strfunc_menuBar.add(strfunc_spec_trace.getModeMenu(), &str_spec_menuHead);
	strfunc_menuBar.add(strfunc_spec_peakrecord.getModeMenu(), &str_spec_menuHead);
	strfunc_menuBar.add(strfunc_spec_AutoSet.getModeMenu(), &str_spec_menuHead);
	strfunc_menuBar.add(strfunc_spec_port.getModeMenu(), &str_spec_menuHead);
//	strfunc_menuBar.add(strfunc_spec_menu_more1.getModeMenu(), &str_spec_menuHead);
//	strfunc_menuBar.add(strfunc_spec_Advanced.getModeMenu(), &str_spec_menuHead);
	str_spec_menuBar.pstr_menuHead = &str_spec_menuHead;
	strfunc_menuBar.changeHead(str_spec_menuBar.pstr_menuHead->next, MENU_LEV2);
//	strfunc_menuBar.insert();
}

 void config_menuBar_listInit(void)
  {
  	strfunc_list.head_init(&str_spec_menu_more1_menuHead);
 	strfunc_menuBar.add(strfunc_spec_detect.getModeMenu(), &str_spec_menu_more1_menuHead);
 	strfunc_menuBar.add(strfunc_spec_unit.getModeMenu(), &str_spec_menu_more1_menuHead);
 	strfunc_menuBar.add(strfunc_spec_field_gant.getModeMenu(), &str_spec_menu_more1_menuHead);
 	strfunc_menuBar.add(strfunc_spec_shortline4.getModeMenu(), &str_spec_menu_more1_menuHead);
  	strfunc_menuBar.add(strfunc_spec_menu_more2.getModeMenu(), &str_spec_menu_more1_menuHead);
  	str_spec_menu_more1_menuBar.pstr_menuHead = &str_spec_menu_more1_menuHead;
  	strfunc_menuBar.changeHead(str_spec_menu_more1_menuBar.pstr_menuHead->next, MENU_LEV2);
  }

 void spec_advanced_listInit(void)
{
	 strfunc_list.head_init(&str_spec_menu_Advanced_menuHead);
//	strfunc_menuBar.add(strfunc_spec_bw_sweep.getModeMenu(), &str_spec_menu_Advanced_menuHead);
	 strfunc_menuBar.add(strfunc_spec_refoffset.getModeMenu(), &str_spec_menu_Advanced_menuHead);
//	strfunc_menuBar.add(strfunc_spec_detect.getModeMenu(), &str_spec_menu_Advanced_menuHead);
	 strfunc_menuBar.add(strfunc_spec_scale.getModeMenu(), &str_spec_menu_Advanced_menuHead);
	strfunc_menuBar.add(strfunc_spec_unit.getModeMenu(), &str_spec_menu_Advanced_menuHead);
	strfunc_menuBar.add(strfunc_spec_field_gant.getModeMenu(), &str_spec_menu_Advanced_menuHead);
	strfunc_menuBar.add(strfunc_spec_AdvancedBack.getModeMenu(), &str_spec_menu_Advanced_menuHead);
	str_spec_menu_Advanced_menuBar.pstr_menuHead = &str_spec_menu_Advanced_menuHead;
	strfunc_menuBar.changeHead(str_spec_menu_Advanced_menuBar.pstr_menuHead->next, MENU_LEV2);
//	strfunc_menuBar.insert();
}
 void freq_span_menuBar_listInit(void)
 {
	 spec_menu_lev = 2;
 	strfunc_list.head_init(&str_freq_span_menuHead);
	strfunc_menuBar.add(strfunc_spec_center.getModeMenu(), &str_freq_span_menuHead);
	strfunc_menuBar.add(strfunc_spec_span.getModeMenu(), &str_freq_span_menuHead);
//	strfunc_menuBar.add(strfunc_spec_center_step.getModeMenu(), &str_freq_span_menuHead);
	strfunc_menuBar.add(strfunc_spec_start.getModeMenu(), &str_freq_span_menuHead);
	strfunc_menuBar.add(strfunc_spec_stop.getModeMenu(), &str_freq_span_menuHead);
	strfunc_menuBar.add(strfunc_spec_back.getModeMenu(), &str_freq_span_menuHead);

 	str_freq_span_menuBar.pstr_menuHead = &str_freq_span_menuHead;
 	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
 void spec_center_step_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_spec_center_step_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_step_mult10.getModeMenu(), &str_spec_center_step_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_step_div10.getModeMenu(), &str_spec_center_step_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_step_step.getModeMenu(), &str_spec_center_step_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_round.getModeMenu(), &str_spec_center_step_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_step_back.getModeMenu(), &str_spec_center_step_menuHead);
 	str_spec_center_step_menuBar.pstr_menuHead = &str_spec_center_step_menuHead;
 	strfunc_menuBar.changeHead(str_spec_center_step_menuBar.pstr_menuHead->next, MENU_LEV2);
 }

 void spec_center_round_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_spec_center_round_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_G_round.getModeMenu(), &str_spec_center_round_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_M_round.getModeMenu(), &str_spec_center_round_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_K_round.getModeMenu(), &str_spec_center_round_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_step_round.getModeMenu(), &str_spec_center_round_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_round_back.getModeMenu(), &str_spec_center_round_menuHead);
 	str_spec_center_round_menuBar.pstr_menuHead = &str_spec_center_round_menuHead;
 	strfunc_menuBar.changeHead(str_spec_center_round_menuBar.pstr_menuHead->next, MENU_LEV2);
 }

 void spec_center_step_sub_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_spec_step_sub_menuHead);
	strfunc_menuBar.add(strfunc_spec_step_sub_custom.getModeMenu(), &str_spec_step_sub_menuHead);
	strfunc_menuBar.add(strfunc_spec_step_sub_span10.getModeMenu(), &str_spec_step_sub_menuHead);
	strfunc_menuBar.add(strfunc_spec_step_sub_span20.getModeMenu(), &str_spec_step_sub_menuHead);
	strfunc_menuBar.add(strfunc_spec_step_sub_span50.getModeMenu(), &str_spec_step_sub_menuHead);
	strfunc_menuBar.add(strfunc_spec_step_sub_back.getModeMenu(), &str_spec_step_sub_menuHead);

 	str_spec_step_sub_menuBar.pstr_menuHead = &str_spec_step_sub_menuHead;
 	strfunc_menuBar.changeHead(str_spec_step_sub_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
 void spec_rbw_step_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_spec_rbw_step_menuHead);
	strfunc_menuBar.add(strfunc_spec_rbw_step_mult10.getModeMenu(), &str_spec_rbw_step_menuHead);
	strfunc_menuBar.add(strfunc_spec_rbw_step_div10.getModeMenu(), &str_spec_rbw_step_menuHead);
	strfunc_menuBar.add(strfunc_spec_rbw_step_custom.getModeMenu(), &str_spec_rbw_step_menuHead);
	strfunc_menuBar.add(strfunc_spec_rbw_step_round.getModeMenu(), &str_spec_rbw_step_menuHead);
	strfunc_menuBar.add(strfunc_spec_rbw_step_back.getModeMenu(), &str_spec_rbw_step_menuHead);

 	str_spec_rbw_step_menuBar.pstr_menuHead = &str_spec_rbw_step_menuHead;
 	strfunc_menuBar.changeHead(str_spec_rbw_step_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
 void spec_peak_freqgap_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_spec_peak_freqgap_menuHead);
	strfunc_menuBar.add(strfunc_spec_peak_freqgap_mult10.getModeMenu(), &str_spec_peak_freqgap_menuHead);
	strfunc_menuBar.add(strfunc_spec_peak_freqgap_div10.getModeMenu(), &str_spec_peak_freqgap_menuHead);
	strfunc_menuBar.add(strfunc_spec_peak_freqgap_custom.getModeMenu(), &str_spec_peak_freqgap_menuHead);
	strfunc_menuBar.add(strfunc_spec_peak_freqgap_round.getModeMenu(), &str_spec_peak_freqgap_menuHead);
	strfunc_menuBar.add(strfunc_spec_peak_freqgap_back.getModeMenu(), &str_spec_peak_freqgap_menuHead);

 	str_spec_peak_freqgap_menuBar.pstr_menuHead = &str_spec_peak_freqgap_menuHead;
 	strfunc_menuBar.changeHead(str_spec_peak_freqgap_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
 void amp_menuBar_listInit(void)
 {
	 spec_menu_lev = 3;
 	strfunc_list.head_init(&str_amp_menuHead);
	strfunc_menuBar.add(strfunc_spec_reflev.getModeMenu(), &str_amp_menuHead);
	strfunc_menuBar.add(strfunc_spec_att_amp.getModeMenu(), &str_amp_menuHead);
	strfunc_menuBar.add(strfunc_spec_detect.getModeMenu(), &str_amp_menuHead);
//	strfunc_menuBar.add(strfunc_spec_scale.getModeMenu(), &str_amp_menuHead);
//	strfunc_menuBar.add(strfunc_spec_refoffset.getModeMenu(), &str_amp_menuHead);
	strfunc_menuBar.add(strfunc_spec_Advanced.getModeMenu(), &str_amp_menuHead);
	strfunc_menuBar.add(strfunc_spec_back.getModeMenu(), &str_amp_menuHead);

 	str_amp_menuBar.pstr_menuHead = &str_amp_menuHead;
 	strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
/* Submit on a worker thread so the LVGL key handler never blocks on IPC. */
#include "panel_switch_ipc.h"
#include <unistd.h>
static pthread_mutex_t switch_request_lock = PTHREAD_MUTEX_INITIALIZER;
static bool switch_request_pending;

static void *fpga_test_request(void *unused)
{
    struct kc908_switch_result r;
    int rc;
    (void)unused;
    rc = kc908_switch_exchange(KC908_SWITCH_SOCKET, &r);
    if (rc) unlink("/run/key-live/auto-pid");
    if (rc)
        fprintf(stderr, "KC908-KEY backend unavailable or result unknown: %s\n", strerror(-rc));
    else
        fprintf(stderr, "KC908-KEY backend step=%d status=%d recovery=%d configured_attempt=%d\n",
                r.step, r.error, r.recovery_error, r.configuration_attempted);
    pthread_mutex_lock(&switch_request_lock);
    switch_request_pending = false;
    pthread_mutex_unlock(&switch_request_lock);
    return NULL;
}

int kc908_picker_submit(void)
{
    pthread_t worker;
    int rc = -1;
    if (CUR_UI_STATUS != SPECTRUM || GetRunflag() != RUN || b_spec_sweep_single)
        return -1;
    pthread_mutex_lock(&switch_request_lock);
    if (!switch_request_pending) {
        switch_request_pending = true;
        rc = pthread_create(&worker, NULL, fpga_test_request, NULL);
        if (rc) {
            switch_request_pending = false;
            fprintf(stderr, "KC908-KEY failed to start request: %s\n", strerror(rc));
        } else {
            pthread_detach(worker);
        }
    }
    pthread_mutex_unlock(&switch_request_lock);
    return rc;
}
 void bw_sweep_menuBar_listInit(void)
 {
	spec_menu_lev = 4;
 	strfunc_list.head_init(&str_bw_sweep_menuHead);
	strfunc_menuBar.add(strfunc_spec_bw.getModeMenu(), &str_bw_sweep_menuHead);
	strfunc_menuBar.add(strfunc_spec_sweep.getModeMenu(), &str_bw_sweep_menuHead);
	strfunc_menuBar.add(strfunc_spec_trigger.getModeMenu(), &str_bw_sweep_menuHead);
	strfunc_menuBar.add(strfunc_spec_shortline0.getModeMenu(), &str_bw_sweep_menuHead);
// 	strfunc_menuBar.add(strfunc_spec_AdvancedMenuBack.getModeMenu(), &str_bw_sweep_menuHead);
	strfunc_menuBar.add(strfunc_spec_back.getModeMenu(), &str_bw_sweep_menuHead);
 	str_bw_sweep_menuBar.pstr_menuHead = &str_bw_sweep_menuHead;
 	strfunc_menuBar.changeHead(str_bw_sweep_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
 void marker_menuBar_listInit(void)
  {
  	strfunc_list.head_init(&str_marker_menuHead);
	strfunc_menuBar.add(strfunc_spec_m1.getModeMenu(), &str_marker_menuHead);
	strfunc_menuBar.add(strfunc_spec_m2.getModeMenu(), &str_marker_menuHead);
	strfunc_menuBar.add(strfunc_spec_more.getModeMenu(), &str_marker_menuHead);
	strfunc_menuBar.add(strfunc_spec_delta.getModeMenu(), &str_marker_menuHead);
  	strfunc_menuBar.add(strfunc_spec_back.getModeMenu(), &str_marker_menuHead);
  	str_marker_menuBar.pstr_menuHead = &str_marker_menuHead;
  	strfunc_menuBar.changeHead(str_marker_menuBar.pstr_menuHead->next, MENU_LEV2);
  }
 void marker_more_menuBar_listInit(void)
  {

  	strfunc_list.head_init(&str_marker_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_m3.getModeMenu(), &str_marker_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_m4.getModeMenu(), &str_marker_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_alloff.getModeMenu(), &str_marker_more_menuHead);
//	strfunc_menuBar.add(strfunc_spec_delta1.getModeMenu(), &str_marker_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_field.getModeMenu(), &str_marker_more_menuHead);
  	strfunc_menuBar.add(strfunc_spec_mrk_more_back.getModeMenu(), &str_marker_more_menuHead);
  	str_marker_more_menuBar.pstr_menuHead = &str_marker_more_menuHead;
  	strfunc_menuBar.changeHead(str_marker_more_menuBar.pstr_menuHead->next, MENU_LEV2);
  }
 void marker_delta_menuBar_listInit(void)
  {
  	strfunc_list.head_init(&str_marker_delta_menuHead);
	strfunc_menuBar.add(strfunc_spec_delta_m2_m1.getModeMenu(), &str_marker_delta_menuHead);
	strfunc_menuBar.add(strfunc_spec_delta_m3_m1.getModeMenu(), &str_marker_delta_menuHead);
	strfunc_menuBar.add(strfunc_spec_delta_m4_m1.getModeMenu(), &str_marker_delta_menuHead);
//	strfunc_menuBar.add(strfunc_spec_delta_more.getModeMenu(), &str_marker_delta_menuHead);
	strfunc_menuBar.add(strfunc_spec_delta_m3_m2.getModeMenu(), &str_marker_delta_menuHead);
  	strfunc_menuBar.add(strfunc_spec_delta_back.getModeMenu(), &str_marker_delta_menuHead);
  	str_marker_delta_menuBar.pstr_menuHead = &str_marker_delta_menuHead;
  	strfunc_menuBar.changeHead(str_marker_delta_menuBar.pstr_menuHead->next, MENU_LEV2);
  }
// void marker_delta_more_menuBar_listInit(void)
//  {
//  	strfunc_list.head_init(&str_marker_delta_more_menuHead);
//	strfunc_menuBar.add(strfunc_spec_delta_m3_m2.getModeMenu(), &str_marker_delta_more_menuHead);
//	strfunc_menuBar.add(strfunc_spec_delta_m4_m2.getModeMenu(), &str_marker_delta_more_menuHead);
//	strfunc_menuBar.add(strfunc_spec_delta_m4_m3.getModeMenu(), &str_marker_delta_more_menuHead);
//	strfunc_menuBar.add(strfunc_spec_delta_alloff.getModeMenu(), &str_marker_delta_more_menuHead);
//  	strfunc_menuBar.add(strfunc_spec_delta_more_back.getModeMenu(), &str_marker_delta_more_menuHead);
//  	str_marker_delta_more_menuBar.pstr_menuHead = &str_marker_delta_more_menuHead;
//  	strfunc_menuBar.changeHead(str_marker_delta_more_menuBar.pstr_menuHead->next, MENU_LEV2);
//  }
 void trace_menuBar_listInit(void)
  {
 	 spec_menu_lev = 6;
  	strfunc_list.head_init(&str_trace_menuHead);
	strfunc_menuBar.add(strfunc_spec_traceAB.getModeMenu(), &str_trace_menuHead);
	strfunc_menuBar.add(strfunc_spec_maxhold.getModeMenu(), &str_trace_menuHead);
	strfunc_menuBar.add(strfunc_spec_view.getModeMenu(), &str_trace_menuHead);
	strfunc_menuBar.add(strfunc_spec_minhold.getModeMenu(), &str_trace_menuHead);
  	strfunc_menuBar.add(strfunc_spec_back.getModeMenu(), &str_trace_menuHead);
  	str_trace_menuBar.pstr_menuHead = &str_trace_menuHead;
  	strfunc_menuBar.changeHead(str_trace_menuBar.pstr_menuHead->next, MENU_LEV2);
  }
 void center_menuBar_listInit(void)
  {
 	 spec_menu_lev = 7;
  	strfunc_list.head_init(&str_center_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_GHz.getModeMenu(), &str_center_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_MHz.getModeMenu(), &str_center_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_kHz.getModeMenu(), &str_center_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_Hz.getModeMenu(), &str_center_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_delete.getModeMenu(), &str_center_menuHead);
  	str_center_menuBar.pstr_menuHead = &str_center_menuHead;
  	strfunc_menuBar.changeHead(str_center_menuBar.pstr_menuHead->next, MENU_LEV2);
  }
 void marker_uint_menuBar_listInit(void)
  {
 	 spec_menu_lev = 7;
  	strfunc_list.head_init(&str_center_menuHead);
	strfunc_menuBar.add(strfunc_spec_marker_GHz.getModeMenu(), &str_center_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_MHz.getModeMenu(), &str_center_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_kHz.getModeMenu(), &str_center_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_Hz.getModeMenu(), &str_center_menuHead);
	strfunc_menuBar.add(strfunc_spec_center_delete.getModeMenu(), &str_center_menuHead);
  	str_center_menuBar.pstr_menuHead = &str_center_menuHead;
  	strfunc_menuBar.changeHead(str_center_menuBar.pstr_menuHead->next, MENU_LEV2);
  }
 void span_menuBar_listInit(void)
  {
	  	strfunc_list.head_init(&str_span_menuHead);
	  	strfunc_menuBar.add(strfunc_spec_span_last.getModeMenu(), &str_span_menuHead);
	  	strfunc_menuBar.add(strfunc_spec_span_full.getModeMenu(), &str_span_menuHead);
		strfunc_menuBar.add(strfunc_spec_span_zero.getModeMenu(), &str_span_menuHead);
		strfunc_menuBar.add(strfunc_spec_span_round.getModeMenu(), &str_span_menuHead);
	  	strfunc_menuBar.add(strfunc_spec_span_back.getModeMenu(), &str_span_menuHead);
//	  	strfunc_menuBar.add(strfunc_spec_back.getModeMenu(), &str_span_menuHead);
	  	str_span_menuBar.pstr_menuHead = &str_span_menuHead;
	  	strfunc_menuBar.changeHead(str_span_menuBar.pstr_menuHead->next, MENU_LEV2);
  }

void mrkx_menuBar_listInit(void)
{
	spec_menu_lev = 8;
	strfunc_list.head_init(&str_mrkx_sub_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_mrktopeak.getModeMenu(), &str_mrkx_sub_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_mrktonextpeak.getModeMenu(), &str_mrkx_sub_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_more.getModeMenu(), &str_mrkx_sub_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_on_off.getModeMenu(), &str_mrkx_sub_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_back.getModeMenu(), &str_mrkx_sub_menuHead);
	str_mrkx_sub_menuBar.pstr_menuHead = &str_mrkx_sub_menuHead;
	strfunc_menuBar.changeHead(str_mrkx_sub_menuBar.pstr_menuHead->next, MENU_LEV2);
}
void mrkx_more_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_mrkx_sub_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_mrktocenter.getModeMenu(), &str_mrkx_sub_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_mrk_autopeak.getModeMenu(), &str_mrkx_sub_more_menuHead);
//	strfunc_menuBar.add(strfunc_spec_mrkx_more1.getModeMenu(), &str_mrkx_sub_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_mrktoother.getModeMenu(), &str_mrkx_sub_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_mrktoreceiver.getModeMenu(), &str_mrkx_sub_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_mrkx_func_more_back.getModeMenu(), &str_mrkx_sub_more_menuHead);
 	str_mrkx_sub_more_menuBar.pstr_menuHead = &str_mrkx_sub_more_menuHead;
 	strfunc_menuBar.changeHead(str_mrkx_sub_more_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void mrkx_more1_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_mrkx_sub_more1_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_field.getModeMenu(), &str_mrkx_sub_more1_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_fieldantgain.getModeMenu(), &str_mrkx_sub_more1_menuHead);
	strfunc_menuBar.add(strfunc_spec_mrkx_mrktoother.getModeMenu(), &str_mrkx_sub_more1_menuHead);
	strfunc_menuBar.add(strfunc_spec_shortline0.getModeMenu(), &str_mrkx_sub_more1_menuHead);
 	strfunc_menuBar.add(strfunc_spec_mrkx_func_more1_back.getModeMenu(), &str_mrkx_sub_more1_menuHead);
 	str_mrkx_sub_more1_menuBar.pstr_menuHead = &str_mrkx_sub_more1_menuHead;
 	strfunc_menuBar.changeHead(str_mrkx_sub_more1_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void scale_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_scale_menuHead);
	strfunc_menuBar.add(strfunc_spec_scale_15dB.getModeMenu(), &str_scale_menuHead);
	strfunc_menuBar.add(strfunc_spec_scale_10dB.getModeMenu(), &str_scale_menuHead);
	strfunc_menuBar.add(strfunc_spec_scale_5dB.getModeMenu(), &str_scale_menuHead);
	strfunc_menuBar.add(strfunc_spec_scale_more.getModeMenu(), &str_scale_menuHead);
	strfunc_menuBar.add(strfunc_spec_scale_back.getModeMenu(), &str_scale_menuHead);
 	str_scale_menuBar.pstr_menuHead = &str_scale_menuHead;
 	strfunc_menuBar.changeHead(str_scale_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void scale_more_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_scale_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_scale_2dB.getModeMenu(), &str_scale_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_scale_1dB.getModeMenu(), &str_scale_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_shortline0.getModeMenu(), &str_scale_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_shortline1.getModeMenu(), &str_scale_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_scale_more_back.getModeMenu(), &str_scale_more_menuHead);
 	str_scale_more_menuBar.pstr_menuHead = &str_scale_more_menuHead;
 	strfunc_menuBar.changeHead(str_scale_more_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void peak_VppdB_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_peak_VppdB_menuHead);
	strfunc_menuBar.add(strfunc_spec_VppdB_1dB.getModeMenu(), &str_peak_VppdB_menuHead);
	strfunc_menuBar.add(strfunc_spec_VppdB_2dB.getModeMenu(), &str_peak_VppdB_menuHead);
	strfunc_menuBar.add(strfunc_spec_VppdB_5dB.getModeMenu(), &str_peak_VppdB_menuHead);
	strfunc_menuBar.add(strfunc_spec_VppdB_more.getModeMenu(), &str_peak_VppdB_menuHead);
	strfunc_menuBar.add(strfunc_spec_VppdB_back.getModeMenu(), &str_peak_VppdB_menuHead);
 	str_peak_VppdB_menuBar.pstr_menuHead = &str_peak_VppdB_menuHead;
 	strfunc_menuBar.changeHead(str_peak_VppdB_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void peak_VppdB_more_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_peak_VppdB_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_VppdB_8dB.getModeMenu(), &str_peak_VppdB_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_VppdB_10dB.getModeMenu(), &str_peak_VppdB_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_VppdB_15dB.getModeMenu(), &str_peak_VppdB_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_VppdB_20dB.getModeMenu(), &str_peak_VppdB_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_VppdB_more_back.getModeMenu(), &str_peak_VppdB_more_menuHead);
 	str_peak_VppdB_more_menuBar.pstr_menuHead = &str_peak_VppdB_more_menuHead;
 	strfunc_menuBar.changeHead(str_peak_VppdB_more_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void attamp_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_attamp_menuHead);
	strfunc_menuBar.add(strfunc_spec_attamp_attauto.getModeMenu(), &str_attamp_menuHead);
	strfunc_menuBar.add(strfunc_spec_attamp_attmanual.getModeMenu(), &str_attamp_menuHead);
	strfunc_menuBar.add(strfunc_spec_attamp_ampauto.getModeMenu(), &str_attamp_menuHead);
//	strfunc_menuBar.add(strfunc_spec_attamp_ampoff.getModeMenu(), &str_attamp_menuHead);
	strfunc_menuBar.add(strfunc_spec_attamp_ampmanual.getModeMenu(), &str_attamp_menuHead);
	strfunc_menuBar.add(strfunc_spec_attamp_back.getModeMenu(), &str_attamp_menuHead);
	str_attamp_menuBar.pstr_menuHead = &str_attamp_menuHead;
 	strfunc_menuBar.changeHead(str_attamp_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void ampmanual_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_ampmanual_menuHead);
	strfunc_menuBar.add(strfunc_spec_ampmanual_on.getModeMenu(), &str_ampmanual_menuHead);
	strfunc_menuBar.add(strfunc_spec_ampmanual_off.getModeMenu(), &str_ampmanual_menuHead);
	strfunc_menuBar.add(strfunc_spec_ampmanual_40dB.getModeMenu(), &str_ampmanual_menuHead);
	strfunc_menuBar.add(strfunc_spec_shortline2.getModeMenu(), &str_ampmanual_menuHead);
	strfunc_menuBar.add(strfunc_spec_ampmanual_back.getModeMenu(), &str_ampmanual_menuHead);
	str_ampmanual_menuBar.pstr_menuHead = &str_ampmanual_menuHead;
 	strfunc_menuBar.changeHead(str_ampmanual_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void attmanual_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_attmanual_menuHead);
	strfunc_menuBar.add(strfunc_spec_attmanual_0dB.getModeMenu(), &str_attmanual_menuHead);
	strfunc_menuBar.add(strfunc_spec_attmanual_10dB.getModeMenu(), &str_attmanual_menuHead);
	strfunc_menuBar.add(strfunc_spec_attmanual_20dB.getModeMenu(), &str_attmanual_menuHead);
	strfunc_menuBar.add(strfunc_spec_attmanual_30dB.getModeMenu(), &str_attmanual_menuHead);
	strfunc_menuBar.add(strfunc_spec_attmanual_back.getModeMenu(), &str_attmanual_menuHead);
	str_attmanual_menuBar.pstr_menuHead = &str_attmanual_menuHead;
 	strfunc_menuBar.changeHead(str_attmanual_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void refoffset_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_refoffset_menuHead);
	strfunc_menuBar.add(strfunc_spec_refoffset_dB.getModeMenu(), &str_refoffset_menuHead);
	strfunc_menuBar.add(strfunc_spec_refoffset_NdB.getModeMenu(), &str_refoffset_menuHead);
 	strfunc_menuBar.add(strfunc_spec_shortline0.getModeMenu(), &str_refoffset_menuHead);
 	strfunc_menuBar.add(strfunc_spec_char_delete_f4.getModeMenu(), &str_refoffset_menuHead);
 	strfunc_menuBar.add(strfunc_spec_refoffset_back.getModeMenu(), &str_refoffset_menuHead);
	str_refoffset_menuBar.pstr_menuHead = &str_refoffset_menuHead;
 	strfunc_menuBar.changeHead(str_refoffset_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void gant_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_gant_menuHead);
	strfunc_menuBar.add(strfunc_spec_gant_dB.getModeMenu(), &str_gant_menuHead);
	strfunc_menuBar.add(strfunc_spec_gant_NdB.getModeMenu(), &str_gant_menuHead);
 	strfunc_menuBar.add(strfunc_spec_shortline2.getModeMenu(), &str_gant_menuHead);
 	strfunc_menuBar.add(strfunc_spec_char_delete_f4.getModeMenu(), &str_gant_menuHead);
 	strfunc_menuBar.add(strfunc_spec_gant_back.getModeMenu(), &str_gant_menuHead);
	str_gant_menuBar.pstr_menuHead = &str_gant_menuHead;
 	strfunc_menuBar.changeHead(str_gant_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void peakthreshold_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_peakthreshold_menuHead);
	strfunc_menuBar.add(strfunc_spec_peakthreshold_dBm.getModeMenu(), &str_peakthreshold_menuHead);
	strfunc_menuBar.add(strfunc_spec_peakthreshold_NdBm.getModeMenu(), &str_peakthreshold_menuHead);
 	strfunc_menuBar.add(strfunc_spec_shortline3.getModeMenu(), &str_peakthreshold_menuHead);
 	strfunc_menuBar.add(strfunc_spec_char_delete_f4.getModeMenu(), &str_peakthreshold_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakthreshold_back.getModeMenu(), &str_peakthreshold_menuHead);
	str_peakthreshold_menuBar.pstr_menuHead = &str_peakthreshold_menuHead;
 	strfunc_menuBar.changeHead(str_peakthreshold_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void trig_video_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_trig_video_menuHead);
	strfunc_menuBar.add(strfunc_spec_trig_video_dBm.getModeMenu(), &str_trig_video_menuHead);
	strfunc_menuBar.add(strfunc_spec_trig_video_NdBm.getModeMenu(), &str_trig_video_menuHead);
 	strfunc_menuBar.add(strfunc_spec_shortline3.getModeMenu(), &str_trig_video_menuHead);
 	strfunc_menuBar.add(strfunc_spec_char_delete_f4.getModeMenu(), &str_trig_video_menuHead);
 	strfunc_menuBar.add(strfunc_spec_trig_video_back.getModeMenu(), &str_trig_video_menuHead);
	str_trig_video_menuBar.pstr_menuHead = &str_trig_video_menuHead;
 	strfunc_menuBar.changeHead(str_trig_video_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void unit_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_unit_menuHead);
	strfunc_menuBar.add(strfunc_spec_unit_dBm.getModeMenu(), &str_unit_menuHead);
	strfunc_menuBar.add(strfunc_spec_unit_dBuV.getModeMenu(), &str_unit_menuHead);
	strfunc_menuBar.add(strfunc_spec_unit_dBuA.getModeMenu(), &str_unit_menuHead);
	strfunc_menuBar.add(strfunc_spec_unit_more.getModeMenu(), &str_unit_menuHead);
	strfunc_menuBar.add(strfunc_spec_unit_back.getModeMenu(), &str_unit_menuHead);
 	str_unit_menuBar.pstr_menuHead = &str_unit_menuHead;
 	strfunc_menuBar.changeHead(str_unit_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void unit_more_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_unit_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_unit_volt.getModeMenu(), &str_unit_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_unit_watt.getModeMenu(), &str_unit_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_unit_dBuV_m.getModeMenu(), &str_unit_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_unit_dBW_mm.getModeMenu(), &str_unit_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_unit_more_back.getModeMenu(), &str_unit_more_menuHead);
 	str_unit_more_menuBar.pstr_menuHead = &str_unit_more_menuHead;
 	strfunc_menuBar.changeHead(str_unit_more_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void detect_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_detect_menuHead);
	strfunc_menuBar.add(strfunc_spec_detect_apeak.getModeMenu(), &str_detect_menuHead);
	strfunc_menuBar.add(strfunc_spec_detect_peak.getModeMenu(), &str_detect_menuHead);
	strfunc_menuBar.add(strfunc_spec_detect_npeak.getModeMenu(), &str_detect_menuHead);
	strfunc_menuBar.add(strfunc_spec_detect_more.getModeMenu(), &str_detect_menuHead);
	strfunc_menuBar.add(strfunc_spec_detect_back.getModeMenu(), &str_detect_menuHead);
 	str_detect_menuBar.pstr_menuHead = &str_detect_menuHead;
 	strfunc_menuBar.changeHead(str_detect_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void detect_more_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_detect_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_detect_average.getModeMenu(), &str_detect_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_detect_rms.getModeMenu(), &str_detect_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_detect_sample.getModeMenu(), &str_detect_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_shortline1.getModeMenu(), &str_detect_more_menuHead);
	strfunc_menuBar.add(strfunc_spec_detect_more_back.getModeMenu(), &str_detect_more_menuHead);
 	str_detect_more_menuBar.pstr_menuHead = &str_detect_more_menuHead;
 	strfunc_menuBar.changeHead(str_detect_more_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void trig_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_trig_menuHead);
	strfunc_menuBar.add(strfunc_spec_trig_freerun.getModeMenu(), &str_trig_menuHead);
	strfunc_menuBar.add(strfunc_spec_trig_video.getModeMenu(), &str_trig_menuHead);
	strfunc_menuBar.add(strfunc_spec_trig_ifpower.getModeMenu(), &str_trig_menuHead);
	strfunc_menuBar.add(strfunc_spec_shortline1.getModeMenu(), &str_trig_menuHead);
	strfunc_menuBar.add(strfunc_spec_trig_back.getModeMenu(), &str_trig_menuHead);

 	str_trig_menuBar.pstr_menuHead = &str_trig_menuHead;
 	strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void meas_menuBar_listInit(void)
 {
	 spec_menu_lev = 11;
 	strfunc_list.head_init(&str_meas_menuHead);
 	strfunc_menuBar.add(strfunc_spec_field.getModeMenu(), &str_meas_menuHead);
 	strfunc_menuBar.add(strfunc_spec_obw.getModeMenu(), &str_meas_menuHead);
 	strfunc_menuBar.add(strfunc_spec_chpower.getModeMenu(), &str_meas_menuHead);
 	strfunc_menuBar.add(strfunc_spec_acpr.getModeMenu(), &str_meas_menuHead);
 	strfunc_menuBar.add(strfunc_spec_back.getModeMenu(), &str_meas_menuHead);
 	str_meas_menuBar.pstr_menuHead = &str_meas_menuHead;
 	strfunc_menuBar.changeHead(str_meas_menuBar.pstr_menuHead->next, MENU_LEV2);
 }

void reflev_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_reflev_menuHead);
	strfunc_menuBar.add(strfunc_spec_reflev_dBm.getModeMenu(), &str_reflev_menuHead);
	strfunc_menuBar.add(strfunc_spec_reflev_NdBm.getModeMenu(), &str_reflev_menuHead);
 	strfunc_menuBar.add(strfunc_spec_shortline0.getModeMenu(), &str_reflev_menuHead);
 	strfunc_menuBar.add(strfunc_spec_char_delete_f4.getModeMenu(), &str_reflev_menuHead);
 	strfunc_menuBar.add(strfunc_spec_reflev_back.getModeMenu(), &str_reflev_menuHead);
 	str_reflev_menuBar.pstr_menuHead = &str_reflev_menuHead;
 	strfunc_menuBar.changeHead(str_reflev_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void reflev_menuBar_listInit_volt(void)
 {
 	strfunc_list.head_init(&str_reflev_menuHead_volt);
	strfunc_menuBar.add(strfunc_spec_reflev_V.getModeMenu(), &str_reflev_menuHead_volt);
	strfunc_menuBar.add(strfunc_spec_reflev_mV.getModeMenu(), &str_reflev_menuHead_volt);
	strfunc_menuBar.add(strfunc_spec_reflev_uV.getModeMenu(), &str_reflev_menuHead_volt);
 	strfunc_menuBar.add(strfunc_spec_reflev_nV.getModeMenu(), &str_reflev_menuHead_volt);
 	strfunc_menuBar.add(strfunc_spec_reflev_back.getModeMenu(), &str_reflev_menuHead_volt);
 	str_reflev_menuBar_volt.pstr_menuHead = &str_reflev_menuHead_volt;
 	strfunc_menuBar.changeHead(str_reflev_menuBar_volt.pstr_menuHead->next, MENU_LEV2);
 }
void reflev_menuBar_listInit_watt(void)
 {
 	strfunc_list.head_init(&str_reflev_menuHead_watt);
	strfunc_menuBar.add(strfunc_spec_reflev_mW.getModeMenu(), &str_reflev_menuHead_watt);
	strfunc_menuBar.add(strfunc_spec_reflev_uW.getModeMenu(), &str_reflev_menuHead_watt);
	strfunc_menuBar.add(strfunc_spec_reflev_nW.getModeMenu(), &str_reflev_menuHead_watt);
	strfunc_menuBar.add(strfunc_spec_reflev_watt_more.getModeMenu(), &str_reflev_menuHead_watt);
 	strfunc_menuBar.add(strfunc_spec_reflev_back.getModeMenu(), &str_reflev_menuHead_watt);
 	str_reflev_menuBar_watt.pstr_menuHead = &str_reflev_menuHead_watt;
 	strfunc_menuBar.changeHead(str_reflev_menuBar_watt.pstr_menuHead->next, MENU_LEV2);
 }
void reflev_menuBar_listInit_watt_more(void)
 {
 	strfunc_list.head_init(&str_reflev_menuHead_watt_more);
	strfunc_menuBar.add(strfunc_spec_reflev_pW.getModeMenu(), &str_reflev_menuHead_watt_more);
	strfunc_menuBar.add(strfunc_spec_reflev_fW.getModeMenu(), &str_reflev_menuHead_watt_more);
	strfunc_menuBar.add(strfunc_spec_reflev_W.getModeMenu(), &str_reflev_menuHead_watt_more);
	strfunc_menuBar.add(strfunc_spec_shortline0.getModeMenu(), &str_reflev_menuHead_watt_more);
 	strfunc_menuBar.add(strfunc_spec_reflev_watt_more_back.getModeMenu(), &str_reflev_menuHead_watt_more);
 	str_reflev_menuBar_watt_more.pstr_menuHead = &str_reflev_menuHead_watt_more;
 	strfunc_menuBar.changeHead(str_reflev_menuBar_watt_more.pstr_menuHead->next, MENU_LEV2);
 }
void sweep_menuBar_listInit(void)
{
	strfunc_list.head_init(&str_sweep_menuHead);
	strfunc_menuBar.add(strfunc_spec_sweep_auto.getModeMenu(), &str_sweep_menuHead);
	strfunc_menuBar.add(strfunc_spec_sweep_manual.getModeMenu(), &str_sweep_menuHead);
	strfunc_menuBar.add(strfunc_spec_sweep_continue.getModeMenu(), &str_sweep_menuHead);
	strfunc_menuBar.add(strfunc_spec_sweep_single.getModeMenu(), &str_sweep_menuHead);
	strfunc_menuBar.add(strfunc_spec_sweep_back.getModeMenu(), &str_sweep_menuHead);
	str_sweep_menuBar.pstr_menuHead = &str_sweep_menuHead;
	strfunc_menuBar.changeHead(str_sweep_menuBar.pstr_menuHead->next, MENU_LEV2);
}

void bw_menuBar_listInit(void)
{
	strfunc_list.head_init(&str_bw_menuHead);
	strfunc_menuBar.add(strfunc_spec_bw_rbwauto.getModeMenu(), &str_bw_menuHead);
	strfunc_menuBar.add(strfunc_spec_bw_rbwmanual.getModeMenu(), &str_bw_menuHead);
	strfunc_menuBar.add(strfunc_spec_bw_vbwmanual.getModeMenu(), &str_bw_menuHead);
	strfunc_menuBar.add(strfunc_spec_bw_vbwauto.getModeMenu(), &str_bw_menuHead);
	strfunc_menuBar.add(strfunc_spec_bw_back.getModeMenu(), &str_bw_menuHead);
	str_bw_menuBar.pstr_menuHead = &str_bw_menuHead;
	strfunc_menuBar.changeHead(str_bw_menuBar.pstr_menuHead->next, MENU_LEV2);
}

void field_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_field_menuHead);
 	strfunc_menuBar.add(strfunc_spec_field_field1.getModeMenu(), &str_field_menuHead);
 	strfunc_menuBar.add(strfunc_spec_field_field2.getModeMenu(), &str_field_menuHead);
 	strfunc_menuBar.add(strfunc_spec_field_more.getModeMenu(), &str_field_menuHead);
 	strfunc_menuBar.add(strfunc_spec_field_gant.getModeMenu(), &str_field_menuHead);
 	strfunc_menuBar.add(strfunc_spec_field_back.getModeMenu(), &str_field_menuHead);
 	str_field_menuBar.pstr_menuHead = &str_field_menuHead;
 	strfunc_menuBar.changeHead(str_field_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void field_more_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_field_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_field_field3.getModeMenu(), &str_field_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_field_field4.getModeMenu(), &str_field_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_field_alloff.getModeMenu(), &str_field_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_shortline0.getModeMenu(), &str_field_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_field_moreback.getModeMenu(), &str_field_more_menuHead);
 	str_field_more_menuBar.pstr_menuHead = &str_field_more_menuHead;
 	strfunc_menuBar.changeHead(str_field_more_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void peakrecord_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_peakrecord_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_onoff.getModeMenu(), &str_peakrecord_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_peakset.getModeMenu(), &str_peakrecord_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_clear.getModeMenu(), &str_peakrecord_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_more.getModeMenu(), &str_peakrecord_menuHead);
 	strfunc_menuBar.add(strfunc_spec_back.getModeMenu(), &str_peakrecord_menuHead);
 	str_peakrecord_menuBar.pstr_menuHead = &str_peakrecord_menuHead;
 	strfunc_menuBar.changeHead(str_peakrecord_menuBar.pstr_menuHead->next, MENU_LEV2);
 }

void peakrecord_clear_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_peakrecord_clear_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_clearSure.getModeMenu(), &str_peakrecord_clear_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_clearN2.getModeMenu(), &str_peakrecord_clear_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_clearN3.getModeMenu(), &str_peakrecord_clear_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_clearN4.getModeMenu(), &str_peakrecord_clear_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_clearBack.getModeMenu(), &str_peakrecord_clear_menuHead);
 	str_peakrecord_clear_menuBar.pstr_menuHead = &str_peakrecord_clear_menuHead;
 	strfunc_menuBar.changeHead(str_peakrecord_clear_menuBar.pstr_menuHead->next, MENU_LEV2);
 }

void peakrecord_more_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_peakrecord_more_menuHead);
// 	strfunc_menuBar.add(strfunc_spec_peakrecord_clear.getModeMenu(), &str_peakrecord_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_hidden.getModeMenu(), &str_peakrecord_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_toreceiver.getModeMenu(), &str_peakrecord_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_listsave.getModeMenu(), &str_peakrecord_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_listread.getModeMenu(), &str_peakrecord_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakrecord_more_back.getModeMenu(), &str_peakrecord_more_menuHead);
 	str_peakrecord_more_menuBar.pstr_menuHead = &str_peakrecord_more_menuHead;
 	strfunc_menuBar.changeHead(str_peakrecord_more_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void peakset_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_peakset_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakset_threshold.getModeMenu(), &str_peakset_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakset_freqgap.getModeMenu(), &str_peakset_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakset_occufilter.getModeMenu(), &str_peakset_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakset_more.getModeMenu(), &str_peakset_menuHead);
// 	strfunc_menuBar.add(strfunc_spec_shortline2.getModeMenu(), &str_peakset_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakset_back.getModeMenu(), &str_peakset_menuHead);
 	str_peakset_menuBar.pstr_menuHead = &str_peakset_menuHead;
 	strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void peakset_more_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_peakset_more_menuHead);
// 	strfunc_menuBar.add(strfunc_spec_peakset_occufilter.getModeMenu(), &str_peakset_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakset_VppdB.getModeMenu(), &str_peakset_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakset_freqround.getModeMenu(), &str_peakset_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakset_submore.getModeMenu(), &str_peakset_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakset_submore1.getModeMenu(), &str_peakset_more_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peakset_more_back.getModeMenu(), &str_peakset_more_menuHead);
 	str_peakset_more_menuBar.pstr_menuHead = &str_peakset_more_menuHead;
 	strfunc_menuBar.changeHead(str_peakset_more_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void occufilter_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_occufilter_menuHead);
 	strfunc_menuBar.add(strfunc_spec_occufilter_filtermid.getModeMenu(), &str_occufilter_menuHead);
 	strfunc_menuBar.add(strfunc_spec_occufilter_filterside.getModeMenu(), &str_occufilter_menuHead);
 	strfunc_menuBar.add(strfunc_spec_occufilter_highoccuset.getModeMenu(), &str_occufilter_menuHead);
 	strfunc_menuBar.add(strfunc_spec_occufilter_lowoccuset.getModeMenu(), &str_occufilter_menuHead);
 	strfunc_menuBar.add(strfunc_spec_occufilter_back.getModeMenu(), &str_occufilter_menuHead);

 	str_occufilter_menuBar.pstr_menuHead = &str_occufilter_menuHead;
 	strfunc_menuBar.changeHead(str_occufilter_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void freqround_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_freqround_menuHead);
 	strfunc_menuBar.add(strfunc_spec_freqround_on_off.getModeMenu(), &str_freqround_menuHead);
 	strfunc_menuBar.add(strfunc_spec_freqround_startfreq.getModeMenu(), &str_freqround_menuHead);
 	strfunc_menuBar.add(strfunc_spec_freqround_freqspace.getModeMenu(), &str_freqround_menuHead);
 	strfunc_menuBar.add(strfunc_spec_freqround_f4.getModeMenu(), &str_freqround_menuHead);
 	strfunc_menuBar.add(strfunc_spec_freqround_back.getModeMenu(), &str_freqround_menuHead);

 	str_freqround_menuBar.pstr_menuHead = &str_freqround_menuHead;
 	strfunc_menuBar.changeHead(str_freqround_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void peak_toreceiver_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_peak_toreceiver_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peak_toreceiver_confirm.getModeMenu(), &str_peak_toreceiver_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peak_toreceiver_no1.getModeMenu(), &str_peak_toreceiver_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peak_toreceiver_no2.getModeMenu(), &str_peak_toreceiver_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peak_toreceiver_no3.getModeMenu(), &str_peak_toreceiver_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peak_toreceiver_back.getModeMenu(), &str_peak_toreceiver_menuHead);
 	str_peak_toreceiver_menuBar.pstr_menuHead = &str_peak_toreceiver_menuHead;
 	strfunc_menuBar.changeHead(str_peak_toreceiver_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
void peak_readlist_menuBar_listInit(void)
 {
 	strfunc_list.head_init(&str_peak_readlist_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peak_readlist_confirm.getModeMenu(), &str_peak_readlist_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peak_readlist_no1.getModeMenu(), &str_peak_readlist_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peak_readlist_no2.getModeMenu(), &str_peak_readlist_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peak_readlist_no3.getModeMenu(), &str_peak_readlist_menuHead);
 	strfunc_menuBar.add(strfunc_spec_peak_readlist_back.getModeMenu(), &str_peak_readlist_menuHead);
 	str_peak_readlist_menuBar.pstr_menuHead = &str_peak_readlist_menuHead;
 	strfunc_menuBar.changeHead(str_peak_readlist_menuBar.pstr_menuHead->next, MENU_LEV2);
 }
//-------------------------------------------------------------------------------------
//----freq_span softkey:init and func
 void freq_span_menuBarUIInit(void);
 void spec_freq_span_enterInit(void)
{
	freq_span_menuBarUIInit();
	freq_span_menuBar_listInit();
}
static int spec_freq_span_enter(void *parameter)
{
	spec_freq_span_enterInit();
	debug("freq_span down\n");
	return 0;
}
static void spec_freq_span_menuInit(void)
{
	str_freq_span_Menu.func = spec_freq_span_enter;
	str_freq_span_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_freq_span_Menu.pi8_text = cp_freq_span[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_freq_span_init(void)
{
	spec_freq_span_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_freq_span_getModeMenu(void)
{
	return &str_freq_span_Menu;
}
static void spec_freq_span_strInit(void)
{
	strfunc_spec_freq_span.init = spec_freq_span_init;
	strfunc_spec_freq_span.getModeMenu = spec_freq_span_getModeMenu;
}
//----freq_span softkey:the end of

//----amp softkey:init and func
void amp_menuBarUIInit(void);
void spec_amp_enterInit(void)
{
	amp_menuBarUIInit();
	amp_menuBar_listInit();
}
static int spec_amp_enter(void *parameter)
{
	spec_amp_enterInit();
	debug("amp down\n");
//	strfunc_appBar.app_func_set(spec_amp_main);
	return 0;
}
static void spec_amp_menuInit(void)
{
	str_amp_Menu.func = spec_amp_enter;
	str_amp_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_amp_Menu.pi8_text = cp_amp[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_amp_init(void)
{
	spec_amp_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_amp_getModeMenu(void)
{
	return &str_amp_Menu;
}
static void spec_amp_strInit(void)
{
	strfunc_spec_amp.init = spec_amp_init;
	strfunc_spec_amp.getModeMenu = spec_amp_getModeMenu;
}
//----amp softkey:the end of

//----BW/SWEEP:init and func
void bw_sweep_menuBarUIInit(void);
extern bool spec_autoSet_flag;
static void spec_bw_sweep_enterInit(void)
{
	if(spec_autoSet_flag == true)return;
	bw_sweep_menuBarUIInit();
	bw_sweep_menuBar_listInit();
	printf_str("spec_rbw_is_manual == %d\n",spec_rbw_is_manual);
	if(spec_rbw_is_manual == true)
	{
		str_bw_Menu.background_color_index = 2;
	}
	else
	{
		str_bw_Menu.background_color_index = 5;
	}
}
static int spec_bw_sweep_enter(void *parameter)
{
	spec_bw_sweep_enterInit();
	debug("bw/sweep down\n");
//	strfunc_appBar.app_func_set(spec_amp_main);
	return 0;
}
static void spec_bw_sweep_menuInit(void)
{
	str_bw_sweep_Menu.func = spec_bw_sweep_enter;
	str_bw_sweep_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_bw_sweep_Menu.pi8_text = cp_bw_sweep[str_lan_theme.en_lan][APP_SPEC_NAME];



}
static bool spec_bw_sweep_init(void)
{
	spec_bw_sweep_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_bw_sweep_getModeMenu(void)
{
	return &str_bw_sweep_Menu;
}
static void spec_bw_sweep_strInit(void)
{
	strfunc_spec_bw_sweep.init = spec_bw_sweep_init;
	strfunc_spec_bw_sweep.getModeMenu = spec_bw_sweep_getModeMenu;
}
//----BW/SWEEP softkey:the end of

//----AutoSet:init and func
//void AutoSet_menuBarUIInit(void);
extern int app_spec_enter(void *parameter);
extern void spec_set_default_data(void);
extern void spec_close_trace_hold(void);
extern void spec_autoSetMsg_init(void);
bool spec_autoSet_flag = false;

extern void spec_span_full_func(void);
extern void spec_span_zero_func(bool is_into);
extern void spec_span_otherSet_func(int64_t span);
bool spec_autoSet_stop_temp = false;
extern bool spec_get_ini_success_flag(void);


static void spec_AutoSet_enterInit(void)
{
	if(spec_get_ini_success_flag() == false)return;
	if(spec_autoSet_flag == true)return;
//	if(spec_autoSet_flag == false)return ;
	if(GetRunflag() != RUN){
		spec_autoSet_stop_temp = true;
		int run = 1;
		spec_run_flag = RUN;
		runstopfun(&run);
	}
	else
	{
		spec_autoSet_stop_temp = false;
	};
	spec_close_trace_hold();

	if(delresappfun.delappfun != NULL)
	{
		delresappfun.delappfun(NULL);
		delresappfun.delappfun = NULL;
	}

	extern uint8_t spec_cs_ss_flag;
	int64_t spec_span_temp = 0;
	if(spec_cs_ss_flag == 0){
		spec_span_temp = spec_span; //center and span mode
	} else {
		spec_span_temp = spec_stop; //start and stop mode
	}

	spec_set_default_data();
	CUR_UI_STATUS = NONE_UI; //设置为其他.

	app_spec_enter(NULL);

	spec_autoSetMsg_init();

	if(b_spec_zero_span_enable == false)
	{
		spec_span_zero_func(true);
		spec_span_otherSet_func(spec_span_temp);
	}
	spec_autoSet_flag = true;
}
static int spec_AutoSet_enter(void *parameter)
{
	spec_AutoSet_enterInit();
	debug("bw/sweep down\n");
	return 0;
}
static void spec_AutoSet_menuInit(void)
{
	str_AutoSet_Menu.func = spec_AutoSet_enter;
	str_AutoSet_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_AutoSet_Menu.pi8_text = cp_AutoSet[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_AutoSet_init(void)
{
	spec_AutoSet_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_AutoSet_getModeMenu(void)
{
	return &str_AutoSet_Menu;
}
static void spec_AutoSet_strInit(void)
{
	strfunc_spec_AutoSet.init = spec_AutoSet_init;
	strfunc_spec_AutoSet.getModeMenu = spec_AutoSet_getModeMenu;
}
//----AutoSet softkey:the end of


//----Advanced:init and func
//void Advanced_menuBarUIInit(void);
static void spec_Advanced_enterInit(void)
{
	if(spec_autoSet_flag == true)return;
	spec_menuBarUIInit();
	spec_advanced_listInit();
//	if(spec_rbw_is_manual == true)
//	{
//		str_bw_Menu.background_color_index = 2;
//	}
//	else
//	{
//		str_bw_Menu.background_color_index = 5;
//	}
}
static int spec_Advanced_enter(void *parameter)
{
	spec_Advanced_enterInit();
	debug("Advanced down\n");
	return 0;
}
static void spec_Advanced_menuInit(void)
{
	str_Advanced_Menu.func = spec_Advanced_enter;
	str_Advanced_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_Advanced_Menu.pi8_text = cp_Advanced[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_Advanced_init(void)
{
	spec_Advanced_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_Advanced_getModeMenu(void)
{
	return &str_Advanced_Menu;
}
static void spec_Advanced_strInit(void)
{
	strfunc_spec_Advanced.init = spec_Advanced_init;
	strfunc_spec_Advanced.getModeMenu = spec_Advanced_getModeMenu;
}
//----Advanced softkey:the end of

//----Advanced:init and func
//void Advanced_menuBarUIInit(void);
static void spec_back_enterInit(void);
static void spec_AdvancedBack_enterInit(void)
{
//	Advanced_menuBarUIInit();
//	Advanced_menuBar_listInit();
	if(spec_edit_flag == 19 || spec_edit_flag == 15)
	{
//		spec_back_enterInit();
		centerspan_setting_fault_handler();
//		strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
//		spec_back_enterInit();
//		spec_menuBarUIInit();
//		spec_menuBar_listInit();
		centerspan_setting_fault_handler();
		strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
}
static int spec_AdvancedBack_enter(void *parameter)
{
	spec_AdvancedBack_enterInit();
	debug("AdvancedBack down\n");
	return 0;
}
static void spec_AdvancedBack_menuInit(void)
{
	str_AdvancedBack_Menu.func = spec_AdvancedBack_enter;
	str_AdvancedBack_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_AdvancedBack_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_AdvancedBack_init(void)
{
	spec_AdvancedBack_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_AdvancedBack_getModeMenu(void)
{
	return &str_AdvancedBack_Menu;
}
static void spec_AdvancedBack_strInit(void)
{
	strfunc_spec_AdvancedBack.init = spec_AdvancedBack_init;
	strfunc_spec_AdvancedBack.getModeMenu = spec_AdvancedBack_getModeMenu;
}
//----AdvancedBack softkey:the end of

//----AdvancedMenu:init and func
static void spec_AdvancedMenuBack_enterInit(void)
{
	spec_menuBarUIInit();
	spec_Advanced_enterInit();
}
static int spec_AdvancedMenuBack_enter(void *parameter)
{
	spec_AdvancedMenuBack_enterInit();
	debug("AdvancedMenuBack down\n");
	return 0;
}
static void spec_AdvancedMenuBack_menuInit(void)
{
	str_AdvancedMenuBack_Menu.func = spec_AdvancedMenuBack_enter;
	str_AdvancedMenuBack_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_AdvancedMenuBack_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_AdvancedMenuBack_init(void)
{
	spec_AdvancedMenuBack_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_AdvancedMenuBack_getModeMenu(void)
{
	return &str_AdvancedMenuBack_Menu;
}
static void spec_AdvancedMenuBack_strInit(void)
{
	strfunc_spec_AdvancedMenuBack.init = spec_AdvancedMenuBack_init;
	strfunc_spec_AdvancedMenuBack.getModeMenu = spec_AdvancedMenuBack_getModeMenu;
}
//----AdvancedMenuBack softkey:the end of

//----marker softkey:init and func
void marker_menuBarUIInit(void);
void spec_marker_enterInit(void)
{
	centerspan_setting_fault_handler();
	marker_menuBarUIInit();
	marker_menuBar_listInit();
	marker_into_func();
//	spec_on_mrkstep_enter_cnt = 0;
}
static int spec_marker_enter(void *parameter)
{
	spec_marker_enterInit();
	debug("marker down\n");
//	strfunc_appBar.app_func_set(spec_marker_main);
	return 0;
}
static void spec_marker_menuInit(void)
{
	str_marker_Menu.func = spec_marker_enter;
	str_marker_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_marker_Menu.pi8_text = cp_marker[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_marker_init(void)
{
	spec_marker_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_marker_getModeMenu(void)
{
	return &str_marker_Menu;
}
static void spec_marker_strInit(void)
{
	strfunc_spec_marker.init = spec_marker_init;
	strfunc_spec_marker.getModeMenu = spec_marker_getModeMenu;
}
//----marker softkey:the end of

//----trace softkey:init and func
void trace_menuBarUIInit(void);
static void spec_trace_enterInit(void)
{
	if(spec_autoSet_flag == true)return;
	trace_menuBarUIInit();
	trace_menuBar_listInit();
}
static int spec_trace_enter(void *parameter)
{
	spec_trace_enterInit();
	debug("trace down\n");
//	strfunc_appBar.app_func_set(spec_amp_main);
	return 0;
}
static void spec_trace_menuInit(void)
{
	str_trace_Menu.func = spec_trace_enter;
	str_trace_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_trace_Menu.pi8_text = cp_trace[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_trace_init(void)
{
	spec_trace_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_trace_getModeMenu(void)
{
	return &str_trace_Menu;
}
static void spec_trace_strInit(void)
{
	strfunc_spec_trace.init = spec_trace_init;
	strfunc_spec_trace.getModeMenu = spec_trace_getModeMenu;
}
//----trace softkey:the end of

//----measurement softkey:init and func
/*void meas_menuBarUIInit(void);
static void spec_meas_enterInit(void)
{
	meas_menuBarUIInit();
	meas_menuBar_listInit();
}
static int spec_meas_enter(void *parameter)
{
	spec_meas_enterInit();
	debug("meas down\n");
//	strfunc_appBar.app_func_set(spec_amp_main);
	return 0;
}
static void spec_meas_menuInit(void)
{
	str_meas_Menu.func = spec_meas_enter;
	str_meas_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_meas_Menu.pi8_text = cp_meas[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_meas_init(void)
{
	spec_meas_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_meas_getModeMenu(void)
{
	return &str_meas_Menu;
}
static void spec_meas_strInit(void)
{
	strfunc_spec_meas.init = spec_meas_init;
	strfunc_spec_meas.getModeMenu = spec_meas_getModeMenu;
}*/
//----measurement softkey:the end of

void config_menuBarUIInit(void);
//----config softkey:init and func
static void spec_config_enterInit(void)
{
	config_menuBarUIInit();

	config_menuBar_listInit();
}
static int spec_config_enter(void *parameter)
{
	spec_config_enterInit();
	debug("config down\n");
	return 0;
}

static void spec_config_menuInit(void)
{
	str_spec_menu_more1_Menu.func = spec_config_enter;
	str_spec_menu_more1_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_spec_menu_more1_Menu.pi8_text = cp_menu_more1[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_config_init(void)
{
	spec_config_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_config_getModeMenu(void)
{
	return &str_spec_menu_more1_Menu;
}
static void spec_config_strInit(void)
{
	strfunc_spec_menu_more1.init = spec_config_init;
	strfunc_spec_menu_more1.getModeMenu = spec_config_getModeMenu;
}
//----config softkey:the end of

//----other softkey:init and func
static void spec_other_enterInit(void)
{
//	other_menuBarUIInit();
//	other_menuBar_listInit();
}
static int spec_other_enter(void *parameter)
{
	spec_other_enterInit();
	debug("other down\n");
//	strfunc_appBar.app_func_set(spec_other_main);
	return 0;
}
static void spec_other_menuInit(void)
{
	str_other_Menu.func = spec_other_enter;
	str_other_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_other_Menu.pi8_text = cp_other[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_other_init(void)
{
	spec_other_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_other_getModeMenu(void)
{
	return &str_other_Menu;
}
static void spec_other_strInit(void)
{
	strfunc_spec_other.init = spec_other_init;
	strfunc_spec_other.getModeMenu = spec_other_getModeMenu;
}
//----other softkey:the end of
//----back softkey:from sub-menu  back to the parent menu
static void spec_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	back_to_spec_func();
}
int spec_back_enter(void *parameter)
{
	if(spec_edit_flag == 15 || (spec_edit_flag == 7 && (lab_current != NULL)))
	{
		spec_back_enterInit();
	}
	else
	{
		spec_back_enterInit();
		strfunc_menuBar.changeHead(str_spec_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	debug("back to spec\n");
	return 0;
}
static void spec_back_menuInit(void)
{
	str_back_Menu.func = spec_back_enter;
	str_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_back_init(void)
{
	spec_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_back_getModeMenu(void)
{
	return &str_back_Menu;
}
static void spec_back_strInit(void)
{
	strfunc_spec_back.init = spec_back_init;
	strfunc_spec_back.getModeMenu = spec_back_getModeMenu;
}
//----back softkey:the end of
//----spec_menu_more2 softkey:
static void spec_menu_more2_enterInit(void)
{
	centerspan_setting_fault_handler();
	back_to_spec_func();
}
int spec_menu_more2_enter(void *parameter)
{
	spec_menu_more2_enterInit();
	strfunc_menuBar.changeHead(str_spec_menuBar.pstr_menuHead->next, MENU_LEV2);
	debug("back to prev menu\n");
	return 0;
}
static void spec_menu_more2_menuInit(void)
{
	str_spec_menu_more2_Menu.func = spec_menu_more2_enter;
	str_spec_menu_more2_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_spec_menu_more2_Menu.pi8_text = cp_menu_more2[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_menu_more2_init(void)
{
	spec_menu_more2_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_menu_more2_getModeMenu(void)
{
	return &str_spec_menu_more2_Menu;
}
static void spec_menu_more2_strInit(void)
{
	strfunc_spec_menu_more2.init = spec_menu_more2_init;
	strfunc_spec_menu_more2.getModeMenu = spec_menu_more2_getModeMenu;
}
//----menu more2 softkey:the end of
//----shortline1 softkey:just do space occupied
int spec_shortline0_enter(void *parameter)
{
	debug("reserved\n");
	return 0;
}
static bool spec_shortline0_init(void)
{
	str_shortline0_Menu.func = spec_shortline0_enter;
	str_shortline0_Menu.u16_keyBind = 0xffff;
	str_shortline0_Menu.pi8_text = cp_shortline[str_lan_theme.en_lan][APP_SPEC_NAME];
	bool b_return = true;
	return b_return;
}
static menuStr * spec_shortline0_getModeMenu(void)
{
	return &str_shortline0_Menu;
}
static void spec_shortline0_strInit(void)
{
	strfunc_spec_shortline0.init = spec_shortline0_init;
	strfunc_spec_shortline0.getModeMenu = spec_shortline0_getModeMenu;
}
//----shortline0 softkey:the end of
//----shortline1 softkey:just do space occupied
int spec_shortline1_enter(void *parameter)
{
	debug("reserved\n");
	return 0;
}
static bool spec_shortline1_init(void)
{
	str_shortline1_Menu.func = spec_shortline1_enter;
	str_shortline1_Menu.u16_keyBind = 0xffff;
	str_shortline1_Menu.pi8_text = cp_shortline[str_lan_theme.en_lan][APP_SPEC_NAME];
	bool b_return = true;
	return b_return;
}
static menuStr * spec_shortline1_getModeMenu(void)
{
	return &str_shortline1_Menu;
}
static void spec_shortline1_strInit(void)
{
	strfunc_spec_shortline1.init = spec_shortline1_init;
	strfunc_spec_shortline1.getModeMenu = spec_shortline1_getModeMenu;
}
//----shortline1 softkey:the end of
//----shortline2 softkey:just do space occupied
int spec_shortline2_enter(void *parameter)
{
	debug("reserved\n");
	return 0;
}
static bool spec_shortline2_init(void)
{
	str_shortline2_Menu.func = spec_shortline2_enter;
	str_shortline2_Menu.u16_keyBind = 0xffff;
	str_shortline2_Menu.pi8_text = cp_shortline[str_lan_theme.en_lan][APP_SPEC_NAME];
	bool b_return = true;
	return b_return;
}
static menuStr * spec_shortline2_getModeMenu(void)
{
	return &str_shortline2_Menu;
}
static void spec_shortline2_strInit(void)
{
	strfunc_spec_shortline2.init = spec_shortline2_init;
	strfunc_spec_shortline2.getModeMenu = spec_shortline2_getModeMenu;
}
//----shortline2 softkey:the end of
//----shortline3 softkey:just do space occupied
int spec_shortline3_enter(void *parameter)
{
	debug("reserved\n");
	return 0;
}
static bool spec_shortline3_init(void)
{
	str_shortline3_Menu.func = spec_shortline3_enter;
	str_shortline3_Menu.u16_keyBind = 0xffff;
	str_shortline3_Menu.pi8_text = cp_shortline[str_lan_theme.en_lan][APP_SPEC_NAME];
	bool b_return = true;
	return b_return;
}
static menuStr * spec_shortline3_getModeMenu(void)
{
	return &str_shortline3_Menu;
}
static void spec_shortline3_strInit(void)
{
	strfunc_spec_shortline3.init = spec_shortline3_init;
	strfunc_spec_shortline3.getModeMenu = spec_shortline3_getModeMenu;
}
//----shortline3 softkey:the end of
//----shortline4 softkey:just do space occupied
int spec_shortline4_enter(void *parameter)
{
	debug("reserved\n");
	return 0;
}
static bool spec_shortline4_init(void)
{
	str_shortline4_Menu.func = spec_shortline4_enter;
	str_shortline4_Menu.u16_keyBind = 0xffff;
	str_shortline4_Menu.pi8_text = cp_shortline[str_lan_theme.en_lan][APP_SPEC_NAME];
	bool b_return = true;
	return b_return;
}
static menuStr * spec_shortline4_getModeMenu(void)
{
	return &str_shortline4_Menu;
}
static void spec_shortline4_strInit(void)
{
	strfunc_spec_shortline4.init = spec_shortline4_init;
	strfunc_spec_shortline4.getModeMenu = spec_shortline4_getModeMenu;
}
//----shortline4 softkey:the end of
/**
 * @brief spec mode: top menu bar UI strinit
 */
static void spec_peakrecord_strInit(void);
static void spec_detect_strInit(void);
static void spec_port_strInit(void);
static void spec_unit_strInit(void);
static void spec_field_gant_strInit(void);
static void spec_refoffset_strInit(void);
void spec_menuBarUIInit(void)
{

	spec_freq_span_strInit();
	strfunc_spec_freq_span.init();
	spec_amp_strInit();
	strfunc_spec_amp.init();
	spec_bw_sweep_strInit();
	strfunc_spec_bw_sweep.init();
	spec_AutoSet_strInit();
	strfunc_spec_AutoSet.init();
	spec_Advanced_strInit();
	strfunc_spec_Advanced.init();
	spec_AdvancedBack_strInit();
	strfunc_spec_AdvancedBack.init();
	spec_AdvancedMenuBack_strInit();
	strfunc_spec_AdvancedMenuBack.init();
	spec_marker_strInit();
	strfunc_spec_marker.init();
	spec_trace_strInit();
	strfunc_spec_trace.init();
	spec_peakrecord_strInit();
	strfunc_spec_peakrecord.init();
	spec_detect_strInit();
	strfunc_spec_detect.init();
	spec_port_strInit();
	strfunc_spec_port.init();
	spec_config_strInit();
	strfunc_spec_menu_more1.init();
	spec_other_strInit();
	strfunc_spec_other.init();


	spec_unit_strInit();
	strfunc_spec_unit.init();
	spec_field_gant_strInit();
	strfunc_spec_field_gant.init();

	spec_refoffset_strInit();
	strfunc_spec_refoffset.init();


	spec_back_strInit();
	strfunc_spec_back.init();
}
/**
 * @brief spec mode: freq span menu bar UI strinit
 */
static void spec_center_strInit(void);
static void spec_span_strInit(void);
static void spec_start_strInit(void);
static void spec_stop_strInit(void);
//static void spec_center_step_strInit(void);
void freq_span_menuBarUIInit(void)
{
	spec_center_strInit();
	strfunc_spec_center.init();
	spec_span_strInit();
	strfunc_spec_span.init();
	spec_start_strInit();
	strfunc_spec_start.init();
	spec_stop_strInit();
	strfunc_spec_stop.init();
}
static void spec_center_step_mult10_strInit(void);
static void spec_center_step_div10_strInit(void);
static void spec_center_step_step_strInit(void);
static void spec_center_round_strInit(void);
static void spec_center_step_back_strInit(void);
void spec_center_step_menuBarUIInit(void)
{
	spec_center_step_mult10_strInit();
	strfunc_spec_center_step_mult10.init();
	spec_center_step_div10_strInit();
	strfunc_spec_center_step_div10.init();
	spec_center_step_step_strInit();
	strfunc_spec_center_step_step.init();
	spec_center_round_strInit();
	strfunc_spec_center_round.init();
	spec_center_step_back_strInit();
	strfunc_spec_center_step_back.init();
}
static void spec_center_G_round_strInit(void);
static void spec_center_M_round_strInit(void);
static void spec_center_K_round_strInit(void);
static void spec_center_step_round_strInit(void);
static void spec_center_round_back_strInit(void);

void spec_center_round_menuBarUIInit(void)
{
	spec_center_G_round_strInit();
	strfunc_spec_center_G_round.init();
	spec_center_K_round_strInit();
	strfunc_spec_center_K_round.init();
	spec_center_M_round_strInit();
	strfunc_spec_center_M_round.init();
	spec_center_step_round_strInit();
	strfunc_spec_center_step_round.init();
	spec_center_round_back_strInit();
	strfunc_spec_center_round_back.init();
}

static void spec_step_sub_custom_strInit(void);
static void spec_step_sub_span10_strInit(void);
static void spec_step_sub_span20_strInit(void);
static void spec_step_sub_span50_strInit(void);
static void spec_step_sub_back_strInit(void);
void spec_center_step_sub_menuBarUIInit(void)
{
	spec_step_sub_custom_strInit();
	strfunc_spec_step_sub_custom.init();
	spec_step_sub_span10_strInit();
	strfunc_spec_step_sub_span10.init();
	spec_step_sub_span20_strInit();
	strfunc_spec_step_sub_span20.init();
	spec_step_sub_span50_strInit();
	strfunc_spec_step_sub_span50.init();
	spec_step_sub_back_strInit();
	strfunc_spec_step_sub_back.init();
}
static void spec_rbw_step_mult10_strInit(void);
static void spec_rbw_step_div10_strInit(void);
static void spec_rbw_step_custom_strInit(void);
static void spec_rbw_step_round_strInit(void);
static void spec_rbw_step_back_strInit(void);
void spec_rbw_step_menuBarUIInit(void)
{
	spec_rbw_step_mult10_strInit();
	strfunc_spec_rbw_step_mult10.init();
	spec_rbw_step_div10_strInit();
	strfunc_spec_rbw_step_div10.init();
	spec_rbw_step_custom_strInit();
	strfunc_spec_rbw_step_custom.init();
	spec_rbw_step_round_strInit();
	strfunc_spec_rbw_step_round.init();
	spec_rbw_step_back_strInit();
	strfunc_spec_rbw_step_back.init();
}
static void spec_peak_freqgap_mult10_strInit(void);
static void spec_peak_freqgap_div10_strInit(void);
static void spec_peak_freqgap_custom_strInit(void);
static void spec_peak_freqgap_round_strInit(void);
static void spec_peak_freqgap_back_strInit(void);
void spec_peak_freqgap_menuBarUIInit(void)
{
	spec_peak_freqgap_mult10_strInit();
	strfunc_spec_peak_freqgap_mult10.init();
	spec_peak_freqgap_div10_strInit();
	strfunc_spec_peak_freqgap_div10.init();
	spec_peak_freqgap_custom_strInit();
	strfunc_spec_peak_freqgap_custom.init();
	spec_peak_freqgap_round_strInit();
	strfunc_spec_peak_freqgap_round.init();
	spec_peak_freqgap_back_strInit();
	strfunc_spec_peak_freqgap_back.init();
}
/**
 * @brief spec mode: amp menu bar UI strinit
 */
static void spec_reflev_strInit(void);
static void spec_scale_strInit(void);
static void spec_att_amp_strInit(void);
static void spec_unit_strInit(void);

void amp_menuBarUIInit(void)
{
	spec_reflev_strInit();
	strfunc_spec_reflev.init();
	spec_scale_strInit();
	strfunc_spec_scale.init();
	spec_att_amp_strInit();
	strfunc_spec_att_amp.init();
}
/**
 * @brief spec mode: bw/sweep menu bar UI strinit
 */
static void spec_bw_strInit(void);
static void spec_sweep_strInit(void);
static void spec_hold_strInit(void);
static void spec_trigger_strInit(void);
void bw_sweep_menuBarUIInit(void)
{
	spec_bw_strInit();
	strfunc_spec_bw.init();
	spec_sweep_strInit();
	strfunc_spec_sweep.init();
	spec_hold_strInit();
	strfunc_spec_hold.init();
	spec_shortline0_strInit();
	strfunc_spec_shortline0.init();
	spec_trigger_strInit();
	strfunc_spec_trigger.init();
}
/**
 * @brief spec mode: marker menu bar UI strinit
 */
static void spec_m1_strInit(void);
static void spec_m2_strInit(void);
static void spec_m3_strInit(void);
static void spec_m4_strInit(void);
static void spec_alloff_strInit(void);
static void spec_more_strInit(void);
static void spec_delta_strInit(void);
static void spec_mrkx_field_strInit(void);
static void spec_mrk_more_back_strInit(void);
void marker_menuBarUIInit(void)
{
	spec_m1_strInit();
	strfunc_spec_m1.init();
	spec_m2_strInit();
	strfunc_spec_m2.init();
	spec_more_strInit();
	strfunc_spec_more.init();
	spec_delta_strInit();
	strfunc_spec_delta.init();
}
void marker_more_menuBarUIInit(void)
{
	spec_m3_strInit();
	strfunc_spec_m3.init();
	spec_m4_strInit();
	strfunc_spec_m4.init();
	spec_alloff_strInit();
	strfunc_spec_alloff.init();
	spec_mrkx_field_strInit();
	strfunc_spec_mrkx_field.init();
	spec_mrk_more_back_strInit();
	strfunc_spec_mrk_more_back.init();
}
static void spec_delta_m2_m1_strInit(void);
static void spec_delta_m3_m1_strInit(void);
static void spec_delta_m4_m1_strInit(void);
static void spec_delta_back_strInit(void);
static void spec_delta_m3_m2_strInit(void);
void marker_delta_menuBarUIInit(void)
{
	spec_delta_m2_m1_strInit();
	strfunc_spec_delta_m2_m1.init();
	spec_delta_m3_m1_strInit();
	strfunc_spec_delta_m3_m1.init();
	spec_delta_m4_m1_strInit();
	strfunc_spec_delta_m4_m1.init();
	spec_delta_m3_m2_strInit();
	strfunc_spec_delta_m3_m2.init();
	spec_delta_back_strInit();
	strfunc_spec_delta_back.init();
}
/**
 * @brief spec mode: trace menu bar UI strinit
 */
static void spec_traceAB_strInit(void);
static void spec_maxhold_strInit(void);
static void spec_view_strInit(void);
static void spec_minhold_strInit(void);
static void spec_clear_strInit(void);
static void spec_AaddB_strInit(void);
void trace_menuBarUIInit(void)
{
	spec_traceAB_strInit();
	strfunc_spec_traceAB.init();
	spec_maxhold_strInit();
	strfunc_spec_maxhold.init();
	spec_view_strInit();
	strfunc_spec_view.init();
	spec_minhold_strInit();
	strfunc_spec_minhold.init();
	spec_clear_strInit();
	strfunc_spec_clear.init();
	spec_AaddB_strInit();
	strfunc_spec_AaddB.init();
}

/**
 * @brief spec mode: center menu bar UI strinit
 */
static void spec_center_kHz_strInit(void);
static void spec_center_MHz_strInit(void);
static void spec_center_GHz_strInit(void);
static void spec_center_Hz_strInit(void);
static void spec_center_delete_strInit(void);
void center_menuBarUIInit(void)
{
	spec_center_kHz_strInit();
	strfunc_spec_center_kHz.init();
	spec_center_MHz_strInit();
	strfunc_spec_center_MHz.init();
	spec_center_GHz_strInit();
	strfunc_spec_center_GHz.init();
	spec_center_Hz_strInit();
	strfunc_spec_center_Hz.init();
	spec_center_delete_strInit();
	strfunc_spec_center_delete.init();
}
/**
 * @brief spec mode: span menu bar UI strinit
 */
static void spec_span_full_strInit(void);
static void spec_span_zero_strInit(void);
static void spec_span_last_strInit(void);
static void spec_span_back_strInit(void);
static void spec_span_round_strInit(void);
void span_menuBarUIInit(void)
{
	spec_span_zero_strInit();
	strfunc_spec_span_zero.init();
	spec_span_full_strInit();
	strfunc_spec_span_full.init();
	spec_span_last_strInit();
	strfunc_spec_span_last.init();
	spec_span_round_strInit();
	strfunc_spec_span_round.init();
//	spec_center_round_strInit();
//	strfunc_spec_center_round.init();
	spec_span_back_strInit();
	strfunc_spec_span_back.init();
}
static void spec_span_kHz_strInit(void);
static void spec_span_MHz_strInit(void);
static void spec_span_GHz_strInit(void);
static void spec_span_Hz_strInit(void);
void span_unit_menuBarUIInit(void)
{
	spec_span_kHz_strInit();
	strfunc_spec_center_kHz.init();
	spec_span_MHz_strInit();
	strfunc_spec_center_MHz.init();
	spec_span_GHz_strInit();
	strfunc_spec_center_GHz.init();
	spec_span_Hz_strInit();
	strfunc_spec_center_Hz.init();
	spec_center_delete_strInit();
	strfunc_spec_center_delete.init();
}
/**
 * @brief spec mode: rbw menu bar UI strinit, unit bar share with the span's unit bar and center's unit bar
 */
static void spec_rbw_kHz_strInit(void);
static void spec_rbw_MHz_strInit(void);
static void spec_rbw_GHz_strInit(void);
static void spec_rbw_Hz_strInit(void);
//static void spec_rbw_delete_strInit(void);
void rbw_menuBarUIInit(void)
{
	spec_rbw_kHz_strInit();
	strfunc_spec_center_kHz.init();
	spec_rbw_MHz_strInit();
	strfunc_spec_center_MHz.init();
	spec_rbw_GHz_strInit();
	strfunc_spec_center_GHz.init();
	spec_rbw_Hz_strInit();
	strfunc_spec_center_Hz.init();
	spec_center_delete_strInit();
	strfunc_spec_center_delete.init();
}
static void spec_freq_step_Hz_strInit(void);
static void spec_freq_step_kHz_strInit(void);
static void spec_freq_step_MHz_strInit(void);
static void spec_freq_step_GHz_strInit(void);
void freq_step_menuBarUIInit(void)
{
	spec_freq_step_kHz_strInit();
	strfunc_spec_center_kHz.init();
	spec_freq_step_MHz_strInit();
	strfunc_spec_center_MHz.init();
	spec_freq_step_GHz_strInit();
	strfunc_spec_center_GHz.init();
	spec_freq_step_Hz_strInit();
	strfunc_spec_center_Hz.init();
	spec_center_delete_strInit();
	strfunc_spec_center_delete.init();
}
static void spec_peak_freqgap_Hz_strInit(void);
static void spec_peak_freqgap_kHz_strInit(void);
static void spec_peak_freqgap_MHz_strInit(void);
static void spec_peak_freqgap_GHz_strInit(void);
void peak_freqgap_menuBarUIInit(void)
{
	spec_peak_freqgap_kHz_strInit();
	strfunc_spec_center_kHz.init();
	spec_peak_freqgap_MHz_strInit();
	strfunc_spec_center_MHz.init();
	spec_peak_freqgap_GHz_strInit();
	strfunc_spec_center_GHz.init();
	spec_peak_freqgap_Hz_strInit();
	strfunc_spec_center_Hz.init();
	spec_center_delete_strInit();
	strfunc_spec_center_delete.init();
}
static void spec_peak_startfreq_GHz_strInit(void);
static void spec_peak_startfreq_MHz_strInit(void);
static void spec_peak_startfreq_kHz_strInit(void);
static void spec_peak_startfreq_Hz_strInit(void);
void peak_startfreq_menuBarUIInit(void)
{
	spec_peak_startfreq_kHz_strInit();
	strfunc_spec_center_kHz.init();
	spec_peak_startfreq_MHz_strInit();
	strfunc_spec_center_MHz.init();
	spec_peak_startfreq_GHz_strInit();
	strfunc_spec_center_GHz.init();
	spec_peak_startfreq_Hz_strInit();
	strfunc_spec_center_Hz.init();
	spec_center_delete_strInit();
	strfunc_spec_center_delete.init();
}
static void spec_peak_spacefreq_GHz_strInit(void);
static void spec_peak_spacefreq_MHz_strInit(void);
static void spec_peak_spacefreq_kHz_strInit(void);
static void spec_peak_spacefreq_Hz_strInit(void);
void peak_spacefreq_menuBarUIInit(void)
{
	spec_peak_spacefreq_kHz_strInit();
	strfunc_spec_center_kHz.init();
	spec_peak_spacefreq_MHz_strInit();
	strfunc_spec_center_MHz.init();
	spec_peak_spacefreq_GHz_strInit();
	strfunc_spec_center_GHz.init();
	spec_peak_spacefreq_Hz_strInit();
	strfunc_spec_center_Hz.init();
	spec_center_delete_strInit();
	strfunc_spec_center_delete.init();
}
static void spec_rbw_step_Hz_strInit(void);
static void spec_rbw_step_kHz_strInit(void);
static void spec_rbw_step_MHz_strInit(void);
static void spec_rbw_step_GHz_strInit(void);
void rbw_step_menuBarUIInit(void)
{
	spec_rbw_step_kHz_strInit();
	strfunc_spec_center_kHz.init();
	spec_rbw_step_MHz_strInit();
	strfunc_spec_center_MHz.init();
	spec_rbw_step_GHz_strInit();
	strfunc_spec_center_GHz.init();
	spec_rbw_step_Hz_strInit();
	strfunc_spec_center_Hz.init();
	spec_center_delete_strInit();
	strfunc_spec_center_delete.init();
}
/**
 * @brief spec mode: marker menu bar UI strinit, unit bar share with the span's unit bar and center's unit bar
 */
static void spec_mrk_kHz_strInit(void);
static void spec_mrk_MHz_strInit(void);
static void spec_mrk_GHz_strInit(void);
static void spec_mrk_Hz_strInit(void);
void mrk_menuBarUIInit(void)
{
	spec_mrk_kHz_strInit();
	strfunc_spec_center_kHz.init();
	spec_mrk_MHz_strInit();
	strfunc_spec_center_MHz.init();
	spec_mrk_GHz_strInit();
	strfunc_spec_marker_GHz.init();
	spec_mrk_Hz_strInit();
	strfunc_spec_center_Hz.init();
	spec_center_delete_strInit();
	strfunc_spec_center_delete.init();
}
/**
 * @brief spec mode: mrkx's sub menu bar UI strinit
 */
static void spec_mrkx_back_strInit(void);
static void spec_mrkx_on_off_strInit(void);
static void spec_mrkx_mrktocenter_strInit(void);
static void spec_mrkx_mrktopeak_strInit(void);
static void spec_mrkx_mrktonextpeak_strInit(void);
static void spec_mrkx_mrktoother_strInit(void);
static void spec_mrkx_more_strInit(void);
static void spec_mrkx_func_more_back_strInit(void);
static void spec_mrkx_mrk_autopeak_strInit(void);
static void spec_mrkx_mrktoreceiver_strInit(void);
//static void spec_mrkx_more1_strInit(void);
//static void spec_mrkx_func_more1_back_strInit(void);
void mrkx_menuBarUIInit(void)
{
//	spec_mrkx_on_off_strInit();
//	strfunc_spec_mrkx_on_off.init();
	spec_mrkx_mrktopeak_strInit();
	strfunc_spec_mrkx_mrktopeak.init();
	spec_mrkx_mrktonextpeak_strInit();
	strfunc_spec_mrkx_mrktonextpeak.init();
	spec_mrkx_more_strInit();
	strfunc_spec_mrkx_more.init();
	spec_mrkx_on_off_strInit();
	strfunc_spec_mrkx_on_off.init();
	spec_mrkx_back_strInit();
	strfunc_spec_mrkx_back.init();
}
void mrkx_more_menuBarUIInit(void)
{
	spec_mrkx_mrktocenter_strInit();
	strfunc_spec_mrkx_mrktocenter.init();
	spec_mrkx_mrk_autopeak_strInit();
	strfunc_spec_mrkx_mrk_autopeak.init();
	spec_mrkx_mrktoother_strInit();
	strfunc_spec_mrkx_mrktoother.init();
	spec_mrkx_mrktoreceiver_strInit();
	strfunc_spec_mrkx_mrktoreceiver.init();
	spec_mrkx_func_more_back_strInit();
	strfunc_spec_mrkx_func_more_back.init();
}
void mrkx_more1_menuBarUIInit(void)
{
//	spec_mrkx_field_strInit();
//	strfunc_spec_mrkx_field.init();
//	spec_mrkx_mrktoother_strInit();
//	strfunc_spec_mrkx_mrktoother.init();
//	spec_shortline0_strInit();
//	strfunc_spec_shortline0.init();
//	spec_mrkx_func_more1_back_strInit();
//	strfunc_spec_mrkx_func_more1_back.init();
}
static void spec_scale_1dB_strInit(void);
static void spec_scale_2dB_strInit(void);
static void spec_scale_5dB_strInit(void);
static void spec_scale_10dB_strInit(void);
static void spec_scale_15dB_strInit(void);
static void spec_scale_more_strInit(void);
static void spec_scale_back_strInit(void);
static void spec_scale_more_back_strInit(void);
void scale_menuBarUIInit(void)
{
	spec_scale_5dB_strInit();
	strfunc_spec_scale_5dB.init();
	spec_scale_10dB_strInit();
	strfunc_spec_scale_10dB.init();
	spec_scale_15dB_strInit();
	strfunc_spec_scale_15dB.init();
	spec_scale_more_strInit();
	strfunc_spec_scale_more.init();
	spec_scale_back_strInit();
	strfunc_spec_scale_back.init();
}
void scale_more_menuBarUIInit(void)
{
	spec_scale_1dB_strInit();
	strfunc_spec_scale_1dB.init();
	spec_scale_2dB_strInit();
	strfunc_spec_scale_2dB.init();
	spec_shortline0_strInit();
	strfunc_spec_shortline0.init();
	spec_shortline1_strInit();
	strfunc_spec_shortline1.init();
	spec_scale_more_back_strInit();
	strfunc_spec_scale_more_back.init();
}
static void spec_VppdB_1dB_strInit(void);
static void spec_VppdB_2dB_strInit(void);
static void spec_VppdB_5dB_strInit(void);
static void spec_VppdB_8dB_strInit(void);
static void spec_VppdB_10dB_strInit(void);
static void spec_VppdB_15dB_strInit(void);
static void spec_VppdB_20dB_strInit(void);
static void spec_VppdB_more_strInit(void);
static void spec_VppdB_back_strInit(void);
static void spec_VppdB_more_back_strInit(void);
void peak_VppdB_menuBarUIInit(void)
{
	spec_VppdB_1dB_strInit();
	strfunc_spec_VppdB_1dB.init();
	spec_VppdB_2dB_strInit();
	strfunc_spec_VppdB_2dB.init();
	spec_VppdB_5dB_strInit();
	strfunc_spec_VppdB_5dB.init();
	spec_VppdB_more_strInit();
	strfunc_spec_VppdB_more.init();
	spec_VppdB_back_strInit();
	strfunc_spec_VppdB_back.init();
}
void peak_VppdB_more_menuBarUIInit(void)
{
	spec_VppdB_8dB_strInit();
	strfunc_spec_VppdB_8dB.init();
	spec_VppdB_10dB_strInit();
	strfunc_spec_VppdB_10dB.init();
	spec_VppdB_15dB_strInit();
	strfunc_spec_VppdB_15dB.init();
	spec_VppdB_20dB_strInit();
	strfunc_spec_VppdB_20dB.init();
	spec_VppdB_more_back_strInit();
	strfunc_spec_VppdB_more_back.init();
}
static void spec_attamp_attauto_strInit(void);
static void spec_attamp_attmanual_strInit(void);
static void spec_attamp_ampauto_strInit(void);
static void spec_attamp_ampmanual_strInit(void);
static void spec_attamp_back_strInit(void);
void attamp_menuBarUIInit(void)
{
	spec_attamp_attauto_strInit();
	strfunc_spec_attamp_attauto.init();
	spec_attamp_attmanual_strInit();
	strfunc_spec_attamp_attmanual.init();
	spec_attamp_ampauto_strInit();
	strfunc_spec_attamp_ampauto.init();
	spec_attamp_ampmanual_strInit();
	strfunc_spec_attamp_ampmanual.init();
	spec_attamp_back_strInit();
	strfunc_spec_attamp_back.init();
}
static void spec_ampmanual_on_strInit(void);
static void spec_ampmanual_off_strInit(void);
static void spec_ampmanual_40dB_strInit(void);
static void spec_ampmanual_back_strInit(void);
void ampmanual_menuBarUIInit(void)
{
	spec_ampmanual_on_strInit();
	strfunc_spec_ampmanual_on.init();
	spec_ampmanual_off_strInit();
	strfunc_spec_ampmanual_off.init();
	spec_ampmanual_40dB_strInit();
	strfunc_spec_ampmanual_40dB.init();
	spec_shortline2_strInit();
	strfunc_spec_shortline2.init();
	spec_ampmanual_back_strInit();
	strfunc_spec_ampmanual_back.init();
}
static void spec_attmanual_0dB_strInit(void);
static void spec_attmanual_10dB_strInit(void);
static void spec_attmanual_20dB_strInit(void);
static void spec_attmanual_30dB_strInit(void);
static void spec_attmanual_back_strInit(void);
void attmanual_menuBarUIInit(void)
{
	spec_attmanual_0dB_strInit();
	strfunc_spec_attmanual_0dB.init();
	spec_attmanual_10dB_strInit();
	strfunc_spec_attmanual_10dB.init();
	spec_attmanual_20dB_strInit();
	strfunc_spec_attmanual_20dB.init();
	spec_attmanual_30dB_strInit();
	strfunc_spec_attmanual_30dB.init();
	spec_attmanual_back_strInit();
	strfunc_spec_attmanual_back.init();
}

static void spec_refoffset_dB_strInit(void);
static void spec_refoffset_NdB_strInit(void);
static void spec_char_delete_f4_strInit(void);
static void spec_refoffset_back_strInit(void);
void refoffset_menuBarUIInit(void)
{
	spec_refoffset_dB_strInit();
	strfunc_spec_refoffset_dB.init();
	spec_refoffset_NdB_strInit();
	strfunc_spec_refoffset_NdB.init();
	spec_shortline0_strInit();
	strfunc_spec_shortline0.init();
	spec_char_delete_f4_strInit();
	strfunc_spec_char_delete_f4.init();
	spec_refoffset_back_strInit();
	strfunc_spec_refoffset_back.init();

}
static void spec_peakthreshold_dBm_strInit(void);
static void spec_peakthreshold_NdBm_strInit(void);
static void spec_peakthreshold_back_strInit(void);
void peakthreshold_menuBarUIInit(void)
{
	spec_peakthreshold_dBm_strInit();
	strfunc_spec_peakthreshold_dBm.init();
	spec_peakthreshold_NdBm_strInit();
	strfunc_spec_peakthreshold_NdBm.init();
	spec_shortline3_strInit();
	strfunc_spec_shortline3.init();
	spec_char_delete_f4_strInit();
	strfunc_spec_char_delete_f4.init();
	spec_peakthreshold_back_strInit();
	strfunc_spec_peakthreshold_back.init();
}
static void spec_trig_video_dBm_strInit(void);
static void spec_trig_video_NdBm_strInit(void);
static void spec_trig_video_back_strInit(void);
void trig_video_menuBarUIInit(void)
{
	spec_trig_video_dBm_strInit();
	strfunc_spec_trig_video_dBm.init();
	spec_trig_video_NdBm_strInit();
	strfunc_spec_trig_video_NdBm.init();
	spec_shortline3_strInit();
	strfunc_spec_shortline3.init();
	spec_char_delete_f4_strInit();
	strfunc_spec_char_delete_f4.init();
	spec_trig_video_back_strInit();
	strfunc_spec_trig_video_back.init();
}
static void spec_gant_dB_strInit(void);
static void spec_gant_NdB_strInit(void);
static void spec_gant_back_strInit(void);
void gant_menuBarUIInit(void)
{
	spec_gant_dB_strInit();
	strfunc_spec_gant_dB.init();
	spec_gant_NdB_strInit();
	strfunc_spec_gant_NdB.init();
	spec_shortline2_strInit();
	strfunc_spec_shortline2.init();
	spec_char_delete_f4_strInit();
	strfunc_spec_char_delete_f4.init();
	spec_gant_back_strInit();
	strfunc_spec_gant_back.init();
}
/**
 * @brief spec mode: unit menu bar UI strinit
 */
static void spec_unit_dBm_strInit(void);
static void spec_unit_dBuV_strInit(void);
static void spec_unit_dBuA_strInit(void);
static void spec_unit_volt_strInit(void);
static void spec_unit_watt_strInit(void);
static void spec_unit_dBuV_m_strInit(void);
static void spec_unit_dBW_mm_strInit(void);
static void spec_unit_more_strInit(void);
static void spec_unit_back_strInit(void);
static void spec_unit_more_back_strInit(void);
void unit_menuBarUIInit(void)
{
	spec_unit_dBm_strInit();
	strfunc_spec_unit_dBm.init();
	spec_unit_dBuV_strInit();
	strfunc_spec_unit_dBuV.init();
	spec_unit_dBuA_strInit();
	strfunc_spec_unit_dBuA.init();
	spec_unit_more_strInit();
	strfunc_spec_unit_more.init();
	spec_unit_back_strInit();
	strfunc_spec_unit_back.init();
}
void unit_more_menuBarUIInit(void)
{
	spec_unit_volt_strInit();
	strfunc_spec_unit_volt.init();
	spec_unit_watt_strInit();
	strfunc_spec_unit_watt.init();
	spec_unit_dBuV_m_strInit();
	strfunc_spec_unit_dBuV_m.init();
	spec_unit_dBW_mm_strInit();
	strfunc_spec_unit_dBW_mm.init();
	spec_unit_more_back_strInit();
	strfunc_spec_unit_more_back.init();
}
static void spec_reflev_dBm_strInit(void);
static void spec_reflev_NdBm_strInit(void);
static void spec_reflev_back_strInit(void);
void reflev_menuBarUIInit(void)
{
	spec_reflev_dBm_strInit();
	strfunc_spec_reflev_dBm.init();
	spec_reflev_NdBm_strInit();
	strfunc_spec_reflev_NdBm.init();
	spec_shortline0_strInit();
	strfunc_spec_shortline0.init();
	spec_char_delete_f4_strInit();
	strfunc_spec_char_delete_f4.init();
	spec_reflev_back_strInit();
	strfunc_spec_reflev_back.init();
}
static void spec_reflev_V_strInit(void);
static void spec_reflev_mV_strInit(void);
static void spec_reflev_uV_strInit(void);
static void spec_reflev_nV_strInit(void);
void reflev_menuBarUIInit_volt(void)
{
	spec_reflev_V_strInit();
	strfunc_spec_reflev_V.init();
	spec_reflev_mV_strInit();
	strfunc_spec_reflev_mV.init();
	spec_reflev_uV_strInit();
	strfunc_spec_reflev_uV.init();
	spec_reflev_nV_strInit();
	strfunc_spec_reflev_nV.init();
	spec_reflev_back_strInit();
	strfunc_spec_reflev_back.init();
}

static void spec_reflev_mW_strInit(void);
static void spec_reflev_uW_strInit(void);
static void spec_reflev_nW_strInit(void);
static void spec_reflev_pW_strInit(void);
static void spec_reflev_fW_strInit(void);
static void spec_reflev_W_strInit(void);
static void spec_reflev_watt_more_strInit(void);
static void spec_reflev_watt_more_back_strInit(void);
void reflev_menuBarUIInit_watt(void)
{
	spec_reflev_mW_strInit();
	strfunc_spec_reflev_mW.init();
	spec_reflev_uW_strInit();
	strfunc_spec_reflev_uW.init();
	spec_reflev_nW_strInit();
	strfunc_spec_reflev_nW.init();
	spec_reflev_watt_more_strInit();
	strfunc_spec_reflev_watt_more.init();
	spec_reflev_back_strInit();
	strfunc_spec_reflev_back.init();
}
void reflev_menuBarUIInit_watt_more(void)
{
	spec_reflev_pW_strInit();
	strfunc_spec_reflev_pW.init();
	spec_reflev_fW_strInit();
	strfunc_spec_reflev_fW.init();
	spec_reflev_W_strInit();
	strfunc_spec_reflev_W.init();
	spec_shortline0_strInit();
	strfunc_spec_shortline0.init();
	spec_reflev_watt_more_back_strInit();
	strfunc_spec_reflev_watt_more_back.init();
}
/**
 * @brief spec mode: detect menu bar UI strinit
 */
static void spec_detect_apeak_strInit(void);
static void spec_detect_peak_strInit(void);
static void spec_detect_npeak_strInit(void);
static void spec_detect_average_strInit(void);
static void spec_detect_rms_strInit(void);
static void spec_detect_sample_strInit(void);
static void spec_detect_more_strInit(void);
static void spec_detect_back_strInit(void);
static void spec_detect_more_back_strInit(void);
void detect_menuBarUIInit(void)
{
	spec_detect_apeak_strInit();
	strfunc_spec_detect_apeak.init();
	spec_detect_peak_strInit();
	strfunc_spec_detect_peak.init();
	spec_detect_npeak_strInit();
	strfunc_spec_detect_npeak.init();
	spec_detect_more_strInit();
	strfunc_spec_detect_more.init();
	spec_detect_back_strInit();
	strfunc_spec_detect_back.init();
}
static void spec_detect_more_strInit(void);
void detect_more_menuBarUIInit(void)
{
	spec_detect_average_strInit();
	strfunc_spec_detect_average.init();
	spec_detect_rms_strInit();
	strfunc_spec_detect_rms.init();
	spec_detect_sample_strInit();
	strfunc_spec_detect_sample.init();
	spec_shortline1_strInit();
	strfunc_spec_shortline1.init();
	spec_detect_more_back_strInit();
	strfunc_spec_detect_more_back.init();
}

static void spec_trig_video_strInit(void);
static void spec_trig_ifpower_strInit(void);
static void spec_trig_freerun_strInit(void);
static void spec_trig_back_strInit(void);
void trig_menuBarUIInit(void)
{
	spec_trig_video_strInit();
	strfunc_spec_trig_video.init();
	spec_trig_ifpower_strInit();
	strfunc_spec_trig_ifpower.init();
	spec_trig_freerun_strInit();
	strfunc_spec_trig_freerun.init();
	spec_shortline1_strInit();
	strfunc_spec_shortline1.init();
	spec_trig_back_strInit();
	strfunc_spec_trig_back.init();
}

/**
 * @brief spec mode: sweep menu bar UI strinit
 */
static void spec_sweep_manual_strInit(void);
static void spec_sweep_auto_strInit(void);
static void spec_sweep_continue_strInit(void);
static void spec_sweep_single_strInit(void);
static void spec_sweep_back_strInit(void);
void sweep_menuBarUIInit(void)
{
	spec_sweep_auto_strInit();
	strfunc_spec_sweep_auto.init();
	spec_sweep_manual_strInit();
	strfunc_spec_sweep_manual.init();

	spec_sweep_continue_strInit();
	strfunc_spec_sweep_continue.init();
	spec_sweep_single_strInit();
	strfunc_spec_sweep_single.init();
	spec_sweep_back_strInit();
	strfunc_spec_sweep_back.init();
}
static void spec_rbw_manual_strInit(void);
static void spec_rbw_auto_strInit(void);
static void spec_vbw_manual_strInit(void);
static void spec_vbw_auto_strInit(void);
static void spec_bw_back_strInit(void);
void bw_menuBarUIInit(void)
{
	spec_rbw_auto_strInit();
	strfunc_spec_bw_rbwauto.init();
	spec_rbw_manual_strInit();
	strfunc_spec_bw_rbwmanual.init();
	spec_vbw_manual_strInit();
	strfunc_spec_bw_vbwmanual.init();
	spec_vbw_auto_strInit();
	strfunc_spec_bw_vbwauto.init();
	spec_bw_back_strInit();
	strfunc_spec_bw_back.init();
}

/**
 * @brief spec mode: detect menu bar UI strinit
 */
static void spec_field_strInit(void);
static void spec_obw_strInit(void);
static void spec_chpower_strInit(void);
static void spec_acpr_strInit(void);
//static void spec_meas_portswitch_strInit(void);
void meas_menuBarUIInit(void)
{
	spec_field_strInit();
	strfunc_spec_field.init();
	spec_obw_strInit();
	strfunc_spec_obw.init();
	spec_chpower_strInit();
	strfunc_spec_chpower.init();
	spec_acpr_strInit();
	strfunc_spec_acpr.init();
}
static void spec_field_gant_strInit(void);
void config_menuBarUIInit(void)
{
	spec_detect_strInit();
	strfunc_spec_detect.init();
	spec_unit_strInit();
	strfunc_spec_unit.init();
	spec_field_gant_strInit();
	strfunc_spec_field_gant.init();
	spec_shortline4_strInit();
	strfunc_spec_shortline4.init();
	spec_menu_more2_strInit();
	strfunc_spec_menu_more2.init();
}
static void spec_field_field1_strInit(void);
static void spec_field_field2_strInit(void);
static void spec_field_more_strInit(void);
static void spec_field_back_strInit(void);
void field_menuBarUIInit(void)
{
	spec_field_field1_strInit();
	strfunc_spec_field_field1.init();
	spec_field_field2_strInit();
	strfunc_spec_field_field2.init();
	spec_field_more_strInit();
	strfunc_spec_field_more.init();
	spec_field_gant_strInit();
	strfunc_spec_field_gant.init();
	spec_field_back_strInit();
	strfunc_spec_field_back.init();
}
static void spec_field_field3_strInit(void);
static void spec_field_field4_strInit(void);
static void spec_field_alloff_strInit(void);
static void spec_field_moreback_strInit(void);
void field_more_menuBarUIInit(void)
{
	spec_field_field3_strInit();
	strfunc_spec_field_field3.init();
	spec_field_field4_strInit();
	strfunc_spec_field_field4.init();
	spec_field_alloff_strInit();
	strfunc_spec_field_alloff.init();
	spec_shortline0_strInit();
	strfunc_spec_shortline0.init();
	spec_field_moreback_strInit();
	strfunc_spec_field_moreback.init();
}
static void spec_peakrecord_onoff_strInit(void);
static void spec_peakrecord_hidden_strInit(void);
static void spec_peakrecord_toreceiver_strInit(void);
static void spec_peakrecord_more_strInit(void);
static void spec_peakrecord_clear_strInit(void);
static void spec_peakrecord_peakset_strInit(void);
static void spec_peakrecord_listsave_strInit(void);
static void spec_peakrecord_listread_strInit(void);
static void spec_peakrecord_more_back_strInit(void);
void peakrecord_menuBarUIInit(void)
{
	spec_peakrecord_onoff_strInit();
	strfunc_spec_peakrecord_onoff.init();
	spec_peakrecord_peakset_strInit();
	strfunc_spec_peakrecord_peakset.init();
	spec_peakrecord_more_strInit();
	strfunc_spec_peakrecord_more.init();
//	spec_peakrecord_back_strInit();
//	strfunc_spec_peakrecord_back.init();
	spec_peakrecord_clear_strInit();
	strfunc_spec_peakrecord_clear.init();
}

static void spec_peakrecord_clearSure_strInit(void);
static void spec_peakrecord_clearN2_strInit(void);
static void spec_peakrecord_clearN3_strInit(void);
static void spec_peakrecord_clearN4_strInit(void);
static void spec_peakrecord_clearBack_strInit(void);
void peakrecord_clear_menuBarUIInit(void)
{
	spec_peakrecord_clearSure_strInit();
	strfunc_spec_peakrecord_clearSure.init();
	spec_peakrecord_clearN2_strInit();
	strfunc_spec_peakrecord_clearN2.init();
	spec_peakrecord_clearN3_strInit();
	strfunc_spec_peakrecord_clearN3.init();
	spec_peakrecord_clearN4_strInit();
	strfunc_spec_peakrecord_clearN4.init();
	spec_peakrecord_clearBack_strInit();
	strfunc_spec_peakrecord_clearBack.init();
}

void peakrecord_more_menuBarUIInit(void)
{
	spec_peakrecord_hidden_strInit();
	strfunc_spec_peakrecord_hidden.init();
	spec_peakrecord_toreceiver_strInit();
	strfunc_spec_peakrecord_toreceiver.init();
	spec_peakrecord_listsave_strInit();
	strfunc_spec_peakrecord_listsave.init();
	spec_peakrecord_listread_strInit();
	strfunc_spec_peakrecord_listread.init();
	spec_peakrecord_more_back_strInit();
	strfunc_spec_peakrecord_more_back.init();
}
static void spec_peakset_freqgap_strInit(void);
static void spec_peakset_VppdB_strInit(void);
static void spec_peakset_occufilter_strInit(void);
static void spec_peakset_threshold_strInit(void);
static void spec_peakset_more_strInit(void);
static void spec_peakset_back_strInit(void);
void peakset_menuBarUIInit(void)
{
	spec_peakset_freqgap_strInit();
	strfunc_spec_peakset_freqgap.init();
	spec_peakset_threshold_strInit();
	strfunc_spec_peakset_threshold.init();
	spec_peakset_occufilter_strInit();
	strfunc_spec_peakset_occufilter.init();
	spec_peakset_more_strInit();
	strfunc_spec_peakset_more.init();
//	spec_shortline2_strInit();
//	strfunc_spec_shortline2.init();
	spec_peakset_back_strInit();
	strfunc_spec_peakset_back.init();
}
static void spec_peakset_freqround_strInit(void);
static void spec_peakset_submore_strInit(void);
static void spec_peakset_submore1_strInit(void);
static void spec_peakset_more_back_strInit(void);
void peakset_more_menuBarUIInit(void)
{
	spec_peakset_VppdB_strInit();
	strfunc_spec_peakset_VppdB.init();
	spec_peakset_freqround_strInit();
	strfunc_spec_peakset_freqround.init();
	spec_peakset_submore_strInit();
	strfunc_spec_peakset_submore.init();
	spec_peakset_submore1_strInit();
	strfunc_spec_peakset_submore1.init();
	spec_peakset_more_back_strInit();
	strfunc_spec_peakset_more_back.init();
}
static void spec_occufilter_filtermid_strInit(void);
static void spec_occufilter_filterside_strInit(void);
static void spec_occufilter_highoccuset_strInit(void);
static void spec_occufilter_lowoccuset_strInit(void);
static void spec_occufilter_back_strInit(void);
void occufilter_menuBarUIInit(void)
{
	spec_occufilter_filtermid_strInit();
	strfunc_spec_occufilter_filtermid.init();
	spec_occufilter_filterside_strInit();
	strfunc_spec_occufilter_filterside.init();
	spec_occufilter_highoccuset_strInit();
	strfunc_spec_occufilter_highoccuset.init();
	spec_occufilter_lowoccuset_strInit();
	strfunc_spec_occufilter_lowoccuset.init();
	spec_occufilter_back_strInit();
	strfunc_spec_occufilter_back.init();
}
static void spec_freqround_on_off_strInit(void);
static void spec_freqround_startfreq_strInit(void);
static void spec_freqround_freqspace_strInit(void);
static void spec_freqround_f4_strInit(void);
static void spec_freqround_back_strInit(void);
void freqround_menuBarUIInit(void)
{
	spec_freqround_on_off_strInit();
	strfunc_spec_freqround_on_off.init();
	spec_freqround_startfreq_strInit();
	strfunc_spec_freqround_startfreq.init();
	spec_freqround_freqspace_strInit();
	strfunc_spec_freqround_freqspace.init();
	spec_freqround_f4_strInit();
	strfunc_spec_freqround_f4.init();
	spec_freqround_back_strInit();
	strfunc_spec_freqround_back.init();
}
static void spec_peak_toreceiver_confirm_strInit(void);
static void spec_peak_toreceiver_no1_strInit(void);
static void spec_peak_toreceiver_no2_strInit(void);
static void spec_peak_toreceiver_no3_strInit(void);
static void spec_peak_toreceiver_back_strInit(void);
void peak_toreceiver_menuBarUIInit(void)
{
	spec_peak_toreceiver_confirm_strInit();
	strfunc_spec_peak_toreceiver_confirm.init();
	spec_peak_toreceiver_no1_strInit();
	strfunc_spec_peak_toreceiver_no1.init();
	spec_peak_toreceiver_no2_strInit();
	strfunc_spec_peak_toreceiver_no2.init();
	spec_peak_toreceiver_no3_strInit();
	strfunc_spec_peak_toreceiver_no3.init();
	spec_peak_toreceiver_back_strInit();
	strfunc_spec_peak_toreceiver_back.init();
}
static void spec_peak_readlist_confirm_strInit(void);
static void spec_peak_readlist_no1_strInit(void);
static void spec_peak_readlist_no2_strInit(void);
static void spec_peak_readlist_no3_strInit(void);
static void spec_peak_readlist_back_strInit(void);
void peak_readlist_menuBarUIInit(void)
{
	spec_peak_readlist_confirm_strInit();
	strfunc_spec_peak_readlist_confirm.init();
	spec_peak_readlist_no1_strInit();
	strfunc_spec_peak_readlist_no1.init();
	spec_peak_readlist_no2_strInit();
	strfunc_spec_peak_readlist_no2.init();
	spec_peak_readlist_no3_strInit();
	strfunc_spec_peak_readlist_no3.init();
	spec_peak_readlist_back_strInit();
	strfunc_spec_peak_readlist_back.init();
}
//----------------------------------------------------
#include<pthread.h>
#include <unistd.h>
pthread_t pthid1,pthid2;

static bool spec_ui_deinit_other(void *none)
{
	extern pthread_mutex_t mutex1;
	extern uint8_t suspend_flag;
	itf_set_spec_displaybuffer_onoff(false);
	suspend_flag = 1;
	spec_param_save();
	non_firstboot_flag = 1;

	if(b_spec_zero_span_enable == true)
		into_or_exit_spec_zero_span(false);

	void *res;

#if __SIZEOF_POINTER__ != 8 //64位操作系统. 如果等于4->32位
	if(pthread_cancel(pthid2))
	{
		perror("can not cancel rx sweep thread2!");
		return false;
	}


	if(pthread_join(pthid2, &res))
	{
		perror("can not join rx sweep thread2!");
	}
	else
	{
		pthread_mutex_unlock(&mutex1);
	}
//#define SPEC_DEBUG
#else
		extern bool exit_spec_pthread_getfunc_flag;
		exit_spec_pthread_getfunc_flag = true;
#endif


	if(pthread_cancel(pthid1))
	{
		perror("can not cancel rx sweep thread1!");
		return false;
	}
	if(pthread_join(pthid1, &res))
	{
		perror("can not join rx sweep thread1!");
	}
	centerspan_setting_fault_handler();
	extern void clear_ini_success_flag(void);
	clear_ini_success_flag();
	return true;
}
static void app_spec_enter_non_first(void *param)
{
	int app_spec_enter(void *parameter);
	app_spec_enter(NULL);
}

static void spec_mode_func_press_fisrt(struct list_head **par)
{
	centerspan_setting_fault_handler();
	*par = str_spec_menuBar.pstr_menuHead;
}
static void spec_mode_func_press_second(void *par)
{

}
static void spec_mode_func_press_third(void *par)
{

}


static void spec_menubar_background_color_init(void)
{
	 str_bw_rbwmanual_Menu.background_color_index = 2;
	 str_bw_vbwauto_Menu.background_color_index = 0;
	 str_sweep_auto_Menu.background_color_index = 5;
	 str_sweep_continue_Menu.background_color_index = 4;
	 str_detect_apeak_Menu.background_color_index = 4;
	 str_scale_10dB_Menu.background_color_index = 4;
	 str_attamp_attauto_Menu.background_color_index = 5;
	 str_attamp_ampauto_Menu.background_color_index = 5;
	 str_ampmanual_on_Menu.background_color_index = 2;
	 str_trig_freerun_Menu.background_color_index = 4;
	 str_VppdB_10dB_Menu.background_color_index = 4;
}
static void spec_menubar_background_color_update(void)
{
	switch(spec_unit)
	{
		case 1:	str_unit_dBm_Menu.background_color_index = 4;	break;
		case 2:	str_unit_dBuV_Menu.background_color_index = 4; break;
		case 3:	str_unit_dBuA_Menu.background_color_index = 4; break;
		case 4:	str_unit_volt_Menu.background_color_index = 4; break;
		case 5:	str_unit_watt_Menu.background_color_index = 4; break;
		case 6:	str_unit_dBuV_m_Menu.background_color_index = 4; break;
		case 7:	str_unit_dBW_mm_Menu.background_color_index = 4; break;
		default: str_unit_dBm_Menu.background_color_index = 4; break;
	}
	switch(spec_detect)
	{
		case SPEC_APEAK:	str_detect_apeak_Menu.background_color_index = 4;	break;
		case SPEC_PEAK:	str_detect_peak_Menu.background_color_index = 4; break;
		case SPEC_NPEAK:	str_detect_npeak_Menu.background_color_index = 4; break;
		case SPEC_AVERAGE:	str_detect_average_Menu.background_color_index = 4; break;
		case SPEC_RMS:	str_detect_rms_Menu.background_color_index = 4; break;
		case SPEC_SAMPLE:	str_detect_sample_Menu.background_color_index = 4; break;
		default: str_detect_apeak_Menu.background_color_index = 4; break;
	}
	switch((int)spec_dBdiv)
	{
		case 1:str_scale_1dB_Menu.background_color_index = 4; break;
		case 2:str_scale_2dB_Menu.background_color_index = 4; break;
		case 5:str_scale_5dB_Menu.background_color_index = 4; break;
		case 10:str_scale_10dB_Menu.background_color_index = 4; break;
		case 15:str_scale_15dB_Menu.background_color_index = 4; break;
		default:str_scale_10dB_Menu.background_color_index = 4; break;
	}
	switch(spec_trigger_mode)
	{
		case 1:	str_trig_freerun_Menu.background_color_index = 4;	break;
		case 2:	str_trig_video_Menu.background_color_index = 4; break;
		case 3:	str_trig_ifpower_Menu.background_color_index = 4; break;
		default: str_trig_freerun_Menu.background_color_index = 4; break;
	}
	if(spec_rbw_is_manual == true)
	{
		str_bw_rbwmanual_Menu.background_color_index = 2;
	}
	else
	{
		str_bw_rbwauto_Menu.background_color_index = 5;
	}
//	 str_bw_vbwauto_Menu.background_color_index = 4;
	 if(b_spec_sweep_time_manual == true)
	{
		 str_sweep_manual_Menu.background_color_index = 2;
	}
	else
	{
		str_sweep_auto_Menu.background_color_index = 5;
	}
	 if(b_spec_sweep_single == true)
	 {
		 str_sweep_single_Menu.background_color_index = 4;
	 }
	 else
	 {
		 str_sweep_continue_Menu.background_color_index = 4;
	 }
	if(b_spec_att_auto == true)
		str_attamp_attauto_Menu.background_color_index = 5;
	else
		str_attamp_attmanual_Menu.background_color_index = 2;
	if(b_spec_amp_auto == true)//	 && spec_port == PORT1	not differentiate port
		str_attamp_ampauto_Menu.background_color_index = 5;
	else
		str_attamp_ampmanual_Menu.background_color_index = 2;
	if(spec_preamp == 1)
		str_ampmanual_on_Menu.background_color_index = 2;
	else if(spec_preamp == 2)
		str_ampmanual_off_Menu.background_color_index = 2;
	else
		str_ampmanual_40dB_Menu.background_color_index = 2;
//	if(b_spec_mrk_autopeak_enable[marker_cnt] == true)
//		str_mrkx_mrk_autopeak_Menu.background_color_index = 4;
	if(b_spec_zero_span_enable == true)
		str_span_zero_Menu.background_color_index = 4;
	else
	{
//		if(spec_trigger_mode == SPEC_IFPOWER)
//		{
//			str_trig_ifpower_Menu.background_color_index = 0;
//			str_trig_freerun_Menu.background_color_index = 4;
//			spec_trig_freerun_func();
//		}
	}
	switch((uint8_t)(peak_VppdB+0.1))
	{
		case 6:	str_VppdB_6dB_Menu.background_color_index = 4;break;
		case 10:	str_VppdB_10dB_Menu.background_color_index = 4;break;
		case 15:	str_VppdB_15dB_Menu.background_color_index = 4;break;
		case 20:	str_VppdB_20dB_Menu.background_color_index = 4;break;
		case 25:	str_VppdB_25dB_Menu.background_color_index = 4;break;
		case 30:	str_VppdB_30dB_Menu.background_color_index = 4;break;
		case 35:	str_VppdB_35dB_Menu.background_color_index = 4;break;
		default:	str_VppdB_6dB_Menu.background_color_index = 4;break;
	}

}

void spec_parameter_update_from_inifile(void)
{
	spec_ref_offset_volt = pow(SPEC_REF_OFFSET_VOLT_STEP,spec_ref_offset_dB);	//calculate linear offset for voltage
	spec_ref_offset_watt = pow(SPEC_REF_OFFSET_WATT_STEP,spec_ref_offset_dB);//calculate linear offset for watt
}

static void spec_recovery_runstop(void)
{
	if(spec_run_flag == RUN)
	{
		int run = 1;
		runstopfun(&run);
	}
	else
	{
		int run = 0;
		runstopfun(&run);
	}
}

static void spec_get_max_freq_range(void)
{	
//	spec_port1_freq_max = 5000000000;
//	spec_port2_freq_max = 10000000000;
	spec_port1_freq_max = (int64_t)(KC908FreqRange.RX_PORT1_MAXFREQ * 1000000);
	spec_port2_freq_max = (int64_t)(KC908FreqRange.RX_PORT2_MAXFREQ * 1000000);
}
void spec_param_load_poweron(void)
{
	spec_get_max_freq_range();
	if(spec_param_load() == true)
	{
		spec_menubar_background_color_update();
		spec_parameter_update_from_inifile();
		debug("***spec_param_load success***\n");
	}
	else
	{
		spec_menubar_background_color_init();
		semi_transp_step_win.button_index = 0;
		debug("***spec_param_load failed***\n");
//		statueBar_warn_Set_real("ini load failed",SPEC_WARN_TIME);
	}
}


#define KCSDR_RT_THREAD_MAXIMUM_PRIO    (99 - 50)

static pthread_attr_t rt_thread_cfg(uint8_t u8_prio)
{
    struct sched_param str_param;
    pthread_attr_t  attr;

    pthread_attr_init(&attr);
    str_param.sched_priority = u8_prio;
    pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
    pthread_attr_setschedparam(&attr, &str_param);
    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);


    return attr;
}
/**
 * @brief spec mode: initial UI area except menu bar
 */
void spec_appUI_dispInit(void)
{
	extern UI_STATUS CUR_UI_STATUS;
	extern str_delresapp delresappfun;

	if(delresappfun.delappfun != NULL)
	{
		delresappfun.delappfun(NULL);
		delresappfun.delappfun = NULL;
	}
	CUR_UI_STATUS = SPECTRUM;
	spec_ui_deinit_local(NULL);
	spec_param_bound_check();
	init_spec_port_status();
	spec_reflev_maxmin_update();

	spec_key_isnew = itf_GetKey_isNew_flag();

//	semi_transp_step_win.button_index = 10;	//POR:SPAN/10

	/*Create a style for the app_father_obj_lab*/
	static lv_style_t style;

	if(app_father_obj_lab == NULL)
	{
		app_father_obj_lab =lv_obj_create(lv_scr_act(), NULL);
		lv_obj_set_size(app_father_obj_lab, 800, 420);
		lv_obj_set_pos(app_father_obj_lab,0,30);

		lv_style_copy(&style, &lv_style_plain);
		style.body.shadow.width = 1;
		style.body.main_color = LV_COLOR_BLACK;
		style.body.grad_color = LV_COLOR_BLACK;
		style.body.shadow.color = LV_COLOR_GRAY;
		style.body.border.opa = 100;
		style.line.opa = 100;
		style.line.width = 1;
		lv_obj_set_style(app_father_obj_lab,&style);
		debug("create app_father_obj_lab\n");
	}
	/*Create a style for the chart*/
	static lv_style_t style_chart;
	if(spec_chart == NULL)
	{
		lv_style_copy(&style_chart,&style);
		spec_chart = lv_chart_create(app_father_obj_lab, NULL);
		lv_obj_set_size(spec_chart, CHART_WIDTH, CHART_HEIGHT);	//spec_chart_height
		style_chart.line.opa = LV_OPA_70;
		style_chart.line.color = LV_COLOR_GRAY;
	//	style_chart.body.shadow.width = 3;
	//	style_chart.body.shadow.type = LV_SHADOW_BOTTOM;
		style_chart.body.border.opa = LV_OPA_100;
		style_chart.body.border.width = 1;	// border width
		style_chart.body.border.color = LV_COLOR_SILVER;//border color
//		style_chart.image.opa = LV_OPA_50;
		lv_obj_set_style(spec_chart, &style_chart);
		lv_obj_align(spec_chart, NULL, LV_ALIGN_CENTER, CHART_XPOS_CENTER_OFFSET, 0);	//LV_ALIGN_IN_TOP_RIGHT LV_ALIGN_CENTER
		lv_chart_set_type(spec_chart,  LV_CHART_TYPE_LINE);   /*Show lines and points too*/
		lv_chart_set_series_opa(spec_chart, LV_OPA_100);                            /*Opacity of the data series*/
		lv_chart_set_series_width(spec_chart, 1);                                  /*Line width and point radious*/
		lv_chart_set_isNeed_label(spec_chart,true);
		lv_chart_set_div_line_count(spec_chart,CHART_HDIV_LINES,9);								/* hdiv:7 lines, vdiv:9 lines */
		lv_chart_set_series_darking(spec_chart,LV_OPA_100);
		lv_chart_set_point_count(spec_chart,DB_CHART_WIDTH);
		debug("create chart \n");
	}
	lv_chart_set_range(spec_chart, spec_reflev - spec_dBdiv*(CHART_HDIV_LINES + 1), spec_reflev);
	debug("lv_chart_set_range \n");

	extern list_trace_array * trace_array_list_head;
	extern list_trace_array * trace_list_poll;
	extern plot_arrayStr * str_plot_array;
	extern plot_arrayStr * p_mrk_plot_array[4];
	if(str_plot_array == NULL)
	{
//		str_plot_array = (plot_arrayStr *)malloc(sizeof(plot_arrayStr));
		str_plot_array = (plot_arrayStr *)calloc(1,sizeof(plot_arrayStr));
		p_mrk_plot_array[0] = (plot_arrayStr *)calloc(1,sizeof(plot_arrayStr));
		p_mrk_plot_array[1] = (plot_arrayStr *)calloc(1,sizeof(plot_arrayStr));
		p_mrk_plot_array[2] = (plot_arrayStr *)calloc(1,sizeof(plot_arrayStr));
		p_mrk_plot_array[3] = (plot_arrayStr *)calloc(1,sizeof(plot_arrayStr));
		if(str_plot_array == NULL)	return;
//		debug("str_plot_array = %p\n",str_plot_array);
		//p_mrk_plot_array[0] = str_plot_array; p_mrk_plot_array[1] = str_plot_array; p_mrk_plot_array[2] = str_plot_array; p_mrk_plot_array[3] = str_plot_array;
	}
	else
	{
//		memset(str_plot_array, 0, sizeof(str_plot_array->amp));
	}

	if(trace_array_list_head == NULL)
	{
		trace_array_list_head = create_trace_array_list(str_plot_array);
		trace_list_poll = trace_array_list_head;
//		debug("head->array = %p\n",trace_array_list_head->p_trace_plot_array);
	}
	spec_init_add_all_series();

	extern char * backup_text;
	if(backup_text == NULL)
		backup_text =(char *)malloc(20);
	spec_init_scale_ruler(spec_reflev,spec_dBdiv,spec_chart);
	//		debug("spec_init_scale_ruler \n");
	init_center_span_paramBar();
	debug("init_bottom_paramBar \n");
	init_bottom_paramBar();
	init_top_paramBar();
	debug("init_top_paramBar \n");
	init_in_chart_paramBar();
	debug("init_inchart_paramBar \n");
	org_array_alloc_init();
	debug("org_array_alloc_init \n");

	extern uint8_t spec_invalid_data_flag;
	spec_invalid_data_flag = 1;
	peak_start_jump_flag = 0;
	srpthread_init();

    pthread_attr_t  attr;
#if __SIZEOF_POINTER__ == 8 //64位操作系统. 如果等于4->32位
		extern bool exit_spec_pthread_getfunc_flag;
		exit_spec_pthread_getfunc_flag = false;
#endif
    attr = rt_thread_cfg(KCSDR_RT_THREAD_MAXIMUM_PRIO - 5);
	if( pthread_create(&pthid2,&attr,spec_pthread_getfunc,NULL) != 0 )
	{

		debug("thread create failed\n");
	}
	usleep(10000);	//waiting for clear bufffer's invalid data.
	if( pthread_create(&pthid1,NULL,spec_pthread_calfunc,NULL) != 0 )
	{
		debug("thread create failed\n");
	}
	debug("srpthread_init \n");

	delresappfun.delappfun = spec_ui_deinit_other;
	delresappfun.restorefun = app_spec_enter_non_first;

	userrunmode(cp_spec[str_lan_theme.en_lan][APP_SPEC_NAME]);

	//just for initial ****_menu listhead
	void spec_field_enterInit(void);
	spec_freq_span_enterInit();
	spec_bw_sweep_enterInit();
	bw_menuBarUIInit();
	bw_menuBar_listInit();
	sweep_menuBarUIInit();
	sweep_menuBar_listInit();
	trig_menuBarUIInit();
	trig_menuBar_listInit();
	span_menuBarUIInit();
	span_menuBar_listInit();
	attmanual_menuBarUIInit();
	attmanual_menuBar_listInit();
	attamp_menuBarUIInit();
	attamp_menuBar_listInit();
	spec_field_enterInit();
	//initial into marker menu
	marker_menuBarUIInit();
	marker_menuBar_listInit();
	spec_init_marker_atleast_one();
	spec_init_edit_obj_bg_color();
	strfunc_menuBar.changeHead(str_spec_menuBar.pstr_menuHead->next, MENU_LEV2);

	mode_function.press_first = spec_mode_func_press_fisrt;
	mode_function.press_second = spec_mode_func_press_second;
	mode_function.press_third = spec_mode_func_press_third;

	init_dotted_line_all();
	peak_record_table_create();
	spec_recovery_runstop();

	spec_poweron_unit_init_func();
}

//****freq/span's submenu*************
//----center softkey:init and func
void spec_center_edit_enterInit(void)
{
	center_menuBarUIInit();
	center_menuBar_listInit();
}
static void spec_center_enterInit(void)
{
	centerspan_setting_fault_handler();
	cs_ss_switch_func(1);
	into_freq_text_step();
	spec_center_step_menu_enterInit(0);
}
static int spec_center_enter(void *parameter)
{
	spec_center_enterInit();
	debug("center down\n");
	return 0;
}
static void spec_center_menuInit(void)
{
	str_center_Menu.func = spec_center_enter;
	str_center_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_center_Menu.pi8_text = cp_center[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_center_init(void)
{
	spec_center_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_getModeMenu(void)
{
	return &str_center_Menu;
}
static void spec_center_strInit(void)
{
	strfunc_spec_center.init = spec_center_init;
	strfunc_spec_center.getModeMenu = spec_center_getModeMenu;
}
//----center softkey:the end of
//----span softkey:init and func
void spec_span_edit_enterInit(void)
{
	span_unit_menuBarUIInit();
	center_menuBar_listInit();
}
void spec_span_enterInit(void)
{
	centerspan_setting_fault_handler();
	span_menuBarUIInit();
	span_menuBar_listInit();
	cs_ss_switch_func(1);
	into_span_text_step();
}
static int spec_span_enter(void *parameter)
{
	spec_span_enterInit();
	debug("span down\n");
	return 0;
}
static void spec_span_menuInit(void)
{
//	extern uint8_t spec_cs_ss_flag;
	str_span_Menu.func = spec_span_enter;
	str_span_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
//	if(spec_cs_ss_flag == 0)
		str_span_Menu.pi8_text = cp_span[str_lan_theme.en_lan][APP_SPEC_NAME];
//	else
//		str_span_Menu.pi8_text = cp_stop[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_span_init(void)
{
	spec_span_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_span_getModeMenu(void)
{
	return &str_span_Menu;
}
void spec_span_strInit(void)
{
	strfunc_spec_span.init = spec_span_init;
	strfunc_spec_span.getModeMenu = spec_span_getModeMenu;
}
//----span softkey:the end of
//----start softkey:init and func
static void spec_start_enterInit(void)
{
	centerspan_setting_fault_handler();
	cs_ss_switch_func(0);
	into_freq_text_step();
	spec_center_step_menu_enterInit(2);
}
static int spec_start_enter(void *parameter)
{
	spec_start_enterInit();
	debug("center/span down\n");
	return 0;
}
static void spec_start_menuInit(void)
{
	str_start_Menu.func = spec_start_enter;
	str_start_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_start_Menu.pi8_text = cp_start[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_start_init(void)
{
	spec_start_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_start_getModeMenu(void)
{
	return &str_start_Menu;
}
static void spec_start_strInit(void)
{
	strfunc_spec_start.init = spec_start_init;
	strfunc_spec_start.getModeMenu = spec_start_getModeMenu;
}
//----start softkey:the end of
//----stop softkey:init and func
void spec_stop_enterInit(void)
{
	centerspan_setting_fault_handler();
	cs_ss_switch_func(0);
	into_span_text_step();
	spec_center_step_menu_enterInit(3);
}
static int spec_stop_enter(void *parameter)
{
	spec_stop_enterInit();
	debug("stop down\n");
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_stop_menuInit(void)
{
	str_stop_Menu.func = spec_stop_enter;
	str_stop_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_stop_Menu.pi8_text = cp_stop[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_stop_init(void)
{
	spec_stop_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_stop_getModeMenu(void)
{
	return &str_stop_Menu;
}
static void spec_stop_strInit(void)
{
	strfunc_spec_stop.init = spec_stop_init;
	strfunc_spec_stop.getModeMenu = spec_stop_getModeMenu;
}
//----stop softkey:the end of
void spec_center_step_menu_enterInit(uint8_t step_flag)
{
	backup_spec_edit_flag = spec_edit_flag;
	str_spec_backup_menuHead = get_str_menubar_menuhead();
	spec_step_flag = step_flag;
	spec_center_step_menuBarUIInit();
	spec_center_step_menuBar_listInit();
	debug("spec_step_flag= %d\n",spec_step_flag);
}
//----cetner_step_mult10 softkey:init and func
static void spec_cetner_step_mult10_enterInit(void)
{
	spec_center_step_mult10_func();
}
static int spec_cetner_step_mult10_enter(void *parameter)
{
	spec_cetner_step_mult10_enterInit();
	debug("cetner_step_mult10 down\n");
	return 0;
}
static void spec_cetner_step_mult10_menuInit(void)
{
	str_center_step_mult10_Menu.func = spec_cetner_step_mult10_enter;
	str_center_step_mult10_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_center_step_mult10_Menu.pi8_text = cp_mult10[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_cetner_step_mult10_init(void)
{
	spec_cetner_step_mult10_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_cetner_step_mult10_getModeMenu(void)
{
	return &str_center_step_mult10_Menu;
}
static void spec_center_step_mult10_strInit(void)
{
	strfunc_spec_center_step_mult10.init = spec_cetner_step_mult10_init;
	strfunc_spec_center_step_mult10.getModeMenu = spec_cetner_step_mult10_getModeMenu;
}
//----cetner_step_mult10 softkey:the end of
//----step_div10 softkey:init and func
static void spec_cetner_step_div10_enterInit(void)
{
	spec_center_step_div10_func();
}
static int spec_cetner_step_div10_enter(void *parameter)
{
	spec_cetner_step_div10_enterInit();
	debug("cetner_step_div10 down\n");
	return 0;
}
static void spec_cetner_step_div10_menuInit(void)
{
	str_center_step_div10_Menu.func = spec_cetner_step_div10_enter;
	str_center_step_div10_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_center_step_div10_Menu.pi8_text = cp_div10[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_cetner_step_div10_init(void)
{
	spec_cetner_step_div10_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_cetner_step_div10_getModeMenu(void)
{
	return &str_center_step_div10_Menu;
}
static void spec_center_step_div10_strInit(void)
{
	strfunc_spec_center_step_div10.init = spec_cetner_step_div10_init;
	strfunc_spec_center_step_div10.getModeMenu = spec_cetner_step_div10_getModeMenu;
}
//----center_step_div10 softkey:the end of
//----centerstep_step softkey:init and func
static void spec_center_step_enterInit(void)
{
	spec_center_step_sub_menuBarUIInit();
	spec_center_step_sub_menuBar_listInit();
	if(spec_step_flag == 0)
	{
		if(b_spec_step_center_div10 == 1)
		{
			str_step_sub_center_10_Menu.background_color_index = 4;
			str_step_sub_center_20_Menu.background_color_index = 0;
			str_step_sub_center_50_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 0;
			spec_step_sub_center_10_func(1);
		}
		else if(b_spec_step_center_div10 == 2)
		{
			str_step_sub_center_20_Menu.background_color_index = 4;
			str_step_sub_center_10_Menu.background_color_index = 0;
			str_step_sub_center_50_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 0;
			spec_step_sub_center_10_func(2);
		}
		else if(b_spec_step_center_div10 == 3)
		{
			str_step_sub_center_50_Menu.background_color_index = 4;
			str_step_sub_center_20_Menu.background_color_index = 0;
			str_step_sub_center_10_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 0;
			spec_step_sub_center_10_func(3);
		}
		else
		{
			str_step_sub_center_10_Menu.background_color_index = 0;
			str_step_sub_center_20_Menu.background_color_index = 0;
			str_step_sub_center_50_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 4;
			spec_step_sub_center_custom_func();
		}
	}
	else if(spec_step_flag == 1)
	{
		if(b_spec_step_span_div10 == 1)
		{
			str_step_sub_center_10_Menu.background_color_index = 4;
			str_step_sub_center_20_Menu.background_color_index = 0;
			str_step_sub_center_50_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 0;
			spec_step_sub_center_10_func(1);
		}
		else if(b_spec_step_span_div10 == 2)
		{
			str_step_sub_center_20_Menu.background_color_index = 4;
			str_step_sub_center_10_Menu.background_color_index = 0;
			str_step_sub_center_50_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 0;
			spec_step_sub_center_10_func(2);
		}
		else if(b_spec_step_span_div10 == 3)
		{
			str_step_sub_center_50_Menu.background_color_index = 4;
			str_step_sub_center_20_Menu.background_color_index = 0;
			str_step_sub_center_10_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 0;
			spec_step_sub_center_10_func(3);
		}
		else
		{
			str_step_sub_center_10_Menu.background_color_index = 0;
			str_step_sub_center_20_Menu.background_color_index = 0;
			str_step_sub_center_50_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 4;
			spec_step_sub_center_custom_func();
		}
	}
	else if(spec_step_flag == 2)
	{
		if(b_spec_step_start_div10 == 1)
		{
			str_step_sub_center_10_Menu.background_color_index = 4;
			str_step_sub_center_20_Menu.background_color_index = 0;
			str_step_sub_center_50_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 0;
			spec_step_sub_center_10_func(1);
		}
		else if(b_spec_step_start_div10 == 2)
		{
			str_step_sub_center_10_Menu.background_color_index = 0;
			str_step_sub_center_20_Menu.background_color_index = 4;
			str_step_sub_center_50_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 0;
			spec_step_sub_center_10_func(2);
		}
		else if(b_spec_step_start_div10 == 3)
		{
			str_step_sub_center_10_Menu.background_color_index = 0;
			str_step_sub_center_20_Menu.background_color_index = 0;
			str_step_sub_center_50_Menu.background_color_index = 4;
			str_step_sub_cetner_custom_Menu.background_color_index = 0;
			spec_step_sub_center_10_func(3);
		}
		else
		{
			str_step_sub_center_10_Menu.background_color_index = 0;
			str_step_sub_center_20_Menu.background_color_index = 0;
			str_step_sub_center_50_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 4;
			spec_step_sub_center_custom_func();
		}
	}
	else
	{
		if(b_spec_step_stop_div10 == 1)
		{
			str_step_sub_center_10_Menu.background_color_index = 4;
			str_step_sub_center_20_Menu.background_color_index = 0;
			str_step_sub_center_50_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 0;
			spec_step_sub_center_10_func(1);
		}
		else if(b_spec_step_stop_div10 == 2)
		{
			str_step_sub_center_10_Menu.background_color_index = 0;
			str_step_sub_center_20_Menu.background_color_index = 4;
			str_step_sub_center_50_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 0;
			spec_step_sub_center_10_func(2);
		}
		else if(b_spec_step_stop_div10 == 3)
		{
			str_step_sub_center_10_Menu.background_color_index = 0;
			str_step_sub_center_20_Menu.background_color_index = 0;
			str_step_sub_center_50_Menu.background_color_index = 4;
			str_step_sub_cetner_custom_Menu.background_color_index = 0;
			spec_step_sub_center_10_func(3);
		}
		else
		{
			str_step_sub_center_10_Menu.background_color_index = 0;
			str_step_sub_center_20_Menu.background_color_index = 0;
			str_step_sub_center_50_Menu.background_color_index = 0;
			str_step_sub_cetner_custom_Menu.background_color_index = 4;
			spec_step_sub_center_custom_func();
		}
	}

	spec_edit_flag = 17;
	spec_disable_switch_edit();
}
static int spec_center_step_enter(void *parameter)
{
	centerspan_setting_fault_handler();
	spec_center_step_enterInit();
	debug("center_step down\n");
	return 0;
}
static void spec_center_step_menuInit(void)
{
	str_center_step_Menu.func = spec_center_step_enter;
	str_center_step_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_center_step_Menu.pi8_text = cp_step[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_center_step_init(void)
{
	spec_center_step_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_step_getModeMenu(void)
{
	return &str_center_step_Menu;
}
static void spec_center_step_step_strInit(void)
{
	strfunc_spec_center_step_step.init = spec_center_step_init;
	strfunc_spec_center_step_step.getModeMenu = spec_center_step_getModeMenu;
}
//----center_step softkey:the end of


//----center_round softkey:init and func
static void spec_center_round_enterInit(void)
{
//	spec_center_step_round_func(0);
	spec_center_round_menuBarUIInit();
	spec_center_round_menuBar_listInit();
}
static int spec_center_round_enter(void *parameter)
{
	spec_center_round_enterInit();
	debug("center_step_round down\n");
	return 0;
}
static void spec_center_round_menuInit(void)
{
	str_center_round_Menu.func = spec_center_round_enter;
	str_center_round_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_center_round_Menu.pi8_text = cp_round[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_center_round_init(void)
{
	spec_center_round_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_round_getModeMenu(void)
{
	return &str_center_round_Menu;
}
static void spec_center_round_strInit(void)
{
	strfunc_spec_center_round.init = spec_center_round_init;
	strfunc_spec_center_round.getModeMenu = spec_center_round_getModeMenu;
}
//----center_round softkey:the end of


//----center_G_round softkey:init and func
static void spec_center_G_round_enterInit(void)
{
	spec_center_step_round_func(1);
//	if(spec_step_flag == 1)
//	{
//		spec_span_enterInit();
//	}
//	else
//	{
//		spec_center_step_menuBarUIInit();
//		spec_center_step_menuBar_listInit();
//	}
}
static int spec_center_G_round_enter(void *parameter)
{
	spec_center_G_round_enterInit();
	debug("center_G_round down\n");
	return 0;
}
static void spec_center_G_round_menuInit(void)
{
	str_center_G_round_Menu.func = spec_center_G_round_enter;
	str_center_G_round_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_center_G_round_Menu.pi8_text = "G";
}
static bool spec_center_G_round_init(void)
{
	spec_center_G_round_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_G_round_getModeMenu(void)
{
	return &str_center_G_round_Menu;
}
static void spec_center_G_round_strInit(void)
{
	strfunc_spec_center_G_round.init = spec_center_G_round_init;
	strfunc_spec_center_G_round.getModeMenu = spec_center_G_round_getModeMenu;
}
//----center_G_round softkey:the end of

//----center_M_round softkey:init and func
static void spec_center_M_round_enterInit(void)
{
	spec_center_step_round_func(2);
//	if(spec_step_flag == 1)
//	{
//		spec_span_enterInit();
//	}
//	else
//	{
//		spec_center_step_menuBarUIInit();
//		spec_center_step_menuBar_listInit();
//	}
}
static int spec_center_M_round_enter(void *parameter)
{
	spec_center_M_round_enterInit();
	debug("center_M_round down\n");
	return 0;
}
static void spec_center_M_round_menuInit(void)
{
	str_center_M_round_Menu.func = spec_center_M_round_enter;
	str_center_M_round_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_center_M_round_Menu.pi8_text = "M";
}
static bool spec_center_M_round_init(void)
{
	spec_center_M_round_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_M_round_getModeMenu(void)
{
	return &str_center_M_round_Menu;
}
static void spec_center_M_round_strInit(void)
{
	strfunc_spec_center_M_round.init = spec_center_M_round_init;
	strfunc_spec_center_M_round.getModeMenu = spec_center_M_round_getModeMenu;
}
//----center_M_round softkey:the end of

//----center_K_round softkey:init and func
static void spec_center_K_round_enterInit(void)
{
	spec_center_step_round_func(3);
//	if(spec_step_flag == 1)
//	{
//		spec_span_enterInit();
//	}
//	else
//	{
//		spec_center_step_menuBarUIInit();
//		spec_center_step_menuBar_listInit();
//	}
}
static int spec_center_K_round_enter(void *parameter)
{
	spec_center_K_round_enterInit();
	debug("center_K_round down\n");
	return 0;
}
static void spec_center_K_round_menuInit(void)
{
	str_center_K_round_Menu.func = spec_center_K_round_enter;
	str_center_K_round_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_center_K_round_Menu.pi8_text = "k";
}
static bool spec_center_K_round_init(void)
{
	spec_center_K_round_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_K_round_getModeMenu(void)
{
	return &str_center_K_round_Menu;
}
static void spec_center_K_round_strInit(void)
{
	strfunc_spec_center_K_round.init = spec_center_K_round_init;
	strfunc_spec_center_K_round.getModeMenu = spec_center_K_round_getModeMenu;
}
//----center_G_round softkey:the end of

//----center_step_round softkey:init and func
static void spec_center_step_round_enterInit(void)
{
	spec_center_step_round_func(0);
//	if(spec_step_flag == 1)
//	{
//		spec_span_enterInit();
//	}
//	else
//	{
//		spec_center_step_menuBarUIInit();
//		spec_center_step_menuBar_listInit();
//	}
}
static int spec_center_step_round_enter(void *parameter)
{
	spec_center_step_round_enterInit();
	debug("center_step_round down\n");
	return 0;
}
static void spec_center_step_round_menuInit(void)
{
	str_center_step_round_Menu.func = spec_center_step_round_enter;
	str_center_step_round_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_center_step_round_Menu.pi8_text = cp_byStep[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_center_step_round_init(void)
{
	spec_center_step_round_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_step_round_getModeMenu(void)
{
	return &str_center_step_round_Menu;
}
static void spec_center_step_round_strInit(void)
{
	strfunc_spec_center_step_round.init = spec_center_step_round_init;
	strfunc_spec_center_step_round.getModeMenu = spec_center_step_round_getModeMenu;
}
//----center_step_round softkey:the end of

//----center_round_back softkey:init and func
static void spec_center_round_back_enterInit(void)
{
//	spec_center_round_back_func();
	if(spec_step_flag == 1)
	{
		spec_span_enterInit();
	}
	else
	{
		spec_center_step_menuBarUIInit();
		spec_center_step_menuBar_listInit();
	}
}
static int spec_center_round_back_enter(void *parameter)
{
	spec_center_round_back_enterInit();
	debug("center_round_back down\n");
	return 0;
}
static void spec_center_round_back_menuInit(void)
{
	str_center_round_back_Menu.func = spec_center_round_back_enter;
	str_center_round_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_center_round_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_center_round_back_init(void)
{
	spec_center_round_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_round_back_getModeMenu(void)
{
	return &str_center_round_back_Menu;
}
static void spec_center_round_back_strInit(void)
{
	strfunc_spec_center_round_back.init = spec_center_round_back_init;
	strfunc_spec_center_round_back.getModeMenu = spec_center_round_back_getModeMenu;
}
//----center_round_back softkey:the end of


//----step_back softkey:init and func
static void spec_step_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	spec_step_back_func();
}
static int spec_step_back_enter(void *parameter)
{
	spec_step_back_enterInit();
	debug("step_back down\n");
	return 0;
}
static void spec_step_back_menuInit(void)
{
	str_step_back_Menu.func = spec_step_back_enter;
	str_step_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_step_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_step_back_init(void)
{
	spec_step_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_step_back_getModeMenu(void)
{
	return &str_step_back_Menu;
}
static void spec_center_step_back_strInit(void)
{
	strfunc_spec_center_step_back.init = spec_step_back_init;
	strfunc_spec_center_step_back.getModeMenu = spec_step_back_getModeMenu;
}
//----step_back softkey:the end of
//----step_sub_custom softkey:init and func
static void spec_step_sub_custom_enterInit(void)
{
	spec_step_sub_center_custom_func();
}
static int spec_step_sub_custom_enter(void *parameter)
{
	spec_step_sub_custom_enterInit();
	debug("step_sub_custom down\n");
	return 0;
}
static void spec_step_sub_custom_menuInit(void)
{
	str_step_sub_cetner_custom_Menu.func = spec_step_sub_custom_enter;
	str_step_sub_cetner_custom_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_step_sub_cetner_custom_Menu.pi8_text = cp_custom[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_step_sub_custom_init(void)
{
	spec_step_sub_custom_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_step_sub_custom_getModeMenu(void)
{
	return &str_step_sub_cetner_custom_Menu;
}
static void spec_step_sub_custom_strInit(void)
{
	strfunc_spec_step_sub_custom.init = spec_step_sub_custom_init;
	strfunc_spec_step_sub_custom.getModeMenu = spec_step_sub_custom_getModeMenu;
}
//----step_sub_custom softkey:the end of
//----step_sub_span10 softkey:init and func
static void spec_step_sub_span10_enterInit(void)
{
	spec_step_sub_center_10_func(1);
}
static int spec_step_sub_span10_enter(void *parameter)
{
	spec_step_sub_span10_enterInit();
	debug("step_sub_span10 down\n");
	return 0;
}
static void spec_step_sub_span10_menuInit(void)
{
	str_step_sub_center_10_Menu.func = spec_step_sub_span10_enter;
	str_step_sub_center_10_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	if(spec_step_flag == 0)
		str_step_sub_center_10_Menu.pi8_text = cp_span10[str_lan_theme.en_lan][APP_SPEC_NAME];
	else if(spec_step_flag == 1)
		str_step_sub_center_10_Menu.pi8_text = cp_span10[str_lan_theme.en_lan][APP_SPEC_NAME];
	else if(spec_step_flag == 2)
		str_step_sub_center_10_Menu.pi8_text = cp_span10[str_lan_theme.en_lan][APP_SPEC_NAME];
	else
		str_step_sub_center_10_Menu.pi8_text = cp_span10[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_step_sub_span10_init(void)
{
	spec_step_sub_span10_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_step_sub_span10_getModeMenu(void)
{
	return &str_step_sub_center_10_Menu;
}
static void spec_step_sub_span10_strInit(void)
{
	strfunc_spec_step_sub_span10.init = spec_step_sub_span10_init;
	strfunc_spec_step_sub_span10.getModeMenu = spec_step_sub_span10_getModeMenu;
}
//----step_sub_span10 softkey:the end of
//----step_sub_span20 softkey:init and func
static void spec_step_sub_span20_enterInit(void)
{
	spec_step_sub_center_10_func(2);
}
static int spec_step_sub_span20_enter(void *parameter)
{
	spec_step_sub_span20_enterInit();
	debug("step_sub_span20 down\n");
	return 0;
}
static void spec_step_sub_span20_menuInit(void)
{
	str_step_sub_center_20_Menu.func = spec_step_sub_span20_enter;
	str_step_sub_center_20_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	if(spec_step_flag == 0)
		str_step_sub_center_20_Menu.pi8_text = cp_span20[str_lan_theme.en_lan][APP_SPEC_NAME];
	else if(spec_step_flag == 1)
		str_step_sub_center_20_Menu.pi8_text = cp_span20[str_lan_theme.en_lan][APP_SPEC_NAME];
	else if(spec_step_flag == 2)
		str_step_sub_center_20_Menu.pi8_text = cp_span20[str_lan_theme.en_lan][APP_SPEC_NAME];
	else
		str_step_sub_center_20_Menu.pi8_text = cp_span20[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_step_sub_span20_init(void)
{
	spec_step_sub_span20_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_step_sub_span20_getModeMenu(void)
{
	return &str_step_sub_center_20_Menu;
}
static void spec_step_sub_span20_strInit(void)
{
	strfunc_spec_step_sub_span20.init = spec_step_sub_span20_init;
	strfunc_spec_step_sub_span20.getModeMenu = spec_step_sub_span20_getModeMenu;
}
//----step_sub_span20 softkey:the end of
//----step_sub_span50 softkey:init and func
static void spec_step_sub_span50_enterInit(void)
{
	spec_step_sub_center_10_func(3);
}
static int spec_step_sub_span50_enter(void *parameter)
{
	spec_step_sub_span50_enterInit();
	debug("step_sub_span50 down\n");
	return 0;
}
static void spec_step_sub_span50_menuInit(void)
{
	str_step_sub_center_50_Menu.func = spec_step_sub_span50_enter;
	str_step_sub_center_50_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	if(spec_step_flag == 0)
		str_step_sub_center_50_Menu.pi8_text = cp_span50[str_lan_theme.en_lan][APP_SPEC_NAME];
	else if(spec_step_flag == 1)
		str_step_sub_center_50_Menu.pi8_text = cp_span50[str_lan_theme.en_lan][APP_SPEC_NAME];
	else if(spec_step_flag == 2)
		str_step_sub_center_50_Menu.pi8_text = cp_span50[str_lan_theme.en_lan][APP_SPEC_NAME];
	else
		str_step_sub_center_50_Menu.pi8_text = cp_span50[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_step_sub_span50_init(void)
{
	spec_step_sub_span50_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_step_sub_span50_getModeMenu(void)
{
	return &str_step_sub_center_50_Menu;
}
static void spec_step_sub_span50_strInit(void)
{
	strfunc_spec_step_sub_span50.init = spec_step_sub_span50_init;
	strfunc_spec_step_sub_span50.getModeMenu = spec_step_sub_span50_getModeMenu;
}
//----step_sub_span50 softkey:the end of
//----step_sub_back softkey:init and func
static void spec_step_sub_back_enterInit(void)
{
	spec_step_sub_back_func();
}
static int spec_step_sub_back_enter(void *parameter)
{
	spec_step_sub_back_enterInit();
	debug("step_sub_back down\n");
	return 0;
}
static void spec_step_sub_back_menuInit(void)
{
	str_step_sub_back_Menu.func = spec_step_sub_back_enter;
	str_step_sub_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_step_sub_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_step_sub_back_init(void)
{
	spec_step_sub_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_step_sub_back_getModeMenu(void)
{
	return &str_step_sub_back_Menu;
}
static void spec_step_sub_back_strInit(void)
{
	strfunc_spec_step_sub_back.init = spec_step_sub_back_init;
	strfunc_spec_step_sub_back.getModeMenu = spec_step_sub_back_getModeMenu;
}
//----step_sub_back softkey:the end of

void spec_rbw_step_menu_enterInit(void)
{
	spec_rbw_step_menuBarUIInit();
	spec_rbw_step_menuBar_listInit();
}
//----rbw_step_mult10 softkey:init and func
static void spec_rbw_step_mult10_enterInit(void)
{
	spec_rbw_step_mult10_func();
}
static int spec_rbw_step_mult10_enter(void *parameter)
{
	spec_rbw_step_mult10_enterInit();
	debug("rbw_step_mult10 down\n");
	return 0;
}
static void spec_rbw_step_mult10_menuInit(void)
{
	str_rbw_step_mult10_Menu.func = spec_rbw_step_mult10_enter;
	str_rbw_step_mult10_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_rbw_step_mult10_Menu.pi8_text = cp_mult10[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_step_mult10_init(void)
{
	spec_rbw_step_mult10_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_rbw_step_mult10_getModeMenu(void)
{
	return &str_rbw_step_mult10_Menu;
}
static void spec_rbw_step_mult10_strInit(void)
{
	strfunc_spec_rbw_step_mult10.init = spec_rbw_step_mult10_init;
	strfunc_spec_rbw_step_mult10.getModeMenu = spec_rbw_step_mult10_getModeMenu;
}
//----rbw_step_mult10 softkey:the end of
//----rbw_step_div10 softkey:init and func
static void spec_rbw_step_div10_enterInit(void)
{
	spec_rbw_step_div10_func();
}
static int spec_rbw_step_div10_enter(void *parameter)
{
	spec_rbw_step_div10_enterInit();
	debug("step_div10 down\n");
	return 0;
}
static void spec_rbw_step_div10_menuInit(void)
{
	str_rbw_step_div10_Menu.func = spec_rbw_step_div10_enter;
	str_rbw_step_div10_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_rbw_step_div10_Menu.pi8_text = cp_div10[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_step_div10_init(void)
{
	spec_rbw_step_div10_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_rbw_step_div10_getModeMenu(void)
{
	return &str_rbw_step_div10_Menu;
}
static void spec_rbw_step_div10_strInit(void)
{
	strfunc_spec_rbw_step_div10.init = spec_rbw_step_div10_init;
	strfunc_spec_rbw_step_div10.getModeMenu = spec_rbw_step_div10_getModeMenu;
}
//----rbw_step_div10 softkey:the end of
//----rbw_step_custom softkey:init and func
static void spec_rbw_step_custom_enterInit(void)
{
	spec_rbw_step_func();
}
static int spec_rbw_step_custom_enter(void *parameter)
{
	spec_rbw_step_custom_enterInit();
	debug("rbw_step_custom down\n");
	return 0;
}
static void spec_rbw_step_custom_menuInit(void)
{
	str_rbw_step_custom_Menu.func = spec_rbw_step_custom_enter;
	str_rbw_step_custom_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_rbw_step_custom_Menu.pi8_text = cp_step[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_step_custom_init(void)
{
	spec_rbw_step_custom_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_rbw_step_custom_getModeMenu(void)
{
	return &str_rbw_step_custom_Menu;
}
static void spec_rbw_step_custom_strInit(void)
{
	strfunc_spec_rbw_step_custom.init = spec_rbw_step_custom_init;
	strfunc_spec_rbw_step_custom.getModeMenu = spec_rbw_step_custom_getModeMenu;
}
//----rbw_step_custom softkey:the end of
//----step_round softkey:init and func
static void spec_rbw_step_round_enterInit(void)
{
	spec_rbw_step_round_func();
}
static int spec_rbw_step_round_enter(void *parameter)
{
	spec_rbw_step_round_enterInit();
	debug("rbw_step_round down\n");
	return 0;
}
static void spec_rbw_step_round_menuInit(void)
{
	str_rbw_step_round_Menu.func = spec_rbw_step_round_enter;
	str_rbw_step_round_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_rbw_step_round_Menu.pi8_text = cp_round[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_step_round_init(void)
{
	spec_rbw_step_round_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_rbw_step_round_getModeMenu(void)
{
	return &str_rbw_step_round_Menu;
}
static void spec_rbw_step_round_strInit(void)
{
	strfunc_spec_rbw_step_round.init = spec_rbw_step_round_init;
	strfunc_spec_rbw_step_round.getModeMenu = spec_rbw_step_round_getModeMenu;
}
//----rbw_step_round softkey:the end of
//----rbw_step_back softkey:init and func
static void spec_rbw_step_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	spec_rbw_step_back_func();
}
static int spec_rbw_step_back_enter(void *parameter)
{
	spec_rbw_step_back_enterInit();
	debug("rbw_step_back down\n");
	return 0;
}
static void spec_rbw_step_back_menuInit(void)
{
	str_rbw_step_back_Menu.func = spec_rbw_step_back_enter;
	str_rbw_step_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_rbw_step_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_step_back_init(void)
{
	spec_rbw_step_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_rbw_step_back_getModeMenu(void)
{
	return &str_rbw_step_back_Menu;
}
static void spec_rbw_step_back_strInit(void)
{
	strfunc_spec_rbw_step_back.init = spec_rbw_step_back_init;
	strfunc_spec_rbw_step_back.getModeMenu = spec_rbw_step_back_getModeMenu;
}
//----rbw_step_back softkey:the end of

void spec_peak_freqgap_menu_enterInit(void)
{
	spec_peak_freqgap_menuBarUIInit();
	spec_peak_freqgap_menuBar_listInit();
}
//----peak_freqgap_mult10 softkey:init and func
static void spec_peak_freqgap_mult10_enterInit(void)
{
//	spec_peak_freqgap_mult10_func();
}
static int spec_peak_freqgap_mult10_enter(void *parameter)
{
	spec_peak_freqgap_mult10_enterInit();
	debug("freqgap_mult10 down\n");
	return 0;
}
static void spec_peak_freqgap_mult10_menuInit(void)
{
	str_peak_freqgap_mult10_Menu.func = spec_peak_freqgap_mult10_enter;
	str_peak_freqgap_mult10_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_peak_freqgap_mult10_Menu.pi8_text = cp_mult10[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_freqgap_mult10_init(void)
{
	spec_peak_freqgap_mult10_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_freqgap_mult10_getModeMenu(void)
{
	return &str_peak_freqgap_mult10_Menu;
}
static void spec_peak_freqgap_mult10_strInit(void)
{
	strfunc_spec_peak_freqgap_mult10.init = spec_peak_freqgap_mult10_init;
	strfunc_spec_peak_freqgap_mult10.getModeMenu = spec_peak_freqgap_mult10_getModeMenu;
}
//----peak_freqgap_mult10 softkey:the end of
//----peak_freqgap_div10 softkey:init and func
static void spec_peak_freqgap_div10_enterInit(void)
{
//	spec_peak_freqgap_div10_func();
}
static int spec_peak_freqgap_div10_enter(void *parameter)
{
	spec_peak_freqgap_div10_enterInit();
	debug("freqgap_div10 down\n");
	return 0;
}
static void spec_peak_freqgap_div10_menuInit(void)
{
	str_peak_freqgap_div10_Menu.func = spec_peak_freqgap_div10_enter;
	str_peak_freqgap_div10_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_peak_freqgap_div10_Menu.pi8_text = cp_div10[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_freqgap_div10_init(void)
{
	spec_peak_freqgap_div10_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_freqgap_div10_getModeMenu(void)
{
	return &str_peak_freqgap_div10_Menu;
}
static void spec_peak_freqgap_div10_strInit(void)
{
	strfunc_spec_peak_freqgap_div10.init = spec_peak_freqgap_div10_init;
	strfunc_spec_peak_freqgap_div10.getModeMenu = spec_peak_freqgap_div10_getModeMenu;
}
//----peak_freqgap_div10 softkey:the end of
//----peak_freqgap_custom softkey:init and func
static void spec_peak_freqgap_custom_enterInit(void)
{
	spec_peak_freqgap_func();
}
static int spec_peak_freqgap_custom_enter(void *parameter)
{
	spec_peak_freqgap_custom_enterInit();
	debug("peak_freqgap_custom down\n");
	return 0;
}
static void spec_peak_freqgap_custom_menuInit(void)
{
	str_peak_freqgap_custom_Menu.func = spec_peak_freqgap_custom_enter;
	str_peak_freqgap_custom_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_peak_freqgap_custom_Menu.pi8_text = cp_step[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_freqgap_custom_init(void)
{
	spec_peak_freqgap_custom_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_freqgap_custom_getModeMenu(void)
{
	return &str_peak_freqgap_custom_Menu;
}
static void spec_peak_freqgap_custom_strInit(void)
{
	strfunc_spec_peak_freqgap_custom.init = spec_peak_freqgap_custom_init;
	strfunc_spec_peak_freqgap_custom.getModeMenu = spec_peak_freqgap_custom_getModeMenu;
}
//----peak_freqgap_custom softkey:the end of
//----step_round softkey:init and func
static void spec_peak_freqgap_round_enterInit(void)
{
//	spec_peak_freqgap_round_func();
}
static int spec_peak_freqgap_round_enter(void *parameter)
{
	spec_peak_freqgap_round_enterInit();
	debug("freqgap_round down\n");
	return 0;
}
static void spec_peak_freqgap_round_menuInit(void)
{
	str_peak_freqgap_round_Menu.func = spec_peak_freqgap_round_enter;
	str_peak_freqgap_round_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_peak_freqgap_round_Menu.pi8_text = cp_custom[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_freqgap_round_init(void)
{
	spec_peak_freqgap_round_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_freqgap_round_getModeMenu(void)
{
	return &str_peak_freqgap_round_Menu;
}
static void spec_peak_freqgap_round_strInit(void)
{
	strfunc_spec_peak_freqgap_round.init = spec_peak_freqgap_round_init;
	strfunc_spec_peak_freqgap_round.getModeMenu = spec_peak_freqgap_round_getModeMenu;
}
//----peak_freqgap_round softkey:the end of
//----peak_freqgap_back softkey:init and func
static void spec_peak_freqgap_back_enterInit(void)
{
	centerspan_setting_fault_handler();
//	spec_peak_freqgap_back_func();
}
static int spec_peak_freqgap_back_enter(void *parameter)
{
	spec_peak_freqgap_back_enterInit();
	debug("freqgap_back down\n");
	return 0;
}
static void spec_peak_freqgap_back_menuInit(void)
{
	str_peak_freqgap_back_Menu.func = spec_peak_freqgap_back_enter;
	str_peak_freqgap_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_peak_freqgap_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_freqgap_back_init(void)
{
	spec_peak_freqgap_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_freqgap_back_getModeMenu(void)
{
	return &str_peak_freqgap_back_Menu;
}
static void spec_peak_freqgap_back_strInit(void)
{
	strfunc_spec_peak_freqgap_back.init = spec_peak_freqgap_back_init;
	strfunc_spec_peak_freqgap_back.getModeMenu = spec_peak_freqgap_back_getModeMenu;
}
//----peak_freqgap_back softkey:the end of

//----port softkey:init and func
static void spec_port_enterInit(void)
{
	if(spec_autoSet_flag == true)return;
//	centerspan_setting_fault_handler();
	spec_portswitch_func();
}
static int spec_port_enter(void *parameter)
{
	spec_port_enterInit();
	debug("Port switch down\n");
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_port_menuInit(void)
{
	str_port_Menu.func = spec_port_enter;
	str_port_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_port_Menu.pi8_text = cp_P1_P2[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_port_init(void)
{
	spec_port_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_port_getModeMenu(void)
{
	return &str_port_Menu;
}
static void spec_port_strInit(void)
{
	strfunc_spec_port.init = spec_port_init;
	strfunc_spec_port.getModeMenu = spec_port_getModeMenu;
}
//----port softkey:the end of

//****amp's submenu*************
//----reflev softkey:init and func
void spec_reflev_edit_enterInit(void)
{
	if(spec_unit == SPEC_VOLT)
	{
		reflev_menuBarUIInit_volt();
		reflev_menuBar_listInit_volt();
	}
	else if(spec_unit == SPEC_WATT)
	{
		reflev_menuBarUIInit_watt();
		reflev_menuBar_listInit_watt();
	}
	else
	{
		reflev_menuBarUIInit();
		reflev_menuBar_listInit();
	}
}
 void spec_reflev_enterInit(void)
{
	amp_reflev_custom_func();

}
static int spec_reflev_enter(void *parameter)
{
	spec_reflev_enterInit();
//	spec_reflev_edit_enterInit();
	debug("reflev down\n");
	return 0;
}
static void spec_reflev_menuInit(void)
{
	str_reflev_Menu.func = spec_reflev_enter;
	str_reflev_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_reflev_Menu.pi8_text = cp_reflev[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_init(void)
{
	spec_reflev_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_getModeMenu(void)
{
	return &str_reflev_Menu;
}
static void spec_reflev_strInit(void)
{
	strfunc_spec_reflev.init = spec_reflev_init;
	strfunc_spec_reflev.getModeMenu = spec_reflev_getModeMenu;
}
//----reflev softkey:the end of
//----scale softkey:init and func
static void spec_scale_butColor(float dBdiv);
static void spec_scale_enterInit(void)
{
	scale_menuBarUIInit();
	scale_menuBar_listInit();
	centerspan_setting_fault_handler();
	spec_scale_butColor(spec_dBdiv);
}
static int spec_scale_enter(void *parameter)
{
	spec_scale_enterInit();
	debug("scale down\n");
	return 0;
}
static void spec_scale_menuInit(void)
{
	str_scale_Menu.func = spec_scale_enter;
	str_scale_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_scale_Menu.pi8_text = cp_scale[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_scale_init(void)
{
	spec_scale_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_scale_getModeMenu(void)
{
	return &str_scale_Menu;
}
static void spec_scale_strInit(void)
{
	strfunc_spec_scale.init = spec_scale_init;
	strfunc_spec_scale.getModeMenu = spec_scale_getModeMenu;
}
//----scale softkey:the end of
//----att_amp softkey:init and func
void spec_att_amp_enterInit(void)
{
	centerspan_setting_fault_handler();
	attamp_menuBarUIInit();
	attamp_menuBar_listInit();
}
static int spec_att_amp_enter(void *parameter)
{
	spec_att_amp_enterInit();
	debug("att_amp down\n");
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_att_amp_menuInit(void)
{
	str_att_amp_Menu.func = spec_att_amp_enter;
	str_att_amp_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_att_amp_Menu.pi8_text = cp_att_amp[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_att_amp_init(void)
{
	spec_att_amp_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_att_amp_getModeMenu(void)
{
	return &str_att_amp_Menu;
}
static void spec_att_amp_strInit(void)
{
	strfunc_spec_att_amp.init = spec_att_amp_init;
	strfunc_spec_att_amp.getModeMenu = spec_att_amp_getModeMenu;
}
//----att_amp softkey:the end of
//----unit softkey:init and func
static void spec_uint_dBm_butColor(SPEC_UNIT set_unit);
static void spec_unit_enterInit(void)
{
	unit_menuBarUIInit();
	unit_menuBar_listInit();
	centerspan_setting_fault_handler();
	spec_uint_dBm_butColor(spec_unit);
}
static int spec_unit_enter(void *parameter)
{
	spec_unit_enterInit();
	debug("unit down\n");
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_unit_menuInit(void)
{
	str_unit_Menu.func = spec_unit_enter;
	str_unit_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_unit_Menu.pi8_text = cp_unit[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_unit_init(void)
{
	spec_unit_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_unit_getModeMenu(void)
{
	return &str_unit_Menu;
}
static void spec_unit_strInit(void)
{
	strfunc_spec_unit.init = spec_unit_init;
	strfunc_spec_unit.getModeMenu = spec_unit_getModeMenu;
}
//----unit softkey:the end of
//----peakrecord softkey:init and func
void spec_peakrecord_enterInit(void)
{
	if(spec_autoSet_flag == true)return;
	centerspan_setting_fault_handler();
	peakrecord_menuBarUIInit();
	peakrecord_menuBar_listInit();
}
static int spec_peakrecord_enter(void *parameter)
{
	spec_peakrecord_enterInit();
	debug("peakrecord down\n");
	return 0;
}
static void spec_peakrecord_menuInit(void)
{
	str_peakrecord_Menu.func = spec_peakrecord_enter;
	str_peakrecord_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_peakrecord_Menu.pi8_text = cp_peakrecord[str_lan_theme.en_lan][APP_SPEC_NAME];
	if(b_spec_peak_record_enable == true)
	{
		str_peakrecord_Menu.background_color_index = 4;
	}
	else
	{
		str_peakrecord_Menu.background_color_index = 0;
	}
}
static bool spec_peakrecord_init(void)
{
	spec_peakrecord_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_getModeMenu(void)
{
	return &str_peakrecord_Menu;
}
static void spec_peakrecord_strInit(void)
{
	strfunc_spec_peakrecord.init = spec_peakrecord_init;
	strfunc_spec_peakrecord.getModeMenu = spec_peakrecord_getModeMenu;
}
//----peakrecord softkey:the end of
//----refoffset softkey:init and func
void spec_refoffset_edit_enterInit(void)
{
	refoffset_menuBarUIInit();
	refoffset_menuBar_listInit();
}
static void spec_refoffset_enterInit(void)
{
	amp_refoffset_custom_func();
//	spec_reflev_edit_enterInit();
}
static int spec_refoffset_enter(void *parameter)
{
	spec_refoffset_enterInit();
	debug("refoffset down\n");
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_refoffset_menuInit(void)
{
	str_refoffset_Menu.func = spec_refoffset_enter;
	str_refoffset_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_refoffset_Menu.pi8_text = cp_refoffset[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_refoffset_init(void)
{
	spec_refoffset_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_refoffset_getModeMenu(void)
{
	return &str_refoffset_Menu;
}
static void spec_refoffset_strInit(void)
{
	strfunc_spec_refoffset.init = spec_refoffset_init;
	strfunc_spec_refoffset.getModeMenu = spec_refoffset_getModeMenu;
}
//----refoffset softkey:the end of

//****bw/sweep's submenu*************
//----bw softkey:init and func
static void spec_bw_enterInit(void)
{
	extern bool spec_rbw_is_manual;
	bw_menuBarUIInit();
	bw_menuBar_listInit();
	if(spec_rbw_is_manual == true)
	{
		rbw_manual_func();
		str_bw_rbwmanual_Menu.background_color_index = 2;
		str_bw_rbwauto_Menu.background_color_index = 0;
	}
	else

	{
		str_bw_rbwmanual_Menu.background_color_index = 0;
		str_bw_rbwauto_Menu.background_color_index = 5;
	}
//	printf_str("spec_rbw_is_manual == %d\n",spec_rbw_is_manual);
	str_spec_backup_menuHead = get_str_menubar_menuhead();
}
int spec_bw_enter(void *parameter)
{
	spec_bw_enterInit();
	debug("bw down\n");
	return 0;
}
static void spec_bw_menuInit(void)
{
	str_bw_Menu.func = spec_bw_enter;
	str_bw_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_bw_Menu.pi8_text = cp_bw[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_bw_init(void)
{
	spec_bw_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_bw_getModeMenu(void)
{
	return &str_bw_Menu;
}
static void spec_bw_strInit(void)
{
	strfunc_spec_bw.init = spec_bw_init;
	strfunc_spec_bw.getModeMenu = spec_bw_getModeMenu;
}
//----bw softkey:the end of
void spec_rbw_edit_enterInit(void)
{
	rbw_menuBarUIInit();
	center_menuBar_listInit();
}
//----rbw manual softkey:init and func
void spec_rbw_manual_enterInit(void)
{
	if(b_spec_zero_span_enable == true)
	{
		statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_invalid_in_zerospan[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return;
	}
	rbw_manual_func();
	spec_rbw_step_menu_enterInit();
	str_bw_rbwmanual_Menu.background_color_index = 2;
	str_bw_rbwauto_Menu.background_color_index = 0;
	str_spec_backup_menuHead = get_str_menubar_menuhead();
}
static int spec_rbw_manual_enter(void *parameter)
{
	spec_rbw_manual_enterInit();
	debug("rbw_manual down\n");
	return 0;
}
static void spec_rbw_manual_menuInit(void)
{
	str_bw_rbwmanual_Menu.func = spec_rbw_manual_enter;
	str_bw_rbwmanual_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_bw_rbwmanual_Menu.pi8_text = cp_rbwmanual[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_manual_init(void)
{
	spec_rbw_manual_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_rbw_manual_getModeMenu(void)
{
	return &str_bw_rbwmanual_Menu;
}
static void spec_rbw_manual_strInit(void)
{
	strfunc_spec_bw_rbwmanual.init = spec_rbw_manual_init;
	strfunc_spec_bw_rbwmanual.getModeMenu = spec_rbw_manual_getModeMenu;
}
//----rbw manual softkey:the end of
//----rbw auto softkey:init and func
static void spec_rbw_auto_enterInit(void)
{
	rbw_auto_func();
	str_bw_rbwmanual_Menu.background_color_index = 0;
	str_bw_rbwauto_Menu.background_color_index = 5;
}
static int spec_rbw_auto_enter(void *parameter)
{
	spec_rbw_auto_enterInit();
	debug("rbw_auto down\n");
	return 0;
}
static void spec_rbw_auto_menuInit(void)
{
	str_bw_rbwauto_Menu.func = spec_rbw_auto_enter;
	str_bw_rbwauto_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_bw_rbwauto_Menu.pi8_text = cp_rbwauto[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_auto_init(void)
{
	spec_rbw_auto_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_rbw_auto_getModeMenu(void)
{
	return &str_bw_rbwauto_Menu;
}
static void spec_rbw_auto_strInit(void)
{
	strfunc_spec_bw_rbwauto.init = spec_rbw_auto_init;
	strfunc_spec_bw_rbwauto.getModeMenu = spec_rbw_auto_getModeMenu;
}
//----rbw auto softkey:the end of
//----vbw manual softkey:init and func
static void spec_vbw_manual_enterInit(void)
{
//	vbw_manual_func();
//	statueBar_warn_Set_real("Not implemented",SPEC_WARN_TIME);
}
static int spec_vbw_manual_enter(void *parameter)
{
	spec_vbw_manual_enterInit();
//	debug("vbw_manual down\n");
	return 0;
}
static void spec_vbw_manual_menuInit(void)
{
	str_bw_vbwmanual_Menu.func = spec_vbw_manual_enter;
	str_bw_vbwmanual_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_bw_vbwmanual_Menu.pi8_text = cp_vbwmanual[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_vbw_manual_init(void)
{
	spec_vbw_manual_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_vbw_manual_getModeMenu(void)
{
	return &str_bw_vbwmanual_Menu;
}
static void spec_vbw_manual_strInit(void)
{
	strfunc_spec_bw_vbwmanual.init = spec_vbw_manual_init;
	strfunc_spec_bw_vbwmanual.getModeMenu = spec_vbw_manual_getModeMenu;
}
//----vbw manual softkey:the end of
//----vbw auto softkey:init and func
static void spec_vbw_auto_enterInit(void)
{
//	vbw_auto_func();
}
static int spec_vbw_auto_enter(void *parameter)
{
	spec_vbw_auto_enterInit();
//	debug("vbw_auto down\n");
	return 0;
}
static void spec_vbw_auto_menuInit(void)
{
	str_bw_vbwauto_Menu.func = spec_vbw_auto_enter;
	str_bw_vbwauto_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_bw_vbwauto_Menu.pi8_text = cp_vbwauto[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_vbw_auto_init(void)
{
	spec_vbw_auto_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_vbw_auto_getModeMenu(void)
{
	return &str_bw_vbwauto_Menu;
}
static void spec_vbw_auto_strInit(void)
{
	strfunc_spec_bw_vbwauto.init = spec_vbw_auto_init;
	strfunc_spec_bw_vbwauto.getModeMenu = spec_vbw_auto_getModeMenu;
}
//----vbw auto softkey:the end of
//----bw back softkey:init and func
static void spec_bw_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	strfunc_menuBar.changeHead(str_bw_sweep_menuBar.pstr_menuHead->next, MENU_LEV2);
//	if(str_bw_rbwmanual_Menu.background_color_index == 2)
//		str_bw_rbwmanual_Menu.background_color_index = 4;
	if(spec_rbw_is_manual == true)
	{
		str_bw_Menu.background_color_index = 2;
	}
	else
	{
		str_bw_Menu.background_color_index = 5;
	}
}
static int spec_bw_back_enter(void *parameter)
{
	spec_bw_back_enterInit();
	debug("bw_back down\n");
	return 0;
}
static void spec_bw_back_menuInit(void)
{
	str_bw_back_Menu.func = spec_bw_back_enter;
	str_bw_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_bw_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_bw_back_init(void)
{
	spec_bw_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_bw_back_getModeMenu(void)
{
	return &str_bw_back_Menu;
}
static void spec_bw_back_strInit(void)
{
	strfunc_spec_bw_back.init = spec_bw_back_init;
	strfunc_spec_bw_back.getModeMenu = spec_bw_back_getModeMenu;
}
//----bw back softkey:the end of

//----sweep softkey:init and func
static void spec_sweep_enterInit(void)
{
	extern bool b_spec_sweep_time_manual;
	centerspan_setting_fault_handler();
	sweep_menuBarUIInit();
	sweep_menuBar_listInit();
	if(b_spec_zero_span_enable == true && b_spec_sweep_time_manual == true)
	{
		sweep_manual_func();
		str_sweep_manual_Menu.background_color_index = 2;
	}
}
static int spec_sweep_enter(void *parameter)
{
	spec_sweep_enterInit();
	debug("sweep down\n");
	return 0;
}
static void spec_sweep_menuInit(void)
{
	str_sweep_Menu.func = spec_sweep_enter;
	str_sweep_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_sweep_Menu.pi8_text = cp_sweep[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_sweep_init(void)
{
	spec_sweep_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_sweep_getModeMenu(void)
{
	return &str_sweep_Menu;
}
static void spec_sweep_strInit(void)
{
	strfunc_spec_sweep.init = spec_sweep_init;
	strfunc_spec_sweep.getModeMenu = spec_sweep_getModeMenu;
}
//----sweep softkey:the end of
//----sweep manual softkey:init and func
static void spec_sweep_manual_enterInit(void)
{
	if(b_spec_zero_span_enable == false)
	{
		statueBar_spec_warn_Set_real(&spec_warn_prompt, spec_cp_valid_in_zerospan[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return;
	}
	sweep_manual_func();
	str_sweep_manual_Menu.background_color_index = 2;
	str_sweep_auto_Menu.background_color_index = 0;
}
static int spec_sweep_manual_enter(void *parameter)
{
	spec_sweep_manual_enterInit();
	debug("sweep_manual down\n");
	return 0;
}
static void spec_sweep_manual_menuInit(void)
{
	str_sweep_manual_Menu.func = spec_sweep_manual_enter;
	str_sweep_manual_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_sweep_manual_Menu.pi8_text = cp_manual[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_sweep_manual_init(void)
{
	spec_sweep_manual_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_sweep_manual_getModeMenu(void)
{
	return &str_sweep_manual_Menu;
}
static void spec_sweep_manual_strInit(void)
{
	strfunc_spec_sweep_manual.init = spec_sweep_manual_init;
	strfunc_spec_sweep_manual.getModeMenu = spec_sweep_manual_getModeMenu;
}
//----sweep manual softkey:the end of
//----sweep auto softkey:init and func
static void spec_sweep_auto_enterInit(void)
{
	centerspan_setting_fault_handler();
	sweep_auto_func();
	str_sweep_manual_Menu.background_color_index = 0;
	str_sweep_auto_Menu.background_color_index = 5;
}
static int spec_sweep_auto_enter(void *parameter)
{
	spec_sweep_auto_enterInit();
	debug("sweep_auto down\n");
	return 0;
}
static void spec_sweep_auto_menuInit(void)
{
	str_sweep_auto_Menu.func = spec_sweep_auto_enter;
	str_sweep_auto_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_sweep_auto_Menu.pi8_text = cp_auto[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_sweep_auto_init(void)
{
	spec_sweep_auto_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_sweep_auto_getModeMenu(void)
{
	return &str_sweep_auto_Menu;
}
static void spec_sweep_auto_strInit(void)
{
	strfunc_spec_sweep_auto.init = spec_sweep_auto_init;
	strfunc_spec_sweep_auto.getModeMenu = spec_sweep_auto_getModeMenu;
}
//----sweep auto softkey:the end of
//----sweep continue softkey:init and func
void spec_sweep_continue_enterInit(void)
{
	centerspan_setting_fault_handler();
	sweep_continue_func();
	str_sweep_continue_Menu.background_color_index = 4;
	str_sweep_single_Menu.background_color_index = 0;
}
static int spec_sweep_continue_enter(void *parameter)
{
	spec_sweep_continue_enterInit();
	debug("sweep_continue down\n");
	return 0;
}
static void spec_sweep_continue_menuInit(void)
{
	str_sweep_continue_Menu.func = spec_sweep_continue_enter;
	str_sweep_continue_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_sweep_continue_Menu.pi8_text = cp_continue[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_sweep_continue_init(void)
{
	spec_sweep_continue_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_sweep_continue_getModeMenu(void)
{
	return &str_sweep_continue_Menu;
}
static void spec_sweep_continue_strInit(void)
{
	strfunc_spec_sweep_continue.init = spec_sweep_continue_init;
	strfunc_spec_sweep_continue.getModeMenu = spec_sweep_continue_getModeMenu;
}
//----sweep continue softkey:the end of
//----sweep single softkey:init and func
void spec_sweep_single_enterInit(void)
{
	centerspan_setting_fault_handler();
	spec_sweep_single_func();
	str_sweep_continue_Menu.background_color_index = 0;
	str_sweep_single_Menu.background_color_index = 4;
	statueBar_spec_warn_Set_real(&spec_warn_prompt, spec_cp_press_runstop_to_scan[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);	//"Press RUN/STOP to scan"
}
static int spec_sweep_single_enter(void *parameter)
{
	spec_sweep_single_enterInit();
	debug("sweep_single down\n");
	return 0;
}
static void spec_sweep_single_menuInit(void)
{
	str_sweep_single_Menu.func = spec_sweep_single_enter;
	str_sweep_single_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_sweep_single_Menu.pi8_text = cp_single[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_sweep_single_init(void)
{
	spec_sweep_single_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_sweep_single_getModeMenu(void)
{
	return &str_sweep_single_Menu;
}
static void spec_sweep_single_strInit(void)
{
	strfunc_spec_sweep_single.init = spec_sweep_single_init;
	strfunc_spec_sweep_single.getModeMenu = spec_sweep_single_getModeMenu;
}
//----sweep single softkey:the end of
//----sweep back softkey:init and func
static void spec_sweep_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	strfunc_menuBar.changeHead(str_bw_sweep_menuBar.pstr_menuHead->next, MENU_LEV2);
//	if(str_sweep_manual_Menu.background_color_index == 2)
//		str_sweep_manual_Menu.background_color_index = 4;
}
static int spec_sweep_back_enter(void *parameter)
{
	spec_sweep_back_enterInit();
	debug("sweep_back down\n");
	return 0;
}
static void spec_sweep_back_menuInit(void)
{
	str_sweep_back_Menu.func = spec_sweep_back_enter;
	str_sweep_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_sweep_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_sweep_back_init(void)
{
	spec_sweep_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_sweep_back_getModeMenu(void)
{
	return &str_sweep_back_Menu;
}
static void spec_sweep_back_strInit(void)
{
	strfunc_spec_sweep_back.init = spec_sweep_back_init;
	strfunc_spec_sweep_back.getModeMenu = spec_sweep_back_getModeMenu;
}
//----sweep back softkey:the end of
//----hold softkey:init and func
static void spec_hold_enterInit(void)
{

}
static int spec_hold_enter(void *parameter)
{
	spec_hold_enterInit();
	debug("hold down\n");
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_hold_menuInit(void)
{
	str_hold_Menu.func = spec_hold_enter;
	str_hold_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_hold_Menu.pi8_text = cp_hold[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_hold_init(void)
{
	spec_hold_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_hold_getModeMenu(void)
{
	return &str_hold_Menu;
}
static void spec_hold_strInit(void)
{
	strfunc_spec_hold.init = spec_hold_init;
	strfunc_spec_hold.getModeMenu = spec_hold_getModeMenu;
}
//----hold softkey:the end of
//----detect softkey:init and func
static void spec_detect_enterInit(void)
{
	extern void spec_detect_method_menu_background_update(SPEC_DETECT cur);
	centerspan_setting_fault_handler();
	detect_menuBarUIInit();
	detect_menuBar_listInit();
	detect_manual_func();
	spec_detect_method_menu_background_update(spec_detect);
}
static int spec_detect_enter(void *parameter)
{
	spec_detect_enterInit();
	debug("detect down\n");
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_detect_menuInit(void)
{
	str_detect_Menu.func = spec_detect_enter;
	str_detect_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_detect_Menu.pi8_text = cp_detect[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_detect_init(void)
{
	spec_detect_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_detect_getModeMenu(void)
{
	return &str_detect_Menu;
}
static void spec_detect_strInit(void)
{
	strfunc_spec_detect.init = spec_detect_init;
	strfunc_spec_detect.getModeMenu = spec_detect_getModeMenu;
}
//----detect softkey:the end of
//----trigger softkey:init and func
void spec_trigger_enterInit(void)
{
	centerspan_setting_fault_handler();
	trig_menuBarUIInit();
	trig_menuBar_listInit();
	if(spec_trigger_mode == SPEC_VIDEO)
	{
		spec_trig_video_enterInit();
	}
	else if(spec_trigger_mode == SPEC_IFPOWER)
	{
		spec_trig_ifpower_enterInit();
	}
}
static int spec_trigger_enter(void *parameter)
{
	spec_trigger_enterInit();
	debug("trigger down\n");
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_trigger_menuInit(void)
{
	str_trigger_Menu.func = spec_trigger_enter;
	str_trigger_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_trigger_Menu.pi8_text = cp_trigger[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_trigger_init(void)
{
	spec_trigger_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_trigger_getModeMenu(void)
{
	return &str_trigger_Menu;
}
static void spec_trigger_strInit(void)
{
	strfunc_spec_trigger.init = spec_trigger_init;
	strfunc_spec_trigger.getModeMenu = spec_trigger_getModeMenu;
}
//----trigger softkey:the end of

//****marker's submenu*************
//----m1 softkey:init and func
void spec_mx_edit_enterInit(void)
{
	str_spec_backup_menuHead = get_str_menubar_menuhead();
	mrk_menuBarUIInit();
	marker_uint_menuBar_listInit();
}
static void spec_m1_enterInit(void)
{
	if(mrk_onoff[0] == ON)
	{
		mrkx_menuBarUIInit();
		mrkx_menuBar_listInit();
	}
//	str_m1_Menu.background_color_index = 4;
	mx_enter_func(1);
}
static int spec_m1_enter(void *parameter)
{
	spec_m1_enterInit();
	debug("m1 down\n");
	return 0;
}
static void spec_m1_menuInit(void)
{
	str_m1_Menu.func = spec_m1_enter;
	str_m1_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_m1_Menu.pi8_text = cp_m1[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_m1_init(void)
{
	spec_m1_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_m1_getModeMenu(void)
{
	return &str_m1_Menu;
}
static void spec_m1_strInit(void)
{
	strfunc_spec_m1.init = spec_m1_init;
	strfunc_spec_m1.getModeMenu = spec_m1_getModeMenu;
}
//----m1 softkey:the end of
//----m2 softkey:init and func
static void spec_m2_enterInit(void)
{
	if(mrk_onoff[1] == ON)
	{
		mrkx_menuBarUIInit();
		mrkx_menuBar_listInit();
	}
//	str_m2_Menu.background_color_index = 4;
	mx_enter_func(2);
}
static int spec_m2_enter(void *parameter)
{
	spec_m2_enterInit();
	debug("m2 down\n");
	return 0;
}
static void spec_m2_menuInit(void)
{
	str_m2_Menu.func = spec_m2_enter;
	str_m2_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_m2_Menu.pi8_text = cp_m2[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_m2_init(void)
{
	spec_m2_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_m2_getModeMenu(void)
{
	return &str_m2_Menu;
}
static void spec_m2_strInit(void)
{
	strfunc_spec_m2.init = spec_m2_init;
	strfunc_spec_m2.getModeMenu = spec_m2_getModeMenu;
}
//----m2 softkey:the end of
//----m3 softkey:init and func
static void spec_m3_enterInit(void)
{
	if(mrk_onoff[2] == ON)
	{
		mrkx_menuBarUIInit();
		mrkx_menuBar_listInit();
	}
//	str_m3_Menu.background_color_index = 4;
	mx_enter_func(3);
}
static int spec_m3_enter(void *parameter)
{
	spec_m3_enterInit();
	debug("m3 down\n");
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_m3_menuInit(void)
{
	str_m3_Menu.func = spec_m3_enter;
	str_m3_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_m3_Menu.pi8_text = cp_m3[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_m3_init(void)
{
	spec_m3_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_m3_getModeMenu(void)
{
	return &str_m3_Menu;
}
static void spec_m3_strInit(void)
{
	strfunc_spec_m3.init = spec_m3_init;
	strfunc_spec_m3.getModeMenu = spec_m3_getModeMenu;
}
//----m3 softkey:the end of
//----m4 softkey:init and func
static void spec_m4_enterInit(void)
{
	if(mrk_onoff[3] == ON)
	{
		mrkx_menuBarUIInit();
		mrkx_menuBar_listInit();
	}
//	str_m4_Menu.background_color_index = 4;
	mx_enter_func(4);
}
static int spec_m4_enter(void *parameter)
{
	spec_m4_enterInit();
	debug("m4 down\n");
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_m4_menuInit(void)
{
	str_m4_Menu.func = spec_m4_enter;
	str_m4_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_m4_Menu.pi8_text = cp_m4[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_m4_init(void)
{
	spec_m4_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_m4_getModeMenu(void)
{
	return &str_m4_Menu;
}
static void spec_m4_strInit(void)
{
	strfunc_spec_m4.init = spec_m4_init;
	strfunc_spec_m4.getModeMenu = spec_m4_getModeMenu;
}
//----m4 softkey:the end of

//--- marker more back softkey:init and func
static void spec_mrk_more_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_marker_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_mrk_more_back_enter(void *parameter)
{
	spec_mrk_more_back_enterInit();
	debug("marker more back\n");
	return 0;
}
static void spec_mrk_more_back_menuInit(void)
{
	str_mrk_more_back_Menu.func = spec_mrk_more_back_enter;
	str_mrk_more_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_mrk_more_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrk_more_back_init(void)
{
	spec_mrk_more_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrk_more_back_getModeMenu(void)
{
	return &str_mrk_more_back_Menu;
}
static void spec_mrk_more_back_strInit(void)
{
	strfunc_spec_mrk_more_back.init = spec_mrk_more_back_init;
	strfunc_spec_mrk_more_back.getModeMenu = spec_mrk_more_back_getModeMenu;
}
//----marker more back softkey:the end of

//----more softkey:init and func
static void spec_more_enterInit(void)
{
	marker_more_menuBarUIInit();
	marker_more_menuBar_listInit();
}
static int spec_more_enter(void *parameter)
{
	spec_more_enterInit();
	debug("more down\n");
	return 0;
}
static void spec_more_menuInit(void)
{
	str_more_Menu.func = spec_more_enter;
	str_more_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_more_Menu.pi8_text = cp_more[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_more_init(void)
{
	spec_more_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_more_getModeMenu(void)
{
	return &str_more_Menu;
}
static void spec_more_strInit(void)
{
	strfunc_spec_more.init = spec_more_init;
	strfunc_spec_more.getModeMenu = spec_more_getModeMenu;
}
//----more softkey:the end of
//----alloff softkey:init and func
static void spec_alloff_enterInit(void)
{
	spec_mrk_alloff_func();
}
static int spec_alloff_enter(void *parameter)
{
	spec_alloff_enterInit();
	debug("alloff down\n");
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_alloff_menuInit(void)
{
	str_alloff_Menu.func = spec_alloff_enter;
	str_alloff_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_alloff_Menu.pi8_text = cp_alloff[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_alloff_init(void)
{
	spec_alloff_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_alloff_getModeMenu(void)
{
	return &str_alloff_Menu;
}
static void spec_alloff_strInit(void)
{
	strfunc_spec_alloff.init = spec_alloff_init;
	strfunc_spec_alloff.getModeMenu = spec_alloff_getModeMenu;
}
//----alloff softkey:the end of
//----delta softkey:init and func
static void spec_delta_enterInit(void)
{
	marker_delta_menuBarUIInit();
	marker_delta_menuBar_listInit();
}
static int spec_delta_enter(void *parameter)
{
	spec_delta_enterInit();
	debug("delta down\n");
	return 0;
}
static void spec_delta_menuInit(void)
{
	str_delta_Menu.func = spec_delta_enter;
	str_delta_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_delta_Menu.pi8_text = cp_delta[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_delta_init(void)
{
	spec_delta_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_delta_getModeMenu(void)
{
	return &str_delta_Menu;
}
static void spec_delta_strInit(void)
{
	strfunc_spec_delta.init = spec_delta_init;
	strfunc_spec_delta.getModeMenu = spec_delta_getModeMenu;
}
//----delta softkey:the end of
//----delta_m2_m1 softkey:init and func
static void spec_delta_m2_m1_enterInit(void)
{
	spec_mrk_delta_ref_mx(SPEC_MRK_DELTA_REF_M1,&spec_mrk_delta_enable[0]);	//ref to m1
	if(spec_mrk_delta_enable[0]  == true)
		str_delta_ref_m1_Menu.background_color_index = 4;
	else
		str_delta_ref_m1_Menu.background_color_index = 0;
}
static int spec_delta_m2_m1_enter(void *parameter)
{
	spec_delta_m2_m1_enterInit();
	debug("delta_m2_m1 down\n");
	return 0;
}
static void spec_delta_m2_m1_menuInit(void)
{
	str_delta_ref_m1_Menu.func = spec_delta_m2_m1_enter;
	str_delta_ref_m1_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_delta_ref_m1_Menu.pi8_text = cp_m2_m1[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_delta_m2_m1_init(void)
{
	spec_delta_m2_m1_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_delta_m2_m1_getModeMenu(void)
{
	return &str_delta_ref_m1_Menu;
}
static void spec_delta_m2_m1_strInit(void)
{
	strfunc_spec_delta_m2_m1.init = spec_delta_m2_m1_init;
	strfunc_spec_delta_m2_m1.getModeMenu = spec_delta_m2_m1_getModeMenu;
}
//----delta_m2_m1 softkey:the end of
//----delta_m3_m1 softkey:init and func
static void spec_delta_m3_m1_enterInit(void)
{
	spec_mrk_delta_ref_mx(SPEC_MRK_DELTA_REF_M2,&spec_mrk_delta_enable[1]);	//ref to m2
	if(spec_mrk_delta_enable[1]  == true)
		str_delta_ref_m2_Menu.background_color_index = 4;
	else
		str_delta_ref_m2_Menu.background_color_index = 0;
}
static int spec_delta_m3_m1_enter(void *parameter)
{
	spec_delta_m3_m1_enterInit();
	debug("delta_m3_m1 down\n");
	return 0;
}
static void spec_delta_m3_m1_menuInit(void)
{
	str_delta_ref_m2_Menu.func = spec_delta_m3_m1_enter;
	str_delta_ref_m2_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_delta_ref_m2_Menu.pi8_text = cp_m3_m1[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_delta_m3_m1_init(void)
{
	spec_delta_m3_m1_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_delta_m3_m1_getModeMenu(void)
{
	return &str_delta_ref_m2_Menu;
}
static void spec_delta_m3_m1_strInit(void)
{
	strfunc_spec_delta_m3_m1.init = spec_delta_m3_m1_init;
	strfunc_spec_delta_m3_m1.getModeMenu = spec_delta_m3_m1_getModeMenu;
}
//----delta_m3_m1 softkey:the end of
//----delta_m4_m1 softkey:init and func
static void spec_delta_m4_m1_enterInit(void)
{
	spec_mrk_delta_ref_mx(SPEC_MRK_DELTA_REF_M3,&spec_mrk_delta_enable[2]);	//ref to m3
	if(spec_mrk_delta_enable[2]  == true)
		str_delta_ref_m3_Menu.background_color_index = 4;
	else
		str_delta_ref_m3_Menu.background_color_index = 0;
}
static int spec_delta_m4_m1_enter(void *parameter)
{
	spec_delta_m4_m1_enterInit();
	debug("delta_m4_m1 down\n");
	return 0;
}
static void spec_delta_m4_m1_menuInit(void)
{
	str_delta_ref_m3_Menu.func = spec_delta_m4_m1_enter;
	str_delta_ref_m3_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_delta_ref_m3_Menu.pi8_text = cp_m4_m1[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_delta_m4_m1_init(void)
{
	spec_delta_m4_m1_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_delta_m4_m1_getModeMenu(void)
{
	return &str_delta_ref_m3_Menu;
}
static void spec_delta_m4_m1_strInit(void)
{
	strfunc_spec_delta_m4_m1.init = spec_delta_m4_m1_init;
	strfunc_spec_delta_m4_m1.getModeMenu = spec_delta_m4_m1_getModeMenu;
}
//----delta_m4_m1 softkey:the end of
//----delta_back softkey:init and func
static void spec_delta_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_marker_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_delta_back_enter(void *parameter)
{
	spec_delta_back_enterInit();
	debug("delta_back down\n");
	return 0;
}
static void spec_delta_back_menuInit(void)
{
	str_delta_back_Menu.func = spec_delta_back_enter;
	str_delta_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_delta_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_delta_back_init(void)
{
	spec_delta_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_delta_back_getModeMenu(void)
{
	return &str_delta_back_Menu;
}
static void spec_delta_back_strInit(void)
{
	strfunc_spec_delta_back.init = spec_delta_back_init;
	strfunc_spec_delta_back.getModeMenu = spec_delta_back_getModeMenu;
}
//----delta_back softkey:the end of
//----delta_m3_m2 softkey:init and func
static void spec_delta_m3_m2_enterInit(void)
{
	spec_mrk_delta_ref_mx(SPEC_MRK_DELTA_REF_M4,&spec_mrk_delta_enable[3]);	//ref to m4
	if(spec_mrk_delta_enable[3]  == true)
		str_delta_ref_m4_Menu.background_color_index = 4;
	else
		str_delta_ref_m4_Menu.background_color_index = 0;
}
static int spec_delta_m3_m2_enter(void *parameter)
{
	spec_delta_m3_m2_enterInit();
	debug("delta_m3_m2 down\n");
	return 0;
}
static void spec_delta_m3_m2_menuInit(void)
{
	str_delta_ref_m4_Menu.func = spec_delta_m3_m2_enter;
	str_delta_ref_m4_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_delta_ref_m4_Menu.pi8_text = cp_m3_m2[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_delta_m3_m2_init(void)
{
	spec_delta_m3_m2_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_delta_m3_m2_getModeMenu(void)
{
	return &str_delta_ref_m4_Menu;
}
static void spec_delta_m3_m2_strInit(void)
{
	strfunc_spec_delta_m3_m2.init = spec_delta_m3_m2_init;
	strfunc_spec_delta_m3_m2.getModeMenu = spec_delta_m3_m2_getModeMenu;
}
//----delta_m3_m2 softkey:the end of

//****trace's submenu*************
//----traceAB softkey:init and func
static void spec_traceAB_enterInit(void)
{
	traceAB_switch_func();
	if(spec_trace == A)
		str_traceAB_Menu.background_color_index = 7;
	else
		str_traceAB_Menu.background_color_index = 8;
}
static int spec_traceAB_enter(void *parameter)
{
	spec_traceAB_enterInit();
	debug("A/B down\n");//"normal"
	return 0;
}
static void spec_traceAB_menuInit(void)
{
	str_traceAB_Menu.func = spec_traceAB_enter;
	str_traceAB_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_traceAB_Menu.pi8_text = cp_traceAB[str_lan_theme.en_lan][APP_SPEC_NAME];
	if(spec_trace == A)
		str_traceAB_Menu.background_color_index = 7;
	else
		str_traceAB_Menu.background_color_index = 8;
}
static bool spec_traceAB_init(void)
{
	spec_traceAB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_traceAB_getModeMenu(void)
{
	return &str_traceAB_Menu;
}
static void spec_traceAB_strInit(void)
{
	strfunc_spec_traceAB.init = spec_traceAB_init;
	strfunc_spec_traceAB.getModeMenu = spec_traceAB_getModeMenu;
}
//----traceAB softkey:the end of
//----maxhold softkey:init and func
static void spec_maxhold_enterInit(void)
{
	trace_maxhold_func();
}
static int spec_maxhold_enter(void *parameter)
{
	spec_maxhold_enterInit();
	debug("maxhold down\n");//"traceA"
	return 0;
}
static void spec_maxhold_menuInit(void)
{
	str_maxhold_Menu.func = spec_maxhold_enter;
	str_maxhold_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_maxhold_Menu.pi8_text = cp_maxhold[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_maxhold_init(void)
{
	spec_maxhold_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_maxhold_getModeMenu(void)
{
	return &str_maxhold_Menu;
}
static void spec_maxhold_strInit(void)
{
	strfunc_spec_maxhold.init = spec_maxhold_init;
	strfunc_spec_maxhold.getModeMenu = spec_maxhold_getModeMenu;
}
//----maxhold softkey:the end of
//----view softkey:init and func
static void spec_view_enterInit(void)
{
	trace_view_func();
}
static int spec_view_enter(void *parameter)
{
	spec_view_enterInit();
	debug("view down\n");	//"TraceB"
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_view_menuInit(void)
{
	str_view_Menu.func = spec_view_enter;
	str_view_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_view_Menu.pi8_text = cp_view[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_view_init(void)
{
	spec_view_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_view_getModeMenu(void)
{
	return &str_view_Menu;
}
static void spec_view_strInit(void)
{
	strfunc_spec_view.init = spec_view_init;
	strfunc_spec_view.getModeMenu = spec_view_getModeMenu;
}
//----view softkey:the end of
//----minhold softkey:init and func
static void spec_minhold_enterInit(void)
{
	trace_minhold_func();
}
static int spec_minhold_enter(void *parameter)
{
	spec_minhold_enterInit();
	debug("minhold down\n");
	return 0;
}
static void spec_minhold_menuInit(void)
{
	str_minhold_Menu.func = spec_minhold_enter;
	str_minhold_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_minhold_Menu.pi8_text = cp_minhold[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_minhold_init(void)
{
	spec_minhold_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_minhold_getModeMenu(void)
{
	return &str_minhold_Menu;
}
static void spec_minhold_strInit(void)
{
	strfunc_spec_minhold.init = spec_minhold_init;
	strfunc_spec_minhold.getModeMenu = spec_minhold_getModeMenu;
}
//----minhold softkey:the end of
//----clear softkey:init and func
static void spec_clear_enterInit(void)
{
	extern SPEC_TRACE spec_trace;
	trace_clear_func(spec_trace, 1);
}
static int spec_clear_enter(void *parameter)
{
	spec_clear_enterInit();
	debug("clear down\n");
	return 0;
}
static void spec_clear_menuInit(void)
{
	str_clear_Menu.func = spec_clear_enter;
	str_clear_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_clear_Menu.pi8_text = cp_clear[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_clear_init(void)
{
	spec_clear_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_clear_getModeMenu(void)
{
	return &str_clear_Menu;
}
static void spec_clear_strInit(void)
{
	strfunc_spec_clear.init = spec_clear_init;
	strfunc_spec_clear.getModeMenu = spec_clear_getModeMenu;
}
//----clear softkey:the end of
//----AaddB softkey:init and func
static void spec_AaddB_enterInit(void)
{

}
static int spec_AaddB_enter(void *parameter)
{
	spec_AaddB_enterInit();
	debug("AaddB down\n");
//	strfunc_appBar.app_func_set(spec_center_main);
	return 0;
}
static void spec_AaddB_menuInit(void)
{
	str_AaddB_Menu.func = spec_AaddB_enter;
	str_AaddB_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_AaddB_Menu.pi8_text = cp_AaddB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_AaddB_init(void)
{
	spec_AaddB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_AaddB_getModeMenu(void)
{
	return &str_AaddB_Menu;
}
static void spec_AaddB_strInit(void)
{
	strfunc_spec_AaddB.init = spec_AaddB_init;
	strfunc_spec_AaddB.getModeMenu = spec_AaddB_getModeMenu;
}
//----AaddB softkey:the end of



//----center_Hz softkey:init and func
static void spec_center_Hz_enterInit(void)
{
	center_freq_limit(1);
	exit_freq_text_edit();
	spec_switch_edit_obj_enable(true);
	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_center_Hz_enter(void *parameter)
{
	spec_center_Hz_enterInit();
	debug("center_Hz down\n");
	return 0;
}
static void spec_center_Hz_menuInit(void)
{
	str_center_Hz_Menu.func = spec_center_Hz_enter;
	str_center_Hz_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_center_Hz_Menu.pi8_text = cp_Hz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_center_Hz_init(void)
{
	spec_center_Hz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_Hz_getModeMenu(void)
{
	return &str_center_Hz_Menu;
}
static void spec_center_Hz_strInit(void)
{
	strfunc_spec_center_Hz.init = spec_center_Hz_init;
	strfunc_spec_center_Hz.getModeMenu = spec_center_Hz_getModeMenu;
}
//----center_Hz softkey:the end of
//----center_kHz softkey:init and func
static void spec_center_kHz_enterInit(void)
{
	center_freq_limit(1000);
	exit_freq_text_edit();
	spec_switch_edit_obj_enable(true);
	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_center_kHz_enter(void *parameter)
{
	spec_center_kHz_enterInit();
	debug("center_kHz down\n");
	return 0;
}
static void spec_center_kHz_menuInit(void)
{
	str_center_kHz_Menu.func = spec_center_kHz_enter;
	str_center_kHz_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_center_kHz_Menu.pi8_text = cp_kHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_center_kHz_init(void)
{
	spec_center_kHz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_kHz_getModeMenu(void)
{
	return &str_center_kHz_Menu;
}
static void spec_center_kHz_strInit(void)
{
	strfunc_spec_center_kHz.init = spec_center_kHz_init;
	strfunc_spec_center_kHz.getModeMenu = spec_center_kHz_getModeMenu;
}
//----center_kHz softkey:the end of
//----center_MHz softkey:init and func
static void spec_center_MHz_enterInit(void)
{
	center_freq_limit(1000000);
	exit_freq_text_edit();
	spec_switch_edit_obj_enable(true);
	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_center_MHz_enter(void *parameter)
{
	spec_center_MHz_enterInit();
	debug("center_MHz down\n");
	return 0;
}
static void spec_center_MHz_menuInit(void)
{
	str_center_MHz_Menu.func = spec_center_MHz_enter;
	str_center_MHz_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_center_MHz_Menu.pi8_text = cp_MHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_center_MHz_init(void)
{
	spec_center_MHz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_MHz_getModeMenu(void)
{
	return &str_center_MHz_Menu;
}
static void spec_center_MHz_strInit(void)
{
	strfunc_spec_center_MHz.init = spec_center_MHz_init;
	strfunc_spec_center_MHz.getModeMenu = spec_center_MHz_getModeMenu;
}
//----center_kHz softkey:the end of
//----center_GHz softkey:init and func
static void spec_center_GHz_enterInit(void)
{
	center_freq_limit(1000000000);
	exit_freq_text_edit();
	spec_switch_edit_obj_enable(true);
	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_center_GHz_enter(void *parameter)
{
	spec_center_GHz_enterInit();
	debug("center_GHz down\n");
	return 0;
}
static void spec_center_GHz_menuInit(void)
{
	str_center_GHz_Menu.func = spec_center_GHz_enter;
	str_center_GHz_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_center_GHz_Menu.pi8_text = cp_GHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_center_GHz_init(void)
{
	spec_center_GHz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_GHz_getModeMenu(void)
{
	return &str_center_GHz_Menu;
}
static void spec_center_GHz_strInit(void)
{
	strfunc_spec_center_GHz.init = spec_center_GHz_init;
	strfunc_spec_center_GHz.getModeMenu = spec_center_GHz_getModeMenu;
}
//----center_GHz softkey:the end of
//----center_delete softkey:init and func
static void spec_center_delete_enterInit(void)
{
	delete_ta_char();
}
static int spec_center_delete_enter(void *parameter)
{
	spec_center_delete_enterInit();
	debug("delete down\n");
	return 0;
}
static int spec_center_delete_longenter(void *parameter)
{
	delete_ta_text();
	debug("delete longfunc\n");
	return 0;
}
static void spec_center_delete_menuInit(void)
{
	str_center_delete_Menu.func = spec_center_delete_enter;
	str_center_delete_Menu.longfunc = spec_center_delete_longenter;
	str_center_delete_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_center_delete_Menu.u16_longkeyBind = KEY_NOR_F5_LONG;
	str_center_delete_Menu.pi8_text = cp_delete[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_center_delete_init(void)
{
	spec_center_delete_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_center_delete_getModeMenu(void)
{
	return &str_center_delete_Menu;
}
static void spec_center_delete_strInit(void)
{
	strfunc_spec_center_delete.init = spec_center_delete_init;
	strfunc_spec_center_delete.getModeMenu = spec_center_delete_getModeMenu;
}
//----center_delete softkey:the end of
//----char_delete_f4 softkey:init and func
static void spec_char_delete_f4_enterInit(void)
{
	delete_ta_char();
}
static int spec_char_delete_f4_enter(void *parameter)
{
	spec_char_delete_f4_enterInit();
	debug("delete down\n");
	return 0;
}

static void spec_char_delete_f4_menuInit(void)
{
	str_char_delete_f4_Menu.func = spec_char_delete_f4_enter;
	str_char_delete_f4_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_char_delete_f4_Menu.pi8_text = cp_delete[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_char_delete_f4_init(void)
{
	spec_char_delete_f4_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_char_delete_f4_getModeMenu(void)
{
	return &str_char_delete_f4_Menu;
}
static void spec_char_delete_f4_strInit(void)
{
	strfunc_spec_char_delete_f4.init = spec_char_delete_f4_init;
	strfunc_spec_char_delete_f4.getModeMenu = spec_char_delete_f4_getModeMenu;
}
//----char_delete_f4 softkey:the end of

//----span sub menu-------------------
//----span_full softkey:init and func
static void spec_span_full_enterInit(void)
{
	spec_span_full_func();
//	exit_span_text_edit();
//	spec_switch_edit_obj_enable(true);
//	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_span_full_enter(void *parameter)
{
	spec_span_full_enterInit();
	debug("span full down\n");
	return 0;
}
static void spec_span_full_menuInit(void)
{
	str_span_full_Menu.func = spec_span_full_enter;
	str_span_full_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_span_full_Menu.pi8_text = cp_fullspan[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_span_full_init(void)
{
	spec_span_full_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_span_full_getModeMenu(void)
{
	return &str_span_full_Menu;
}
static void spec_span_full_strInit(void)
{
	strfunc_spec_span_full.init = spec_span_full_init;
	strfunc_spec_span_full.getModeMenu = spec_span_full_getModeMenu;
}
//----span_full softkey:the end of
//----span_zero softkey:init and func
static void spec_span_zero_enterInit(void)
{
	spec_span_zero_func(true);
//	exit_span_text_edit();
//	spec_switch_edit_obj_enable(true);
//	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_span_zero_enter(void *parameter)
{
#if ENABLE_ZERO_SPAN
	spec_span_zero_enterInit();
#endif
//	debug("span zero down\n");
	return 0;
}
static void spec_span_zero_menuInit(void)
{
	str_span_zero_Menu.func = spec_span_zero_enter;
	str_span_zero_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_span_zero_Menu.pi8_text = cp_zerospan[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_span_zero_init(void)
{
	spec_span_zero_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_span_zero_getModeMenu(void)
{
	return &str_span_zero_Menu;
}
static void spec_span_zero_strInit(void)
{
	strfunc_spec_span_zero.init = spec_span_zero_init;
	strfunc_spec_span_zero.getModeMenu = spec_span_zero_getModeMenu;
}
//----span_zero softkey:the end of
//----span_last softkey:init and func
static void spec_span_last_enterInit(void)
{
	spec_span_last_func();
//	exit_span_text_edit();
//	spec_switch_edit_obj_enable(true);
//	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_span_last_enter(void *parameter)
{
	spec_span_last_enterInit();
	debug("span last down\n");
	return 0;
}
static void spec_span_last_menuInit(void)
{
	str_span_last_Menu.func = spec_span_last_enter;
	str_span_last_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_span_last_Menu.pi8_text = cp_lastspan[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_span_last_init(void)
{
	spec_span_last_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_span_last_getModeMenu(void)
{
	return &str_span_last_Menu;
}
static void spec_span_last_strInit(void)
{
	strfunc_spec_span_last.init = spec_span_last_init;
	strfunc_spec_span_last.getModeMenu = spec_span_last_getModeMenu;
}
//----span_last softkey:the end of

//----span_round softkey:init and func
static void spec_span_round_enterInit(void)
{
//	spec_center_step_menu_enterInit(1);
	spec_step_flag = 1;
//	spec_center_step_round_func(4);
	spec_center_round_menuBarUIInit();
	spec_center_round_menuBar_listInit();

}
static int spec_span_round_enter(void *parameter)
{
	spec_span_round_enterInit();
	debug("span round down\n");
	return 0;
}
static void spec_span_round_menuInit(void)
{
	str_span_round_Menu.func = spec_span_round_enter;
	str_span_round_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_span_round_Menu.pi8_text = cp_round[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_span_round_init(void)
{
	spec_span_round_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_span_round_getModeMenu(void)
{
	return &str_span_round_Menu;
}
static void spec_span_round_strInit(void)
{
	strfunc_spec_span_round.init = spec_span_round_init;
	strfunc_spec_span_round.getModeMenu = spec_span_round_getModeMenu;
}
//----span_stepset softkey:the end of

//----span sub menu back softkey:init and func
static void spec_span_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_span_back_enter(void *parameter)
{
	spec_span_back_enterInit();
	debug("back to span func\n");
	return 0;
}
static void spec_span_back_menuInit(void)
{
	str_span_back_Menu.func = spec_span_back_enter;
	str_span_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_span_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_span_back_init(void)
{
	spec_span_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_span_back_getModeMenu(void)
{
	return &str_span_back_Menu;
}
static void spec_span_back_strInit(void)
{
	strfunc_spec_span_back.init = spec_span_back_init;
	strfunc_spec_span_back.getModeMenu = spec_span_back_getModeMenu;
}
//----span sub menu back softkey:the end of

//----span_Hz softkey:init and func
static void spec_span_Hz_enterInit(void)
{
	span_bandwidth_limit(1);
	exit_span_text_edit();
	spec_switch_edit_obj_enable(true);
	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_span_Hz_enter(void *parameter)
{
	spec_span_Hz_enterInit();
	debug("span_Hz down\n");
	return 0;
}
static void spec_span_Hz_menuInit(void)
{
	str_center_Hz_Menu.func = spec_span_Hz_enter;
	str_center_Hz_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_center_Hz_Menu.pi8_text = cp_Hz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_span_Hz_init(void)
{
	spec_span_Hz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_span_Hz_getModeMenu(void)
{
	return &str_center_Hz_Menu;
}
static void spec_span_Hz_strInit(void)
{
	strfunc_spec_center_Hz.init = spec_span_Hz_init;
	strfunc_spec_center_Hz.getModeMenu = spec_span_Hz_getModeMenu;
}
//----span_Hz softkey:the end of
//----span_kHz softkey:init and func
static void spec_span_kHz_enterInit(void)
{
	span_bandwidth_limit(1000);
	exit_span_text_edit();
	spec_switch_edit_obj_enable(true);
	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_span_kHz_enter(void *parameter)
{
	spec_span_kHz_enterInit();
	debug("span_kHz down\n");
	return 0;
}
static void spec_span_kHz_menuInit(void)
{
	str_center_kHz_Menu.func = spec_span_kHz_enter;
	str_center_kHz_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_center_kHz_Menu.pi8_text = cp_kHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_span_kHz_init(void)
{
	spec_span_kHz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_span_kHz_getModeMenu(void)
{
	return &str_center_kHz_Menu;
}
static void spec_span_kHz_strInit(void)
{
	strfunc_spec_center_kHz.init = spec_span_kHz_init;
	strfunc_spec_center_kHz.getModeMenu = spec_span_kHz_getModeMenu;
}
//----span_kHz softkey:the end of
//----span_MHz softkey:init and func
static void spec_span_MHz_enterInit(void)
{
	span_bandwidth_limit(1000000);
	exit_span_text_edit();
	spec_switch_edit_obj_enable(true);
	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_span_MHz_enter(void *parameter)
{
	spec_span_MHz_enterInit();
	debug("span_MHz down\n");
	return 0;
}
static void spec_span_MHz_menuInit(void)
{
	str_center_MHz_Menu.func = spec_span_MHz_enter;
	str_center_MHz_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_center_MHz_Menu.pi8_text = cp_MHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_span_MHz_init(void)
{
	spec_span_MHz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_span_MHz_getModeMenu(void)
{
	return &str_center_MHz_Menu;
}
static void spec_span_MHz_strInit(void)
{
	strfunc_spec_center_MHz.init = spec_span_MHz_init;
	strfunc_spec_center_MHz.getModeMenu = spec_span_MHz_getModeMenu;
}
//----span_MHz softkey:the end of
//----span_GHz softkey:init and func
static void spec_span_GHz_enterInit(void)
{
	span_bandwidth_limit(1000000000);
	exit_span_text_edit();
	spec_switch_edit_obj_enable(true);
	strfunc_menuBar.changeHead(str_freq_span_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_span_GHz_enter(void *parameter)
{
	spec_span_GHz_enterInit();
	debug("span_GHz down\n");
	return 0;
}
static void spec_span_GHz_menuInit(void)
{
	str_center_GHz_Menu.func = spec_span_GHz_enter;
	str_center_GHz_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_center_GHz_Menu.pi8_text = cp_GHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_span_GHz_init(void)
{
	spec_span_GHz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_span_GHz_getModeMenu(void)
{
	return &str_center_GHz_Menu;
}
static void spec_span_GHz_strInit(void)
{
	strfunc_spec_center_GHz.init = spec_span_GHz_init;
	strfunc_spec_center_GHz.getModeMenu = spec_span_GHz_getModeMenu;
}
//----span_GHz softkey:the end of

//----freq step custom softkey:the start
void spec_freq_step_custom_edit_enterInit(void)
{
	freq_step_menuBarUIInit();
	center_menuBar_listInit();
}
//----freq_step_Hz softkey:init and func
static void spec_freq_step_Hz_enterInit(void)
{
	freq_step_limit(1);
//	spec_shift_step_exit();
	strfunc_menuBar.changeHead(str_spec_step_sub_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_step_sub_center_custom_func();
//	spec_step_exit_active_centerorspan_type();
}
static int spec_freq_step_Hz_enter(void *parameter)
{
	spec_freq_step_Hz_enterInit();
	debug("step_Hz down\n");
	return 0;
}
static void spec_freq_step_Hz_menuInit(void)
{
	str_center_Hz_Menu.func = spec_freq_step_Hz_enter;
	str_center_Hz_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_center_Hz_Menu.pi8_text = cp_Hz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_freq_step_Hz_init(void)
{
	spec_freq_step_Hz_menuInit();
	return true;
}
static menuStr * spec_freq_step_Hz_getModeMenu(void)
{
	return &str_center_Hz_Menu;
}
static void spec_freq_step_Hz_strInit(void)
{
	strfunc_spec_center_Hz.init = spec_freq_step_Hz_init;
	strfunc_spec_center_Hz.getModeMenu = spec_freq_step_Hz_getModeMenu;
}
//----freq_step_Hz softkey:the end of
//----freq_step_kHz softkey:init and func
static void spec_freq_step_kHz_enterInit(void)
{
	freq_step_limit(1000);
//	spec_shift_step_exit();
	strfunc_menuBar.changeHead(str_spec_step_sub_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_step_sub_center_custom_func();
//	spec_step_exit_active_centerorspan_type();
}
static int spec_freq_step_kHz_enter(void *parameter)
{
	spec_freq_step_kHz_enterInit();
	debug("step_kHz down\n");
	return 0;
}
static void spec_freq_step_kHz_menuInit(void)
{
	str_center_kHz_Menu.func = spec_freq_step_kHz_enter;
	str_center_kHz_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_center_kHz_Menu.pi8_text = cp_kHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_freq_step_kHz_init(void)
{
	spec_freq_step_kHz_menuInit();
	return true;
}
static menuStr * spec_freq_step_kHz_getModeMenu(void)
{
	return &str_center_kHz_Menu;
}
static void spec_freq_step_kHz_strInit(void)
{
	strfunc_spec_center_kHz.init = spec_freq_step_kHz_init;
	strfunc_spec_center_kHz.getModeMenu = spec_freq_step_kHz_getModeMenu;
}
//----freq_step_kHz softkey:the end of
//----freq_step_MHz softkey:init and func
static void spec_freq_step_MHz_enterInit(void)
{
	freq_step_limit(1000000);
//	spec_shift_step_exit();
	strfunc_menuBar.changeHead(str_spec_step_sub_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_step_sub_center_custom_func();
//	spec_step_exit_active_centerorspan_type();
}
static int spec_freq_step_MHz_enter(void *parameter)
{
	spec_freq_step_MHz_enterInit();
	debug("step_MHz down\n");
	return 0;
}
static void spec_freq_step_MHz_menuInit(void)
{
	str_center_MHz_Menu.func = spec_freq_step_MHz_enter;
	str_center_MHz_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_center_MHz_Menu.pi8_text = cp_MHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_freq_step_MHz_init(void)
{
	spec_freq_step_MHz_menuInit();
	return true;
}
static menuStr * spec_freq_step_MHz_getModeMenu(void)
{
	return &str_center_MHz_Menu;
}
static void spec_freq_step_MHz_strInit(void)
{
	strfunc_spec_center_MHz.init = spec_freq_step_MHz_init;
	strfunc_spec_center_MHz.getModeMenu = spec_freq_step_MHz_getModeMenu;
}
//----freq_step_MHz softkey:the end of
//----freq_step_GHz softkey:init and func
static void spec_freq_step_GHz_enterInit(void)
{
	freq_step_limit(1000000000);
//	spec_shift_step_exit();
	strfunc_menuBar.changeHead(str_spec_step_sub_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_step_sub_center_custom_func();
//	spec_step_exit_active_centerorspan_type();
}
static int spec_freq_step_GHz_enter(void *parameter)
{
	spec_freq_step_GHz_enterInit();
	debug("step_GHz down\n");
	return 0;
}
static void spec_freq_step_GHz_menuInit(void)
{
	str_center_GHz_Menu.func = spec_freq_step_GHz_enter;
	str_center_GHz_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_center_GHz_Menu.pi8_text = cp_GHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_freq_step_GHz_init(void)
{
	spec_freq_step_GHz_menuInit();
	return true;
}
static menuStr * spec_freq_step_GHz_getModeMenu(void)
{
	return &str_center_GHz_Menu;
}
static void spec_freq_step_GHz_strInit(void)
{
	strfunc_spec_center_GHz.init = spec_freq_step_GHz_init;
	strfunc_spec_center_GHz.getModeMenu = spec_freq_step_GHz_getModeMenu;
}
//----freq_step_GHz softkey:the end of
//----peak freqgap custom softkey:the end of
//----peak freqgap custom softkey:the start
void spec_peak_frqgap_custom_edit_enterInit(void)
{
	peak_freqgap_menuBarUIInit();
	center_menuBar_listInit();
}
//----peak freqgap_Hz softkey:init and func
static void spec_peak_freqgap_Hz_enterInit(void)
{
	exit_peakfreqgap_lab_set_text(1);
	strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_freqgap_Hz_enter(void *parameter)
{
	spec_peak_freqgap_Hz_enterInit();
	debug("freqgap step_Hz down\n");
	return 0;
}
static void spec_peak_freqgap_Hz_menuInit(void)
{
	str_center_Hz_Menu.func = spec_peak_freqgap_Hz_enter;
	str_center_Hz_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_center_Hz_Menu.pi8_text = cp_Hz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_freqgap_Hz_init(void)
{
	spec_peak_freqgap_Hz_menuInit();
	return true;
}
static menuStr * spec_peak_freqgap_Hz_getModeMenu(void)
{
	return &str_center_Hz_Menu;
}
static void spec_peak_freqgap_Hz_strInit(void)
{
	strfunc_spec_center_Hz.init = spec_peak_freqgap_Hz_init;
	strfunc_spec_center_Hz.getModeMenu = spec_peak_freqgap_Hz_getModeMenu;
}
//----peak_freqgap_Hz softkey:the end of
//----peak_freqgap_kHz softkey:init and func
static void spec_peak_freqgap_kHz_enterInit(void)
{
	exit_peakfreqgap_lab_set_text(1000);
	strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_freqgap_kHz_enter(void *parameter)
{
	spec_peak_freqgap_kHz_enterInit();
	debug("freqgap step_kHz down\n");
	return 0;
}
static void spec_peak_freqgap_kHz_menuInit(void)
{
	str_center_kHz_Menu.func = spec_peak_freqgap_kHz_enter;
	str_center_kHz_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_center_kHz_Menu.pi8_text = cp_kHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_freqgap_kHz_init(void)
{
	spec_peak_freqgap_kHz_menuInit();
	return true;
}
static menuStr * spec_peak_freqgap_kHz_getModeMenu(void)
{
	return &str_center_kHz_Menu;
}
static void spec_peak_freqgap_kHz_strInit(void)
{
	strfunc_spec_center_kHz.init = spec_peak_freqgap_kHz_init;
	strfunc_spec_center_kHz.getModeMenu = spec_peak_freqgap_kHz_getModeMenu;
}
//----peak_freqgap_kHz softkey:the end of
//----peak_freqgap_MHz softkey:init and func
static void spec_peak_freqgap_MHz_enterInit(void)
{
	exit_peakfreqgap_lab_set_text(1000000);
	strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_freqgap_MHz_enter(void *parameter)
{
	spec_peak_freqgap_MHz_enterInit();
	debug("freqgap step_MHz down\n");
	return 0;
}
static void spec_peak_freqgap_MHz_menuInit(void)
{
	str_center_MHz_Menu.func = spec_peak_freqgap_MHz_enter;
	str_center_MHz_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_center_MHz_Menu.pi8_text = cp_MHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_freqgap_MHz_init(void)
{
	spec_peak_freqgap_MHz_menuInit();
	return true;
}
static menuStr * spec_peak_freqgap_MHz_getModeMenu(void)
{
	return &str_center_MHz_Menu;
}
static void spec_peak_freqgap_MHz_strInit(void)
{
	strfunc_spec_center_MHz.init = spec_peak_freqgap_MHz_init;
	strfunc_spec_center_MHz.getModeMenu = spec_peak_freqgap_MHz_getModeMenu;
}
//----peak_freqgap_MHz softkey:the end of
//----peak_freqgap_GHz softkey:init and func
static void spec_peak_freqgap_GHz_enterInit(void)
{
	exit_peakfreqgap_lab_set_text(1000000000);
	strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_freqgap_GHz_enter(void *parameter)
{
	spec_peak_freqgap_GHz_enterInit();
	debug("freqgap step_GHz down\n");
	return 0;
}
static void spec_peak_freqgap_GHz_menuInit(void)
{
	str_center_GHz_Menu.func = spec_peak_freqgap_GHz_enter;
	str_center_GHz_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_center_GHz_Menu.pi8_text = cp_GHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_freqgap_GHz_init(void)
{
	spec_peak_freqgap_GHz_menuInit();
	return true;
}
static menuStr * spec_peak_freqgap_GHz_getModeMenu(void)
{
	return &str_center_GHz_Menu;
}
static void spec_peak_freqgap_GHz_strInit(void)
{
	strfunc_spec_center_GHz.init = spec_peak_freqgap_GHz_init;
	strfunc_spec_center_GHz.getModeMenu = spec_peak_freqgap_GHz_getModeMenu;
}
//----peak_freqgap_GHz softkey:the end of
//----peak_freqgap custom softkey:the end of

//----peak freqround start softkey:the start
void spec_peak_startfreq_edit_enterInit(void)
{
	peak_startfreq_menuBarUIInit();
	center_menuBar_listInit();
}
//----peak startfreq_Hz softkey:init and func
static void spec_peak_startfreq_Hz_enterInit(void)
{
	exit_peakstartfreq_lab_set_text(1);
	strfunc_menuBar.changeHead(str_freqround_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_startfreq_Hz_enter(void *parameter)
{
	spec_peak_startfreq_Hz_enterInit();
	debug("startfreq step_Hz down\n");
	return 0;
}
static void spec_peak_startfreq_Hz_menuInit(void)
{
	str_center_Hz_Menu.func = spec_peak_startfreq_Hz_enter;
	str_center_Hz_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_center_Hz_Menu.pi8_text = cp_Hz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_startfreq_Hz_init(void)
{
	spec_peak_startfreq_Hz_menuInit();
	return true;
}
static menuStr * spec_peak_startfreq_Hz_getModeMenu(void)
{
	return &str_center_Hz_Menu;
}
static void spec_peak_startfreq_Hz_strInit(void)
{
	strfunc_spec_center_Hz.init = spec_peak_startfreq_Hz_init;
	strfunc_spec_center_Hz.getModeMenu = spec_peak_startfreq_Hz_getModeMenu;
}
//----peak_startfreq_Hz softkey:the end of
//----peak startfreq_kHz softkey:init and func
static void spec_peak_startfreq_kHz_enterInit(void)
{
	exit_peakstartfreq_lab_set_text(1000);
	strfunc_menuBar.changeHead(str_freqround_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_startfreq_kHz_enter(void *parameter)
{
	spec_peak_startfreq_kHz_enterInit();
	debug("startfreq step_kHz down\n");
	return 0;
}
static void spec_peak_startfreq_kHz_menuInit(void)
{
	str_center_kHz_Menu.func = spec_peak_startfreq_kHz_enter;
	str_center_kHz_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_center_kHz_Menu.pi8_text = cp_kHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_startfreq_kHz_init(void)
{
	spec_peak_startfreq_kHz_menuInit();
	return true;
}
static menuStr * spec_peak_startfreq_kHz_getModeMenu(void)
{
	return &str_center_kHz_Menu;
}
static void spec_peak_startfreq_kHz_strInit(void)
{
	strfunc_spec_center_kHz.init = spec_peak_startfreq_kHz_init;
	strfunc_spec_center_kHz.getModeMenu = spec_peak_startfreq_kHz_getModeMenu;
}
//----peak_startfreq_kHz softkey:the end of
//----peak startfreq_MHz softkey:init and func
static void spec_peak_startfreq_MHz_enterInit(void)
{
	exit_peakstartfreq_lab_set_text(1000000);
	strfunc_menuBar.changeHead(str_freqround_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_startfreq_MHz_enter(void *parameter)
{
	spec_peak_startfreq_MHz_enterInit();
	debug("startfreq step_MHz down\n");
	return 0;
}
static void spec_peak_startfreq_MHz_menuInit(void)
{
	str_center_MHz_Menu.func = spec_peak_startfreq_MHz_enter;
	str_center_MHz_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_center_MHz_Menu.pi8_text = cp_MHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_startfreq_MHz_init(void)
{
	spec_peak_startfreq_MHz_menuInit();
	return true;
}
static menuStr * spec_peak_startfreq_MHz_getModeMenu(void)
{
	return &str_center_MHz_Menu;
}
static void spec_peak_startfreq_MHz_strInit(void)
{
	strfunc_spec_center_MHz.init = spec_peak_startfreq_MHz_init;
	strfunc_spec_center_MHz.getModeMenu = spec_peak_startfreq_MHz_getModeMenu;
}
//----peak_startfreq_MHz softkey:the end of
//----peak startfreq_GHz softkey:init and func
static void spec_peak_startfreq_GHz_enterInit(void)
{
	exit_peakstartfreq_lab_set_text(1000000000);
	strfunc_menuBar.changeHead(str_freqround_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_startfreq_GHz_enter(void *parameter)
{
	spec_peak_startfreq_GHz_enterInit();
	debug("startfreq step_GHz down\n");
	return 0;
}
static void spec_peak_startfreq_GHz_menuInit(void)
{
	str_center_GHz_Menu.func = spec_peak_startfreq_GHz_enter;
	str_center_GHz_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_center_GHz_Menu.pi8_text = cp_GHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_startfreq_GHz_init(void)
{
	spec_peak_startfreq_GHz_menuInit();
	return true;
}
static menuStr * spec_peak_startfreq_GHz_getModeMenu(void)
{
	return &str_center_GHz_Menu;
}
static void spec_peak_startfreq_GHz_strInit(void)
{
	strfunc_spec_center_GHz.init = spec_peak_startfreq_GHz_init;
	strfunc_spec_center_GHz.getModeMenu = spec_peak_startfreq_GHz_getModeMenu;
}
//----peak_startfreq_GHz softkey:the end of
//----peak freqround space softkey:the start
void spec_peak_spacefreq_edit_enterInit(void)
{
	peak_spacefreq_menuBarUIInit();
	center_menuBar_listInit();
}
//----peak spacefreq_Hz softkey:init and func
static void spec_peak_spacefreq_Hz_enterInit(void)
{
	exit_peakspacefreq_lab_set_text(1);
	strfunc_menuBar.changeHead(str_freqround_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_spacefreq_Hz_enter(void *parameter)
{
	spec_peak_spacefreq_Hz_enterInit();
	debug("spacefreq step_Hz down\n");
	return 0;
}
static void spec_peak_spacefreq_Hz_menuInit(void)
{
	str_center_Hz_Menu.func = spec_peak_spacefreq_Hz_enter;
	str_center_Hz_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_center_Hz_Menu.pi8_text = cp_Hz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_spacefreq_Hz_init(void)
{
	spec_peak_spacefreq_Hz_menuInit();
	return true;
}
static menuStr * spec_peak_spacefreq_Hz_getModeMenu(void)
{
	return &str_center_Hz_Menu;
}
static void spec_peak_spacefreq_Hz_strInit(void)
{
	strfunc_spec_center_Hz.init = spec_peak_spacefreq_Hz_init;
	strfunc_spec_center_Hz.getModeMenu = spec_peak_spacefreq_Hz_getModeMenu;
}
//----peak_spacefreq_Hz softkey:the end of
//----peak spacefreq_kHz softkey:init and func
static void spec_peak_spacefreq_kHz_enterInit(void)
{
	exit_peakspacefreq_lab_set_text(1000);
	strfunc_menuBar.changeHead(str_freqround_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_spacefreq_kHz_enter(void *parameter)
{
	spec_peak_spacefreq_kHz_enterInit();
	debug("spacefreq step_kHz down\n");
	return 0;
}
static void spec_peak_spacefreq_kHz_menuInit(void)
{
	str_center_kHz_Menu.func = spec_peak_spacefreq_kHz_enter;
	str_center_kHz_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_center_kHz_Menu.pi8_text = cp_kHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_spacefreq_kHz_init(void)
{
	spec_peak_spacefreq_kHz_menuInit();
	return true;
}
static menuStr * spec_peak_spacefreq_kHz_getModeMenu(void)
{
	return &str_center_kHz_Menu;
}
static void spec_peak_spacefreq_kHz_strInit(void)
{
	strfunc_spec_center_kHz.init = spec_peak_spacefreq_kHz_init;
	strfunc_spec_center_kHz.getModeMenu = spec_peak_spacefreq_kHz_getModeMenu;
}
//----peak_spacefreq_kHz softkey:the end of
//----peak spacefreq_MHz softkey:init and func
static void spec_peak_spacefreq_MHz_enterInit(void)
{
	exit_peakspacefreq_lab_set_text(1000000);
	strfunc_menuBar.changeHead(str_freqround_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_spacefreq_MHz_enter(void *parameter)
{
	spec_peak_spacefreq_MHz_enterInit();
	debug("spacefreq step_MHz down\n");
	return 0;
}
static void spec_peak_spacefreq_MHz_menuInit(void)
{
	str_center_MHz_Menu.func = spec_peak_spacefreq_MHz_enter;
	str_center_MHz_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_center_MHz_Menu.pi8_text = cp_MHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_spacefreq_MHz_init(void)
{
	spec_peak_spacefreq_MHz_menuInit();
	return true;
}
static menuStr * spec_peak_spacefreq_MHz_getModeMenu(void)
{
	return &str_center_MHz_Menu;
}
static void spec_peak_spacefreq_MHz_strInit(void)
{
	strfunc_spec_center_MHz.init = spec_peak_spacefreq_MHz_init;
	strfunc_spec_center_MHz.getModeMenu = spec_peak_spacefreq_MHz_getModeMenu;
}
//----peak_spacefreq_MHz softkey:the end of
//----peak spacefreq_GHz softkey:init and func
static void spec_peak_spacefreq_GHz_enterInit(void)
{
	exit_peakspacefreq_lab_set_text(1000000000);
	strfunc_menuBar.changeHead(str_freqround_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_spacefreq_GHz_enter(void *parameter)
{
	spec_peak_spacefreq_GHz_enterInit();
	debug("spacefreq step_GHz down\n");
	return 0;
}
static void spec_peak_spacefreq_GHz_menuInit(void)
{
	str_center_GHz_Menu.func = spec_peak_spacefreq_GHz_enter;
	str_center_GHz_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_center_GHz_Menu.pi8_text = cp_GHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_spacefreq_GHz_init(void)
{
	spec_peak_spacefreq_GHz_menuInit();
	return true;
}
static menuStr * spec_peak_spacefreq_GHz_getModeMenu(void)
{
	return &str_center_GHz_Menu;
}
static void spec_peak_spacefreq_GHz_strInit(void)
{
	strfunc_spec_center_GHz.init = spec_peak_spacefreq_GHz_init;
	strfunc_spec_center_GHz.getModeMenu = spec_peak_spacefreq_GHz_getModeMenu;
}
//----peak_spacefreq_GHz softkey:the end of

//----peak freqgap custom softkey:the start
void spec_rbw_step_custom_edit_enterInit(void)
{
	rbw_step_menuBarUIInit();
	center_menuBar_listInit();
}
//----rbw_step_Hz softkey:init and func
static void spec_rbw_step_Hz_enterInit(void)
{
	rbw_step_limit(1);
	spec_rbw_step_exit();
	spec_step_exit_active_rbw_type();
	strfunc_menuBar.changeHead(str_spec_rbw_step_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_rbw_step_Hz_enter(void *parameter)
{
	spec_rbw_step_Hz_enterInit();
	debug("RBW step_Hz down\n");
	return 0;
}
static void spec_rbw_step_Hz_menuInit(void)
{
	str_center_Hz_Menu.func = spec_rbw_step_Hz_enter;
	str_center_Hz_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_center_Hz_Menu.pi8_text = cp_Hz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_step_Hz_init(void)
{
	spec_rbw_step_Hz_menuInit();
	return true;
}
static menuStr * spec_rbw_step_Hz_getModeMenu(void)
{
	return &str_center_Hz_Menu;
}
static void spec_rbw_step_Hz_strInit(void)
{
	strfunc_spec_center_Hz.init = spec_rbw_step_Hz_init;
	strfunc_spec_center_Hz.getModeMenu = spec_rbw_step_Hz_getModeMenu;
}
//----rbw_step_Hz softkey:the end of
//----rbw_step_kHz softkey:init and func
static void spec_rbw_step_kHz_enterInit(void)
{
	rbw_step_limit(1000);
	spec_rbw_step_exit();
	spec_step_exit_active_rbw_type();
	strfunc_menuBar.changeHead(str_spec_rbw_step_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_rbw_step_kHz_enter(void *parameter)
{
	spec_rbw_step_kHz_enterInit();
	debug("RBW step_kHz down\n");
	return 0;
}
static void spec_rbw_step_kHz_menuInit(void)
{
	str_center_kHz_Menu.func = spec_rbw_step_kHz_enter;
	str_center_kHz_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_center_kHz_Menu.pi8_text = cp_kHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_step_kHz_init(void)
{
	spec_rbw_step_kHz_menuInit();
	return true;
}
static menuStr * spec_rbw_step_kHz_getModeMenu(void)
{
	return &str_center_kHz_Menu;
}
static void spec_rbw_step_kHz_strInit(void)
{
	strfunc_spec_center_kHz.init = spec_rbw_step_kHz_init;
	strfunc_spec_center_kHz.getModeMenu = spec_rbw_step_kHz_getModeMenu;
}
//----rbw_step_kHz softkey:the end of
//----rbw_step_MHz softkey:init and func
static void spec_rbw_step_MHz_enterInit(void)
{
	rbw_step_limit(1000000);
	spec_rbw_step_exit();
	spec_step_exit_active_rbw_type();
	strfunc_menuBar.changeHead(str_spec_rbw_step_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_rbw_step_MHz_enter(void *parameter)
{
	spec_rbw_step_MHz_enterInit();
	debug("RBW step_MHz down\n");
	return 0;
}
static void spec_rbw_step_MHz_menuInit(void)
{
	str_center_MHz_Menu.func = spec_rbw_step_MHz_enter;
	str_center_MHz_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_center_MHz_Menu.pi8_text = cp_MHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_step_MHz_init(void)
{
	spec_rbw_step_MHz_menuInit();
	return true;
}
static menuStr * spec_rbw_step_MHz_getModeMenu(void)
{
	return &str_center_MHz_Menu;
}
static void spec_rbw_step_MHz_strInit(void)
{
	strfunc_spec_center_MHz.init = spec_rbw_step_MHz_init;
	strfunc_spec_center_MHz.getModeMenu = spec_rbw_step_MHz_getModeMenu;
}
//----rbw_step_MHz softkey:the end of
//----rbw_step_GHz softkey:init and func
static void spec_rbw_step_GHz_enterInit(void)
{
	rbw_step_limit(1000000000);
	spec_rbw_step_exit();
	spec_step_exit_active_rbw_type();
	strfunc_menuBar.changeHead(str_spec_rbw_step_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_rbw_step_GHz_enter(void *parameter)
{
	spec_rbw_step_GHz_enterInit();
	debug("RBW step_GHz down\n");
	return 0;
}
static void spec_rbw_step_GHz_menuInit(void)
{
	str_center_GHz_Menu.func = spec_rbw_step_GHz_enter;
	str_center_GHz_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_center_GHz_Menu.pi8_text = cp_GHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_step_GHz_init(void)
{
	spec_rbw_step_GHz_menuInit();
	return true;
}
static menuStr * spec_rbw_step_GHz_getModeMenu(void)
{
	return &str_center_GHz_Menu;
}
static void spec_rbw_step_GHz_strInit(void)
{
	strfunc_spec_center_GHz.init = spec_rbw_step_GHz_init;
	strfunc_spec_center_GHz.getModeMenu = spec_rbw_step_GHz_getModeMenu;
}
//----rbw_step_GHz softkey:the end of
//----rbw_Hz softkey:init and func
static void spec_rbw_Hz_enterInit(void)
{
	rbw_bandwidth_limit(1);
	exit_rbw_lab_set_text();
	spec_switch_edit_obj_enable(true);
//	strfunc_menuBar.changeHead(str_spec_rbw_step_menuBar.pstr_menuHead->next, MENU_LEV2);
	strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
}
static int spec_rbw_Hz_enter(void *parameter)
{
	spec_rbw_Hz_enterInit();
	debug("rbw_Hz down\n");
	return 0;
}
static void spec_rbw_Hz_menuInit(void)
{
	str_center_Hz_Menu.func = spec_rbw_Hz_enter;
	str_center_Hz_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_center_Hz_Menu.pi8_text = cp_Hz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_Hz_init(void)
{
	spec_rbw_Hz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_rbw_Hz_getModeMenu(void)
{
	return &str_center_Hz_Menu;
}
static void spec_rbw_Hz_strInit(void)
{
	strfunc_spec_center_Hz.init = spec_rbw_Hz_init;
	strfunc_spec_center_Hz.getModeMenu = spec_rbw_Hz_getModeMenu;
}
//----rbw_Hz softkey:the end of
//----rbw_kHz softkey:init and func
static void spec_rbw_kHz_enterInit(void)
{
	rbw_bandwidth_limit(1000);
	exit_rbw_lab_set_text();
	spec_switch_edit_obj_enable(true);
//	strfunc_menuBar.changeHead(str_spec_rbw_step_menuBar.pstr_menuHead->next, MENU_LEV2);
	strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
}
static int spec_rbw_kHz_enter(void *parameter)
{
	spec_rbw_kHz_enterInit();
	debug("rbw_kHz down\n");
	return 0;
}
static void spec_rbw_kHz_menuInit(void)
{
	str_center_kHz_Menu.func = spec_rbw_kHz_enter;
	str_center_kHz_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_center_kHz_Menu.pi8_text = cp_kHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_kHz_init(void)
{
	spec_rbw_kHz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_rbw_kHz_getModeMenu(void)
{
	return &str_center_kHz_Menu;
}
static void spec_rbw_kHz_strInit(void)
{
	strfunc_spec_center_kHz.init = spec_rbw_kHz_init;
	strfunc_spec_center_kHz.getModeMenu = spec_rbw_kHz_getModeMenu;
}
//----rbw_kHz softkey:the end of
//----rbw_MHz softkey:init and func
static void spec_rbw_MHz_enterInit(void)
{
	rbw_bandwidth_limit(1000000);
	exit_rbw_lab_set_text();
	spec_switch_edit_obj_enable(true);
//	strfunc_menuBar.changeHead(str_spec_rbw_step_menuBar.pstr_menuHead->next, MENU_LEV2);
	strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
}
static int spec_rbw_MHz_enter(void *parameter)
{
	spec_rbw_MHz_enterInit();
	debug("rbw_MHz down\n");
	return 0;
}
static void spec_rbw_MHz_menuInit(void)
{
	str_center_MHz_Menu.func = spec_rbw_MHz_enter;
	str_center_MHz_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_center_MHz_Menu.pi8_text = cp_MHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_MHz_init(void)
{
	spec_rbw_MHz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_rbw_MHz_getModeMenu(void)
{
	return &str_center_MHz_Menu;
}
static void spec_rbw_MHz_strInit(void)
{
	strfunc_spec_center_MHz.init = spec_rbw_MHz_init;
	strfunc_spec_center_MHz.getModeMenu = spec_rbw_MHz_getModeMenu;
}
//----rbw_kHz softkey:the end of
//----rbw_GHz softkey:init and func
static void spec_rbw_GHz_enterInit(void)
{
	spec_lab_edit_cancel(&style_right_rbw_val);
//	strfunc_menuBar.changeHead(str_spec_rbw_step_menuBar.pstr_menuHead->next, MENU_LEV2);
	strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
}
static int spec_rbw_GHz_enter(void *parameter)
{
	spec_rbw_GHz_enterInit();
	debug("rbw GHzz down\n");
	return 0;
}
static void spec_rbw_GHz_menuInit(void)
{
	str_center_GHz_Menu.func = spec_rbw_GHz_enter;
	str_center_GHz_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_center_GHz_Menu.pi8_text = cp_cancel[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_rbw_GHz_init(void)
{
	spec_rbw_GHz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_rbw_GHz_getModeMenu(void)
{
	return &str_center_GHz_Menu;
}
static void spec_rbw_GHz_strInit(void)
{
	strfunc_spec_center_GHz.init = spec_rbw_GHz_init;
	strfunc_spec_center_GHz.getModeMenu = spec_rbw_GHz_getModeMenu;
}
//----rbw_GHz softkey:the end of

//****mrkx's submenu*************
//----back softkey:init and func
static void spec_mrkx_back_enterInit(void)
{
	if(marker_cnt < 2)
		strfunc_menuBar.changeHead(str_marker_menuBar.pstr_menuHead->next, MENU_LEV2);
	else if(marker_cnt == 2 || marker_cnt == 3)
		strfunc_menuBar.changeHead(str_marker_more_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_mrkx_back_enter(void *parameter)
{
	spec_mrkx_back_enterInit();
	debug("back to marker\n");
	return 0;
}
static void spec_mrkx_back_menuInit(void)
{
	str_mrkx_back_Menu.func = spec_mrkx_back_enter;
	str_mrkx_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_mrkx_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrkx_back_init(void)
{
	spec_mrkx_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrkx_back_getModeMenu(void)
{
	return &str_mrkx_back_Menu;
}
static void spec_mrkx_back_strInit(void)
{
	strfunc_spec_mrkx_back.init = spec_mrkx_back_init;
	strfunc_spec_mrkx_back.getModeMenu = spec_mrkx_back_getModeMenu;
}
//----mrkx_back softkey:the end of
//----mrkx_func_more back softkey:init and func
static void spec_mrkx_func_more_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_mrkx_sub_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_mrkx_func_more_back_enter(void *parameter)
{
	spec_mrkx_func_more_back_enterInit();
	debug("back to mrkx func\n");
	return 0;
}
static void spec_mrkx_func_more_back_menuInit(void)
{
	str_mrkx_func_more_back_Menu.func = spec_mrkx_func_more_back_enter;
	str_mrkx_func_more_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_mrkx_func_more_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrkx_func_more_back_init(void)
{
	spec_mrkx_func_more_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrkx_func_more_back_getModeMenu(void)
{
	return &str_mrkx_func_more_back_Menu;
}
static void spec_mrkx_func_more_back_strInit(void)
{
	strfunc_spec_mrkx_func_more_back.init = spec_mrkx_func_more_back_init;
	strfunc_spec_mrkx_func_more_back.getModeMenu = spec_mrkx_func_more_back_getModeMenu;
}
//----mrkx_func_more back softkey:the end of
//----mx func more softkey:init and func
static void spec_mrkx_more_enterInit(void)
{
	mrkx_more_menuBarUIInit();
	mrkx_more_menuBar_listInit();
	str_mrkx_mrk_autopeak_Menu.background_color_index =  (b_spec_mrk_autopeak_enable[marker_cnt] == true)? 	1 : 0;
}
static int spec_mrkx_more_enter(void *parameter)
{
	spec_mrkx_more_enterInit();
	debug("more down\n");
	return 0;
}
static void spec_mrkx_more_menuInit(void)
{
	str_mrkx_more_Menu.func = spec_mrkx_more_enter;
	str_mrkx_more_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_mrkx_more_Menu.pi8_text = cp_mrk_func[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrkx_more_init(void)
{
	spec_mrkx_more_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrkx_more_getModeMenu(void)
{
	return &str_mrkx_more_Menu;
}
static void spec_mrkx_more_strInit(void)
{
	strfunc_spec_mrkx_more.init = spec_mrkx_more_init;
	strfunc_spec_mrkx_more.getModeMenu = spec_mrkx_more_getModeMenu;
}
//----mx func more softkey:the end of

//----on/off softkey:init and func
static void spec_mrkx_on_off_enterInit(void)
{
	spec_mrkx_back_enterInit();
	on_off_current_mrk();
}
static int spec_mrkx_on_off_enter(void *parameter)
{
	spec_mrkx_on_off_enterInit();
	debug("on_off down\n");
	return 0;
}
static void spec_mrkx_on_off_menuInit(void)
{
	str_mrkx_on_off_Menu.func = spec_mrkx_on_off_enter;
	str_mrkx_on_off_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_mrkx_on_off_Menu.pi8_text = cp_off[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrkx_on_off_init(void)
{
	spec_mrkx_on_off_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrkx_on_off_getModeMenu(void)
{
	return &str_mrkx_on_off_Menu;
}
static void spec_mrkx_on_off_strInit(void)
{
	strfunc_spec_mrkx_on_off.init = spec_mrkx_on_off_init;
	strfunc_spec_mrkx_on_off.getModeMenu = spec_mrkx_on_off_getModeMenu;
}
//----mrkx_on_off softkey:the end of
//----mrktocenter softkey:init and func
static void spec_mrkx_mrktocenter_enterInit(void)
{
	tocenter_current_mrk();
//	spec_mrkx_back_enterInit();
}
static int spec_mrkx_mrktocenter_enter(void *parameter)
{
	spec_mrkx_mrktocenter_enterInit();
	debug("mrktocenter down\n");
	return 0;
}
static void spec_mrkx_mrktocenter_menuInit(void)
{
	str_mrkx_mrktocenter_Menu.func = spec_mrkx_mrktocenter_enter;
	str_mrkx_mrktocenter_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_mrkx_mrktocenter_Menu.pi8_text = cp_mrktocenter[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrkx_mrktocenter_init(void)
{
	spec_mrkx_mrktocenter_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrkx_mrktocenter_getModeMenu(void)
{
	return &str_mrkx_mrktocenter_Menu;
}
static void spec_mrkx_mrktocenter_strInit(void)
{
	strfunc_spec_mrkx_mrktocenter.init = spec_mrkx_mrktocenter_init;
	strfunc_spec_mrkx_mrktocenter.getModeMenu = spec_mrkx_mrktocenter_getModeMenu;
}
//----mrkx_mrktocenter softkey:the end of
//----mrktopeak softkey:init and func
static void spec_mrkx_mrktopeak_enterInit(void)
{
	marktomaxamp_func();
//	spec_mrkx_back_enterInit();
}
static int spec_mrkx_mrktopeak_enter(void *parameter)
{
	spec_mrkx_mrktopeak_enterInit();
	debug("mrktopeak down\n");
	return 0;
}
static void spec_mrkx_mrktopeak_menuInit(void)
{
	str_mrkx_mrktopeak_Menu.func = spec_mrkx_mrktopeak_enter;
	str_mrkx_mrktopeak_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_mrkx_mrktopeak_Menu.pi8_text = cp_mrktopeak[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrkx_mrktopeak_init(void)
{
	spec_mrkx_mrktopeak_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrkx_mrktopeak_getModeMenu(void)
{
	return &str_mrkx_mrktopeak_Menu;
}
static void spec_mrkx_mrktopeak_strInit(void)
{
	strfunc_spec_mrkx_mrktopeak.init = spec_mrkx_mrktopeak_init;
	strfunc_spec_mrkx_mrktopeak.getModeMenu = spec_mrkx_mrktopeak_getModeMenu;
}
//----mrkx_mrktopeak softkey:the end of
//----mrktonextpeak softkey:init and func
static void spec_mrkx_mrktonextpeak_enterInit(void)
{
	to_nextpeak_current_mrk(marker_cnt);
}
static int spec_mrkx_mrktonextpeak_enter(void *parameter)
{
	spec_mrkx_mrktonextpeak_enterInit();
	debug("mrktonextpeak down\n");
	return 0;
}
static void spec_mrkx_mrktonextpeak_menuInit(void)
{
	str_mrkx_mrktonextpeak_Menu.func = spec_mrkx_mrktonextpeak_enter;
	str_mrkx_mrktonextpeak_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_mrkx_mrktonextpeak_Menu.pi8_text = cp_mrktonextpeak[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrkx_mrktonextpeak_init(void)
{
	spec_mrkx_mrktonextpeak_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrkx_mrktonextpeak_getModeMenu(void)
{
	return &str_mrkx_mrktonextpeak_Menu;
}
static void spec_mrkx_mrktonextpeak_strInit(void)
{
	strfunc_spec_mrkx_mrktonextpeak.init = spec_mrkx_mrktonextpeak_init;
	strfunc_spec_mrkx_mrktonextpeak.getModeMenu = spec_mrkx_mrktonextpeak_getModeMenu;
}
//----mrkx_mrktonextpeak softkey:the end of
//----mrktoother softkey:init and func
static void spec_mrkx_mrktoother_enterInit(void)
{
	toother_current_mrk();
//	spec_mrkx_back_enterInit();
}
static int spec_mrkx_mrktoother_enter(void *parameter)
{
	spec_mrkx_mrktoother_enterInit();
	debug("MrkToOther down\n");
	return 0;
}
static void spec_mrkx_mrktoother_menuInit(void)
{
	str_mrkx_mrktoother_Menu.func = spec_mrkx_mrktoother_enter;
	str_mrkx_mrktoother_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_mrkx_mrktoother_Menu.pi8_text = cp_mrktoother[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrkx_mrktoother_init(void)
{
	spec_mrkx_mrktoother_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrkx_mrktoother_getModeMenu(void)
{
	return &str_mrkx_mrktoother_Menu;
}
static void spec_mrkx_mrktoother_strInit(void)
{
	strfunc_spec_mrkx_mrktoother.init = spec_mrkx_mrktoother_init;
	strfunc_spec_mrkx_mrktoother.getModeMenu = spec_mrkx_mrktoother_getModeMenu;
}
//----mrkx_mrktoother softkey:the end of
//----mrk auto peak softkey:init and func
static void spec_mrkx_mrk_autopeak_enterInit(void)
{
	auto_peak_mrk();
}
static int spec_mrkx_mrk_autopeak_enter(void *parameter)
{
	spec_mrkx_mrk_autopeak_enterInit();
	debug("Mrk_autopeak down\n");
	return 0;
}
static void spec_mrkx_mrk_autopeak_menuInit(void)
{
	str_mrkx_mrk_autopeak_Menu.func = spec_mrkx_mrk_autopeak_enter;
	str_mrkx_mrk_autopeak_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_mrkx_mrk_autopeak_Menu.pi8_text = cp_mrkautopeak[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrkx_mrk_autopeak_init(void)
{
	spec_mrkx_mrk_autopeak_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrkx_mrk_autopeak_getModeMenu(void)
{
	return &str_mrkx_mrk_autopeak_Menu;
}
static void spec_mrkx_mrk_autopeak_strInit(void)
{
	strfunc_spec_mrkx_mrk_autopeak.init = spec_mrkx_mrk_autopeak_init;
	strfunc_spec_mrkx_mrk_autopeak.getModeMenu = spec_mrkx_mrk_autopeak_getModeMenu;
}
//----mrkx_mrk_autopeak softkey:the end of
//----mrktoreceiver softkey:init and func
static void spec_mrkx_mrktoreceiver_enterInit(void)
{
	toreceiver_current_mrk();
}
static int spec_mrkx_mrktoreceiver_enter(void *parameter)
{
	spec_mrkx_mrktoreceiver_enterInit();
	debug("Mrktoreceiver down\n");
	return 0;
}
static void spec_mrkx_mrktoreceiver_menuInit(void)
{
	str_mrkx_mrktoreceiver_Menu.func = spec_mrkx_mrktoreceiver_enter;
	str_mrkx_mrktoreceiver_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_mrkx_mrktoreceiver_Menu.pi8_text = cp_toreceiver[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrkx_mrktoreceiver_init(void)
{
	spec_mrkx_mrktoreceiver_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrkx_mrktoreceiver_getModeMenu(void)
{
	return &str_mrkx_mrktoreceiver_Menu;
}
static void spec_mrkx_mrktoreceiver_strInit(void)
{
	strfunc_spec_mrkx_mrktoreceiver.init = spec_mrkx_mrktoreceiver_init;
	strfunc_spec_mrkx_mrktoreceiver.getModeMenu = spec_mrkx_mrktoreceiver_getModeMenu;
}
//----mrkx_mrktoreceiver softkey:the end of
//----mrkx field softkey:init and func
static void spec_mrkx_field_enterInit(void)
{
	mrk_field_func();
}
static int spec_mrkx_field_enter(void *parameter)
{
	spec_mrkx_field_enterInit();
	debug("mrk_field down\n");
	return 0;
}
static void spec_mrkx_field_menuInit(void)
{
	str_mrkx_field_Menu.func = spec_mrkx_field_enter;
	str_mrkx_field_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_mrkx_field_Menu.pi8_text = cp_field[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrkx_field_init(void)
{
	spec_mrkx_field_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrkx_field_getModeMenu(void)
{
	return &str_mrkx_field_Menu;
}
static void spec_mrkx_field_strInit(void)
{
	strfunc_spec_mrkx_field.init = spec_mrkx_field_init;
	strfunc_spec_mrkx_field.getModeMenu = spec_mrkx_field_getModeMenu;
}
//----mrkx_field softkey:the end of

//----mrkx_func_more1 back softkey:init and func
/*static void spec_mrkx_func_more1_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_mrkx_sub_more_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_mrkx_func_more1_back_enter(void *parameter)
{
	spec_mrkx_func_more1_back_enterInit();
	debug("back to mrkx more func\n");
	return 0;
}
static void spec_mrkx_func_more1_back_menuInit(void)
{
	str_mrkx_func_more1_back_Menu.func = spec_mrkx_func_more1_back_enter;
	str_mrkx_func_more1_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_mrkx_func_more1_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrkx_func_more1_back_init(void)
{
	spec_mrkx_func_more1_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrkx_func_more1_back_getModeMenu(void)
{
	return &str_mrkx_func_more1_back_Menu;
}
static void spec_mrkx_func_more1_back_strInit(void)
{
	strfunc_spec_mrkx_func_more1_back.init = spec_mrkx_func_more1_back_init;
	strfunc_spec_mrkx_func_more1_back.getModeMenu = spec_mrkx_func_more1_back_getModeMenu;
}*/
//----mrkx_func_more1 back softkey:the end of
//----reflev_dBm softkey:init and func
static void spec_reflev_dBm_enterInit(void)
{
	exit_reflev_lab_set_text(0);
	spec_switch_edit_obj_enable(true);
	strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_edit_flag_clear();
}
static int spec_reflev_dBm_enter(void *parameter)
{
	spec_reflev_dBm_enterInit();
	debug("reflev_dBm down\n");
	return 0;
}
static void spec_reflev_dBm_menuInit(void)
{
	str_reflev_dBm_Menu.func = spec_reflev_dBm_enter;
	str_reflev_dBm_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_reflev_dBm_Menu.pi8_text = cp_plus[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_dBm_init(void)
{
	spec_reflev_dBm_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_dBm_getModeMenu(void)
{
	return &str_reflev_dBm_Menu;
}
static void spec_reflev_dBm_strInit(void)
{
	strfunc_spec_reflev_dBm.init = spec_reflev_dBm_init;
	strfunc_spec_reflev_dBm.getModeMenu = spec_reflev_dBm_getModeMenu;
}
//----reflev_dBm softkey:the end of
//----reflev_NdBm softkey:init and func
static void spec_reflev_NdBm_enterInit(void)
{
	exit_reflev_lab_set_text(1);
	spec_switch_edit_obj_enable(true);
	strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_edit_flag_clear();
}
static int spec_reflev_NdBm_enter(void *parameter)
{
	spec_reflev_NdBm_enterInit();
	debug("reflev_NdBm down\n");
	return 0;
}
static void spec_reflev_NdBm_menuInit(void)
{
	str_reflev_NdBm_Menu.func = spec_reflev_NdBm_enter;
	str_reflev_NdBm_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_reflev_NdBm_Menu.pi8_text = cp_minus[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_NdBm_init(void)
{
	spec_reflev_NdBm_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_NdBm_getModeMenu(void)
{
	return &str_reflev_NdBm_Menu;
}
static void spec_reflev_NdBm_strInit(void)
{
	strfunc_spec_reflev_NdBm.init = spec_reflev_NdBm_init;
	strfunc_spec_reflev_NdBm.getModeMenu = spec_reflev_NdBm_getModeMenu;
}
//----reflev_NdBm softkey:the end of
//----reflev_V softkey:init and func
static void spec_reflev_V_enterInit(void)
{
	if(lab_current == lab_right_reflev_val)
	{
		exit_reflev_lab_set_text(1);
		strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else if(lab_current == lab_inchart_peakthreshold_val)
	{
		exit_peakthreshold_lab_set_text(1);
		strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		exit_trg_lab_set_text(1);
		strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	spec_switch_edit_obj_enable(true);
	spec_edit_flag_clear();
}
static int spec_reflev_V_enter(void *parameter)
{
	spec_reflev_V_enterInit();
	debug("reflev_V down\n");
	return 0;
}
static void spec_reflev_V_menuInit(void)
{
	str_reflev_V_Menu.func = spec_reflev_V_enter;
	str_reflev_V_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_reflev_V_Menu.pi8_text = cp_V[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_V_init(void)
{
	spec_reflev_V_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_V_getModeMenu(void)
{
	return &str_reflev_V_Menu;
}
static void spec_reflev_V_strInit(void)
{
	strfunc_spec_reflev_V.init = spec_reflev_V_init;
	strfunc_spec_reflev_V.getModeMenu = spec_reflev_V_getModeMenu;
}
//----reflev_V softkey:the end of
//----reflev_mV softkey:init and func
static void spec_reflev_mV_enterInit(void)
{
	if(lab_current == lab_right_reflev_val)
	{
		exit_reflev_lab_set_text(0);
		strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else if(lab_current == lab_inchart_peakthreshold_val)
	{
		exit_peakthreshold_lab_set_text(0);
		strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		exit_trg_lab_set_text(0);
		strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	spec_switch_edit_obj_enable(true);
	spec_edit_flag_clear();
}
static int spec_reflev_mV_enter(void *parameter)
{
	spec_reflev_mV_enterInit();
	debug("reflev_mV down\n");
	return 0;
}
static void spec_reflev_mV_menuInit(void)
{
	str_reflev_mV_Menu.func = spec_reflev_mV_enter;
	str_reflev_mV_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_reflev_mV_Menu.pi8_text = cp_mV[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_mV_init(void)
{
	spec_reflev_mV_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_mV_getModeMenu(void)
{
	return &str_reflev_mV_Menu;
}
static void spec_reflev_mV_strInit(void)
{
	strfunc_spec_reflev_mV.init = spec_reflev_mV_init;
	strfunc_spec_reflev_mV.getModeMenu = spec_reflev_mV_getModeMenu;
}
//----reflev_mV softkey:the end of
//----reflev_uV softkey:init and func
static void spec_reflev_uV_enterInit(void)
{
	if(lab_current == lab_right_reflev_val)
	{
		exit_reflev_lab_set_text(2);
		strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else if(lab_current == lab_inchart_peakthreshold_val)
	{
		exit_peakthreshold_lab_set_text(2);
		strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		exit_trg_lab_set_text(2);
		strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	spec_switch_edit_obj_enable(true);
	spec_edit_flag_clear();
}
static int spec_reflev_uV_enter(void *parameter)
{
	spec_reflev_uV_enterInit();
	debug("reflev_uV down\n");
	return 0;
}
static void spec_reflev_uV_menuInit(void)
{
	str_reflev_uV_Menu.func = spec_reflev_uV_enter;
	str_reflev_uV_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_reflev_uV_Menu.pi8_text = cp_uV[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_uV_init(void)
{
	spec_reflev_uV_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_uV_getModeMenu(void)
{
	return &str_reflev_uV_Menu;
}
static void spec_reflev_uV_strInit(void)
{
	strfunc_spec_reflev_uV.init = spec_reflev_uV_init;
	strfunc_spec_reflev_uV.getModeMenu = spec_reflev_uV_getModeMenu;
}
//----reflev_uV softkey:the end of
//----reflev_nV softkey:init and func
static void spec_reflev_nV_enterInit(void)
{
	if(lab_current == lab_right_reflev_val)
	{
		exit_reflev_lab_set_text(3);
		strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else if(lab_current == lab_inchart_peakthreshold_val)
	{
		exit_peakthreshold_lab_set_text(3);
		strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		exit_trg_lab_set_text(3);
		strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	spec_switch_edit_obj_enable(true);
	spec_edit_flag_clear();
}
static int spec_reflev_nV_enter(void *parameter)
{
	spec_reflev_nV_enterInit();
	debug("reflev_nV down\n");
	return 0;
}
static void spec_reflev_nV_menuInit(void)
{
	str_reflev_nV_Menu.func = spec_reflev_nV_enter;
	str_reflev_nV_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_reflev_nV_Menu.pi8_text = cp_nV[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_nV_init(void)
{
	spec_reflev_nV_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_nV_getModeMenu(void)
{
	return &str_reflev_nV_Menu;
}
static void spec_reflev_nV_strInit(void)
{
	strfunc_spec_reflev_nV.init = spec_reflev_nV_init;
	strfunc_spec_reflev_nV.getModeMenu = spec_reflev_nV_getModeMenu;
}
//----reflev_nV softkey:the end of
//----reflev_mW softkey:init and func
static void spec_reflev_mW_enterInit(void)
{
	if(lab_current == lab_right_reflev_val)
	{
		exit_reflev_lab_set_text(0);
		strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else if(lab_current == lab_inchart_peakthreshold_val)
	{
		exit_peakthreshold_lab_set_text(0);
		strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		exit_trg_lab_set_text(0);
		strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	spec_switch_edit_obj_enable(true);
	spec_edit_flag_clear();
}
static int spec_reflev_mW_enter(void *parameter)
{
	spec_reflev_mW_enterInit();
	debug("reflev_mW down\n");
	return 0;
}
static void spec_reflev_mW_menuInit(void)
{
	str_reflev_mW_Menu.func = spec_reflev_mW_enter;
	str_reflev_mW_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_reflev_mW_Menu.pi8_text = cp_mW[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_mW_init(void)
{
	spec_reflev_mW_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_mW_getModeMenu(void)
{
	return &str_reflev_mW_Menu;
}
static void spec_reflev_mW_strInit(void)
{
	strfunc_spec_reflev_mW.init = spec_reflev_mW_init;
	strfunc_spec_reflev_mW.getModeMenu = spec_reflev_mW_getModeMenu;
}
//----reflev_mW softkey:the end of
//----reflev_uW softkey:init and func
static void spec_reflev_uW_enterInit(void)
{
	if(lab_current == lab_right_reflev_val)
	{
		exit_reflev_lab_set_text(1);
		strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else if(lab_current == lab_inchart_peakthreshold_val)
	{
		exit_peakthreshold_lab_set_text(1);
		strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		exit_trg_lab_set_text(1);
		strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	spec_switch_edit_obj_enable(true);
	spec_edit_flag_clear();
}
static int spec_reflev_uW_enter(void *parameter)
{
	spec_reflev_uW_enterInit();
	debug("reflev_uW down\n");
	return 0;
}
static void spec_reflev_uW_menuInit(void)
{
	str_reflev_uW_Menu.func = spec_reflev_uW_enter;
	str_reflev_uW_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_reflev_uW_Menu.pi8_text = cp_uW[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_uW_init(void)
{
	spec_reflev_uW_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_uW_getModeMenu(void)
{
	return &str_reflev_uW_Menu;
}
static void spec_reflev_uW_strInit(void)
{
	strfunc_spec_reflev_uW.init = spec_reflev_uW_init;
	strfunc_spec_reflev_uW.getModeMenu = spec_reflev_uW_getModeMenu;
}
//----reflev_uW softkey:the end of
//----reflev_nW softkey:init and func
static void spec_reflev_nW_enterInit(void)
{
	if(lab_current == lab_right_reflev_val)
	{
		exit_reflev_lab_set_text(2);
		strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else if(lab_current == lab_inchart_peakthreshold_val)
	{
		exit_peakthreshold_lab_set_text(2);
		strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		exit_trg_lab_set_text(2);
		strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	spec_switch_edit_obj_enable(true);
	spec_edit_flag_clear();
}
static int spec_reflev_nW_enter(void *parameter)
{
	spec_reflev_nW_enterInit();
	debug("reflev_nW down\n");
	return 0;
}
static void spec_reflev_nW_menuInit(void)
{
	str_reflev_nW_Menu.func = spec_reflev_nW_enter;
	str_reflev_nW_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_reflev_nW_Menu.pi8_text = cp_nW[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_nW_init(void)
{
	spec_reflev_nW_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_nW_getModeMenu(void)
{
	return &str_reflev_nW_Menu;
}
static void spec_reflev_nW_strInit(void)
{
	strfunc_spec_reflev_nW.init = spec_reflev_nW_init;
	strfunc_spec_reflev_nW.getModeMenu = spec_reflev_nW_getModeMenu;
}
//----reflev_nW softkey:the end of
//----reflev_watt_more softkey:init and func
static void spec_reflev_watt_more_enterInit(void)
{
	reflev_menuBarUIInit_watt_more();
	reflev_menuBar_listInit_watt_more();
}
static int spec_reflev_watt_more_enter(void *parameter)
{
	spec_reflev_watt_more_enterInit();
	debug("reflev_watt_more down\n");
	return 0;
}
static void spec_reflev_watt_more_menuInit(void)
{
	str_reflev_watt_more_Menu.func = spec_reflev_watt_more_enter;
	str_reflev_watt_more_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_reflev_watt_more_Menu.pi8_text = cp_more[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_watt_more_init(void)
{
	spec_reflev_watt_more_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_watt_more_getModeMenu(void)
{
	return &str_reflev_watt_more_Menu;
}
static void spec_reflev_watt_more_strInit(void)
{
	strfunc_spec_reflev_watt_more.init = spec_reflev_watt_more_init;
	strfunc_spec_reflev_watt_more.getModeMenu = spec_reflev_watt_more_getModeMenu;
}
//----reflev_watt_more softkey:the end of
//----reflev_pW softkey:init and func
static void spec_reflev_pW_enterInit(void)
{
	if(lab_current == lab_right_reflev_val)
	{
		exit_reflev_lab_set_text(3);
		strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else if(lab_current == lab_inchart_peakthreshold_val)
	{
		exit_peakthreshold_lab_set_text(3);
		strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		exit_trg_lab_set_text(3);
		strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	spec_switch_edit_obj_enable(true);
	spec_edit_flag_clear();
}
static int spec_reflev_pW_enter(void *parameter)
{
	spec_reflev_pW_enterInit();
	debug("reflev_pW down\n");
	return 0;
}
static void spec_reflev_pW_menuInit(void)
{
	str_reflev_pW_Menu.func = spec_reflev_pW_enter;
	str_reflev_pW_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_reflev_pW_Menu.pi8_text = cp_pW[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_pW_init(void)
{
	spec_reflev_pW_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_pW_getModeMenu(void)
{
	return &str_reflev_pW_Menu;
}
static void spec_reflev_pW_strInit(void)
{
	strfunc_spec_reflev_pW.init = spec_reflev_pW_init;
	strfunc_spec_reflev_pW.getModeMenu = spec_reflev_pW_getModeMenu;
}
//----reflev_pW softkey:the end of
//----reflev_fW softkey:init and func
static void spec_reflev_fW_enterInit(void)
{
	if(lab_current == lab_right_reflev_val)
	{
		exit_reflev_lab_set_text(4);
		strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else if(lab_current == lab_inchart_peakthreshold_val)
	{
		exit_peakthreshold_lab_set_text(4);
		strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		exit_trg_lab_set_text(4);
		strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	spec_switch_edit_obj_enable(true);
	spec_edit_flag_clear();
}
static int spec_reflev_fW_enter(void *parameter)
{
	spec_reflev_fW_enterInit();
	debug("reflev_fW down\n");
	return 0;
}
static void spec_reflev_fW_menuInit(void)
{
	str_reflev_fW_Menu.func = spec_reflev_fW_enter;
	str_reflev_fW_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_reflev_fW_Menu.pi8_text = cp_fW[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_fW_init(void)
{
	spec_reflev_fW_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_fW_getModeMenu(void)
{
	return &str_reflev_fW_Menu;
}
static void spec_reflev_fW_strInit(void)
{
	strfunc_spec_reflev_fW.init = spec_reflev_fW_init;
	strfunc_spec_reflev_fW.getModeMenu = spec_reflev_fW_getModeMenu;
}
//----reflev_fW softkey:the end of
//----reflev_W softkey:init and func
static void spec_reflev_W_enterInit(void)
{
	if(lab_current == lab_right_reflev_val)
	{
		exit_reflev_lab_set_text(5);
		strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else if(lab_current == lab_inchart_peakthreshold_val)
	{
		exit_peakthreshold_lab_set_text(5);
		strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		exit_trg_lab_set_text(5);
		strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	spec_switch_edit_obj_enable(true);
	spec_edit_flag_clear();
}
static int spec_reflev_W_enter(void *parameter)
{
	spec_reflev_W_enterInit();
	debug("reflev_W down\n");
	return 0;
}
static void spec_reflev_W_menuInit(void)
{
	str_reflev_W_Menu.func = spec_reflev_W_enter;
	str_reflev_W_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_reflev_W_Menu.pi8_text = cp_W[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_W_init(void)
{
	spec_reflev_W_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_W_getModeMenu(void)
{
	return &str_reflev_W_Menu;
}
static void spec_reflev_W_strInit(void)
{
	strfunc_spec_reflev_W.init = spec_reflev_W_init;
	strfunc_spec_reflev_W.getModeMenu = spec_reflev_W_getModeMenu;
}
//----reflev_W softkey:the end of
//----reflev_watt_more_back softkey:init and func
static void spec_reflev_watt_more_back_enterInit(void)
{
//	centerspan_setting_fault_handler();
	strfunc_menuBar.changeHead(str_reflev_menuBar_watt.pstr_menuHead->next, MENU_LEV2);
}
static int spec_reflev_watt_more_back_enter(void *parameter)
{
	spec_reflev_watt_more_back_enterInit();
	debug("reflev_watt_more_back down\n");
	return 0;
}
static void spec_reflev_watt_more_back_menuInit(void)
{
	str_reflev_watt_more_back_Menu.func = spec_reflev_watt_more_back_enter;
	str_reflev_watt_more_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_reflev_watt_more_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_watt_more_back_init(void)
{
	spec_reflev_watt_more_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_watt_more_back_getModeMenu(void)
{
	return &str_reflev_watt_more_back_Menu;
}
static void spec_reflev_watt_more_back_strInit(void)
{
	strfunc_spec_reflev_watt_more_back.init = spec_reflev_watt_more_back_init;
	strfunc_spec_reflev_watt_more_back.getModeMenu = spec_reflev_watt_more_back_getModeMenu;
}
//----reflev_watt_more_back softkey:the end of
//----reflev_back softkey:init and func
static void spec_reflev_back_enterInit(void)
{

		if(lab_current == lab_right_reflev_val)
		{
			strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
		}
		else if(lab_current == lab_inchart_peakthreshold_val)
		{
			strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
		}
		else
		{
			strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
		}


	centerspan_setting_fault_handler();
}
static int spec_reflev_back_enter(void *parameter)
{
	spec_reflev_back_enterInit();
	debug("reflev_back down\n");
	return 0;
}
static void spec_reflev_back_menuInit(void)
{
	str_reflev_back_Menu.func = spec_reflev_back_enter;
	str_reflev_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_reflev_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_reflev_back_init(void)
{
	spec_reflev_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_reflev_back_getModeMenu(void)
{
	return &str_reflev_back_Menu;
}
static void spec_reflev_back_strInit(void)
{
	strfunc_spec_reflev_back.init = spec_reflev_back_init;
	strfunc_spec_reflev_back.getModeMenu = spec_reflev_back_getModeMenu;
}
//----reflev_back softkey:the end of
//----refoffset_dB softkey:init and func
static void spec_refoffset_dB_enterInit(void)
{
	exit_refoffset_lab_set_text(true);
	strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_edit_flag_clear();
	spec_switch_addsub_and_type_true();
}
static int spec_refoffset_dB_enter(void *parameter)
{
	spec_refoffset_dB_enterInit();
	debug("refoffset_dB down\n");
	return 0;
}
static void spec_refoffset_dB_menuInit(void)
{
	str_refoffset_dB_Menu.func = spec_refoffset_dB_enter;
	str_refoffset_dB_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_refoffset_dB_Menu.pi8_text = cp_plus[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_refoffset_dB_init(void)
{
	spec_refoffset_dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_refoffset_dB_getModeMenu(void)
{
	return &str_refoffset_dB_Menu;
}
static void spec_refoffset_dB_strInit(void)
{
	strfunc_spec_refoffset_dB.init = spec_refoffset_dB_init;
	strfunc_spec_refoffset_dB.getModeMenu = spec_refoffset_dB_getModeMenu;
}
//----refoffset_dB softkey:the end of
//----refoffset_NdB softkey:init and func
static void spec_refoffset_NdB_enterInit(void)
{
	exit_refoffset_lab_set_text(false);
	strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_edit_flag_clear();
	spec_switch_addsub_and_type_true();
}
static int spec_refoffset_NdB_enter(void *parameter)
{
	spec_refoffset_NdB_enterInit();
	debug("refoffset_NdB down\n");
	return 0;
}
static void spec_refoffset_NdB_menuInit(void)
{
	str_refoffset_NdB_Menu.func = spec_refoffset_NdB_enter;
	str_refoffset_NdB_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_refoffset_NdB_Menu.pi8_text = cp_minus[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_refoffset_NdB_init(void)
{
	spec_refoffset_NdB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_refoffset_NdB_getModeMenu(void)
{
	return &str_refoffset_NdB_Menu;
}
static void spec_refoffset_NdB_strInit(void)
{
	strfunc_spec_refoffset_NdB.init = spec_refoffset_NdB_init;
	strfunc_spec_refoffset_NdB.getModeMenu = spec_refoffset_NdB_getModeMenu;
}
//----refoffset_NdB softkey:the end of
//----refoffset_back softkey:init and func
static void spec_refoffset_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	strfunc_menuBar.changeHead(str_spec_menu_Advanced_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_refoffset_back_enter(void *parameter)
{
	spec_refoffset_back_enterInit();
	debug("refoffset_back down\n");
	return 0;
}
static void spec_refoffset_back_menuInit(void)
{
	str_refoffset_back_Menu.func = spec_refoffset_back_enter;
	str_refoffset_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_refoffset_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_refoffset_back_init(void)
{
	spec_refoffset_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_refoffset_back_getModeMenu(void)
{
	return &str_refoffset_back_Menu;
}
static void spec_refoffset_back_strInit(void)
{
	strfunc_spec_refoffset_back.init = spec_refoffset_back_init;
	strfunc_spec_refoffset_back.getModeMenu = spec_refoffset_back_getModeMenu;
}
//----refoffset_back softkey:the end of
//----peakthreshold_dBm softkey:init and func
static void spec_peakthreshold_dBm_enterInit(void)
{
	exit_peakthreshold_lab_set_text(0);
	strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_edit_flag_clear();
	spec_switch_addsub_and_type_true();
}
static int spec_peakthreshold_dBm_enter(void *parameter)
{
	spec_peakthreshold_dBm_enterInit();
	debug("peakthreshold_dBm down\n");
	return 0;
}
static void spec_peakthreshold_dBm_menuInit(void)
{
	str_peakthreshold_dBm_Menu.func = spec_peakthreshold_dBm_enter;
	str_peakthreshold_dBm_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_peakthreshold_dBm_Menu.pi8_text = cp_plus[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakthreshold_dBm_init(void)
{
	spec_peakthreshold_dBm_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakthreshold_dBm_getModeMenu(void)
{
	return &str_peakthreshold_dBm_Menu;
}
static void spec_peakthreshold_dBm_strInit(void)
{
	strfunc_spec_peakthreshold_dBm.init = spec_peakthreshold_dBm_init;
	strfunc_spec_peakthreshold_dBm.getModeMenu = spec_peakthreshold_dBm_getModeMenu;
}
//----peakthreshold_dBm softkey:the end of
//----peakthreshold_NdBm softkey:init and func
static void spec_peakthreshold_NdBm_enterInit(void)
{
	exit_peakthreshold_lab_set_text(1);
	strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_edit_flag_clear();
	spec_switch_addsub_and_type_true();
}
static int spec_peakthreshold_NdBm_enter(void *parameter)
{
	spec_peakthreshold_NdBm_enterInit();
	debug("peakthreshold_NdBm down\n");
	return 0;
}
static void spec_peakthreshold_NdBm_menuInit(void)
{
	str_peakthreshold_NdBm_Menu.func = spec_peakthreshold_NdBm_enter;
	str_peakthreshold_NdBm_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_peakthreshold_NdBm_Menu.pi8_text = cp_minus[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakthreshold_NdBm_init(void)
{
	spec_peakthreshold_NdBm_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakthreshold_NdBm_getModeMenu(void)
{
	return &str_peakthreshold_NdBm_Menu;
}
static void spec_peakthreshold_NdBm_strInit(void)
{
	strfunc_spec_peakthreshold_NdBm.init = spec_peakthreshold_NdBm_init;
	strfunc_spec_peakthreshold_NdBm.getModeMenu = spec_peakthreshold_NdBm_getModeMenu;
}
//----peakthreshold_NdBm softkey:the end of
//----peakthreshold_back softkey:init and func
static void spec_peakthreshold_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peakthreshold_back_enter(void *parameter)
{
	spec_peakthreshold_back_enterInit();
	debug("peakthreshold_back down\n");
	return 0;
}
static void spec_peakthreshold_back_menuInit(void)
{
	str_peakthreshold_back_Menu.func = spec_peakthreshold_back_enter;
	str_peakthreshold_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_peakthreshold_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakthreshold_back_init(void)
{
	spec_peakthreshold_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakthreshold_back_getModeMenu(void)
{
	return &str_peakthreshold_back_Menu;
}
static void spec_peakthreshold_back_strInit(void)
{
	strfunc_spec_peakthreshold_back.init = spec_peakthreshold_back_init;
	strfunc_spec_peakthreshold_back.getModeMenu = spec_peakthreshold_back_getModeMenu;
}
//----peakthreshold_back softkey:the end of
//----trig_video_dBm softkey:init and func
static void spec_trig_video_dBm_enterInit(void)
{
	exit_trg_lab_set_text(0);
	strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_edit_flag_clear();
	spec_switch_addsub_and_type_true();
}
static int spec_trig_video_dBm_enter(void *parameter)
{
	spec_trig_video_dBm_enterInit();
	debug("trig_video_dBm down\n");
	return 0;
}
static void spec_trig_video_dBm_menuInit(void)
{
	str_trig_video_dBm_Menu.func = spec_trig_video_dBm_enter;
	str_trig_video_dBm_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_trig_video_dBm_Menu.pi8_text = cp_plus[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_trig_video_dBm_init(void)
{
	spec_trig_video_dBm_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_trig_video_dBm_getModeMenu(void)
{
	return &str_trig_video_dBm_Menu;
}
static void spec_trig_video_dBm_strInit(void)
{
	strfunc_spec_trig_video_dBm.init = spec_trig_video_dBm_init;
	strfunc_spec_trig_video_dBm.getModeMenu = spec_trig_video_dBm_getModeMenu;
}
//----trig_video_dBm softkey:the end of
//----trig_video_NdBm softkey:init and func
static void spec_trig_video_NdBm_enterInit(void)
{
	exit_trg_lab_set_text(1);
	strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_edit_flag_clear();
	spec_switch_addsub_and_type_true();
}
static int spec_trig_video_NdBm_enter(void *parameter)
{
	spec_trig_video_NdBm_enterInit();
	debug("trig_video_NdBm down\n");
	return 0;
}
static void spec_trig_video_NdBm_menuInit(void)
{
	str_trig_video_NdBm_Menu.func = spec_trig_video_NdBm_enter;
	str_trig_video_NdBm_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_trig_video_NdBm_Menu.pi8_text = cp_minus[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_trig_video_NdBm_init(void)
{
	spec_trig_video_NdBm_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_trig_video_NdBm_getModeMenu(void)
{
	return &str_trig_video_NdBm_Menu;
}
static void spec_trig_video_NdBm_strInit(void)
{
	strfunc_spec_trig_video_NdBm.init = spec_trig_video_NdBm_init;
	strfunc_spec_trig_video_NdBm.getModeMenu = spec_trig_video_NdBm_getModeMenu;
}
//----trig_video_NdBm softkey:the end of
//----trig_video_back softkey:init and func
static void spec_trig_video_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	strfunc_menuBar.changeHead(str_trig_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_trig_video_back_enter(void *parameter)
{
	spec_trig_video_back_enterInit();
	debug("trig_video_back down\n");
	return 0;
}
static void spec_trig_video_back_menuInit(void)
{
	str_trig_video_back_Menu.func = spec_trig_video_back_enter;
	str_trig_video_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_trig_video_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_trig_video_back_init(void)
{
	spec_trig_video_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_trig_video_back_getModeMenu(void)
{
	return &str_trig_video_back_Menu;
}
static void spec_trig_video_back_strInit(void)
{
	strfunc_spec_trig_video_back.init = spec_trig_video_back_init;
	strfunc_spec_trig_video_back.getModeMenu = spec_trig_video_back_getModeMenu;
}
//----trig_video_back softkey:the end of
//----gant_dB softkey:init and func
static void spec_gant_dB_enterInit(void)
{
	exit_Gant_lab_set_text(true);
	strfunc_menuBar.changeHead(str_spec_menu_Advanced_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_edit_flag_clear();
	spec_switch_addsub_and_type_true();
}
static int spec_gant_dB_enter(void *parameter)
{
	spec_gant_dB_enterInit();
	debug("gant_dB down\n");
	return 0;
}
static void spec_gant_dB_menuInit(void)
{
	str_gant_dB_Menu.func = spec_gant_dB_enter;
	str_gant_dB_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_gant_dB_Menu.pi8_text = cp_plus[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_gant_dB_init(void)
{
	spec_gant_dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_gant_dB_getModeMenu(void)
{
	return &str_gant_dB_Menu;
}
static void spec_gant_dB_strInit(void)
{
	strfunc_spec_gant_dB.init = spec_gant_dB_init;
	strfunc_spec_gant_dB.getModeMenu = spec_gant_dB_getModeMenu;
}
//----gant_dB softkey:the end of
//----gant_NdB softkey:init and func
static void spec_gant_NdB_enterInit(void)
{
	exit_Gant_lab_set_text(false);
	strfunc_menuBar.changeHead(str_spec_menu_Advanced_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_edit_flag_clear();
	spec_switch_addsub_and_type_true();
}
static int spec_gant_NdB_enter(void *parameter)
{
	spec_gant_NdB_enterInit();
	debug("gant_NdB down\n");
	return 0;
}
static void spec_gant_NdB_menuInit(void)
{
	str_gant_NdB_Menu.func = spec_gant_NdB_enter;
	str_gant_NdB_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_gant_NdB_Menu.pi8_text = cp_minus[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_gant_NdB_init(void)
{
	spec_gant_NdB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_gant_NdB_getModeMenu(void)
{
	return &str_gant_NdB_Menu;
}
static void spec_gant_NdB_strInit(void)
{
	strfunc_spec_gant_NdB.init = spec_gant_NdB_init;
	strfunc_spec_gant_NdB.getModeMenu = spec_gant_NdB_getModeMenu;
}
//----gant_NdB softkey:the end of
//----gant_back softkey:init and func
static void spec_gant_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	strfunc_menuBar.changeHead(str_spec_menu_Advanced_menuBar.pstr_menuHead->next, MENU_LEV2);
	spec_edit_flag_clear();
}
static int spec_gant_back_enter(void *parameter)
{
	spec_gant_back_enterInit();
	debug("gant_back down\n");
	return 0;
}
static void spec_gant_back_menuInit(void)
{
	str_gant_back_Menu.func = spec_gant_back_enter;
	str_gant_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_gant_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_gant_back_init(void)
{
	spec_gant_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_gant_back_getModeMenu(void)
{
	return &str_gant_back_Menu;
}
static void spec_gant_back_strInit(void)
{
	strfunc_spec_gant_back.init = spec_gant_back_init;
	strfunc_spec_gant_back.getModeMenu = spec_gant_back_getModeMenu;
}
//----gant_back softkey:the end of

//----scale_1dB softkey:init and func
static void spec_scale_1dB_enterInit(void)
{
	amp_scale_xdB_func(1);
	str_scale_1dB_Menu.background_color_index = 4;
	str_scale_2dB_Menu.background_color_index = 0;
	str_scale_5dB_Menu.background_color_index = 0;
	str_scale_10dB_Menu.background_color_index = 0;
	str_scale_15dB_Menu.background_color_index = 0;
}
static int spec_scale_1dB_enter(void *parameter)
{
	spec_scale_1dB_enterInit();
	debug("scale_1dB down\n");
	return 0;
}
static void spec_scale_1dB_menuInit(void)
{
	str_scale_1dB_Menu.func = spec_scale_1dB_enter;
	str_scale_1dB_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_scale_1dB_Menu.pi8_text = cp_1dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_scale_1dB_init(void)
{
	spec_scale_1dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_scale_1dB_getModeMenu(void)
{
	return &str_scale_1dB_Menu;
}
static void spec_scale_1dB_strInit(void)
{
	strfunc_spec_scale_1dB.init = spec_scale_1dB_init;
	strfunc_spec_scale_1dB.getModeMenu = spec_scale_1dB_getModeMenu;
}
//----scale_1dB softkey:the end of
//----scale_2dB softkey:init and func
static void spec_scale_2dB_enterInit(void)
{
	amp_scale_xdB_func(2);
	str_scale_1dB_Menu.background_color_index = 0;
	str_scale_2dB_Menu.background_color_index = 4;
	str_scale_5dB_Menu.background_color_index = 0;
	str_scale_10dB_Menu.background_color_index = 0;
	str_scale_15dB_Menu.background_color_index = 0;
}
static int spec_scale_2dB_enter(void *parameter)
{
	spec_scale_2dB_enterInit();
	debug("scale_2dB down\n");
	return 0;
}
static void spec_scale_2dB_menuInit(void)
{
	str_scale_2dB_Menu.func = spec_scale_2dB_enter;
	str_scale_2dB_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_scale_2dB_Menu.pi8_text = cp_2dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_scale_2dB_init(void)
{
	spec_scale_2dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_scale_2dB_getModeMenu(void)
{
	return &str_scale_2dB_Menu;
}
static void spec_scale_2dB_strInit(void)
{
	strfunc_spec_scale_2dB.init = spec_scale_2dB_init;
	strfunc_spec_scale_2dB.getModeMenu = spec_scale_2dB_getModeMenu;
}
//----scale_2dB softkey:the end of
//----scale_5dB softkey:init and func
static void spec_scale_butColor(float dBdiv)
{
	str_scale_1dB_Menu.background_color_index = 0;
	str_scale_2dB_Menu.background_color_index = 0;
	str_scale_5dB_Menu.background_color_index = 0;
	str_scale_10dB_Menu.background_color_index = 0;
	str_scale_15dB_Menu.background_color_index = 0;
	if((uint8_t)dBdiv == 1)
	{
		str_scale_1dB_Menu.background_color_index = 4;
	}
	else if((uint8_t)dBdiv == 2)
	{
		str_scale_2dB_Menu.background_color_index = 4;
	}
	else if((uint8_t)dBdiv == 5)
	{
		str_scale_5dB_Menu.background_color_index = 4;
	}
	else if((uint8_t)dBdiv == 10)
	{
		str_scale_10dB_Menu.background_color_index = 4;
	}
	else if((uint8_t)dBdiv == 15)
	{
		str_scale_15dB_Menu.background_color_index = 4;
	}
}
static void spec_scale_5dB_enterInit(void)
{
	amp_scale_xdB_func(5);
	spec_scale_butColor(spec_dBdiv);
}
static int spec_scale_5dB_enter(void *parameter)
{
	spec_scale_5dB_enterInit();
	debug("scale_5dB down\n");
	return 0;
}
static void spec_scale_5dB_menuInit(void)
{
	str_scale_5dB_Menu.func = spec_scale_5dB_enter;
	str_scale_5dB_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_scale_5dB_Menu.pi8_text = cp_5dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_scale_5dB_init(void)
{
	spec_scale_5dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_scale_5dB_getModeMenu(void)
{
	return &str_scale_5dB_Menu;
}
static void spec_scale_5dB_strInit(void)
{
	strfunc_spec_scale_5dB.init = spec_scale_5dB_init;
	strfunc_spec_scale_5dB.getModeMenu = spec_scale_5dB_getModeMenu;
}
//----scale_5dB softkey:the end of
//----scale_10dB softkey:init and func
static void spec_scale_10dB_enterInit(void)
{
	amp_scale_xdB_func(10);
	str_scale_1dB_Menu.background_color_index = 0;
	str_scale_2dB_Menu.background_color_index = 0;
	str_scale_5dB_Menu.background_color_index = 0;
	str_scale_10dB_Menu.background_color_index = 4;
	str_scale_15dB_Menu.background_color_index = 0;
}
static int spec_scale_10dB_enter(void *parameter)
{
	spec_scale_10dB_enterInit();
	debug("scale_10dB down\n");
	return 0;
}
static void spec_scale_10dB_menuInit(void)
{
	str_scale_10dB_Menu.func = spec_scale_10dB_enter;
	str_scale_10dB_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_scale_10dB_Menu.pi8_text = cp_10dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_scale_10dB_init(void)
{
	spec_scale_10dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_scale_10dB_getModeMenu(void)
{
	return &str_scale_10dB_Menu;
}
static void spec_scale_10dB_strInit(void)
{
	strfunc_spec_scale_10dB.init = spec_scale_10dB_init;
	strfunc_spec_scale_10dB.getModeMenu = spec_scale_10dB_getModeMenu;
}
//----scale_10dB softkey:the end of
//----scale_15dB softkey:init and func
static void spec_scale_15dB_enterInit(void)
{
	amp_scale_xdB_func(15);
	str_scale_1dB_Menu.background_color_index = 0;
	str_scale_2dB_Menu.background_color_index = 0;
	str_scale_5dB_Menu.background_color_index = 0;
	str_scale_10dB_Menu.background_color_index = 0;
	str_scale_15dB_Menu.background_color_index = 4;
}
static int spec_scale_15dB_enter(void *parameter)
{
	spec_scale_15dB_enterInit();
	debug("scale_15dB down\n");
	return 0;
}
static void spec_scale_15dB_menuInit(void)
{
	str_scale_15dB_Menu.func = spec_scale_15dB_enter;
	str_scale_15dB_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_scale_15dB_Menu.pi8_text = cp_15dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_scale_15dB_init(void)
{
	spec_scale_15dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_scale_15dB_getModeMenu(void)
{
	return &str_scale_15dB_Menu;
}
static void spec_scale_15dB_strInit(void)
{
	strfunc_spec_scale_15dB.init = spec_scale_15dB_init;
	strfunc_spec_scale_15dB.getModeMenu = spec_scale_15dB_getModeMenu;
}
//----scale_15dB key:the end of
//----scale_more softkey:init and func
static void spec_scale_more_enterInit(void)
{
	scale_more_menuBarUIInit();
	scale_more_menuBar_listInit();
}
static int spec_scale_more_enter(void *parameter)
{
	spec_scale_more_enterInit();
	debug("scale_more down\n");
	return 0;
}
static void spec_scale_more_menuInit(void)
{
	str_scale_more_Menu.func = spec_scale_more_enter;
	str_scale_more_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_scale_more_Menu.pi8_text = cp_more[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_scale_more_init(void)
{
	spec_scale_more_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_scale_more_getModeMenu(void)
{
	return &str_scale_more_Menu;
}
static void spec_scale_more_strInit(void)
{
	strfunc_spec_scale_more.init = spec_scale_more_init;
	strfunc_spec_scale_more.getModeMenu = spec_scale_more_getModeMenu;
}
//----scale_more key:the end of
//----scale_back softkey:init and func
static void spec_scale_back_enterInit(void)
{
//	strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
	strfunc_menuBar.changeHead(str_spec_menu_Advanced_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_scale_back_enter(void *parameter)
{
	spec_scale_back_enterInit();
	debug("scale_back down\n");
	return 0;
}
static void spec_scale_back_menuInit(void)
{
	str_scale_back_Menu.func = spec_scale_back_enter;
	str_scale_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_scale_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_scale_back_init(void)
{
	spec_scale_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_scale_back_getModeMenu(void)
{
	return &str_scale_back_Menu;
}
static void spec_scale_back_strInit(void)
{
	strfunc_spec_scale_back.init = spec_scale_back_init;
	strfunc_spec_scale_back.getModeMenu = spec_scale_back_getModeMenu;
}
//----scale_back key:the end of
//----scale_more_back softkey:init and func
static void spec_scale_more_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_scale_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_scale_more_back_enter(void *parameter)
{
	spec_scale_more_back_enterInit();
	debug("scale_more_back down\n");
	return 0;
}
static void spec_scale_more_back_menuInit(void)
{
	str_scale_more_back_Menu.func = spec_scale_more_back_enter;
	str_scale_more_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_scale_more_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_scale_more_back_init(void)
{
	spec_scale_more_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_scale_more_back_getModeMenu(void)
{
	return &str_scale_more_back_Menu;
}
static void spec_scale_more_back_strInit(void)
{
	strfunc_spec_scale_more_back.init = spec_scale_more_back_init;
	strfunc_spec_scale_more_back.getModeMenu = spec_scale_more_back_getModeMenu;
}
//----scale_more_back key:the end of
//----peak VppdB_1dB softkey:init and func
static void spec_VppdB_1dB_enterInit(void)
{
	peak_VppdB_xdB_func(6);
	str_VppdB_6dB_Menu.background_color_index = 4;	//3dB
	str_VppdB_10dB_Menu.background_color_index = 0;	//5dB
	str_VppdB_15dB_Menu.background_color_index = 0;	//6dB
	str_VppdB_20dB_Menu.background_color_index = 0;	//10dB
	str_VppdB_25dB_Menu.background_color_index = 0;	//15dB
	str_VppdB_30dB_Menu.background_color_index = 0;	//20dB
	str_VppdB_35dB_Menu.background_color_index = 0;	//30dB
}
static int spec_VppdB_1dB_enter(void *parameter)
{
	spec_VppdB_1dB_enterInit();
	debug("VppdB_1dB down\n");
	return 0;
}
static void spec_VppdB_1dB_menuInit(void)
{
	str_VppdB_6dB_Menu.func = spec_VppdB_1dB_enter;
	str_VppdB_6dB_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_VppdB_6dB_Menu.pi8_text = cp_6dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_VppdB_1dB_init(void)
{
	spec_VppdB_1dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_VppdB_1dB_getModeMenu(void)
{
	return &str_VppdB_6dB_Menu;
}
static void spec_VppdB_1dB_strInit(void)
{
	strfunc_spec_VppdB_1dB.init = spec_VppdB_1dB_init;
	strfunc_spec_VppdB_1dB.getModeMenu = spec_VppdB_1dB_getModeMenu;
}
//----VppdB_1dB softkey:the end of
//----peak VppdB_2dB softkey:init and func
static void spec_VppdB_2dB_enterInit(void)
{
	peak_VppdB_xdB_func(10);
	str_VppdB_6dB_Menu.background_color_index = 0;
	str_VppdB_10dB_Menu.background_color_index = 4;
	str_VppdB_15dB_Menu.background_color_index = 0;
	str_VppdB_20dB_Menu.background_color_index = 0;
	str_VppdB_25dB_Menu.background_color_index = 0;
	str_VppdB_30dB_Menu.background_color_index = 0;
	str_VppdB_35dB_Menu.background_color_index = 0;
}
static int spec_VppdB_2dB_enter(void *parameter)
{
	spec_VppdB_2dB_enterInit();
	debug("VppdB_2dB down\n");
	return 0;
}
static void spec_VppdB_2dB_menuInit(void)
{
	str_VppdB_10dB_Menu.func = spec_VppdB_2dB_enter;
	str_VppdB_10dB_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_VppdB_10dB_Menu.pi8_text = cp_10dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_VppdB_2dB_init(void)
{
	spec_VppdB_2dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_VppdB_2dB_getModeMenu(void)
{
	return &str_VppdB_10dB_Menu;
}
static void spec_VppdB_2dB_strInit(void)
{
	strfunc_spec_VppdB_2dB.init = spec_VppdB_2dB_init;
	strfunc_spec_VppdB_2dB.getModeMenu = spec_VppdB_2dB_getModeMenu;
}
//----VppdB_2dB softkey:the end of
//----peak VppdB_5dB softkey:init and func
static void spec_VppdB_5dB_enterInit(void)
{
	peak_VppdB_xdB_func(15);
	str_VppdB_6dB_Menu.background_color_index = 0;
	str_VppdB_10dB_Menu.background_color_index = 0;
	str_VppdB_15dB_Menu.background_color_index = 4;
	str_VppdB_20dB_Menu.background_color_index = 0;
	str_VppdB_25dB_Menu.background_color_index = 0;
	str_VppdB_30dB_Menu.background_color_index = 0;
	str_VppdB_35dB_Menu.background_color_index = 0;
}
static int spec_VppdB_5dB_enter(void *parameter)
{
	spec_VppdB_5dB_enterInit();
	debug("VppdB_5dB down\n");
	return 0;
}
static void spec_VppdB_5dB_menuInit(void)
{
	str_VppdB_15dB_Menu.func = spec_VppdB_5dB_enter;
	str_VppdB_15dB_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_VppdB_15dB_Menu.pi8_text = cp_15dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_VppdB_5dB_init(void)
{
	spec_VppdB_5dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_VppdB_5dB_getModeMenu(void)
{
	return &str_VppdB_15dB_Menu;
}
static void spec_VppdB_5dB_strInit(void)
{
	strfunc_spec_VppdB_5dB.init = spec_VppdB_5dB_init;
	strfunc_spec_VppdB_5dB.getModeMenu = spec_VppdB_5dB_getModeMenu;
}
//----VppdB_5dB softkey:the end of
//----peak VppdB_8dB softkey:init and func
static void spec_VppdB_8dB_enterInit(void)
{
	peak_VppdB_xdB_func(20);
	str_VppdB_6dB_Menu.background_color_index = 0;
	str_VppdB_10dB_Menu.background_color_index = 0;
	str_VppdB_15dB_Menu.background_color_index = 0;
	str_VppdB_20dB_Menu.background_color_index = 4;
	str_VppdB_25dB_Menu.background_color_index = 0;
	str_VppdB_30dB_Menu.background_color_index = 0;
	str_VppdB_35dB_Menu.background_color_index = 0;
}
static int spec_VppdB_8dB_enter(void *parameter)
{
	spec_VppdB_8dB_enterInit();
	debug("VppdB_8dB down\n");
	return 0;
}
static void spec_VppdB_8dB_menuInit(void)
{
	str_VppdB_20dB_Menu.func = spec_VppdB_8dB_enter;
	str_VppdB_20dB_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_VppdB_20dB_Menu.pi8_text = cp_20dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_VppdB_8dB_init(void)
{
	spec_VppdB_8dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_VppdB_8dB_getModeMenu(void)
{
	return &str_VppdB_20dB_Menu;
}
static void spec_VppdB_8dB_strInit(void)
{
	strfunc_spec_VppdB_8dB.init = spec_VppdB_8dB_init;
	strfunc_spec_VppdB_8dB.getModeMenu = spec_VppdB_8dB_getModeMenu;
}
//----VppdB_8dB softkey:the end of
//----peak VppdB_10dB softkey:init and func
static void spec_VppdB_10dB_enterInit(void)
{
	peak_VppdB_xdB_func(25);
	str_VppdB_6dB_Menu.background_color_index = 0;
	str_VppdB_10dB_Menu.background_color_index = 0;
	str_VppdB_15dB_Menu.background_color_index = 0;
	str_VppdB_20dB_Menu.background_color_index = 0;
	str_VppdB_25dB_Menu.background_color_index = 4;
	str_VppdB_30dB_Menu.background_color_index = 0;
	str_VppdB_35dB_Menu.background_color_index = 0;
}
static int spec_VppdB_10dB_enter(void *parameter)
{
	spec_VppdB_10dB_enterInit();
	debug("VppdB_10dB down\n");
	return 0;
}
static void spec_VppdB_10dB_menuInit(void)
{
	str_VppdB_25dB_Menu.func = spec_VppdB_10dB_enter;
	str_VppdB_25dB_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_VppdB_25dB_Menu.pi8_text = cp_25dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_VppdB_10dB_init(void)
{
	spec_VppdB_10dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_VppdB_10dB_getModeMenu(void)
{
	return &str_VppdB_25dB_Menu;
}
static void spec_VppdB_10dB_strInit(void)
{
	strfunc_spec_VppdB_10dB.init = spec_VppdB_10dB_init;
	strfunc_spec_VppdB_10dB.getModeMenu = spec_VppdB_10dB_getModeMenu;
}
//----VppdB_10dB softkey:the end of
//----peak VppdB_15dB softkey:init and func
static void spec_VppdB_15dB_enterInit(void)
{
	peak_VppdB_xdB_func(30);
	str_VppdB_6dB_Menu.background_color_index = 0;
	str_VppdB_10dB_Menu.background_color_index = 0;
	str_VppdB_15dB_Menu.background_color_index = 0;
	str_VppdB_20dB_Menu.background_color_index = 0;
	str_VppdB_25dB_Menu.background_color_index = 0;
	str_VppdB_30dB_Menu.background_color_index = 4;
	str_VppdB_35dB_Menu.background_color_index = 0;
}
static int spec_VppdB_15dB_enter(void *parameter)
{
	spec_VppdB_15dB_enterInit();
	debug("VppdB_15dB down\n");
	return 0;
}
static void spec_VppdB_15dB_menuInit(void)
{
	str_VppdB_30dB_Menu.func = spec_VppdB_15dB_enter;
	str_VppdB_30dB_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_VppdB_30dB_Menu.pi8_text = cp_30dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_VppdB_15dB_init(void)
{
	spec_VppdB_15dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_VppdB_15dB_getModeMenu(void)
{
	return &str_VppdB_30dB_Menu;
}
static void spec_VppdB_15dB_strInit(void)
{
	strfunc_spec_VppdB_15dB.init = spec_VppdB_15dB_init;
	strfunc_spec_VppdB_15dB.getModeMenu = spec_VppdB_15dB_getModeMenu;
}
//----VppdB_15dB softkey:the end of
//----peak VppdB_20dB softkey:init and func
static void spec_VppdB_20dB_enterInit(void)
{
	peak_VppdB_xdB_func(35);
	str_VppdB_6dB_Menu.background_color_index = 0;
	str_VppdB_10dB_Menu.background_color_index = 0;
	str_VppdB_15dB_Menu.background_color_index = 0;
	str_VppdB_20dB_Menu.background_color_index = 0;
	str_VppdB_25dB_Menu.background_color_index = 0;
	str_VppdB_30dB_Menu.background_color_index = 0;
	str_VppdB_35dB_Menu.background_color_index = 4;
}
static int spec_VppdB_20dB_enter(void *parameter)
{
	spec_VppdB_20dB_enterInit();
	debug("VppdB_20dB down\n");
	return 0;
}
static void spec_VppdB_20dB_menuInit(void)
{
	str_VppdB_35dB_Menu.func = spec_VppdB_20dB_enter;
	str_VppdB_35dB_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_VppdB_35dB_Menu.pi8_text = cp_35dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_VppdB_20dB_init(void)
{
	spec_VppdB_20dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_VppdB_20dB_getModeMenu(void)
{
	return &str_VppdB_35dB_Menu;
}
static void spec_VppdB_20dB_strInit(void)
{
	strfunc_spec_VppdB_20dB.init = spec_VppdB_20dB_init;
	strfunc_spec_VppdB_20dB.getModeMenu = spec_VppdB_20dB_getModeMenu;
}
//----VppdB_20dB softkey:the end of
//----peak VppdB_more softkey:init and func
static void spec_VppdB_more_enterInit(void)
{
	peak_VppdB_more_menuBarUIInit();
	peak_VppdB_more_menuBar_listInit();
}
static int spec_VppdB_more_enter(void *parameter)
{
	spec_VppdB_more_enterInit();
	debug("VppdB_more down\n");
	return 0;
}
static void spec_VppdB_more_menuInit(void)
{
	str_VppdB_more_Menu.func = spec_VppdB_more_enter;
	str_VppdB_more_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_VppdB_more_Menu.pi8_text = cp_more[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_VppdB_more_init(void)
{
	spec_VppdB_more_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_VppdB_more_getModeMenu(void)
{
	return &str_VppdB_more_Menu;
}
static void spec_VppdB_more_strInit(void)
{
	strfunc_spec_VppdB_more.init = spec_VppdB_more_init;
	strfunc_spec_VppdB_more.getModeMenu = spec_VppdB_more_getModeMenu;
}
//----VppdB_more softkey:the end of
//----peak VppdB_back softkey:init and func
static void spec_VppdB_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_peakset_more_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_VppdB_back_enter(void *parameter)
{
	spec_VppdB_back_enterInit();
	debug("VppdB_back down\n");
	return 0;
}
static void spec_VppdB_back_menuInit(void)
{
	str_VppdB_back_Menu.func = spec_VppdB_back_enter;
	str_VppdB_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_VppdB_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_VppdB_back_init(void)
{
	spec_VppdB_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_VppdB_back_getModeMenu(void)
{
	return &str_VppdB_back_Menu;
}
static void spec_VppdB_back_strInit(void)
{
	strfunc_spec_VppdB_back.init = spec_VppdB_back_init;
	strfunc_spec_VppdB_back.getModeMenu = spec_VppdB_back_getModeMenu;
}
//----VppdB_back softkey:the end of
//----peak VppdB_more_back softkey:init and func
static void spec_VppdB_more_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_peak_VppdB_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_VppdB_more_back_enter(void *parameter)
{
	spec_VppdB_more_back_enterInit();
	debug("VppdB_more_back down\n");
	return 0;
}
static void spec_VppdB_more_back_menuInit(void)
{
	str_VppdB_more_back_Menu.func = spec_VppdB_more_back_enter;
	str_VppdB_more_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_VppdB_more_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_VppdB_more_back_init(void)
{
	spec_VppdB_more_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_VppdB_more_back_getModeMenu(void)
{
	return &str_VppdB_more_back_Menu;
}
static void spec_VppdB_more_back_strInit(void)
{
	strfunc_spec_VppdB_more_back.init = spec_VppdB_more_back_init;
	strfunc_spec_VppdB_more_back.getModeMenu = spec_VppdB_more_back_getModeMenu;
}
//----VppdB_more_back softkey:the end of
//----attamp_attauto softkey:init and func
static void spec_attamp_attauto_enterInit(void)
{
	amp_attauto_func();
	str_attamp_attauto_Menu.background_color_index = 5;
	str_attamp_attmanual_Menu.background_color_index = 0;
	str_attmanual_0dB_Menu.background_color_index = 0;
	str_attmanual_10dB_Menu.background_color_index = 0;
	str_attmanual_20dB_Menu.background_color_index = 0;
	str_attmanual_30dB_Menu.background_color_index = 0;
}
static int spec_attamp_attauto_enter(void *parameter)
{
	spec_attamp_attauto_enterInit();
	debug("attamp_attauto down\n");
	return 0;
}
static void spec_attamp_attauto_menuInit(void)
{
	str_attamp_attauto_Menu.func = spec_attamp_attauto_enter;
	str_attamp_attauto_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_attamp_attauto_Menu.pi8_text = cp_attauto[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_attamp_attauto_init(void)
{
	spec_attamp_attauto_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_attamp_attauto_getModeMenu(void)
{
	return &str_attamp_attauto_Menu;
}
static void spec_attamp_attauto_strInit(void)
{
	strfunc_spec_attamp_attauto.init = spec_attamp_attauto_init;
	strfunc_spec_attamp_attauto.getModeMenu = spec_attamp_attauto_getModeMenu;
}
//----attamp_attauto softkey:the end of
//----attamp_attmanual softkey:init and func
void spec_attamp_attmanual_enterInit(void)
{
	centerspan_setting_fault_handler();
	attmanual_menuBarUIInit();
	attmanual_menuBar_listInit();
	amp_attmanual_func();
	str_attamp_attauto_Menu.background_color_index = 0;
	str_attamp_attmanual_Menu.background_color_index = 2;
}
static int spec_attamp_attmanual_enter(void *parameter)
{
	spec_attamp_attmanual_enterInit();
	debug("attamp_attmanual down\n");
	return 0;
}
static void spec_attamp_attmanual_menuInit(void)
{
	str_attamp_attmanual_Menu.func = spec_attamp_attmanual_enter;
	str_attamp_attmanual_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_attamp_attmanual_Menu.pi8_text = cp_attmanual[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_attamp_attmanual_init(void)
{
	spec_attamp_attmanual_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_attamp_attmanual_getModeMenu(void)
{
	return &str_attamp_attmanual_Menu;
}
static void spec_attamp_attmanual_strInit(void)
{
	strfunc_spec_attamp_attmanual.init = spec_attamp_attmanual_init;
	strfunc_spec_attamp_attmanual.getModeMenu = spec_attamp_attmanual_getModeMenu;
}
//----attamp_attmanual softkey:the end of

//----attamp_ampauto softkey:init and func
static void spec_attamp_ampauto_enterInit(void)
{
	amp_ampauto_func();
//	if(spec_port == PORT2)	not differentiate port
//		return ;
//	else
	{

			str_attamp_ampauto_Menu.background_color_index = 5;
			str_attamp_ampmanual_Menu.background_color_index = 0;
	}
}
static int spec_attamp_ampauto_enter(void *parameter)
{
	spec_attamp_ampauto_enterInit();
	debug("attamp_amp auto down\n");
	return 0;
}
static void spec_attamp_ampauto_menuInit(void)
{
	str_attamp_ampauto_Menu.func = spec_attamp_ampauto_enter;
	str_attamp_ampauto_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_attamp_ampauto_Menu.pi8_text = cp_ampauto[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_attamp_ampauto_init(void)
{
	spec_attamp_ampauto_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_attamp_ampauto_getModeMenu(void)
{
	return &str_attamp_ampauto_Menu;
}
static void spec_attamp_ampauto_strInit(void)
{
	strfunc_spec_attamp_ampauto.init = spec_attamp_ampauto_init;
	strfunc_spec_attamp_ampauto.getModeMenu = spec_attamp_ampauto_getModeMenu;
}
//----attamp_ampauto softkey:the end of
//----attamp_ampmanual softkey:init and func
static void spec_attamp_ampmanual_enterInit(void)
{
	centerspan_setting_fault_handler();
	ampmanual_menuBarUIInit();
	ampmanual_menuBar_listInit();
	amp_ampmanual_func();
	str_attamp_ampmanual_Menu.background_color_index = 2;
	str_attamp_ampauto_Menu.background_color_index = 0;
}
static int spec_attamp_ampmanual_enter(void *parameter)
{
	spec_attamp_ampmanual_enterInit();
	debug("amp manual down\n");
	return 0;
}
static void spec_attamp_ampmanual_menuInit(void)
{
	str_attamp_ampmanual_Menu.func = spec_attamp_ampmanual_enter;
	str_attamp_ampmanual_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_attamp_ampmanual_Menu.pi8_text = cp_ampmanual[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_attamp_ampmanual_init(void)
{
	spec_attamp_ampmanual_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_attamp_ampmanual_getModeMenu(void)
{
	return &str_attamp_ampmanual_Menu;
}
static void spec_attamp_ampmanual_strInit(void)
{
	strfunc_spec_attamp_ampmanual.init = spec_attamp_ampmanual_init;
	strfunc_spec_attamp_ampmanual.getModeMenu = spec_attamp_ampmanual_getModeMenu;
}
//----attamp_ampmanual softkey:the end of
//----attamp_back softkey:init and func
static void spec_attamp_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
//	if(str_attamp_attmanual_Menu.background_color_index == 2)
//		str_attamp_attmanual_Menu.background_color_index = 2;
//	if(str_attamp_ampmanual_Menu.background_color_index == 2)
//		str_attamp_ampmanual_Menu.background_color_index = 4;
}
static int spec_attamp_back_enter(void *parameter)
{
	spec_attamp_back_enterInit();
	debug("attamp_back down\n");
	return 0;
}
static void spec_attamp_back_menuInit(void)
{
	str_attamp_back_Menu.func = spec_attamp_back_enter;
	str_attamp_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_attamp_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_attamp_back_init(void)
{
	spec_attamp_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_attamp_back_getModeMenu(void)
{
	return &str_attamp_back_Menu;
}
static void spec_attamp_back_strInit(void)
{
	strfunc_spec_attamp_back.init = spec_attamp_back_init;
	strfunc_spec_attamp_back.getModeMenu = spec_attamp_back_getModeMenu;
}
//----attamp_back softkey:the end of
//----ampmanual_on softkey:init and func
static void spec_ampmanual_on_enterInit(void)
{
	amp_ampon_func();
	str_ampmanual_on_Menu.background_color_index = 2;
	str_ampmanual_off_Menu.background_color_index = 0;
	str_ampmanual_40dB_Menu.background_color_index = 0;
}
static int spec_ampmanual_on_enter(void *parameter)
{
	spec_ampmanual_on_enterInit();
	debug("amp on down\n");
	return 0;
}
static void spec_ampmanual_on_menuInit(void)
{
	str_ampmanual_on_Menu.func = spec_ampmanual_on_enter;
	str_ampmanual_on_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_ampmanual_on_Menu.pi8_text = cp_ampon[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_ampmanual_on_init(void)
{
	spec_ampmanual_on_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_ampmanual_on_getModeMenu(void)
{
	return &str_ampmanual_on_Menu;
}
static void spec_ampmanual_on_strInit(void)
{
	strfunc_spec_ampmanual_on.init = spec_ampmanual_on_init;
	strfunc_spec_ampmanual_on.getModeMenu = spec_ampmanual_on_getModeMenu;
}
//----ampmanual_on softkey:the end of
//----ampmanual_off softkey:init and func
static void spec_ampmanual_off_enterInit(void)
{
	amp_ampoff_func();
	str_ampmanual_on_Menu.background_color_index = 0;
	str_ampmanual_off_Menu.background_color_index = 2;
	str_ampmanual_40dB_Menu.background_color_index = 0;
}
static int spec_ampmanual_off_enter(void *parameter)
{
	spec_ampmanual_off_enterInit();
	debug("amp off down\n");
	return 0;
}
static void spec_ampmanual_off_menuInit(void)
{
	str_ampmanual_off_Menu.func = spec_ampmanual_off_enter;
	str_ampmanual_off_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_ampmanual_off_Menu.pi8_text = cp_ampoff[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_ampmanual_off_init(void)
{
	spec_ampmanual_off_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_ampmanual_off_getModeMenu(void)
{
	return &str_ampmanual_off_Menu;
}
static void spec_ampmanual_off_strInit(void)
{
	strfunc_spec_ampmanual_off.init = spec_ampmanual_off_init;
	strfunc_spec_ampmanual_off.getModeMenu = spec_ampmanual_off_getModeMenu;
}
//----ampmanual_off softkey:the end of
//----ampmanual_40dB softkey:init and func
static void spec_ampmanual_40dB_enterInit(void)
{
	amp_40dB_func();
	str_ampmanual_on_Menu.background_color_index = 0;
	str_ampmanual_off_Menu.background_color_index = 0;
	str_ampmanual_40dB_Menu.background_color_index = 2;
}
static int spec_ampmanual_40dB_enter(void *parameter)
{
	spec_ampmanual_40dB_enterInit();
	debug("amp 40dB down\n");
	return 0;
}
static void spec_ampmanual_40dB_menuInit(void)
{
	str_ampmanual_40dB_Menu.func = spec_ampmanual_40dB_enter;
	str_ampmanual_40dB_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_ampmanual_40dB_Menu.pi8_text = cp_40dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_ampmanual_40dB_init(void)
{
	spec_ampmanual_40dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_ampmanual_40dB_getModeMenu(void)
{
	return &str_ampmanual_40dB_Menu;
}
static void spec_ampmanual_40dB_strInit(void)
{
	strfunc_spec_ampmanual_40dB.init = spec_ampmanual_40dB_init;
	strfunc_spec_ampmanual_40dB.getModeMenu = spec_ampmanual_40dB_getModeMenu;
}
//----ampmanual_40dB softkey:the end of
//----ampmanual_back softkey:init and func
static void spec_ampmanual_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_attamp_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_ampmanual_back_enter(void *parameter)
{
	spec_ampmanual_back_enterInit();
	debug("ampmanual_back down\n");
	return 0;
}
static void spec_ampmanual_back_menuInit(void)
{
	str_ampmanual_back_Menu.func = spec_ampmanual_back_enter;
	str_ampmanual_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_ampmanual_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_ampmanual_back_init(void)
{
	spec_ampmanual_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_ampmanual_back_getModeMenu(void)
{
	return &str_ampmanual_back_Menu;
}
static void spec_ampmanual_back_strInit(void)
{
	strfunc_spec_ampmanual_back.init = spec_ampmanual_back_init;
	strfunc_spec_ampmanual_back.getModeMenu = spec_ampmanual_back_getModeMenu;
}
//----ampmanual_back softkey:the end of
//----attmanual_0dB softkey:init and func
static void spec_attmanual_0dB_enterInit(void)
{
	amp_attmanual_xdB_func(0);
	str_attmanual_0dB_Menu.background_color_index = 2;
	str_attmanual_10dB_Menu.background_color_index = 0;
	str_attmanual_20dB_Menu.background_color_index = 0;
	str_attmanual_30dB_Menu.background_color_index = 0;
}
static int spec_attmanual_0dB_enter(void *parameter)
{
	spec_attmanual_0dB_enterInit();
	debug("attmanual_0dB down\n");
	return 0;
}
static void spec_attmanual_0dB_menuInit(void)
{
	str_attmanual_0dB_Menu.func = spec_attmanual_0dB_enter;
	str_attmanual_0dB_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_attmanual_0dB_Menu.pi8_text = cp_0dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_attmanual_0dB_init(void)
{
	spec_attmanual_0dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_attmanual_0dB_getModeMenu(void)
{
	return &str_attmanual_0dB_Menu;
}
static void spec_attmanual_0dB_strInit(void)
{
	strfunc_spec_attmanual_0dB.init = spec_attmanual_0dB_init;
	strfunc_spec_attmanual_0dB.getModeMenu = spec_attmanual_0dB_getModeMenu;
}
//----attmanual_0dB softkey:the end of
//----attmanual_10dB softkey:init and func
static void spec_attmanual_10dB_enterInit(void)
{
	amp_attmanual_xdB_func(10);
	str_attmanual_0dB_Menu.background_color_index = 0;
	str_attmanual_10dB_Menu.background_color_index = 2;
	str_attmanual_20dB_Menu.background_color_index = 0;
	str_attmanual_30dB_Menu.background_color_index = 0;
}
static int spec_attmanual_10dB_enter(void *parameter)
{
	spec_attmanual_10dB_enterInit();
	debug("attmanual_10dB down\n");
	return 0;
}
static void spec_attmanual_10dB_menuInit(void)
{
	str_attmanual_10dB_Menu.func = spec_attmanual_10dB_enter;
	str_attmanual_10dB_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_attmanual_10dB_Menu.pi8_text = cp_10dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_attmanual_10dB_init(void)
{
	spec_attmanual_10dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_attmanual_10dB_getModeMenu(void)
{
	return &str_attmanual_10dB_Menu;
}
static void spec_attmanual_10dB_strInit(void)
{
	strfunc_spec_attmanual_10dB.init = spec_attmanual_10dB_init;
	strfunc_spec_attmanual_10dB.getModeMenu = spec_attmanual_10dB_getModeMenu;
}
//----attmanual_10dB softkey:the end of
//----attmanual_20dB softkey:init and func
static void spec_attmanual_20dB_enterInit(void)
{
	amp_attmanual_xdB_func(20);
	str_attmanual_0dB_Menu.background_color_index = 0;
	str_attmanual_10dB_Menu.background_color_index = 0;
	str_attmanual_20dB_Menu.background_color_index = 2;
	str_attmanual_30dB_Menu.background_color_index = 0;
}
static int spec_attmanual_20dB_enter(void *parameter)
{
	spec_attmanual_20dB_enterInit();
	debug("attmanual_20dB down\n");
	return 0;
}
static void spec_attmanual_20dB_menuInit(void)
{
	str_attmanual_20dB_Menu.func = spec_attmanual_20dB_enter;
	str_attmanual_20dB_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_attmanual_20dB_Menu.pi8_text = cp_20dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_attmanual_20dB_init(void)
{
	spec_attmanual_20dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_attmanual_20dB_getModeMenu(void)
{
	return &str_attmanual_20dB_Menu;
}
static void spec_attmanual_20dB_strInit(void)
{
	strfunc_spec_attmanual_20dB.init = spec_attmanual_20dB_init;
	strfunc_spec_attmanual_20dB.getModeMenu = spec_attmanual_20dB_getModeMenu;
}
//----attmanual_20dB softkey:the end of
//----attmanual_30dB softkey:init and func
static void spec_attmanual_30dB_enterInit(void)
{
	amp_attmanual_xdB_func(30);
	str_attmanual_0dB_Menu.background_color_index = 0;
	str_attmanual_10dB_Menu.background_color_index = 0;
	str_attmanual_20dB_Menu.background_color_index = 0;
	str_attmanual_30dB_Menu.background_color_index = 2;
}
static int spec_attmanual_30dB_enter(void *parameter)
{
	spec_attmanual_30dB_enterInit();
	debug("attmanual_30dB down\n");
	return 0;
}
static void spec_attmanual_30dB_menuInit(void)
{
	str_attmanual_30dB_Menu.func = spec_attmanual_30dB_enter;
	str_attmanual_30dB_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_attmanual_30dB_Menu.pi8_text = cp_30dB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_attmanual_30dB_init(void)
{
	spec_attmanual_30dB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_attmanual_30dB_getModeMenu(void)
{
	return &str_attmanual_30dB_Menu;
}
static void spec_attmanual_30dB_strInit(void)
{
	strfunc_spec_attmanual_30dB.init = spec_attmanual_30dB_init;
	strfunc_spec_attmanual_30dB.getModeMenu = spec_attmanual_30dB_getModeMenu;
}
//----attmanual_30dB softkey:the end of
//----attmanual_back softkey:init and func
static void spec_attmanual_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_attamp_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_attmanual_back_enter(void *parameter)
{
	spec_attmanual_back_enterInit();
	debug("attmanual_back down\n");
	return 0;
}
static void spec_attmanual_back_menuInit(void)
{
	str_attmanual_back_Menu.func = spec_attmanual_back_enter;
	str_attmanual_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_attmanual_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_attmanual_back_init(void)
{
	spec_attmanual_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_attmanual_back_getModeMenu(void)
{
	return &str_attmanual_back_Menu;
}
static void spec_attmanual_back_strInit(void)
{
	strfunc_spec_attmanual_back.init = spec_attmanual_back_init;
	strfunc_spec_attmanual_back.getModeMenu = spec_attmanual_back_getModeMenu;
}
//----attmanual_back softkey:the end of
//----unit_dBm softkey:init and func
static void spec_uint_dBm_butColor(SPEC_UNIT set_unit)
{
	str_unit_dBm_Menu.background_color_index = 0;
	str_unit_dBuV_Menu.background_color_index = 0;
	str_unit_dBuA_Menu.background_color_index = 0;
	str_unit_volt_Menu.background_color_index = 0;
	str_unit_watt_Menu.background_color_index = 0;
	str_unit_dBuV_m_Menu.background_color_index = 0;
	str_unit_dBW_mm_Menu.background_color_index = 0;
	switch(set_unit)
	{
	case SPEC_dBm:{str_unit_dBm_Menu.background_color_index = 4;break;}
	case SPEC_dBuV:{str_unit_dBuV_Menu.background_color_index = 4;break;}
	case SPEC_dBuA:{str_unit_dBuA_Menu.background_color_index = 4;break;}
	case SPEC_VOLT:{str_unit_volt_Menu.background_color_index = 4;break;}
	case SPEC_WATT:{str_unit_watt_Menu.background_color_index = 4;break;}
	case SPEC_dBuV_m:{str_unit_dBuV_m_Menu.background_color_index = 4;break;}
	case SPEC_dBW_mm:{str_unit_dBW_mm_Menu.background_color_index = 4;break;}
	}
}
static void spec_unit_dBm_enterInit(void)
{
	amp_unit_switch_func(SPEC_dBm);
	spec_uint_dBm_butColor(SPEC_dBm);
}
static int spec_unit_dBm_enter(void *parameter)
{
	spec_unit_dBm_enterInit();
	debug("unit_dBm down\n");
	return 0;
}
static void spec_unit_dBm_menuInit(void)
{
	str_unit_dBm_Menu.func = spec_unit_dBm_enter;
	str_unit_dBm_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_unit_dBm_Menu.pi8_text = cp_dBm[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_unit_dBm_init(void)
{
	spec_unit_dBm_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_unit_dBm_getModeMenu(void)
{
	return &str_unit_dBm_Menu;
}
static void spec_unit_dBm_strInit(void)
{
	strfunc_spec_unit_dBm.init = spec_unit_dBm_init;
	strfunc_spec_unit_dBm.getModeMenu = spec_unit_dBm_getModeMenu;
}
//----unit_dBm softkey:the end of
//----unit_dBuV softkey:init and func
static void spec_unit_dBuV_enterInit(void)
{
	amp_unit_switch_func(SPEC_dBuV);
	str_unit_dBm_Menu.background_color_index = 0;
	str_unit_dBuV_Menu.background_color_index = 4;
	str_unit_dBuA_Menu.background_color_index = 0;
	str_unit_volt_Menu.background_color_index = 0;
	str_unit_watt_Menu.background_color_index = 0;
	str_unit_dBuV_m_Menu.background_color_index = 0;
	str_unit_dBW_mm_Menu.background_color_index = 0;
}
static int spec_unit_dBuV_enter(void *parameter)
{
	spec_unit_dBuV_enterInit();
	debug("unit_dBuV down\n");
	return 0;
}
static void spec_unit_dBuV_menuInit(void)
{
	str_unit_dBuV_Menu.func = spec_unit_dBuV_enter;
	str_unit_dBuV_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_unit_dBuV_Menu.pi8_text = cp_dBuV[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_unit_dBuV_init(void)
{
	spec_unit_dBuV_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_unit_dBuV_getModeMenu(void)
{
	return &str_unit_dBuV_Menu;
}
static void spec_unit_dBuV_strInit(void)
{
	strfunc_spec_unit_dBuV.init = spec_unit_dBuV_init;
	strfunc_spec_unit_dBuV.getModeMenu = spec_unit_dBuV_getModeMenu;
}
//----unit_dBuV softkey:the end of
//----unit_dBuA softkey:init and func
static void spec_unit_dBuA_enterInit(void)
{
	amp_unit_switch_func(SPEC_dBuA);
	str_unit_dBm_Menu.background_color_index = 0;
	str_unit_dBuV_Menu.background_color_index = 0;
	str_unit_dBuA_Menu.background_color_index = 4;
	str_unit_volt_Menu.background_color_index = 0;
	str_unit_watt_Menu.background_color_index = 0;
	str_unit_dBuV_m_Menu.background_color_index = 0;
	str_unit_dBW_mm_Menu.background_color_index = 0;
}
static int spec_unit_dBuA_enter(void *parameter)
{
	spec_unit_dBuA_enterInit();
	debug("unit_dBuA down\n");
	return 0;
}
static void spec_unit_dBuA_menuInit(void)
{
	str_unit_dBuA_Menu.func = spec_unit_dBuA_enter;
	str_unit_dBuA_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_unit_dBuA_Menu.pi8_text = cp_dBuA[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_unit_dBuA_init(void)
{
	spec_unit_dBuA_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_unit_dBuA_getModeMenu(void)
{
	return &str_unit_dBuA_Menu;
}
static void spec_unit_dBuA_strInit(void)
{
	strfunc_spec_unit_dBuA.init = spec_unit_dBuA_init;
	strfunc_spec_unit_dBuA.getModeMenu = spec_unit_dBuA_getModeMenu;
}
//----unit_dBuA softkey:the end of
//----unit_volt softkey:init and func
static void spec_unit_volt_enterInit(void)
{
	amp_unit_switch_func(SPEC_VOLT);
	str_unit_dBm_Menu.background_color_index = 0;
	str_unit_dBuV_Menu.background_color_index = 0;
	str_unit_dBuA_Menu.background_color_index = 0;
	str_unit_volt_Menu.background_color_index = 4;
	str_unit_watt_Menu.background_color_index = 0;
	str_unit_dBuV_m_Menu.background_color_index = 0;
	str_unit_dBW_mm_Menu.background_color_index = 0;
}
static int spec_unit_volt_enter(void *parameter)
{
	spec_unit_volt_enterInit();
	debug("unit_volt down\n");
	return 0;
}
static void spec_unit_volt_menuInit(void)
{
	str_unit_volt_Menu.func = spec_unit_volt_enter;
	str_unit_volt_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_unit_volt_Menu.pi8_text = cp_volt[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_unit_volt_init(void)
{
	spec_unit_volt_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_unit_volt_getModeMenu(void)
{
	return &str_unit_volt_Menu;
}
static void spec_unit_volt_strInit(void)
{
	strfunc_spec_unit_volt.init = spec_unit_volt_init;
	strfunc_spec_unit_volt.getModeMenu = spec_unit_volt_getModeMenu;
}
//----unit_volt softkey:the end of
//----unit_watt softkey:init and func
static void spec_unit_watt_enterInit(void)
{
	amp_unit_switch_func(SPEC_WATT);
	str_unit_dBm_Menu.background_color_index = 0;
	str_unit_dBuV_Menu.background_color_index = 0;
	str_unit_dBuA_Menu.background_color_index = 0;
	str_unit_volt_Menu.background_color_index = 0;
	str_unit_watt_Menu.background_color_index = 4;
	str_unit_dBuV_m_Menu.background_color_index = 0;
	str_unit_dBW_mm_Menu.background_color_index = 0;
}
static int spec_unit_watt_enter(void *parameter)
{
	spec_unit_watt_enterInit();
	debug("unit_watt down\n");
	return 0;
}
static void spec_unit_watt_menuInit(void)
{
	str_unit_watt_Menu.func = spec_unit_watt_enter;
	str_unit_watt_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_unit_watt_Menu.pi8_text = cp_watt[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_unit_watt_init(void)
{
	spec_unit_watt_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_unit_watt_getModeMenu(void)
{
	return &str_unit_watt_Menu;
}
static void spec_unit_watt_strInit(void)
{
	strfunc_spec_unit_watt.init = spec_unit_watt_init;
	strfunc_spec_unit_watt.getModeMenu = spec_unit_watt_getModeMenu;
}
//----unit_watt softkey:the end of
//----unit_dBuV_m softkey:init and func
static void spec_unit_dBuV_m_enterInit(void)
{
	amp_unit_switch_func(SPEC_dBuV_m);
	str_unit_dBm_Menu.background_color_index = 0;
	str_unit_dBuV_Menu.background_color_index = 0;
	str_unit_dBuA_Menu.background_color_index = 0;
	str_unit_volt_Menu.background_color_index = 0;
	str_unit_watt_Menu.background_color_index = 0;
	str_unit_dBuV_m_Menu.background_color_index = 4;
	str_unit_dBW_mm_Menu.background_color_index = 0;
}
static int spec_unit_dBuV_m_enter(void *parameter)
{
	spec_unit_dBuV_m_enterInit();
	debug("unit_dBuV_m down\n");
	return 0;
}
static void spec_unit_dBuV_m_menuInit(void)
{
	str_unit_dBuV_m_Menu.func = spec_unit_dBuV_m_enter;
	str_unit_dBuV_m_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_unit_dBuV_m_Menu.pi8_text = cp_dBuV_m[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_unit_dBuV_m_init(void)
{
	spec_unit_dBuV_m_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_unit_dBuV_m_getModeMenu(void)
{
	return &str_unit_dBuV_m_Menu;
}
static void spec_unit_dBuV_m_strInit(void)
{
	strfunc_spec_unit_dBuV_m.init = spec_unit_dBuV_m_init;
	strfunc_spec_unit_dBuV_m.getModeMenu = spec_unit_dBuV_m_getModeMenu;
}
//----unit_dBuV_m softkey:the end of
//----unit_dBW_m softkey:init and func
static void spec_unit_dBW_mm_enterInit(void)
{
	amp_unit_switch_func(SPEC_dBW_mm);
	str_unit_dBm_Menu.background_color_index = 0;
	str_unit_dBuV_Menu.background_color_index = 0;
	str_unit_dBuA_Menu.background_color_index = 0;
	str_unit_volt_Menu.background_color_index = 0;
	str_unit_watt_Menu.background_color_index = 0;
	str_unit_dBuV_m_Menu.background_color_index = 0;
	str_unit_dBW_mm_Menu.background_color_index = 4;
}
static int spec_unit_dBW_mm_enter(void *parameter)
{
	spec_unit_dBW_mm_enterInit();
	debug("unit_dBW_mm down\n");
	return 0;
}
static void spec_unit_dBW_mm_menuInit(void)
{
	str_unit_dBW_mm_Menu.func = spec_unit_dBW_mm_enter;
	str_unit_dBW_mm_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_unit_dBW_mm_Menu.pi8_text = cp_dBW_mm[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_unit_dBW_mm_init(void)
{
	spec_unit_dBW_mm_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_unit_dBW_mm_getModeMenu(void)
{
	return &str_unit_dBW_mm_Menu;
}
static void spec_unit_dBW_mm_strInit(void)
{
	strfunc_spec_unit_dBW_mm.init = spec_unit_dBW_mm_init;
	strfunc_spec_unit_dBW_mm.getModeMenu = spec_unit_dBW_mm_getModeMenu;
}
//----unit_dBW_mm softkey:the end of
//----unit_more softkey:init and func
static void spec_unit_more_enterInit(void)
{
	unit_more_menuBarUIInit();
	unit_more_menuBar_listInit();
}
static int spec_unit_more_enter(void *parameter)
{
	spec_unit_more_enterInit();
	debug("unit_more down\n");
	return 0;
}
static void spec_unit_more_menuInit(void)
{
	str_unit_more_Menu.func = spec_unit_more_enter;
	str_unit_more_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_unit_more_Menu.pi8_text = cp_more[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_unit_more_init(void)
{
	spec_unit_more_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_unit_more_getModeMenu(void)
{
	return &str_unit_more_Menu;
}
static void spec_unit_more_strInit(void)
{
	strfunc_spec_unit_more.init = spec_unit_more_init;
	strfunc_spec_unit_more.getModeMenu = spec_unit_more_getModeMenu;
}
//----unit_more softkey:the end of
//----unit_back softkey:init and func
static void spec_unit_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_spec_menu_Advanced_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_unit_back_enter(void *parameter)
{
	spec_unit_back_enterInit();
	debug("unit_back down\n");
	return 0;
}
static void spec_unit_back_menuInit(void)
{
	str_unit_back_Menu.func = spec_unit_back_enter;
	str_unit_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_unit_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_unit_back_init(void)
{
	spec_unit_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_unit_back_getModeMenu(void)
{
	return &str_unit_back_Menu;
}
static void spec_unit_back_strInit(void)
{
	strfunc_spec_unit_back.init = spec_unit_back_init;
	strfunc_spec_unit_back.getModeMenu = spec_unit_back_getModeMenu;
}
//----unit_back softkey:the end of
//----unit_more_back softkey:init and func
static void spec_unit_more_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_unit_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_unit_more_back_enter(void *parameter)
{
	spec_unit_more_back_enterInit();
	debug("unit_more_back down\n");
	return 0;
}
static void spec_unit_more_back_menuInit(void)
{
	str_unit_more_back_Menu.func = spec_unit_more_back_enter;
	str_unit_more_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_unit_more_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_unit_more_back_init(void)
{
	spec_unit_more_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_unit_more_back_getModeMenu(void)
{
	return &str_unit_more_back_Menu;
}
static void spec_unit_more_back_strInit(void)
{
	strfunc_spec_unit_more_back.init = spec_unit_more_back_init;
	strfunc_spec_unit_more_back.getModeMenu = spec_unit_more_back_getModeMenu;
}
//----unit_more_back softkey:the end of

//----detect_apeak softkey:init and func
void spec_detect_method_menu_background_update(SPEC_DETECT cur)
{
	str_detect_apeak_Menu.background_color_index = 0;
	str_detect_peak_Menu.background_color_index = 0;
	str_detect_npeak_Menu.background_color_index = 0;
	str_detect_average_Menu.background_color_index = 0;
	str_detect_rms_Menu.background_color_index = 0;
	switch(cur)
	{
		case SPEC_APEAK:	str_detect_apeak_Menu.background_color_index = 4;	break;
		case SPEC_PEAK:	str_detect_peak_Menu.background_color_index = 4;		break;
		case SPEC_NPEAK:	str_detect_npeak_Menu.background_color_index = 4;	break;
		case SPEC_AVERAGE:	str_detect_average_Menu.background_color_index = 4;	break;
		case SPEC_RMS:	str_detect_rms_Menu.background_color_index = 4;		break;
		default:break;
	}
}

static void spec_detect_apeak_enterInit(void)
{
	detect_method_func(SPEC_APEAK);
	spec_detect_method_menu_background_update(spec_detect);

}
static int spec_detect_apeak_enter(void *parameter)
{
	spec_detect_apeak_enterInit();
	debug("auto peak down\n");
	return 0;
}
static void spec_detect_apeak_menuInit(void)
{
	str_detect_apeak_Menu.func = spec_detect_apeak_enter;
	str_detect_apeak_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_detect_apeak_Menu.pi8_text = cp_apeak[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_detect_apeak_init(void)
{
	spec_detect_apeak_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_detect_apeak_getModeMenu(void)
{
	return &str_detect_apeak_Menu;
}
static void spec_detect_apeak_strInit(void)
{
	strfunc_spec_detect_apeak.init = spec_detect_apeak_init;
	strfunc_spec_detect_apeak.getModeMenu = spec_detect_apeak_getModeMenu;
}
//----detect_apeak softkey:the end of
//----detect_peak softkey:init and func
static void spec_detect_peak_enterInit(void)
{
	detect_method_func(SPEC_PEAK);
	str_detect_apeak_Menu.background_color_index = 0;
	str_detect_peak_Menu.background_color_index = 4;
	str_detect_npeak_Menu.background_color_index = 0;
	str_detect_average_Menu.background_color_index = 0;
	str_detect_rms_Menu.background_color_index = 0;
	str_detect_sample_Menu.background_color_index = 0;
}
static int spec_detect_peak_enter(void *parameter)
{
	spec_detect_peak_enterInit();
	debug("peak down\n");
	return 0;
}
static void spec_detect_peak_menuInit(void)
{
	str_detect_peak_Menu.func = spec_detect_peak_enter;
	str_detect_peak_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_detect_peak_Menu.pi8_text = cp_peak[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_detect_peak_init(void)
{
	spec_detect_peak_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_detect_peak_getModeMenu(void)
{
	return &str_detect_peak_Menu;
}
static void spec_detect_peak_strInit(void)
{
	strfunc_spec_detect_peak.init = spec_detect_peak_init;
	strfunc_spec_detect_peak.getModeMenu = spec_detect_peak_getModeMenu;
}
//----detect_peak softkey:the end of
//----detect_npeak softkey:init and func
static void spec_detect_npeak_enterInit(void)
{
	detect_method_func(SPEC_NPEAK);
	str_detect_apeak_Menu.background_color_index = 0;
	str_detect_peak_Menu.background_color_index = 0;
	str_detect_npeak_Menu.background_color_index = 4;
	str_detect_average_Menu.background_color_index = 0;
	str_detect_rms_Menu.background_color_index = 0;
	str_detect_sample_Menu.background_color_index = 0;
}
static int spec_detect_npeak_enter(void *parameter)
{
	spec_detect_npeak_enterInit();
	debug("negetive peak down\n");
	return 0;
}
static void spec_detect_npeak_menuInit(void)
{
	str_detect_npeak_Menu.func = spec_detect_npeak_enter;
	str_detect_npeak_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_detect_npeak_Menu.pi8_text = cp_npeak[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_detect_npeak_init(void)
{
	spec_detect_npeak_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_detect_npeak_getModeMenu(void)
{
	return &str_detect_npeak_Menu;
}
static void spec_detect_npeak_strInit(void)
{
	strfunc_spec_detect_npeak.init = spec_detect_npeak_init;
	strfunc_spec_detect_npeak.getModeMenu = spec_detect_npeak_getModeMenu;
}
//----detect_npeak softkey:the end of
//----detect_average softkey:init and func
static void spec_detect_average_enterInit(void)
{
	detect_method_func(SPEC_AVERAGE);
	str_detect_apeak_Menu.background_color_index = 0;
	str_detect_peak_Menu.background_color_index = 0;
	str_detect_npeak_Menu.background_color_index = 0;
	str_detect_average_Menu.background_color_index = 4;
	str_detect_rms_Menu.background_color_index = 0;
	str_detect_sample_Menu.background_color_index = 0;
}
static int spec_detect_average_enter(void *parameter)
{
	spec_detect_average_enterInit();
	debug("average down\n");
	return 0;
}
static void spec_detect_average_menuInit(void)
{
	str_detect_average_Menu.func = spec_detect_average_enter;
	str_detect_average_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_detect_average_Menu.pi8_text = cp_average[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_detect_average_init(void)
{
	spec_detect_average_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_detect_average_getModeMenu(void)
{
	return &str_detect_average_Menu;
}
static void spec_detect_average_strInit(void)
{
	strfunc_spec_detect_average.init = spec_detect_average_init;
	strfunc_spec_detect_average.getModeMenu = spec_detect_average_getModeMenu;
}
//----detect_average softkey:the end of
//----detect_rms softkey:init and func
static void spec_detect_rms_enterInit(void)
{
	detect_method_func(SPEC_RMS);
	str_detect_apeak_Menu.background_color_index = 0;
	str_detect_peak_Menu.background_color_index = 0;
	str_detect_npeak_Menu.background_color_index = 0;
	str_detect_average_Menu.background_color_index = 0;
	str_detect_rms_Menu.background_color_index = 4;
	str_detect_sample_Menu.background_color_index = 0;
}
static int spec_detect_rms_enter(void *parameter)
{
	spec_detect_rms_enterInit();
	debug("rms down\n");
	return 0;
}
static void spec_detect_rms_menuInit(void)
{
	str_detect_rms_Menu.func = spec_detect_rms_enter;
	str_detect_rms_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_detect_rms_Menu.pi8_text = cp_rms[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_detect_rms_init(void)
{
	spec_detect_rms_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_detect_rms_getModeMenu(void)
{
	return &str_detect_rms_Menu;
}
static void spec_detect_rms_strInit(void)
{
	strfunc_spec_detect_rms.init = spec_detect_rms_init;
	strfunc_spec_detect_rms.getModeMenu = spec_detect_rms_getModeMenu;
}
//----detect_rms softkey:the end of
//----detect_sample softkey:init and func
static void spec_detect_sample_enterInit(void)
{
	detect_method_func(SPEC_SAMPLE);
	str_detect_apeak_Menu.background_color_index = 0;
	str_detect_peak_Menu.background_color_index = 0;
	str_detect_npeak_Menu.background_color_index = 0;
	str_detect_average_Menu.background_color_index = 0;
	str_detect_rms_Menu.background_color_index = 0;
	str_detect_sample_Menu.background_color_index = 4;
}
static int spec_detect_sample_enter(void *parameter)
{
	spec_detect_sample_enterInit();
	debug("sample down\n");
	return 0;
}
static void spec_detect_sample_menuInit(void)
{
	str_detect_sample_Menu.func = spec_detect_sample_enter;
	str_detect_sample_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_detect_sample_Menu.pi8_text = cp_sample[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_detect_sample_init(void)
{
	spec_detect_sample_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_detect_sample_getModeMenu(void)
{
	return &str_detect_sample_Menu;
}
static void spec_detect_sample_strInit(void)
{
	strfunc_spec_detect_sample.init = spec_detect_sample_init;
	strfunc_spec_detect_sample.getModeMenu = spec_detect_sample_getModeMenu;
}
//----detect_sample softkey:the end of
//----detect_more softkey:init and func
static void spec_detect_more_enterInit(void)
{
	detect_more_menuBarUIInit();
	detect_more_menuBar_listInit();
}
static int spec_detect_more_enter(void *parameter)
{
	spec_detect_more_enterInit();
	debug("more down\n");
	return 0;
}
static void spec_detect_more_menuInit(void)
{
	str_detect_more_Menu.func = spec_detect_more_enter;
	str_detect_more_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_detect_more_Menu.pi8_text = cp_more[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_detect_more_init(void)
{
	spec_detect_more_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_detect_more_getModeMenu(void)
{
	return &str_detect_more_Menu;
}
static void spec_detect_more_strInit(void)
{
	strfunc_spec_detect_more.init = spec_detect_more_init;
	strfunc_spec_detect_more.getModeMenu = spec_detect_more_getModeMenu;
}
//----detect_more softkey:the end of
//----detect_back softkey:init and func
static void spec_detect_back_enterInit(void)
{
	centerspan_setting_fault_handler();
//	strfunc_menuBar.changeHead(str_spec_menu_Advanced_menuBar.pstr_menuHead->next, MENU_LEV2);
	strfunc_menuBar.changeHead(str_amp_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_detect_back_enter(void *parameter)
{
	spec_detect_back_enterInit();
	debug("back down\n");
	return 0;
}
static void spec_detect_back_menuInit(void)
{
	str_detect_back_Menu.func = spec_detect_back_enter;
	str_detect_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_detect_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_detect_back_init(void)
{
	spec_detect_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_detect_back_getModeMenu(void)
{
	return &str_detect_back_Menu;
}
static void spec_detect_back_strInit(void)
{
	strfunc_spec_detect_back.init = spec_detect_back_init;
	strfunc_spec_detect_back.getModeMenu = spec_detect_back_getModeMenu;
}
//----detect_back softkey:the end of
//----detect_more_back softkey:init and func
static void spec_detect_more_back_enterInit(void)
{
	strfunc_menuBar.changeHead(str_detect_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_detect_more_back_enter(void *parameter)
{
	spec_detect_more_back_enterInit();
	debug("moreback down\n");
	return 0;
}
static void spec_detect_more_back_menuInit(void)
{
	str_detect_more_back_Menu.func = spec_detect_more_back_enter;
	str_detect_more_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_detect_more_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_detect_more_back_init(void)
{
	spec_detect_more_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_detect_more_back_getModeMenu(void)
{
	return &str_detect_more_back_Menu;
}
static void spec_detect_more_back_strInit(void)
{
	strfunc_spec_detect_more_back.init = spec_detect_more_back_init;
	strfunc_spec_detect_more_back.getModeMenu = spec_detect_more_back_getModeMenu;
}
//----detect_more_back softkey:the end of
//****trigger's submenu*************
//----trig_video softkey:init and func
void spec_trig_video_edit_enterInit(void)
{
	if(spec_unit == SPEC_VOLT)
	{
		reflev_menuBarUIInit_volt();
		reflev_menuBar_listInit_volt();
	}
	else if(spec_unit == SPEC_WATT)
	{
		reflev_menuBarUIInit_watt();
		reflev_menuBar_listInit_watt();
	}
	else
	{
		trig_video_menuBarUIInit();
		trig_video_menuBar_listInit();
	}
}
void spec_trig_video_enterInit(void)
{
	spec_trig_video_func();
	str_trig_video_Menu.background_color_index = 4;
	str_trig_ifpower_Menu.background_color_index = 0;
	str_trig_freerun_Menu.background_color_index = 0;
}
static int spec_trig_video_enter(void *parameter)
{
	spec_trig_video_enterInit();
	debug("trig video down\n");
	return 0;
}
static void spec_trig_video_menuInit(void)
{
	str_trig_video_Menu.func = spec_trig_video_enter;
	str_trig_video_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_trig_video_Menu.pi8_text = cp_video[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_trig_video_init(void)
{
	spec_trig_video_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_trig_video_getModeMenu(void)
{
	return &str_trig_video_Menu;
}
static void spec_trig_video_strInit(void)
{
	strfunc_spec_trig_video.init = spec_trig_video_init;
	strfunc_spec_trig_video.getModeMenu = spec_trig_video_getModeMenu;
}
//----trig_video softkey:the end of
//----trig_power softkey:init and func
void spec_trig_ifpower_enterInit(void)
{
	if(b_spec_zero_span_enable != true)
	{
		statueBar_spec_warn_Set_real(&spec_warn_prompt, spec_cp_valid_in_zerospan[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return;
	}
	spec_trig_ifpower_func();
	str_trig_video_Menu.background_color_index = 0;
	str_trig_ifpower_Menu.background_color_index = 4;
	str_trig_freerun_Menu.background_color_index = 0;
}
static int spec_trig_ifpower_enter(void *parameter)
{
	spec_trig_ifpower_enterInit();
	debug("trig ifpower down\n");
	return 0;
}
static void spec_trig_ifpower_menuInit(void)
{
	str_trig_ifpower_Menu.func = spec_trig_ifpower_enter;
	str_trig_ifpower_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_trig_ifpower_Menu.pi8_text = cp_ifpower[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_trig_ifpower_init(void)
{
	spec_trig_ifpower_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_trig_ifpower_getModeMenu(void)
{
	return &str_trig_ifpower_Menu;
}
static void spec_trig_ifpower_strInit(void)
{
	strfunc_spec_trig_ifpower.init = spec_trig_ifpower_init;
	strfunc_spec_trig_ifpower.getModeMenu = spec_trig_ifpower_getModeMenu;
}
//----trig_ifpower softkey:the end of
//----trig_off softkey:init and func
static void spec_trig_freerun_enterInit(void)
{
	str_trig_video_Menu.background_color_index = 0;
	str_trig_ifpower_Menu.background_color_index = 0;
	str_trig_freerun_Menu.background_color_index = 4;
	spec_trig_freerun_func();
}
static int spec_trig_freerun_enter(void *parameter)
{
	spec_trig_freerun_enterInit();
	debug("trig freerun down\n");
	return 0;
}
static void spec_trig_freerun_menuInit(void)
{
	str_trig_freerun_Menu.func = spec_trig_freerun_enter;
	str_trig_freerun_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_trig_freerun_Menu.pi8_text = cp_freerun[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_trig_freerun_init(void)
{
	spec_trig_freerun_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_trig_freerun_getModeMenu(void)
{
	return &str_trig_freerun_Menu;
}
static void spec_trig_freerun_strInit(void)
{
	strfunc_spec_trig_freerun.init = spec_trig_freerun_init;
	strfunc_spec_trig_freerun.getModeMenu = spec_trig_freerun_getModeMenu;
}
//----trig_freerun softkey:the end of
//----trig_back softkey:init and func
static void spec_trig_back_enterInit(void)
{
	if(spec_edit_flag == 21)
	{
		centerspan_setting_fault_handler();
//		strfunc_menuBar.changeHead(str_bw_sweep_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		centerspan_setting_fault_handler();
		strfunc_menuBar.changeHead(str_bw_sweep_menuBar.pstr_menuHead->next, MENU_LEV2);
	}

}
static int spec_trig_back_enter(void *parameter)
{
	spec_trig_back_enterInit();
	debug("trig back down\n");
	return 0;
}
static void spec_trig_back_menuInit(void)
{
	str_trig_back_Menu.func = spec_trig_back_enter;
	str_trig_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_trig_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_trig_back_init(void)
{
	spec_trig_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_trig_back_getModeMenu(void)
{
	return &str_trig_back_Menu;
}
static void spec_trig_back_strInit(void)
{
	strfunc_spec_trig_back.init = spec_trig_back_init;
	strfunc_spec_trig_back.getModeMenu = spec_trig_back_getModeMenu;
}
//----trig_back softkey:the end of

//****meas's submenu*************
//----field strength softkey:init and func
void spec_field_enterInit(void)
{
	field_menuBarUIInit();
	field_menuBar_listInit();
}
static int spec_field_enter(void *parameter)
{
	spec_field_enterInit();
	debug("field down\n");
	return 0;
}
static void spec_field_menuInit(void)
{
	str_field_Menu.func = spec_field_enter;
	str_field_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_field_Menu.pi8_text = cp_field[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_field_init(void)
{
	spec_field_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_field_getModeMenu(void)
{
	return &str_field_Menu;
}
static void spec_field_strInit(void)
{
	strfunc_spec_field.init = spec_field_init;
	strfunc_spec_field.getModeMenu = spec_field_getModeMenu;
}
//----field strength softkey:the end of
//****field's submenu*************
//----field1 softkey:init and func
static void spec_field_field1_enterInit(void)
{
	field_func(0,&str_field_field1_Menu);
}
static int spec_field_field1_enter(void *parameter)
{
	spec_field_field1_enterInit();
	debug("field1 down\n");
	return 0;
}
static void spec_field_field1_menuInit(void)
{
	str_field_field1_Menu.func = spec_field_field1_enter;
	str_field_field1_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_field_field1_Menu.pi8_text = cp_field1[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_field_field1_init(void)
{
	spec_field_field1_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_field_field1_getModeMenu(void)
{
	return &str_field_field1_Menu;
}
static void spec_field_field1_strInit(void)
{
	strfunc_spec_field_field1.init = spec_field_field1_init;
	strfunc_spec_field_field1.getModeMenu = spec_field_field1_getModeMenu;
}
//----field1 softkey:the end of
//----field2 softkey:init and func
static void spec_field_field2_enterInit(void)
{
	field_func(1,&str_field_field2_Menu);
}
static int spec_field_field2_enter(void *parameter)
{
	spec_field_field2_enterInit();
	debug("field2 down\n");
	return 0;
}
static void spec_field_field2_menuInit(void)
{
	str_field_field2_Menu.func = spec_field_field2_enter;
	str_field_field2_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_field_field2_Menu.pi8_text = cp_field2[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_field_field2_init(void)
{
	spec_field_field2_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_field_field2_getModeMenu(void)
{
	return &str_field_field2_Menu;
}
static void spec_field_field2_strInit(void)
{
	strfunc_spec_field_field2.init = spec_field_field2_init;
	strfunc_spec_field_field2.getModeMenu = spec_field_field2_getModeMenu;
}
//----field2 softkey:the end of
//----field more softkey:init and func
static void spec_field_more_enterInit(void)
{
	field_more_menuBarUIInit();
	field_more_menuBar_listInit();
}
static int spec_field_more_enter(void *parameter)
{
	spec_field_more_enterInit();
	debug("field more down\n");
	return 0;
}
static void spec_field_more_menuInit(void)
{
	str_field_more_Menu.func = spec_field_more_enter;
	str_field_more_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_field_more_Menu.pi8_text = cp_more[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_field_more_init(void)
{
	spec_field_more_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_field_more_getModeMenu(void)
{
	return &str_field_more_Menu;
}
static void spec_field_more_strInit(void)
{
	strfunc_spec_field_more.init = spec_field_more_init;
	strfunc_spec_field_more.getModeMenu = spec_field_more_getModeMenu;
}
//----field more softkey:the end of
//----gant softkey:init and func
void spec_gant_edit_enterInit(void)
{
	gant_menuBarUIInit();
	gant_menuBar_listInit();
}
static void spec_field_gant_enterInit(void)
{
	field_Gant_custom_func();
}
static int spec_field_gant_enter(void *parameter)
{	
	spec_field_gant_enterInit();
	debug("gant down\n");
	return 0;
}
static void spec_field_gant_menuInit(void)
{	
	str_field_gant_Menu.func = spec_field_gant_enter;
	str_field_gant_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_field_gant_Menu.pi8_text = cp_gant[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_field_gant_init(void)
{
	spec_field_gant_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_field_gant_getModeMenu(void)
{
	return &str_field_gant_Menu;
}
static void spec_field_gant_strInit(void)
{
	strfunc_spec_field_gant.init = spec_field_gant_init;
	strfunc_spec_field_gant.getModeMenu = spec_field_gant_getModeMenu;
}
//----gant softkey:the end of
//----field back softkey:init and func
static void spec_field_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	strfunc_menuBar.changeHead(str_meas_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_field_back_enter(void *parameter)
{
	spec_field_back_enterInit();
	debug("back down\n");
	return 0;
}
static void spec_field_back_menuInit(void)
{
	str_field_back_Menu.func = spec_field_back_enter;
	str_field_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_field_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_field_back_init(void)
{
	spec_field_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_field_back_getModeMenu(void)
{
	return &str_field_back_Menu;
}
static void spec_field_back_strInit(void)
{
	strfunc_spec_field_back.init = spec_field_back_init;
	strfunc_spec_field_back.getModeMenu = spec_field_back_getModeMenu;
}
//----field back softkey:the end of
//----field3 softkey:init and func
static void spec_field_field3_enterInit(void)
{
	field_func(2,&str_field_field3_Menu);
}
static int spec_field_field3_enter(void *parameter)
{
	spec_field_field3_enterInit();
	debug("field3 down\n");
	return 0;
}
static void spec_field_field3_menuInit(void)
{
	str_field_field3_Menu.func = spec_field_field3_enter;
	str_field_field3_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_field_field3_Menu.pi8_text = cp_field3[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_field_field3_init(void)
{
	spec_field_field3_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_field_field3_getModeMenu(void)
{
	return &str_field_field3_Menu;
}
static void spec_field_field3_strInit(void)
{
	strfunc_spec_field_field3.init = spec_field_field3_init;
	strfunc_spec_field_field3.getModeMenu = spec_field_field3_getModeMenu;
}
//----field3 softkey:the end of
//----field4 softkey:init and func
static void spec_field_field4_enterInit(void)
{
	field_func(3,&str_field_field4_Menu);
}
static int spec_field_field4_enter(void *parameter)
{
	spec_field_field4_enterInit();
	debug("field4 down\n");
	return 0;
}
static void spec_field_field4_menuInit(void)
{
	str_field_field4_Menu.func = spec_field_field4_enter;
	str_field_field4_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_field_field4_Menu.pi8_text = cp_field4[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_field_field4_init(void)
{
	spec_field_field4_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_field_field4_getModeMenu(void)
{
	return &str_field_field4_Menu;
}
static void spec_field_field4_strInit(void)
{
	strfunc_spec_field_field4.init = spec_field_field4_init;
	strfunc_spec_field_field4.getModeMenu = spec_field_field4_getModeMenu;
}
//----field4 softkey:the end of
//----field alloff softkey:init and func
static void spec_field_alloff_enterInit(void)
{
	spec_field_alloff();
	str_field_field1_Menu.background_color_index = 0;
	str_field_field2_Menu.background_color_index = 0;
	str_field_field3_Menu.background_color_index = 0;
	str_field_field4_Menu.background_color_index = 0;
}
static int spec_field_alloff_enter(void *parameter)
{
	spec_field_alloff_enterInit();
	debug("alloff down\n");
	return 0;
}
static void spec_field_alloff_menuInit(void)
{
	str_field_alloff_Menu.func = spec_field_alloff_enter;
	str_field_alloff_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_field_alloff_Menu.pi8_text = cp_alloff[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_field_alloff_init(void)
{
	spec_field_alloff_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_field_alloff_getModeMenu(void)
{
	return &str_field_alloff_Menu;
}
static void spec_field_alloff_strInit(void)
{
	strfunc_spec_field_alloff.init = spec_field_alloff_init;
	strfunc_spec_field_alloff.getModeMenu = spec_field_alloff_getModeMenu;
}
//----field alloff softkey:the end of
//----field moreback softkey:init and func
static void spec_field_moreback_enterInit(void)
{
	centerspan_setting_fault_handler();
	strfunc_menuBar.changeHead(str_field_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_field_moreback_enter(void *parameter)
{
	spec_field_moreback_enterInit();
	debug("back down\n");
	return 0;
}
static void spec_field_moreback_menuInit(void)
{
	str_field_moreback_Menu.func = spec_field_moreback_enter;
	str_field_moreback_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_field_moreback_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_field_moreback_init(void)
{
	spec_field_moreback_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_field_moreback_getModeMenu(void)
{
	return &str_field_moreback_Menu;
}
static void spec_field_moreback_strInit(void)
{
	strfunc_spec_field_moreback.init = spec_field_moreback_init;
	strfunc_spec_field_moreback.getModeMenu = spec_field_moreback_getModeMenu;
}
//----field moreback softkey:the end of

//----peakrecord onoff softkey:init and func
static void spec_peakrecord_onoff_enterInit(void)
{
	peak_record_func();
	if(b_spec_peak_record_enable == true)
	{
		str_peakrecord_Menu.background_color_index = 4;
	}
	else
	{
		str_peakrecord_Menu.background_color_index = 0;
	}
}
static int spec_peakrecord_onoff_enter(void *parameter)
{
	spec_peakrecord_onoff_enterInit();
	debug("onoff down\n");
	return 0;
}
static void spec_peakrecord_onoff_menuInit(void)
{
	str_peakrecord_onoff_Menu.func = spec_peakrecord_onoff_enter;
	str_peakrecord_onoff_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_peakrecord_onoff_Menu.pi8_text = cp_onoff[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakrecord_onoff_init(void)
{
	spec_peakrecord_onoff_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_onoff_getModeMenu(void)
{
	return &str_peakrecord_onoff_Menu;
}
static void spec_peakrecord_onoff_strInit(void)
{
	strfunc_spec_peakrecord_onoff.init = spec_peakrecord_onoff_init;
	strfunc_spec_peakrecord_onoff.getModeMenu = spec_peakrecord_onoff_getModeMenu;
}
//----peakrecord onoff softkey:the end of
//----peakrecord hidden softkey:init and func
static void spec_peakrecord_hidden_enterInit(void)
{
	peak_record_hidden();
}
static int spec_peakrecord_hidden_enter(void *parameter)
{
	spec_peakrecord_hidden_enterInit();
	debug("hidden down\n");
	return 0;
}
static void spec_peakrecord_hidden_menuInit(void)
{
	str_peakrecord_hidden_Menu.func = spec_peakrecord_hidden_enter;
	str_peakrecord_hidden_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_peakrecord_hidden_Menu.pi8_text = cp_hidden[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakrecord_hidden_init(void)
{
	spec_peakrecord_hidden_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_hidden_getModeMenu(void)
{
	return &str_peakrecord_hidden_Menu;
}
static void spec_peakrecord_hidden_strInit(void)
{
	strfunc_spec_peakrecord_hidden.init = spec_peakrecord_hidden_init;
	strfunc_spec_peakrecord_hidden.getModeMenu = spec_peakrecord_hidden_getModeMenu;
}
//----peakrecord hidden softkey:the end of
//----peakrecord peakset softkey:init and func
static void spec_peakrecord_peakset_enterInit(void)
{
	peakset_menuBarUIInit();
	peakset_menuBar_listInit();
}
static int spec_peakrecord_peakset_enter(void *parameter)
{
	spec_peakrecord_peakset_enterInit();
	debug("peakset down\n");
	return 0;
}
static void spec_peakrecord_peakset_menuInit(void)
{
	str_peakrecord_peakset_Menu.func = spec_peakrecord_peakset_enter;
	str_peakrecord_peakset_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_peakrecord_peakset_Menu.pi8_text = cp_peakset[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakrecord_peakset_init(void)
{
	spec_peakrecord_peakset_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_peakset_getModeMenu(void)
{
	return &str_peakrecord_peakset_Menu;
}
static void spec_peakrecord_peakset_strInit(void)
{
	strfunc_spec_peakrecord_peakset.init = spec_peakrecord_peakset_init;
	strfunc_spec_peakrecord_peakset.getModeMenu = spec_peakrecord_peakset_getModeMenu;
}
//----peakrecord peakset softkey:the end of

//----peakrecord more softkey:init and func
static void spec_peakrecord_more_enterInit(void)
{
	peakrecord_more_menuBarUIInit();
	peakrecord_more_menuBar_listInit();
}
static int spec_peakrecord_more_enter(void *parameter)
{
	spec_peakrecord_more_enterInit();
	debug("more down\n");
	return 0;
}
static void spec_peakrecord_more_menuInit(void)
{
	str_peakrecord_more_Menu.func = spec_peakrecord_more_enter;
	str_peakrecord_more_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_peakrecord_more_Menu.pi8_text = cp_more[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakrecord_more_init(void)
{
	spec_peakrecord_more_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_more_getModeMenu(void)
{
	return &str_peakrecord_more_Menu;
}
static void spec_peakrecord_more_strInit(void)
{
	strfunc_spec_peakrecord_more.init = spec_peakrecord_more_init;
	strfunc_spec_peakrecord_more.getModeMenu = spec_peakrecord_more_getModeMenu;
}
//----peakrecord more softkey:the end of

//----peakrecord clearSure softkey:init and func
static void spec_peakrecord_clearSure_enterInit(void)
{
	peak_record_clear();
	peakrecord_menuBarUIInit();
	peakrecord_menuBar_listInit();
}
static int spec_peakrecord_clearSure_enter(void *parameter)
{
	spec_peakrecord_clearSure_enterInit();
	debug("clearSure down\n");
	return 0;
}
static void spec_peakrecord_clearSure_menuInit(void)
{
	str_peakrecord_clearSure_Menu.func = spec_peakrecord_clearSure_enter;
	str_peakrecord_clearSure_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_peakrecord_clearSure_Menu.pi8_text = cp_confirm[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakrecord_clearSure_init(void)
{
	spec_peakrecord_clearSure_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_clearSure_getModeMenu(void)
{
	return &str_peakrecord_clearSure_Menu;
}
static void spec_peakrecord_clearSure_strInit(void)
{
	strfunc_spec_peakrecord_clearSure.init = spec_peakrecord_clearSure_init;
	strfunc_spec_peakrecord_clearSure.getModeMenu = spec_peakrecord_clearSure_getModeMenu;
}
//----peakrecord clearSure softkey:the end of

//----peakrecord clearN2 softkey:init and func
static void spec_peakrecord_clearN2_enterInit(void)
{

}
static int spec_peakrecord_clearN2_enter(void *parameter)
{
	spec_peakrecord_clearN2_enterInit();
	debug("clearN2 down\n");
	return 0;
}
static void spec_peakrecord_clearN2_menuInit(void)
{
	str_peakrecord_clearN2_Menu.func = spec_peakrecord_clearN2_enter;
	str_peakrecord_clearN2_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_peakrecord_clearN2_Menu.pi8_text = cp_no2[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakrecord_clearN2_init(void)
{
	spec_peakrecord_clearN2_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_clearN2_getModeMenu(void)
{
	return &str_peakrecord_clearN2_Menu;
}
static void spec_peakrecord_clearN2_strInit(void)
{
	strfunc_spec_peakrecord_clearN2.init = spec_peakrecord_clearN2_init;
	strfunc_spec_peakrecord_clearN2.getModeMenu = spec_peakrecord_clearN2_getModeMenu;
}
//----peakrecord clearN2 softkey:the end of
//----peakrecord clearN3 softkey:init and func
static void spec_peakrecord_clearN3_enterInit(void)
{

}
static int spec_peakrecord_clearN3_enter(void *parameter)
{
	spec_peakrecord_clearN3_enterInit();
	debug("clearN3 down\n");
	return 0;
}
static void spec_peakrecord_clearN3_menuInit(void)
{
	str_peakrecord_clearN3_Menu.func = spec_peakrecord_clearN3_enter;
	str_peakrecord_clearN3_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_peakrecord_clearN3_Menu.pi8_text = cp_no3[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakrecord_clearN3_init(void)
{
	spec_peakrecord_clearN3_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_clearN3_getModeMenu(void)
{
	return &str_peakrecord_clearN3_Menu;
}
static void spec_peakrecord_clearN3_strInit(void)
{
	strfunc_spec_peakrecord_clearN3.init = spec_peakrecord_clearN3_init;
	strfunc_spec_peakrecord_clearN3.getModeMenu = spec_peakrecord_clearN3_getModeMenu;
}
//----peakrecord clearN3 softkey:the end of
//----peakrecord clearN4 softkey:init and func
static void spec_peakrecord_clearN4_enterInit(void)
{

}
static int spec_peakrecord_clearN4_enter(void *parameter)
{
	spec_peakrecord_clearN4_enterInit();
	debug("clearN4 down\n");
	return 0;
}
static void spec_peakrecord_clearN4_menuInit(void)
{
	str_peakrecord_clearN4_Menu.func = spec_peakrecord_clearN4_enter;
	str_peakrecord_clearN4_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_peakrecord_clearN4_Menu.pi8_text = cp_no4[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakrecord_clearN4_init(void)
{
	spec_peakrecord_clearN4_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_clearN4_getModeMenu(void)
{
	return &str_peakrecord_clearN4_Menu;
}
static void spec_peakrecord_clearN4_strInit(void)
{
	strfunc_spec_peakrecord_clearN4.init = spec_peakrecord_clearN4_init;
	strfunc_spec_peakrecord_clearN4.getModeMenu = spec_peakrecord_clearN4_getModeMenu;
}
//----peakrecord clearN4 softkey:the end of

//----peakrecord clearBack softkey:init and func
static void spec_peakrecord_clearBack_enterInit(void)
{
	peakrecord_menuBarUIInit();
	peakrecord_menuBar_listInit();
}
static int spec_peakrecord_clearBack_enter(void *parameter)
{
	spec_peakrecord_clearBack_enterInit();
	debug("clearBack down\n");
	return 0;
}
static void spec_peakrecord_clearBack_menuInit(void)
{
	str_peakrecord_clearBack_Menu.func = spec_peakrecord_clearBack_enter;
	str_peakrecord_clearBack_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_peakrecord_clearBack_Menu.pi8_text = cp_cancel[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakrecord_clearBack_init(void)
{
	spec_peakrecord_clearBack_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_clearBack_getModeMenu(void)
{
	return &str_peakrecord_clearBack_Menu;
}
static void spec_peakrecord_clearBack_strInit(void)
{
	strfunc_spec_peakrecord_clearBack.init = spec_peakrecord_clearBack_init;
	strfunc_spec_peakrecord_clearBack.getModeMenu = spec_peakrecord_clearBack_getModeMenu;
}
//----peakrecord clearBack softkey:the end of

//----peakrecord clear softkey:init and func
static void spec_peakrecord_clear_enterInit(void)
{
	peakrecord_clear_menuBarUIInit();
	peakrecord_clear_menuBar_listInit();
}
static int spec_peakrecord_clear_enter(void *parameter)
{
	spec_peakrecord_clear_enterInit();
	debug("clear down\n");
	return 0;
}
static void spec_peakrecord_clear_menuInit(void)
{
	str_peakrecord_clear_Menu.func = spec_peakrecord_clear_enter;
	str_peakrecord_clear_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_peakrecord_clear_Menu.pi8_text = cp_clearlist[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakrecord_clear_init(void)
{
	spec_peakrecord_clear_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_clear_getModeMenu(void)
{
	return &str_peakrecord_clear_Menu;
}
static void spec_peakrecord_clear_strInit(void)
{
	strfunc_spec_peakrecord_clear.init = spec_peakrecord_clear_init;
	strfunc_spec_peakrecord_clear.getModeMenu = spec_peakrecord_clear_getModeMenu;
}
//----peakrecord clear softkey:the end of



//----peakrecord toreceiver softkey:init and func
static void spec_peakrecord_toreceiver_enterInit(void)
{
	centerspan_setting_fault_handler();
	peak_toreceiver_func();
}
static int spec_peakrecord_toreceiver_enter(void *parameter)
{
	spec_peakrecord_toreceiver_enterInit();
	debug("toreceiver down\n");
	return 0;
}
static void spec_peakrecord_toreceiver_menuInit(void)
{
	str_peakrecord_toreceiver_Menu.func = spec_peakrecord_toreceiver_enter;
	str_peakrecord_toreceiver_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_peakrecord_toreceiver_Menu.pi8_text = cp_toreceiver[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakrecord_toreceiver_init(void)
{
	spec_peakrecord_toreceiver_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_toreceiver_getModeMenu(void)
{
	return &str_peakrecord_toreceiver_Menu;
}
static void spec_peakrecord_toreceiver_strInit(void)
{
	strfunc_spec_peakrecord_toreceiver.init = spec_peakrecord_toreceiver_init;
	strfunc_spec_peakrecord_toreceiver.getModeMenu = spec_peakrecord_toreceiver_getModeMenu;
}
//----peakrecord toreceiver softkey:the end of
//----peakrecord listsave softkey:init and func
static void spec_peakset_listsave_enterInit(void)
{
	centerspan_setting_fault_handler();
	spec_peak_listsave();
}
static int spec_peakset_listsave_enter(void *parameter)
{
	spec_peakset_listsave_enterInit();
	debug("listsave down\n");
	return 0;
}
static void spec_peakset_listsave_menuInit(void)
{
	str_peakrecord_listsave_Menu.func = spec_peakset_listsave_enter;
	str_peakrecord_listsave_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_peakrecord_listsave_Menu.pi8_text = cp_listsave[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakset_listsave_init(void)
{
	spec_peakset_listsave_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakset_listsave_getModeMenu(void)
{
	return &str_peakrecord_listsave_Menu;
}
static void spec_peakrecord_listsave_strInit(void)
{
	strfunc_spec_peakrecord_listsave.init = spec_peakset_listsave_init;
	strfunc_spec_peakrecord_listsave.getModeMenu = spec_peakset_listsave_getModeMenu;
}
//---- peakrecord listsave softkey:the end of
//----peakrecord listread softkey:init and func
static void spec_peakset_listread_enterInit(void)
{
	centerspan_setting_fault_handler();
	peak_readlist_func();
}
static int spec_peakset_listread_enter(void *parameter)
{
	spec_peakset_listread_enterInit();
	debug("listread down\n");
	return 0;
}
static void spec_peakset_listread_menuInit(void)
{
	str_peakrecord_listread_Menu.func = spec_peakset_listread_enter;
	str_peakrecord_listread_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_peakrecord_listread_Menu.pi8_text = cp_listread[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakset_listread_init(void)
{
	spec_peakset_listread_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakset_listread_getModeMenu(void)
{
	return &str_peakrecord_listread_Menu;
}
static void spec_peakrecord_listread_strInit(void)
{
	strfunc_spec_peakrecord_listread.init = spec_peakset_listread_init;
	strfunc_spec_peakrecord_listread.getModeMenu = spec_peakset_listread_getModeMenu;
}
//---- peakrecord listread softkey:the end of
//----peakrecord more back softkey:init and func
static void spec_peakrecord_more_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	strfunc_menuBar.changeHead(str_peakrecord_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peakrecord_more_back_enter(void *parameter)
{
	spec_peakrecord_more_back_enterInit();
	debug("peak more back down\n");
	return 0;
}
static void spec_peakrecord_more_back_menuInit(void)
{
	str_peakrecord_more_back_Menu.func = spec_peakrecord_more_back_enter;
	str_peakrecord_more_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_peakrecord_more_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakrecord_more_back_init(void)
{
	spec_peakrecord_more_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakrecord_more_back_getModeMenu(void)
{
	return &str_peakrecord_more_back_Menu;
}
static void spec_peakrecord_more_back_strInit(void)
{
	strfunc_spec_peakrecord_more_back.init = spec_peakrecord_more_back_init;
	strfunc_spec_peakrecord_more_back.getModeMenu = spec_peakrecord_more_back_getModeMenu;
}
//----peakrecord more back softkey:the end of
//----peakset freqgap softkey:init and func
static void spec_peakset_freqgap_enterInit(void)
{
//	spec_peak_freqgap_menu_enterInit();
	spec_peak_freqgap_func();
}
static int spec_peakset_freqgap_enter(void *parameter)
{
	spec_peakset_freqgap_enterInit();
	debug("freqgap down\n");
	return 0;
}
static void spec_peakset_freqgap_menuInit(void)
{
	str_peakset_freqgap_Menu.func = spec_peakset_freqgap_enter;
	str_peakset_freqgap_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_peakset_freqgap_Menu.pi8_text = cp_freqgap[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakset_freqgap_init(void)
{
	spec_peakset_freqgap_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakset_freqgap_getModeMenu(void)
{
	return &str_peakset_freqgap_Menu;
}
static void spec_peakset_freqgap_strInit(void)
{
	strfunc_spec_peakset_freqgap.init = spec_peakset_freqgap_init;
	strfunc_spec_peakset_freqgap.getModeMenu = spec_peakset_freqgap_getModeMenu;
}
//---- peakset freqgap softkey:the end of
//----peakset VppdB softkey:init and func
static void spec_peakset_VppdB_enterInit(void)
{
	peak_VppdB_menuBarUIInit();
	peak_VppdB_menuBar_listInit();
	centerspan_setting_fault_handler();
}
static int spec_peakset_VppdB_enter(void *parameter)
{
	spec_peakset_VppdB_enterInit();
	debug("VppdB down\n");
	return 0;
}
static void spec_peakset_VppdB_menuInit(void)
{
	str_peakset_VppdB_Menu.func = spec_peakset_VppdB_enter;
	str_peakset_VppdB_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_peakset_VppdB_Menu.pi8_text = cp_VppdB[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakset_VppdB_init(void)
{
	spec_peakset_VppdB_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakset_VppdB_getModeMenu(void)
{
	return &str_peakset_VppdB_Menu;
}
static void spec_peakset_VppdB_strInit(void)
{
	strfunc_spec_peakset_VppdB.init = spec_peakset_VppdB_init;
	strfunc_spec_peakset_VppdB.getModeMenu = spec_peakset_VppdB_getModeMenu;
}
//---- peakset VppdB softkey:the end of
//----peakset threshold softkey:init and func
void spec_peakthreshold_edit_enterInit(void)
{

	if(spec_unit == SPEC_VOLT)
	{
		reflev_menuBarUIInit_volt();
		reflev_menuBar_listInit_volt();
	}
	else if(spec_unit == SPEC_WATT)
	{
		reflev_menuBarUIInit_watt();
		reflev_menuBar_listInit_watt();
	}
	else
	{
		peakthreshold_menuBarUIInit();
		peakthreshold_menuBar_listInit();
	}
}
void spec_peakset_threshold_enterInit(void)
{
	centerspan_setting_fault_handler();
	spec_peak_threshold_func();
}
static int spec_peakset_threshold_enter(void *parameter)
{
	spec_peakset_threshold_enterInit();
	debug("threshold down\n");
	return 0;
}
static void spec_peakset_threshold_menuInit(void)
{
	str_peakset_threshold_Menu.func = spec_peakset_threshold_enter;
	str_peakset_threshold_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_peakset_threshold_Menu.pi8_text = cp_threshold[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakset_threshold_init(void)
{
	spec_peakset_threshold_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakset_threshold_getModeMenu(void)
{
	return &str_peakset_threshold_Menu;
}
static void spec_peakset_threshold_strInit(void)
{
	strfunc_spec_peakset_threshold.init = spec_peakset_threshold_init;
	strfunc_spec_peakset_threshold.getModeMenu = spec_peakset_threshold_getModeMenu;
}
//---- peakset threshold softkey:the end of
//----peakset more softkey:init and func
void spec_peakset_more_enterInit(void)
{
	centerspan_setting_fault_handler();
	peakset_more_menuBarUIInit();
	peakset_more_menuBar_listInit();
}
static int spec_peakset_more_enter(void *parameter)
{
	spec_peakset_more_enterInit();
	debug("peakset more down\n");
	return 0;
}
static void spec_peakset_more_menuInit(void)
{
	str_peakset_more_Menu.func = spec_peakset_more_enter;
	str_peakset_more_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_peakset_more_Menu.pi8_text = cp_more[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakset_more_init(void)
{
	spec_peakset_more_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakset_more_getModeMenu(void)
{
	return &str_peakset_more_Menu;
}
static void spec_peakset_more_strInit(void)
{
	strfunc_spec_peakset_more.init = spec_peakset_more_init;
	strfunc_spec_peakset_more.getModeMenu = spec_peakset_more_getModeMenu;
}
//---- peakset more softkey:the end of
//----peakset back softkey:init and func
static void spec_peakset_back_enterInit(void)
{
	if(spec_edit_flag == 23 || spec_edit_flag == 29)
	{
		centerspan_setting_fault_handler();
//		strfunc_menuBar.changeHead(str_peakrecord_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		centerspan_setting_fault_handler();
		strfunc_menuBar.changeHead(str_peakrecord_menuBar.pstr_menuHead->next, MENU_LEV2);
	}

}
static int spec_peakset_back_enter(void *parameter)
{
	spec_peakset_back_enterInit();
	debug("peakset back down\n");
	return 0;
}
static void spec_peakset_back_menuInit(void)
{
	str_peakset_back_Menu.func = spec_peakset_back_enter;
	str_peakset_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_peakset_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakset_back_init(void)
{
	spec_peakset_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakset_back_getModeMenu(void)
{
	return &str_peakset_back_Menu;
}
static void spec_peakset_back_strInit(void)
{
	strfunc_spec_peakset_back.init = spec_peakset_back_init;
	strfunc_spec_peakset_back.getModeMenu = spec_peakset_back_getModeMenu;
}
//----peakset back softkey:the end of

//----peakset occufilter softkey:init and func
void spec_peakset_occufilter_enterInit(void)
{
	centerspan_setting_fault_handler();
	occufilter_menuBarUIInit();
	occufilter_menuBar_listInit();
	if(peak_occufilter_onoff_enable == true)
	{
		str_occufilter_filtermid_Menu.background_color_index = 4;
	}
	else
	{
		str_occufilter_filtermid_Menu.background_color_index = 0;
	}
}
static int spec_peakset_occufilter_enter(void *parameter)
{
	spec_peakset_occufilter_enterInit();
	debug("occufilter down\n");
	return 0;
}
static void spec_peakset_occufilter_menuInit(void)
{
	str_peakset_occufilter_Menu.func = spec_peakset_occufilter_enter;
	str_peakset_occufilter_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_peakset_occufilter_Menu.pi8_text = cp_occufilter[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakset_occufilter_init(void)
{
	spec_peakset_occufilter_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakset_occufilter_getModeMenu(void)
{
	return &str_peakset_occufilter_Menu;
}
static void spec_peakset_occufilter_strInit(void)
{
	strfunc_spec_peakset_occufilter.init = spec_peakset_occufilter_init;
	strfunc_spec_peakset_occufilter.getModeMenu = spec_peakset_occufilter_getModeMenu;
}
//---- peakset occufilter softkey:the end of
//----peakset freqround softkey:init and func
void spec_peakset_freqround_enterInit(void)
{
	centerspan_setting_fault_handler();
	freqround_menuBarUIInit();
	freqround_menuBar_listInit();
	if(spec_peak_freqround_onoff_enable == true)
		str_freqround_on_off_Menu.background_color_index = 4;
	else
		str_freqround_on_off_Menu.background_color_index = 0;
}
static int spec_peakset_freqround_enter(void *parameter)
{
	spec_peakset_freqround_enterInit();
	debug("freqround down\n");
	return 0;
}
static void spec_peakset_freqround_menuInit(void)
{
	str_peakset_freqround_Menu.func = spec_peakset_freqround_enter;
	str_peakset_freqround_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_peakset_freqround_Menu.pi8_text = cp_freqround[str_lan_theme.en_lan][APP_SPEC_NAME];
//	str_peakset_freqround_Menu.pi8_text = cp_shortline[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakset_freqround_init(void)
{
	spec_peakset_freqround_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakset_freqround_getModeMenu(void)
{
	return &str_peakset_freqround_Menu;
}
static void spec_peakset_freqround_strInit(void)
{
	strfunc_spec_peakset_freqround.init = spec_peakset_freqround_init;
	strfunc_spec_peakset_freqround.getModeMenu = spec_peakset_freqround_getModeMenu;
}
//---- peakset freqround softkey:the end of
//----peakset submore softkey:init and func
void spec_peakset_submore_enterInit(void)
{

}
static int spec_peakset_submore_enter(void *parameter)
{
	spec_peakset_submore_enterInit();
	debug("submore down\n");
	return 0;
}
static void spec_peakset_submore_menuInit(void)
{
	str_peakset_submore_Menu.func = spec_peakset_submore_enter;
	str_peakset_submore_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_peakset_submore_Menu.pi8_text = cp_shortline[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakset_submore_init(void)
{
	spec_peakset_submore_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakset_submore_getModeMenu(void)
{
	return &str_peakset_submore_Menu;
}
static void spec_peakset_submore_strInit(void)
{
	strfunc_spec_peakset_submore.init = spec_peakset_submore_init;
	strfunc_spec_peakset_submore.getModeMenu = spec_peakset_submore_getModeMenu;
}
//---- peakset submore softkey:the end of
//----peakset submore1 softkey:init and func
void spec_peakset_submore1_enterInit(void)
{

}
static int spec_peakset_submore1_enter(void *parameter)
{
	spec_peakset_submore1_enterInit();
	debug("submore1 down\n");
	return 0;
}
static void spec_peakset_submore1_menuInit(void)
{
	str_peakset_submore1_Menu.func = spec_peakset_submore1_enter;
	str_peakset_submore1_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_peakset_submore1_Menu.pi8_text = cp_shortline[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakset_submore1_init(void)
{
	spec_peakset_submore1_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakset_submore1_getModeMenu(void)
{
	return &str_peakset_submore1_Menu;
}
static void spec_peakset_submore1_strInit(void)
{
	strfunc_spec_peakset_submore1.init = spec_peakset_submore1_init;
	strfunc_spec_peakset_submore1.getModeMenu = spec_peakset_submore1_getModeMenu;
}
//---- peakset submore1 softkey:the end of
//----peakset more back softkey:init and func
static void spec_peakset_more_back_enterInit(void)
{
	centerspan_setting_fault_handler();
	strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peakset_more_back_enter(void *parameter)
{
	spec_peakset_more_back_enterInit();
	debug("peakset more_back down\n");
	return 0;
}
static void spec_peakset_more_back_menuInit(void)
{
	str_peakset_more_back_Menu.func = spec_peakset_more_back_enter;
	str_peakset_more_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_peakset_more_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peakset_more_back_init(void)
{
	spec_peakset_more_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peakset_more_back_getModeMenu(void)
{
	return &str_peakset_more_back_Menu;
}
static void spec_peakset_more_back_strInit(void)
{
	strfunc_spec_peakset_more_back.init = spec_peakset_more_back_init;
	strfunc_spec_peakset_more_back.getModeMenu = spec_peakset_more_back_getModeMenu;
}
//----peakset more_back softkey:the end of

//----occufilter filtermid softkey:init and func
void spec_occufilter_filtermid_enterInit(void)
{
	spec_peak_occurfilter_onoff_func();
}
static int spec_occufilter_filtermid_enter(void *parameter)
{
	spec_occufilter_filtermid_enterInit();
	debug("occur onoff down\n");
	return 0;
}
static void spec_occufilter_filtermid_menuInit(void)
{
	str_occufilter_filtermid_Menu.func = spec_occufilter_filtermid_enter;
	str_occufilter_filtermid_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_occufilter_filtermid_Menu.pi8_text = cp_onoff[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_occufilter_filtermid_init(void)
{
	spec_occufilter_filtermid_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_occufilter_filtermid_getModeMenu(void)
{
	return &str_occufilter_filtermid_Menu;
}
static void spec_occufilter_filtermid_strInit(void)
{
	strfunc_spec_occufilter_filtermid.init = spec_occufilter_filtermid_init;
	strfunc_spec_occufilter_filtermid.getModeMenu = spec_occufilter_filtermid_getModeMenu;
}
//---- occufilter_filtermid freqround softkey:the end
//----occufilter_filterside softkey:init and func
void spec_occufilter_filterside_enterInit(void)
{
	spec_peak_filter_midorside_func();
}
static int spec_occufilter_filterside_enter(void *parameter)
{
	spec_occufilter_filterside_enterInit();
	debug("filtersidedown\n");
	return 0;
}
static void spec_occufilter_filterside_menuInit(void)
{
	str_occufilter_filterside_Menu.func = spec_occufilter_filterside_enter;
	str_occufilter_filterside_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_occufilter_filterside_Menu.pi8_text = cp_filterside[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_occufilter_filterside_init(void)
{
	spec_occufilter_filterside_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_occufilter_filterside_getModeMenu(void)
{
	return &str_occufilter_filterside_Menu;
}
static void spec_occufilter_filterside_strInit(void)
{
	strfunc_spec_occufilter_filterside.init = spec_occufilter_filterside_init;
	strfunc_spec_occufilter_filterside.getModeMenu = spec_occufilter_filterside_getModeMenu;
}
//---- occufilter_filterside freqround softkey:the end
//----occufilter_highoccuset softkey:init and func
void spec_occufilter_highoccuset_enterInit(void)
{
	spec_peak_highoccuset_func();
}
static int spec_occufilter_highoccuset_enter(void *parameter)
{
	spec_occufilter_highoccuset_enterInit();
	debug("highoccuset down\n");
	return 0;
}
static void spec_occufilter_highoccuset_menuInit(void)
{
	str_occufilter_highoccuset_Menu.func = spec_occufilter_highoccuset_enter;
	str_occufilter_highoccuset_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_occufilter_highoccuset_Menu.pi8_text = cp_highoccuset[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_occufilter_highoccuset_init(void)
{
	spec_occufilter_highoccuset_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_occufilter_highoccuset_getModeMenu(void)
{
	return &str_occufilter_highoccuset_Menu;
}
static void spec_occufilter_highoccuset_strInit(void)
{
	strfunc_spec_occufilter_highoccuset.init = spec_occufilter_highoccuset_init;
	strfunc_spec_occufilter_highoccuset.getModeMenu = spec_occufilter_highoccuset_getModeMenu;
}
//---- occufilter_highoccuset freqround softkey:the end
//----occufilter_lowoccuset softkey:init and func
void spec_occufilter_lowoccuset_enterInit(void)
{
	spec_peak_lowoccuset_func();
}
static int spec_occufilter_lowoccuset_enter(void *parameter)
{
	spec_occufilter_lowoccuset_enterInit();
	debug("lowoccuset down\n");
	return 0;
}
static void spec_occufilter_lowoccuset_menuInit(void)
{
	str_occufilter_lowoccuset_Menu.func = spec_occufilter_lowoccuset_enter;
	str_occufilter_lowoccuset_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_occufilter_lowoccuset_Menu.pi8_text = cp_lowoccuset[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_occufilter_lowoccuset_init(void)
{
	spec_occufilter_lowoccuset_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_occufilter_lowoccuset_getModeMenu(void)
{
	return &str_occufilter_lowoccuset_Menu;
}
static void spec_occufilter_lowoccuset_strInit(void)
{
	strfunc_spec_occufilter_lowoccuset.init = spec_occufilter_lowoccuset_init;
	strfunc_spec_occufilter_lowoccuset.getModeMenu = spec_occufilter_lowoccuset_getModeMenu;
}
//---- occufilter_lowoccuset freqround softkey:the end
//----occufilter  back softkey:init and func
static void spec_occufilter_back_enterInit(void)
{
	if(spec_edit_flag == 35 || spec_edit_flag == 37)
	{
		centerspan_setting_fault_handler();
//		strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		centerspan_setting_fault_handler();
		strfunc_menuBar.changeHead(str_peakset_menuBar.pstr_menuHead->next, MENU_LEV2);
	}

}
static int spec_occufilter_back_enter(void *parameter)
{
	spec_occufilter_back_enterInit();
	debug("occufilter_back down\n");
	return 0;
}
static void spec_occufilter_back_menuInit(void)
{
	str_occufilter_back_Menu.func = spec_occufilter_back_enter;
	str_occufilter_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_occufilter_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_occufilter_back_init(void)
{
	spec_occufilter_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_occufilter_back_getModeMenu(void)
{
	return &str_occufilter_back_Menu;
}
static void spec_occufilter_back_strInit(void)
{
	strfunc_spec_occufilter_back.init = spec_occufilter_back_init;
	strfunc_spec_occufilter_back.getModeMenu = spec_occufilter_back_getModeMenu;
}
//----occufilter_back softkey:the end of
//----freqround on_off softkey:init and func
void spec_freqround_on_off_enterInit(void)
{
	spec_peak_freqround_onoff_func();
}
static int spec_freqround_on_off_enter(void *parameter)
{
	spec_freqround_on_off_enterInit();
	debug("on_off down\n");
	return 0;
}
static void spec_freqround_on_off_menuInit(void)
{
	str_freqround_on_off_Menu.func = spec_freqround_on_off_enter;
	str_freqround_on_off_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_freqround_on_off_Menu.pi8_text = cp_onoff[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_freqround_on_off_init(void)
{
	spec_freqround_on_off_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_freqround_on_off_getModeMenu(void)
{
	return &str_freqround_on_off_Menu;
}
static void spec_freqround_on_off_strInit(void)
{
	strfunc_spec_freqround_on_off.init = spec_freqround_on_off_init;
	strfunc_spec_freqround_on_off.getModeMenu = spec_freqround_on_off_getModeMenu;
}
//----freqround on_off softkey:the end of
//---- freqround_startfreq  softkey:
void spec_freqround_startfreq_enterInit(void)
{
	spec_peak_startfreq_func();
}
static int spec_freqround_startfreq_enter(void *parameter)
{
	spec_freqround_startfreq_enterInit();
	debug("startfreq down\n");
	return 0;
}
static void spec_freqround_startfreq_menuInit(void)
{
	str_freqround_startfreq_Menu.func = spec_freqround_startfreq_enter;
	str_freqround_startfreq_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_freqround_startfreq_Menu.pi8_text = cp_startfreq[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_freqround_startfreq_init(void)
{
	spec_freqround_startfreq_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_freqround_startfreq_getModeMenu(void)
{
	return &str_freqround_startfreq_Menu;
}
static void spec_freqround_startfreq_strInit(void)
{
	strfunc_spec_freqround_startfreq.init = spec_freqround_startfreq_init;
	strfunc_spec_freqround_startfreq.getModeMenu = spec_freqround_startfreq_getModeMenu;
}
//---- freqround_startfreq freqround softkey:the end
//----freqround freqspace softkey:init and func
void spec_freqround_freqspace_enterInit(void)
{
	spec_peak_spacefreq_func();
}
static int spec_freqround_freqspace_enter(void *parameter)
{
	spec_freqround_freqspace_enterInit();
	debug("freqspace down\n");
	return 0;
}
static void spec_freqround_freqspace_menuInit(void)
{
	str_freqround_freqspace_Menu.func = spec_freqround_freqspace_enter;
	str_freqround_freqspace_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_freqround_freqspace_Menu.pi8_text = cp_freqspace[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_freqround_freqspace_init(void)
{
	spec_freqround_freqspace_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_freqround_freqspace_getModeMenu(void)
{
	return &str_freqround_freqspace_Menu;
}
static void spec_freqround_freqspace_strInit(void)
{
	strfunc_spec_freqround_freqspace.init = spec_freqround_freqspace_init;
	strfunc_spec_freqround_freqspace.getModeMenu = spec_freqround_freqspace_getModeMenu;
}
//---- freqround_freqspace freqround softkey:the end
//----freqround f4 softkey:init and func
void spec_freqround_f4_enterInit(void)
{

}
static int spec_freqround_f4_enter(void *parameter)
{
	spec_freqround_f4_enterInit();
	debug("f4 down\n");
	return 0;
}
static void spec_freqround_f4_menuInit(void)
{
	str_freqround_f4_Menu.func = spec_freqround_f4_enter;
	str_freqround_f4_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_freqround_f4_Menu.pi8_text = cp_shortline[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_freqround_f4_init(void)
{
	spec_freqround_f4_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_freqround_f4_getModeMenu(void)
{
	return &str_freqround_f4_Menu;
}
static void spec_freqround_f4_strInit(void)
{
	strfunc_spec_freqround_f4.init = spec_freqround_f4_init;
	strfunc_spec_freqround_f4.getModeMenu = spec_freqround_f4_getModeMenu;
}
//---- freqround_f4 freqround softkey:the end
//----freqround  back softkey:init and func
static void spec_freqround_back_enterInit(void)
{
	if(spec_edit_flag == 39 || spec_edit_flag == 41)
	{
		centerspan_setting_fault_handler();
//		strfunc_menuBar.changeHead(str_peakset_more_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
	else
	{
		centerspan_setting_fault_handler();
		strfunc_menuBar.changeHead(str_peakset_more_menuBar.pstr_menuHead->next, MENU_LEV2);
	}
}
static int spec_freqround_back_enter(void *parameter)
{
	spec_freqround_back_enterInit();
	debug("freqround_back down\n");
	return 0;
}
static void spec_freqround_back_menuInit(void)
{
	str_freqround_back_Menu.func = spec_freqround_back_enter;
	str_freqround_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_freqround_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_freqround_back_init(void)
{
	spec_freqround_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_freqround_back_getModeMenu(void)
{
	return &str_freqround_back_Menu;
}
static void spec_freqround_back_strInit(void)
{
	strfunc_spec_freqround_back.init = spec_freqround_back_init;
	strfunc_spec_freqround_back.getModeMenu = spec_freqround_back_getModeMenu;
}
//----freqround_back softkey:the end of

//----peak toreceiver confirm softkey:init and func
static void spec_peak_toreceiver_confirm_enterInit(void)
{
	peak_toreceiver_comfirm_func(peak_list_row_index);
}
static int spec_peak_toreceiver_confirm_enter(void *parameter)
{
	spec_peak_toreceiver_confirm_enterInit();
	debug("torx confirm down\n");
	return 0;
}
static void spec_peak_toreceiver_confirm_menuInit(void)
{
	str_peak_toreceiver_confirm_Menu.func = spec_peak_toreceiver_confirm_enter;
	str_peak_toreceiver_confirm_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_peak_toreceiver_confirm_Menu.pi8_text = cp_confirm[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_toreceiver_confirm_init(void)
{
	spec_peak_toreceiver_confirm_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_toreceiver_confirm_getModeMenu(void)
{
	return &str_peak_toreceiver_confirm_Menu;
}
static void spec_peak_toreceiver_confirm_strInit(void)
{
	strfunc_spec_peak_toreceiver_confirm.init = spec_peak_toreceiver_confirm_init;
	strfunc_spec_peak_toreceiver_confirm.getModeMenu = spec_peak_toreceiver_confirm_getModeMenu;
}
//----peak torx confirm softkey:the end of
//----peak toreceiver no1 softkey:init and func
static void spec_peak_toreceiver_no1_enterInit(void)
{
//	peak_toreceiver_comfirm_func(1);
}
static int spec_peak_toreceiver_no1_enter(void *parameter)
{
	spec_peak_toreceiver_no1_enterInit();
	debug("torx no1 down\n");
	return 0;
}
static void spec_peak_toreceiver_no1_menuInit(void)
{
	str_peak_toreceiver_no1_Menu.func = spec_peak_toreceiver_no1_enter;
	str_peak_toreceiver_no1_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_peak_toreceiver_no1_Menu.pi8_text = cp_no1[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_toreceiver_no1_init(void)
{
	spec_peak_toreceiver_no1_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_toreceiver_no1_getModeMenu(void)
{
	return &str_peak_toreceiver_no1_Menu;
}
static void spec_peak_toreceiver_no1_strInit(void)
{
	strfunc_spec_peak_toreceiver_no1.init = spec_peak_toreceiver_no1_init;
	strfunc_spec_peak_toreceiver_no1.getModeMenu = spec_peak_toreceiver_no1_getModeMenu;
}
//----peak torx no1 softkey:the end of
//----peak toreceiver no2 softkey:init and func
static void spec_peak_toreceiver_no2_enterInit(void)
{
//	peak_toreceiver_comfirm_func(2);
}
static int spec_peak_toreceiver_no2_enter(void *parameter)
{
	spec_peak_toreceiver_no2_enterInit();
	debug("torx no2 down\n");
	return 0;
}
static void spec_peak_toreceiver_no2_menuInit(void)
{
	str_peak_toreceiver_no2_Menu.func = spec_peak_toreceiver_no2_enter;
	str_peak_toreceiver_no2_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_peak_toreceiver_no2_Menu.pi8_text = cp_no2[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_toreceiver_no2_init(void)
{
	spec_peak_toreceiver_no2_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_toreceiver_no2_getModeMenu(void)
{
	return &str_peak_toreceiver_no2_Menu;
}
static void spec_peak_toreceiver_no2_strInit(void)
{
	strfunc_spec_peak_toreceiver_no2.init = spec_peak_toreceiver_no2_init;
	strfunc_spec_peak_toreceiver_no2.getModeMenu = spec_peak_toreceiver_no2_getModeMenu;
}
//----peak torx no2 softkey:the end of
//----peak toreceiver no3 softkey:init and func
static void spec_peak_toreceiver_no3_enterInit(void)
{
//	peak_toreceiver_comfirm_func(3);
}
static int spec_peak_toreceiver_no3_enter(void *parameter)
{
	spec_peak_toreceiver_no3_enterInit();
	debug("torx no3 down\n");
	return 0;
}
static void spec_peak_toreceiver_no3_menuInit(void)
{
	str_peak_toreceiver_no3_Menu.func = spec_peak_toreceiver_no3_enter;
	str_peak_toreceiver_no3_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_peak_toreceiver_no3_Menu.pi8_text = cp_no3[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_toreceiver_no3_init(void)
{
	spec_peak_toreceiver_no3_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_toreceiver_no3_getModeMenu(void)
{
	return &str_peak_toreceiver_no3_Menu;
}
static void spec_peak_toreceiver_no3_strInit(void)
{
	strfunc_spec_peak_toreceiver_no3.init = spec_peak_toreceiver_no3_init;
	strfunc_spec_peak_toreceiver_no3.getModeMenu = spec_peak_toreceiver_no3_getModeMenu;
}
//----peak torx no3 softkey:the end of
//----peak toreceiver back softkey:init and func
static void spec_peak_toreceiver_back_enterInit(void)
{
	peak_toreceiver_back_func();
	strfunc_menuBar.changeHead(str_peakrecord_more_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_toreceiver_back_enter(void *parameter)
{
	spec_peak_toreceiver_back_enterInit();
	debug("torx back back down\n");
	return 0;
}
static void spec_peak_toreceiver_back_menuInit(void)
{
	str_peak_toreceiver_back_Menu.func = spec_peak_toreceiver_back_enter;
	str_peak_toreceiver_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_peak_toreceiver_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_toreceiver_back_init(void)
{
	spec_peak_toreceiver_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_toreceiver_back_getModeMenu(void)
{
	return &str_peak_toreceiver_back_Menu;
}
static void spec_peak_toreceiver_back_strInit(void)
{
	strfunc_spec_peak_toreceiver_back.init = spec_peak_toreceiver_back_init;
	strfunc_spec_peak_toreceiver_back.getModeMenu = spec_peak_toreceiver_back_getModeMenu;
}
//----peak torx back softkey:the end of
//----peak readlist confirm softkey:init and func
static void spec_peak_readlist_confirm_enterInit(void)
{
	peak_filename_comfirm_func(peak_filename_row_index);
	strfunc_menuBar.changeHead(str_peakrecord_more_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_readlist_confirm_enter(void *parameter)
{
	spec_peak_readlist_confirm_enterInit();
	debug("readlist confirm down\n");
	return 0;
}
static void spec_peak_readlist_confirm_menuInit(void)
{
	str_peak_readlist_confirm_Menu.func = spec_peak_readlist_confirm_enter;
	str_peak_readlist_confirm_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	str_peak_readlist_confirm_Menu.pi8_text = cp_confirm[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_readlist_confirm_init(void)
{
	spec_peak_readlist_confirm_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_readlist_confirm_getModeMenu(void)
{
	return &str_peak_readlist_confirm_Menu;
}
static void spec_peak_readlist_confirm_strInit(void)
{
	strfunc_spec_peak_readlist_confirm.init = spec_peak_readlist_confirm_init;
	strfunc_spec_peak_readlist_confirm.getModeMenu = spec_peak_readlist_confirm_getModeMenu;
}
//----peak readlist confirm softkey:the end of
//----peak readlist no1 softkey:init and func
static void spec_peak_readlist_no1_enterInit(void)
{
	peak_filename_comfirm_func(1);
	strfunc_menuBar.changeHead(str_peakrecord_more_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_readlist_no1_enter(void *parameter)
{
	spec_peak_readlist_no1_enterInit();
	debug("readlist no1 down\n");
	return 0;
}
static void spec_peak_readlist_no1_menuInit(void)
{
	str_peak_readlist_no1_Menu.func = spec_peak_readlist_no1_enter;
	str_peak_readlist_no1_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_peak_readlist_no1_Menu.pi8_text = cp_no1[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_readlist_no1_init(void)
{
	spec_peak_readlist_no1_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_readlist_no1_getModeMenu(void)
{
	return &str_peak_readlist_no1_Menu;
}
static void spec_peak_readlist_no1_strInit(void)
{
	strfunc_spec_peak_readlist_no1.init = spec_peak_readlist_no1_init;
	strfunc_spec_peak_readlist_no1.getModeMenu = spec_peak_readlist_no1_getModeMenu;
}
//----peak readlist no1 softkey:the end of
//----peak readlist no2 softkey:init and func
static void spec_peak_readlist_no2_enterInit(void)
{
	peak_filename_comfirm_func(2);
	strfunc_menuBar.changeHead(str_peakrecord_more_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_readlist_no2_enter(void *parameter)
{
	spec_peak_readlist_no2_enterInit();
	debug("readlist no2 down\n");
	return 0;
}
static void spec_peak_readlist_no2_menuInit(void)
{
	str_peak_readlist_no2_Menu.func = spec_peak_readlist_no2_enter;
	str_peak_readlist_no2_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_peak_readlist_no2_Menu.pi8_text = cp_no2[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_readlist_no2_init(void)
{
	spec_peak_readlist_no2_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_readlist_no2_getModeMenu(void)
{
	return &str_peak_readlist_no2_Menu;
}
static void spec_peak_readlist_no2_strInit(void)
{
	strfunc_spec_peak_readlist_no2.init = spec_peak_readlist_no2_init;
	strfunc_spec_peak_readlist_no2.getModeMenu = spec_peak_readlist_no2_getModeMenu;
}
//----peak readlist no2 softkey:the end of
//----peak readlist no3 softkey:init and func
static void spec_peak_readlist_no3_enterInit(void)
{
	peak_filename_comfirm_func(3);
	strfunc_menuBar.changeHead(str_peakrecord_more_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_readlist_no3_enter(void *parameter)
{
	spec_peak_readlist_no3_enterInit();
	debug("readlist no3 down\n");
	return 0;
}
static void spec_peak_readlist_no3_menuInit(void)
{
	str_peak_readlist_no3_Menu.func = spec_peak_readlist_no3_enter;
	str_peak_readlist_no3_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_peak_readlist_no3_Menu.pi8_text = cp_no3[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_readlist_no3_init(void)
{
	spec_peak_readlist_no3_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_readlist_no3_getModeMenu(void)
{
	return &str_peak_readlist_no3_Menu;
}
static void spec_peak_readlist_no3_strInit(void)
{
	strfunc_spec_peak_readlist_no3.init = spec_peak_readlist_no3_init;
	strfunc_spec_peak_readlist_no3.getModeMenu = spec_peak_readlist_no3_getModeMenu;
}
//----peak readlist no3 softkey:the end of
//----peak readlist back softkey:init and func
static void spec_peak_readlist_back_enterInit(void)
{
	peak_readlist_back_func();
	strfunc_menuBar.changeHead(str_peakrecord_more_menuBar.pstr_menuHead->next, MENU_LEV2);
}
static int spec_peak_readlist_back_enter(void *parameter)
{
	spec_peak_readlist_back_enterInit();
	debug("readlist back down\n");
	return 0;
}
static void spec_peak_readlist_back_menuInit(void)
{
	str_peak_readlist_back_Menu.func = spec_peak_readlist_back_enter;
	str_peak_readlist_back_Menu.u16_keyBind = KEY_NOR_F5_DOWN;
	str_peak_readlist_back_Menu.pi8_text = cp_back[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_peak_readlist_back_init(void)
{
	spec_peak_readlist_back_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_peak_readlist_back_getModeMenu(void)
{
	return &str_peak_readlist_back_Menu;
}
static void spec_peak_readlist_back_strInit(void)
{
	strfunc_spec_peak_readlist_back.init = spec_peak_readlist_back_init;
	strfunc_spec_peak_readlist_back.getModeMenu = spec_peak_readlist_back_getModeMenu;
}
//----peak readlist back softkey:the end of

//----OBW(occupied bandwidth) softkey:init and func
static void spec_obw_enterInit(void)
{
	statueBar_spec_warn_Set_real(&spec_warn_prompt, spec_cp_not_implemented[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
//	spec_meas_obw_func();
}
static int spec_obw_enter(void *parameter)
{
	spec_obw_enterInit();
	debug("obw down\n");
	return 0;
}
static void spec_obw_menuInit(void)
{
	str_obw_Menu.func = spec_obw_enter;
	str_obw_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_obw_Menu.pi8_text = cp_obw[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_obw_init(void)
{
	spec_obw_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_obw_getModeMenu(void)
{
	return &str_obw_Menu;
}
static void spec_obw_strInit(void)
{
	strfunc_spec_obw.init = spec_obw_init;
	strfunc_spec_obw.getModeMenu = spec_obw_getModeMenu;
}
//----OBW(occupied bandwidth) softkey:the end of
//----CP(channel power) softkey:init and func
static void spec_chpower_enterInit(void)
{
	statueBar_spec_warn_Set_real(&spec_warn_prompt, spec_cp_not_implemented[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
}
static int spec_chpower_enter(void *parameter)
{
	spec_chpower_enterInit();
	debug("chpower down\n");
	return 0;
}
static void spec_chpower_menuInit(void)
{
	str_chpower_Menu.func = spec_chpower_enter;
	str_chpower_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_chpower_Menu.pi8_text = cp_chpower[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_chpower_init(void)
{
	spec_chpower_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_chpower_getModeMenu(void)
{
	return &str_chpower_Menu;
}
static void spec_chpower_strInit(void)
{
	strfunc_spec_chpower.init = spec_chpower_init;
	strfunc_spec_chpower.getModeMenu = spec_chpower_getModeMenu;
}
//----CP(channel power)  softkey:the end of
//----ACPR(adjacent channel power ratio) softkey:init and func
static void spec_acpr_enterInit(void)
{
	statueBar_spec_warn_Set_real(&spec_warn_prompt, spec_cp_not_implemented[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
}
static int spec_acpr_enter(void *parameter)
{
	spec_acpr_enterInit();
	debug("acpr down\n");
	return 0;
}
static void spec_acpr_menuInit(void)
{
	str_acpr_Menu.func = spec_acpr_enter;
	str_acpr_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_acpr_Menu.pi8_text = cp_acpr[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_acpr_init(void)
{
	spec_acpr_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_acpr_getModeMenu(void)
{
	return &str_acpr_Menu;
}
static void spec_acpr_strInit(void)
{
	strfunc_spec_acpr.init = spec_acpr_init;
	strfunc_spec_acpr.getModeMenu = spec_acpr_getModeMenu;
}
//----ACPR(adjacent channel power ratio) softkey:the end of

//----mrk_kHz softkey:init and func
static void spec_mrk_Hz_enterInit(void)
{
	exit_mrkx_text_edit(1);
//	strfunc_menuBar.changeHead(str_marker_menuBar.pstr_menuHead->next, MENU_LEV2);
	strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
}
static int spec_mrk_Hz_enter(void *parameter)
{
	spec_mrk_Hz_enterInit();
	debug("mrk_Hz down\n");
	return 0;
}
static void spec_mrk_Hz_menuInit(void)
{
	str_center_Hz_Menu.func = spec_mrk_Hz_enter;
	str_center_Hz_Menu.u16_keyBind = KEY_NOR_F4_DOWN;
	str_center_Hz_Menu.pi8_text = cp_Hz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrk_Hz_init(void)
{
	spec_mrk_Hz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrk_Hz_getModeMenu(void)
{
	return &str_center_Hz_Menu;
}
static void spec_mrk_Hz_strInit(void)
{
	strfunc_spec_center_Hz.init = spec_mrk_Hz_init;
	strfunc_spec_center_Hz.getModeMenu = spec_mrk_Hz_getModeMenu;
}
//----mrk_Hz softkey:the end of
//----mrk_kHz softkey:init and func
static void spec_mrk_kHz_enterInit(void)
{
	exit_mrkx_text_edit(1000);
//	strfunc_menuBar.changeHead(str_marker_menuBar.pstr_menuHead->next, MENU_LEV2);
	strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
}
static int spec_mrk_kHz_enter(void *parameter)
{
	spec_mrk_kHz_enterInit();
	debug("mrk_kHz down\n");
	return 0;
}
static void spec_mrk_kHz_menuInit(void)
{
	str_center_kHz_Menu.func = spec_mrk_kHz_enter;
	str_center_kHz_Menu.u16_keyBind = KEY_NOR_F3_DOWN;
	str_center_kHz_Menu.pi8_text = cp_kHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrk_kHz_init(void)
{
	spec_mrk_kHz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrk_kHz_getModeMenu(void)
{
	return &str_center_kHz_Menu;
}
static void spec_mrk_kHz_strInit(void)
{
	strfunc_spec_center_kHz.init = spec_mrk_kHz_init;
	strfunc_spec_center_kHz.getModeMenu = spec_mrk_kHz_getModeMenu;
}
//----mrk_kHz softkey:the end of
//----mrk_MHz softkey:init and func
static void spec_mrk_MHz_enterInit(void)
{
	exit_mrkx_text_edit(1000000);
//	strfunc_menuBar.changeHead(str_marker_menuBar.pstr_menuHead->next, MENU_LEV2);
	strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
}
static int spec_mrk_MHz_enter(void *parameter)
{
	spec_mrk_MHz_enterInit();
	debug("mrk_MHz down\n");
	return 0;
}
static void spec_mrk_MHz_menuInit(void)
{
	str_center_MHz_Menu.func = spec_mrk_MHz_enter;
	str_center_MHz_Menu.u16_keyBind = KEY_NOR_F2_DOWN;
	str_center_MHz_Menu.pi8_text = cp_MHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrk_MHz_init(void)
{
	spec_mrk_MHz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrk_MHz_getModeMenu(void)
{
	return &str_center_MHz_Menu;
}
static void spec_mrk_MHz_strInit(void)
{
	strfunc_spec_center_MHz.init = spec_mrk_MHz_init;
	strfunc_spec_center_MHz.getModeMenu = spec_mrk_MHz_getModeMenu;
}
//----mrk_MHz softkey:the end of
//----mrk_GHz softkey:init and func
static void spec_mrk_GHz_enterInit(void)
{
	if((spec_mrk_delta_enable[0] == true && (marker_cnt != 0)) || \
	   (spec_mrk_delta_enable[1] == true && (marker_cnt != 1)) || \
	   (spec_mrk_delta_enable[2] == true && (marker_cnt != 2)) || \
	   (spec_mrk_delta_enable[3] == true && (marker_cnt != 3)) )
	{
		mrkx_delta_direction_toggle();
	}
	else
	{
		exit_mrkx_text_edit(1000000000);
//		strfunc_menuBar.changeHead(str_marker_menuBar.pstr_menuHead->next, MENU_LEV2);
		strfunc_menuBar.changeHead(str_spec_backup_menuHead, MENU_LEV2);
	}
}
static int spec_mrk_GHz_enter(void *parameter)
{
	spec_mrk_GHz_enterInit();
	debug("mrk_GHz down\n");
	return 0;
}
static void spec_mrk_GHz_menuInit(void)
{
	str_marker_GHz_Menu.func = spec_mrk_GHz_enter;
	str_marker_GHz_Menu.u16_keyBind = KEY_NOR_F1_DOWN;
	if((spec_mrk_delta_enable[0] == true && (marker_cnt != 0)) || \
	   (spec_mrk_delta_enable[1] == true && (marker_cnt != 1)) || \
	   (spec_mrk_delta_enable[2] == true && (marker_cnt != 2)) || \
	   (spec_mrk_delta_enable[3] == true && (marker_cnt != 3)) )
		str_marker_GHz_Menu.pi8_text = cp_sign[str_lan_theme.en_lan][APP_SPEC_NAME];
	else
		str_marker_GHz_Menu.pi8_text = cp_GHz[str_lan_theme.en_lan][APP_SPEC_NAME];
}
static bool spec_mrk_GHz_init(void)
{
	spec_mrk_GHz_menuInit();
	bool b_return = true;
	return b_return;
}
static menuStr * spec_mrk_GHz_getModeMenu(void)
{
	return &str_marker_GHz_Menu;
}
static void spec_mrk_GHz_strInit(void)
{
	strfunc_spec_marker_GHz.init = spec_mrk_GHz_init;
	strfunc_spec_marker_GHz.getModeMenu = spec_mrk_GHz_getModeMenu;
}
//----mrk_GHz softkey:the end of


/*
 * ys add start
 * 自动设置的弹窗;
 */

static const char *cp_wait[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT] =
{
	{"Please wait ..."},
	{"请稍等..."},
	{""},
};

static lv_obj_t * newMsgWinObj;
static lv_obj_t * MsgWinCnt;
void spec_autoSetMsg_exit(void);
void spec_autoSetMsg_init(void)
{
	if(newMsgWinObj != NULL)
	{
		spec_autoSetMsg_exit();
	}
	newMsgWinObj = lv_obj_create(lv_scr_act(), NULL);//创建背景
	static lv_style_t newMsgWinStyle;

	lv_style_copy(&newMsgWinStyle, &lv_style_btn_ina);
	newMsgWinStyle.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	newMsgWinStyle.body.grad_color = LV_COLOR_MAKE(0x2F, 0x4F, 0x4F);
	newMsgWinStyle.body.main_color = LV_COLOR_MAKE(0x2F, 0x4F, 0x4F);

	newMsgWinStyle.text.letter_space = 2;
	newMsgWinStyle.text.line_space = 1;
	newMsgWinStyle.line.width = 1;
	newMsgWinStyle.line.color = LV_COLOR_WHITE;
	newMsgWinStyle.body.empty = false;
	newMsgWinStyle.body.border.opa = LV_OPA_70;
	newMsgWinStyle.body.opa = LV_OPA_90;
	newMsgWinStyle.body.border.width = 1;
	newMsgWinStyle.body.padding.hor = 3;
	newMsgWinStyle.body.padding.ver = 2;
	newMsgWinStyle.body.radius = 1;


	lv_obj_set_style(newMsgWinObj, &newMsgWinStyle);
	lv_obj_set_size(newMsgWinObj ,200, 40);
	lv_obj_set_pos(newMsgWinObj,300,220);

	MsgWinCnt = lv_label_create(newMsgWinObj,NULL);
	lv_label_set_text(MsgWinCnt,cp_wait[str_lan_theme.en_lan][APP_SPEC_NAME]);
	lv_obj_align(MsgWinCnt,newMsgWinObj,LV_ALIGN_CENTER,4,0);
}

void spec_autoSetMsg_exit(void)
{
	if(newMsgWinObj != NULL)
	{
		lv_obj_del(newMsgWinObj);
		newMsgWinObj = NULL;
	}
}
//ys add end









