

#ifndef SPEC_DISPLAY_H_
#define SPEC_DISPLAY_H_

#include "spec_menuBar.h"


#define		SEG_MAX_BW		15000000
#define 	RBW_MIN			1
#define 	RBW_MAX			20000000
#define 	PEAK_FREQGAP_MIN			1
#define 	PEAK_FREQGAP_MAX			1000000000

#define 	PEAK_ROUNDFREQ_START_MAX			(int64_t)(22000000000)

#define		PORT1_FREQUENCY_MAX	 6000000000
#define		PORT2_FREQUENCY_MAX	 (int64_t)(22000000000)
#define 	SPAN_MIN		1000

#define		SPEC_FREQ_BORDER_EXTEND	(int64_t)(7500000)
#define 	SPEC_CENTER_MIN	(0)

#define		FREQ_STEP_MIN	1
#define		FREQ_STEP_MAX	(int64_t)(22000000000)

#define		SPEC_REFLEV_MAX		20
#define		SPEC_REFLEV_MIN		-200

#define 	SPEC_REF_OFFSET_MIN		(-100)
#define 	SPEC_REF_OFFSET_MAX		(100)
#define		SPEC_REF_OFFSET_WATT_STEP	(1.2589254117941673)
#define		SPEC_REF_OFFSET_VOLT_STEP	(1.1220184543019634)
//just modify sign position----------

#define		SPEC_CENTER_LAB_POS_X	3 + CHART_XPOS_CENTER_OFFSET
#define		SPEC_CENTER_LAB_POS_Y	393
#define		SPEC_CENTER_TA_POS_X	77 + CHART_XPOS_CENTER_OFFSET
#define		SPEC_CENTER_TA_POS_Y	391

#define		SPEC_SPAN_LAB_POS_X		594 + CHART_XPOS_CENTER_OFFSET
#define		SPEC_SPAN_LAB_POS_Y		393
#define		SPEC_SPAN_TA_POS_X		640 + CHART_XPOS_CENTER_OFFSET
#define		SPEC_SPAN_TA_POS_Y		391
#define		SPEC_SPAN_TA_LAST_POS_X		798 + CHART_XPOS_CENTER_OFFSET

#define 	SPEC_MK_WIDTH_PX		8
#define 	SPEC_MK_HEIGHT_PX		8


#define		SPEC_COLOR_EDIT_BG		LV_COLOR_WHITE
#define		SPEC_COLOR_EDIT_TEXT	LV_COLOR_BLACK

#define 	SPEC_MRK_AUTO_UNIT		1
#define 	SPEC_MRK_TA_SIZE		(150)
#define		SPEC_MRK_DELTA_POS_X	(415)
#define		SPEC_MRK_ARROW_POS_X	(435)
#define		SPEC_MRK_MX_POS_X		(445)
#define		SPEC_MRK_FREQ_POS_X		(472)
#define		SPEC_MRK_HZ_POS_X		(622)
#define		SPEC_MRK_AMP_POS_X		(660)
#define		SPEC_MRK_DBM_POS_X		(730)
#define 	SPEC_MRK_ARROW_POS_Y_OFFSET	3
#define 	SPEC_MRK_DELTA_POS_Y_OFFSET	3
#define		SPEC_MRK_POS_Y_OFFSET 	1

#define 	MARKER_DELTA_SYMBOL
//#define 	SPEC_MRK_DELTA_M2_M1	(0x01)
//#define 	SPEC_MRK_DELTA_M3_M1	(0x02)
//#define 	SPEC_MRK_DELTA_M4_M1	(0x04)
//#define 	SPEC_MRK_DELTA_M3_M2	(0x08)
//#define 	SPEC_MRK_DELTA_M4_M2	(0x10)
//#define 	SPEC_MRK_DELTA_M4_M3	(0x20)
#define 	SPEC_MRK_DELTA_REF_M1	(0x01)
#define 	SPEC_MRK_DELTA_REF_M2	(0x02)
#define 	SPEC_MRK_DELTA_REF_M3	(0x04)
#define 	SPEC_MRK_DELTA_REF_M4	(0x08)

#define		SPEC_TRACEA_NORMAL_COLOR	LV_COLOR_YELLOW
#define		SPEC_TRACEA_VIEW_COLOR	LV_COLOR_RED
#define		SPEC_TRACEA_MAX_COLOR	LV_COLOR_CYAN
#define		SPEC_TRACEA_MIN_COLOR	LV_COLOR_TEAL

#define		SPEC_TRACEB_NORMAL_COLOR	LV_COLOR_SG
#define		SPEC_TRACEB_VIEW_COLOR	LV_COLOR_BLUE
#define		SPEC_TRACEB_MAX_COLOR	LV_COLOR_MAGENTA
#define		SPEC_TRACEB_MIN_COLOR	LV_COLOR_ORANGE



#define		SPEC_TRACE_VIEW_OPA		LV_OPA_60

//really memory number is SPEC_PEAKLIST_NUM - 10
#define		SPEC_PEAKLIST_NUM		(110)
#define		SPEC_PEAKLIST_NUM200		(200)
#define		SPEC_PEAKLIST_AMP_INF	(-300)


LV_FONT_DECLARE(arial_18);
LV_FONT_DECLARE(kcfont24equaldgt);


#if __SIZEOF_POINTER__ == 8
#define 	USE_SIMULATION_PARAM
#endif

typedef enum
{
	OFF = 1,
	ON
}ONOFF_flag;

typedef enum
{
	A = 1,
	B
}SPEC_TRACE;

typedef enum
{
	SPEC_PEAK = 1,
	SPEC_NPEAK,
	SPEC_AVERAGE,
	SPEC_RMS,
	SPEC_THROUGH,
	SPEC_APEAK,
	SPEC_SAMPLE,
	SPEC_TRACE_AVER,
	SPEC_TRACE_RMS,
}SPEC_DETECT;


typedef enum
{
	SPEC_dBm = 1,
	SPEC_dBuV,
	SPEC_dBuA,
	SPEC_VOLT,
	SPEC_WATT,
	SPEC_dBuV_m,
	SPEC_dBW_mm
}SPEC_UNIT;

typedef enum
{
	SPEC_FREERUN = 1,
	SPEC_VIDEO,
	SPEC_IFPOWER,
}SPEC_TRIG_MODE;


typedef struct
{
	float amp[DB_CHART_WIDTH];	//[0],[2],[4]:max; [1],[3],[5]:min;
	int64_t freq[CHART_WIDTH];
}plot_arrayStr;

typedef struct
{
	float amp[11];
	int64_t freq[10];
	float occur_prob[10];
	int32_t monitor_time[10];	//uint:second
	int32_t occur_offaccum_time[10];	//uint:second
	int64_t occur_start_time[10];
	int64_t occur_end_time[10];
}peak_recordStr;

typedef struct
{
	float amp[SPEC_PEAKLIST_NUM];
	int64_t freq[SPEC_PEAKLIST_NUM];
	float occur_prob[SPEC_PEAKLIST_NUM];
	int32_t monitor_time[SPEC_PEAKLIST_NUM];
	int32_t occur_offaccum_time[SPEC_PEAKLIST_NUM];
	int64_t occur_start_time[SPEC_PEAKLIST_NUM];
	int64_t occur_end_time[SPEC_PEAKLIST_NUM];
}peak_record20Str;
typedef struct
{
	float amp[SPEC_PEAKLIST_NUM200];
	int64_t freq[SPEC_PEAKLIST_NUM200];
	float occur_prob[SPEC_PEAKLIST_NUM200];
	int32_t monitor_time[SPEC_PEAKLIST_NUM200];
	int32_t occur_offaccum_time[SPEC_PEAKLIST_NUM200];
	int64_t occur_start_time[SPEC_PEAKLIST_NUM200];
	int64_t occur_end_time[SPEC_PEAKLIST_NUM200];
}peak_record200Str;

typedef struct
{
	uint16_t x;
	float amp;
	int64_t freq;
}data_dot;

typedef struct trace_array
{
	plot_arrayStr * p_trace_plot_array;
	struct trace_array * next;
}list_trace_array;

extern int64_t spec_port1_freq_max;
extern int64_t spec_port2_freq_max;

extern bool spec_key_isnew;

extern uint16_t spec_chart_height;
extern peak_recordStr peak_record;
extern peak_record20Str peak_record20;
extern int32_t peak_freq_gap;
extern int64_t peak_freqround_start;
extern int32_t peak_freqround_space;
extern float peak_VppdB;
extern float spec_peak_threshold;
extern float peak_occufilter_h;
extern float peak_occufilter_l;
extern bool peak_occufilter_mid_enable;
extern bool peak_occufilter_onoff_enable;

extern lv_chart_series_t * traceA_ser;
extern lv_chart_series_t * traceB_ser;
extern lv_chart_series_t * maxholdA_ser;	//color:LV_COLOR_CYAN
extern lv_chart_series_t * maxholdB_ser;	//color:LV_COLOR_MAGENTA
extern lv_chart_series_t * minholdA_ser;	//color:LV_COLOR_CYAN
extern lv_chart_series_t * minholdB_ser;	//color:LV_COLOR_MAGENTA
extern lv_chart_series_t * viewA_ser;	//color:LV_COLOR_RED
extern lv_chart_series_t * viewB_ser;	//color:LV_COLOR_BLUE

extern lv_obj_t * ta_span;
extern lv_obj_t * ta_center;
extern lv_style_t style_ta_span;
extern lv_style_t style_ta_center;

extern uint8_t spec_edit_flag;
extern bool 	spec_switch_edit_obj;
extern uint8_t	spec_edit_obj_cnt;
extern bool	spec_edit_obj_can_type;
extern uint8_t backup_spec_edit_flag;
extern lv_obj_t * spec_meas_disbk_obj;
extern lv_style_t style_spec_meas_disbk_obj;
extern int64_t spec_freq_max;
extern int64_t spec_center;
extern int64_t spec_span;
extern int64_t spec_start;
extern int64_t spec_stop;
extern int64_t spec_center_step;
extern int64_t spec_span_step;
extern int64_t spec_start_step;
extern int64_t spec_stop_step;
extern int64_t spec_bw;
extern int32_t spec_rbw;
extern int32_t spec_rbw_step;
extern float spec_GantdB;
extern plot_arrayStr * str_plot_array;
extern plot_arrayStr * p_mrk_plot_array[4];
extern lv_point_t spec_mrk_xy[4];
extern lv_coord_t read_spec_mrk_xy_x[4];
extern SPEC_DETECT spec_detect;
extern SPEC_TRACE spec_trace;
extern PORT	spec_port;
extern SPEC_UNIT		spec_unit;
extern SPEC_UNIT 		spec_last_unit;
extern 	SPEC_TRIG_MODE	spec_trigger_mode;
extern str_status_port spec_status_port;
//uint8_t spec_on_mrkstep_enter_cnt;

extern double spec_reflev;
extern double spec_reflev_dis;
extern float	spec_reflev_send;
extern float spec_ref_offset_dB;
extern  lv_obj_t  * lab_right_reflev_val;
extern lv_obj_t  * lab_right_detection_val;
extern  lv_obj_t  * lab_right_rbw_val;
extern  lv_obj_t  *  lab_right_sweeptime_val;
extern lv_obj_t  * lab_inchart_refoffset;
extern lv_obj_t  * lab_inchart_refoffset_val;
extern lv_obj_t  * lab_inchart_Gant;
extern lv_obj_t  * lab_inchart_Gant_val;
extern lv_obj_t  * lab_inchart_trg;
extern lv_obj_t  * lab_inchart_trg_val;
extern lv_obj_t  * lab_inchart_peakthreshold;
extern lv_obj_t  * lab_inchart_peakthreshold_val;
extern lv_obj_t  * lab_inchart_peakfreqgap;
extern lv_obj_t  * lab_inchart_peakfreqgap_val;
extern lv_obj_t  * lab_inchart_peakOFH;
extern lv_obj_t  * lab_inchart_peakOFH_val;
extern lv_obj_t  * lab_inchart_peakOFL;
extern lv_obj_t  * lab_inchart_peakOFL_val;
extern lv_obj_t  * lab_inchart_peakstartfreq;
extern lv_obj_t  * lab_inchart_peakstartfreq_val;
extern lv_obj_t  * lab_inchart_peakspacefreq;
extern lv_obj_t  * lab_inchart_peakspacefreq_val;
extern double spec_ref_offset_volt;
extern double spec_ref_offset_watt;
extern float spec_dBdiv;
extern int32_t spec_preatt;
extern uint8_t  spec_preamp;
extern bool b_spec_amp_auto;
extern float spec_sweeptime;
extern float spec_trig_level;

extern lv_obj_t * ta_current;
extern lv_obj_t * lab_current;
extern RunFlag spec_run_flag;
extern ONOFF_flag mrk_onoff[4];
extern uint8_t marker_cnt;
extern bool spec_mrk_delta_enable[4];
extern	bool spec_rbw_is_manual;
extern	bool b_spec_sweep_time_manual;
extern bool b_spec_sweep_single;
extern bool b_spec_one_frame_end;
extern bool b_spec_att_auto;
extern uint8_t b_spec_step_center_div10;
extern uint8_t b_spec_step_span_div10;
extern uint8_t b_spec_step_start_div10;
extern uint8_t b_spec_step_stop_div10;
extern bool b_spec_freq_step_rbwdiv10;
extern bool b_spec_mrk_autopeak_enable[4];
extern bool b_spec_zero_span_enable;
extern bool b_spec_peak_record_enable;
extern uint8_t reflev_watt_unit_flag;
extern uint8_t reflev_volt_unit_flag;
extern uint8_t spec_edit_numcnt;

extern lv_style_t style_right_rbw_val;
extern lv_style_t style_right_detection_val;
extern lv_style_t style_right_sweeptime_val;
extern lv_style_t style_right_reflev_val;
extern lv_style_t style_inchart_refoffset_val;
extern lv_style_t style_inchart_Gant_val;
extern lv_style_t style_inchart_trg_val;
extern lv_style_t style_inchart_peakthreshold_val;
extern lv_style_t style_inchart_peakfreqgap_val;
extern lv_style_t style_inchart_peakOFH_val;
extern lv_style_t style_inchart_peakOFL_val;
extern lv_style_t style_inchart_peakstartfreq_val;
extern lv_style_t style_inchart_peakspacefreq_val;

extern warnStr spec_warn_overflow;
extern warnStr spec_warn_prompt;
extern warnStr spec_warn_warning;
extern warnStr spec_warn_error;
void statueBar_spec_warn_Set_real(warnStr *pstr_warn, char * txt, int loop_times, int beep_type);

void spec_init_scale_ruler(float Ref,float dB_per_div,lv_obj_t *obj_parent);
//void spec_add_marker(lv_point_t xy);
//void spec_add_hollow_marker(lv_point_t xy);
void draw_spec_oneframe(float * y_array,lv_chart_series_t * series);
void decimation_xtoy(float * x_array,float *y_array,uint32_t xdot,uint16_t ydot);
void decimation_xtoy_max(float * x_array,float *y_array,uint32_t xdot,uint16_t ydot);
void decmax_xtoy_cal_freq(float * x_array,float *y_array,uint32_t xdot,uint16_t ydot,int64_t *f_array,uint32_t Fs);
void decmaxmin_xtoy_cal_freq(float * x_array,float *y_array,uint32_t xdot,uint16_t ydot,int64_t *f_array,uint32_t Fs);
lv_coord_t get_coordt_y(lv_obj_t * chart,float y_amp);
void init_center_span_paramBar(void);
void init_top_paramBar(void);
void init_bottom_paramBar(void);
void init_in_chart_paramBar(void);
void init_param_ta_text(void);
void into_freq_text_step(void);
void into_freq_text_edit(void);
void into_span_text_step(void);
void into_span_text_edit(void);
void center_param_align_left(lv_obj_t * ta);
void span_param_align_right(lv_obj_t * ta);
void delete_ta_char(void);
void delete_ta_text(void);
void exit_freq_text_edit(void);
void exit_span_text_edit(void);
int center_freq_limit(uint32_t mult);
int span_bandwidth_limit(uint32_t mult);
void rbw_bandwidth_limit(uint32_t mult);
void freq_step_limit(uint32_t mult);
void marker_into_func(void);
void mx_enter_func(uint8_t mx);
void spec_mrk_delta_ref_mx(uint8_t mx_mx,bool *delta_enable);
void spec_mrk_delta_alloff(void);
void on_off_current_mrk(void);
void tocenter_current_mrk(void);
void tomaxiamp_current_mrk(uint8_t marker_x);
void marktomaxamp_func(void);
void to_nextpeak_current_mrk(uint8_t marker_x);
void toother_current_mrk(void);
void auto_peak_mrk(void);
void toreceiver_current_mrk(void);
void toreceiver_comfirm_freq(int64_t freq_Hz);
void mx_back_func(void);
void spec_mrk_alloff_func(void);
void into_mrkx_text_edit(void);
void exit_mrkx_text_edit(uint32_t mult);
void mrkx_delta_direction_toggle(void);
void spec_marker_refresh(void);
void mrkx_freq_add(uint8_t step);
void mrkx_freq_sub(uint8_t step);
void step_switch_enter_func(void);
void cs_ss_switch_func(uint8_t cur_mode);
void spec_step_round(uint8_t style);
void spec_center_add(void);
void spec_center_sub(void);
void spec_span_add(void);
void spec_span_sub(void);
void spec_span_full_func(void);
void spec_span_last_func(void);
void spec_span_zero_func(bool is_into);
void back_to_spec_func(void);
void spec_chart_reflesh(void);
void spec_chart_marker_refresh(void);
void spec_reflev_maxmin_update(void);

void cal_maxhold_array(plot_arrayStr * x_array,plot_arrayStr * y_array,uint16_t dot);
void cal_minhold_array(plot_arrayStr * x_array,plot_arrayStr * y_array,uint16_t dot);
void traceAB_switch_func(void);
void trace_maxhold_func(void);
void trace_minhold_func(void);
void trace_view_func(void);
void trace_clear_func(SPEC_TRACE cur_trace, uint8_t do_fresh);
void spec_init_add_all_series(void);

list_trace_array * create_trace_array_list(plot_arrayStr * trace_plot_array);

void rbw_manual_func(void);
void rbw_auto_func(void);
void exit_rbw_lab_set_text(void);
void spec_rbw_add(void);
void spec_rbw_sub(void);
void amp_reflev_custom_func(void);
void amp_refoffset_custom_func(void);
void field_Gant_custom_func(void);
void sweep_manual_func(void);
void sweep_auto_func(void);
void sweep_continue_func(void);
void spec_sweep_single_func(void);
void exit_reflev_lab_set_text(uint8_t sign_dbm);
void spec_reflev_add(void);
void spec_reflev_sub(void);
void exit_sweeptime_lab_set_text(void);
void spec_sweeptime_add(void);
void spec_sweeptime_sub(void);
void exit_refoffset_lab_set_text(bool sign_db);
void spec_refoffset_add(void);
void spec_refoffset_sub(void);
void amp_scale_xdB_func(float xdB);
void amp_attmanual_func(void);
void amp_attmanual_xdB_func(int32_t xdB);
void amp_attauto_func(void);
void amp_ampauto_func(void);
void amp_ampoff_func(void);
void amp_ampon_func(void);
void amp_40dB_func(void);
void amp_ampmanual_func(void);
void amp_unit_switch_func(SPEC_UNIT set_unit);
void spec_poweron_unit_init_func(void);
void amp_scale_custom_func(void);
void exit_scale_ta_set_text(void);

void peak_VppdB_xdB_func(float xdB);
void peak_freqgap_limit(uint32_t mult);
void detect_manual_func(void);
void spec_detect_method_add(void);
void spec_detect_method_sub(void);

void rbw_step_limit(uint32_t mult);


void detect_method_func(SPEC_DETECT dtc_m);
void org_array_alloc_init(void);

void cal_seg_N(void);
void rst_stitch_dec_param(void);

bool spec_ui_deinit_local(void *none);

void centerspan_setting_fault_handler(void);
void marker_move_to_next(void);
void spec_edit_flag_clear(void);

void init_spec_port_status(void);
void spec_portswitch_func(void);
void spec_shift_att(void);
void spec_shift_amp(void);
void spec_init_marker_atleast_one(void);


void into_lab_set_edit(lv_obj_t * cur_lab,lv_style_t *cur_lab_style);
void exit_lab_set_step(lv_style_t *cur_lab_style);
void spec_lab_edit_cancel(lv_style_t *cur_lab_style);
void into_input_set_edit(void);
void cancel_hotkey_status_display(void);
void add_hotkey_status_display(lv_obj_t * cur_obj,lv_style_t * cur_style);
void fresh_inchart_param_val(void);

void spec_chart_height_change(uint16_t new_h);

void spec_switch_edit_obj_enable(bool en);
void spec_edit_obj_swtich_add(void);
void spec_edit_obj_swtich_sub(void);
void invert_edit_val_background_color(bool invert);
void invert_edit_val_background_color_inchart(bool invert);
void spec_sync_edit_obj_cnt(lv_obj_t * cur_obj);
void spec_init_edit_obj_bg_color(void);
void spec_disable_switch_edit(void);
void spec_switch_addsub_and_type_true(void);
void spec_recovery_edit_bg_color(void);
void init_lab_set_step(lv_obj_t * cur_lab,lv_style_t *cur_lab_style);
void fresh_inchart_param_pos(void);
void spec_rbw_step_round(void);

void peak_startfreq_limit(uint32_t mult);
void peak_spacefreq_limit(uint32_t mult);


void spec_statusBarABChange(void);




#endif /* SPEC_DISPLAY_H_ */
