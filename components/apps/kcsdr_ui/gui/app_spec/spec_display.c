
/**
 *  spec_menuBar.c
 *  Created on: 5 29, 2018
 *  Author:kchsc
 *  @brief main implement display about in the spec_chart area
 */

#include <stdlib.h>
#include <math.h>
#include "../common/common.h"
#include "app_spec.h"
#include "spec_menuBar.h"
#include "spec_display.h"
#include "spec_stitch.h"
#include "../app_interface/app_interface_spec.h"
#include "spec_field.h"
#include "dotted_line.h"
#include "../app_receiver/app_recv_display.h"
#include "spec_obw.h"
#include "spec_peak_record.h"
#include "spec_trigger.h"
#include "semi_transparent.h"
#include "spec_digital_button.h"
#include "spec_queue.h"
#include <pthread.h>
#include "spec_constant_string.h"


//test hsc branch push to origin

lv_obj_t * spec_meas_disbk_obj = NULL;
lv_style_t style_spec_meas_disbk_obj;

uint16_t spec_chart_height	= CHART_HEIGHT;

bool spec_key_isnew = true;

SPEC_TRACE spec_trace  = A;
SPEC_DETECT spec_detect = SPEC_APEAK;	//default
SPEC_DETECT spec_detect_zero_bk = SPEC_APEAK;	//backup before into zero span mode
PORT		spec_port = PORT1;
str_status_port spec_status_port;
SPEC_UNIT		spec_unit = SPEC_dBm;
SPEC_UNIT 		spec_last_unit =  SPEC_dBm;
SPEC_TRIG_MODE	spec_trigger_mode = SPEC_FREERUN;

lv_chart_series_t * traceA_ser = NULL;	//color:LV_COLOR_YELLOW
lv_chart_series_t * traceB_ser = NULL;	//color:LV_COLOR_LIME
lv_chart_series_t * maxholdA_ser = NULL;	//color:LV_COLOR_CYAN
lv_chart_series_t * maxholdB_ser = NULL;	//color:LV_COLOR_MAGENTA
lv_chart_series_t * minholdA_ser = NULL;	//color:LV_COLOR_CYAN
lv_chart_series_t * minholdB_ser = NULL;	//color:LV_COLOR_MAGENTA
lv_chart_series_t * viewA_ser = NULL;	//color:LV_COLOR_RED
lv_chart_series_t * viewB_ser = NULL;	//color:LV_COLOR_BLUE

//plot_arrayStr_640 str_plot_array640;	//fft data array,
plot_arrayStr * str_plot_array = NULL;	//fft data array,a point consists of a maximum and a minimum
plot_arrayStr * p_traceAmaxhold_plot_array = NULL;	//the pointer of the traceA maxhold
plot_arrayStr * p_traceBmaxhold_plot_array = NULL;	//the pointer of the traceB maxhold
plot_arrayStr * p_traceAminhold_plot_array = NULL;	//the pointer of the traceA minhold
plot_arrayStr * p_traceBminhold_plot_array = NULL;	//the pointer of the traceB minhold
plot_arrayStr * p_traceAview_plot_array = NULL;	//the pointer of the traceA view
plot_arrayStr * p_traceBview_plot_array = NULL;	//the pointer of the traceB view
plot_arrayStr * p_mrk_plot_array[4] = {NULL};

peak_recordStr peak_record;			//Just for display and from peak_record20 copy on the screen
peak_record20Str peak_record20;		//really peak list
peak_record200Str peak_record200;		//really peak list mid


list_trace_array * trace_array_list_head = NULL;
list_trace_array * trace_list_poll = NULL;

int64_t spec_port1_freq_max = 6000000000;
int64_t spec_port2_freq_max = 22000000000;
int64_t spec_freq_max =PORT1_FREQUENCY_MAX;		//default
int64_t spec_center = 1000000000;
int64_t spec_span = 100000000;
int64_t spec_center_step = 1000;
int64_t spec_span_step = 1000;
int64_t spec_start_step = 1000;
int64_t spec_stop_step = 1000;
int64_t	last_spec_span = 100000000;
int64_t spec_start = 950000000;
int64_t spec_stop = 1050000000;
int64_t spec_bw = SEG_MAX_BW;
int32_t spec_rbw = 1000000;
int32_t spec_rbw_step = 1000;
uint32_t spec_fft_set = 4096;		//the number of the FFT points;4096*7/16 =1792
double spec_reflev = 20;			//default:dBm	spec_reflev_dis = spec_reflev + spec_ref_offset_dB.
double spec_reflev_dis = 20;
float  spec_ref_offset_dB = 0;
double	spec_ref_offset_volt = 1;	//multiplier factor
double  spec_ref_offset_watt = 1;	//multiplier factor
float	spec_reflev_send = 20;
float 	spec_ret_reflev_send = 20;
float	spec_reflev_limit_max = SPEC_REFLEV_MAX;
float	spec_reflev_limit_min = SPEC_REFLEV_MIN;
float spec_dBdiv = 10;
int32_t spec_preatt = 0;	//manual att value
uint8_t  spec_preamp = 1;	//true:on amp, false:off amp;	1: 0dB(gain:-20dB),2：20dB(gain:0dB),3:40dB(gain:20dB)
float spec_sweeptime = 100;
float spec_trig_level = -120;
int32_t peak_freq_gap = 9000;
float peak_VppdB = 10;
float spec_peak_threshold = -45;
int64_t peak_freqround_start = 3000000;
int32_t peak_freqround_space = 9000;
float peak_occufilter_h = 100.0;
float peak_occufilter_l = 0.0;
bool peak_occufilter_mid_enable = true;
bool peak_occufilter_onoff_enable = false;

lv_obj_t *scale_lab[7] = {NULL};	/* scale ruler display lab array. 8 line*/

//spec_edit_flag: 0:have not editable(switch edit object,and enter into editable); 1:mrker step; 2:mrker edit; 3:center step; 4:center edit; 5:span step; 6:span edit;
//7:reflev step; 8:reflev edit; 9:rbw step; 10:rbw edit; 11:scale step; 12:scale edit; 13:sweeptime step; 14:sweeptime edit;
//15:refoffset step; 16:refoffset edit; 17:shift step; 18:shift edit; 19:Gant step; 20:Gant edit; 21:trig step; 22:trig edit;
//23:peak freqgap step;24:peak freqgap edit; 25:peak_list step; 26:reserved; 27:detect_method step;28:reserved; 29:peak threshold step; 30:peak threshold edit;
//31:peak_filename step; 32:reserved; 33:rbw step step; 34:rbw step edit; 35:OFH step; 36:OFH edit; 37:OFL step; 38:OFL edit; 39:freqround start step; 40:freqround start edit;
//41:freqround space step; 42:freqround space edit;
uint8_t spec_edit_flag = 0;
bool	spec_edit_obj_can_type = false;
bool 	spec_switch_edit_obj = true;
uint8_t spec_edit_numcnt = 0;
uint8_t backup_spec_edit_flag = 0;
uint8_t spec_cs_ss_flag = 0;	//center span and start stop switch flag;
uint8_t spec_setting_flag = 0;	//center,span,start,stop,... sett flag;

bool b_spec_sweep_time_manual = false;
bool b_spec_sweep_single = false;
bool b_spec_one_frame_end = false;
bool spec_rbw_is_manual = false;
bool spec_backup_rbw_inzerospan = true;
int32_t spec_backup_rbwvalue_inzerospan = 1000000;
bool b_spec_att_auto = true;
bool b_spec_amp_auto = true;
uint8_t b_spec_step_center_div10 = 1;		//0:custom step; 1:span/10; 2:span/20; 3:span/50;
uint8_t b_spec_step_span_div10 = 1;		//0:custom step; 1:span/10; 2:span/20; 3:span/50;
uint8_t b_spec_step_start_div10 = 1;		//0:custom step; 1:span/10; 2:span/20; 3:span/50;
uint8_t b_spec_step_stop_div10 = 1;		//0:custom step; 1:span/10; 2:span/20; 3:span/50;
bool b_spec_freq_step_rbwdiv10 = true;
bool b_spec_mrk_autopeak_enable[4] = {false};
bool b_spec_zero_span_enable = false;
bool b_spec_peak_record_enable = false;

uint8_t marker_cnt = 0xff;	//current marker cnt
bool spec_mrk_delta_enable[4] = {false,false,false};	//[0]:ref to m1; [1]:ref to m2; [2]:ref to m3; [3]:ref to m4;
static 	lv_obj_t * spec_mk_lab[4] = {NULL};		//'1';'2'
static lv_obj_t * spec_mrkx_lab[4] = {NULL};	//'M1';'M2'
static lv_obj_t * spec_mrkx_Hz_lab[4] = {NULL};		//'Hz';'MHz'
static lv_obj_t * spec_mrkx_dBm_lab[4] = {NULL};	//'dBm';'mW';'mV'
static lv_obj_t * spec_mrkx_amp_lab[4] = {NULL};	//'-12.34';
static lv_obj_t * spec_mrkx_arrow_lab = {NULL};		//'*'
#ifdef MARKER_DELTA_SYMBOL
static lv_obj_t * spec_mrk_delta_lab[4] = {NULL};	//'/_\'
static lv_style_t  style_mrk_delta_sym[4];
#endif

static 	lv_obj_t * spec_marker[4] = {NULL};
static 	lv_point_t *marker_points[4] = {NULL};
static 	lv_point_t *marker_points_fill[4] = {NULL};
static 	lv_style_t style_marker_lab[4];
static 	lv_style_t style_marker[4];
static 	char spec_mk_lab_text[4][2] = {{'0','\0'},{'0','\0'},{'0','\0'},{'0','\0'}};
 	ONOFF_flag mrk_onoff[4] ={OFF,OFF,OFF,OFF};
lv_point_t spec_mrk_xy[4];
lv_coord_t read_spec_mrk_xy_x[4];
static lv_obj_t * ta_mrkx[4] = {NULL};	//'123.456'
static lv_style_t style_ta_mrkx[4];

static lv_style_t style_param_lab_center;
static lv_style_t style_param_lab_span;
static lv_style_t style_Mx_lab[4];

//bottom parameter object's variable
char * backup_text;
lv_obj_t * ta_current = NULL;			//current editable text area
lv_obj_t * lab_current = NULL;			//current editable value's label,
static lv_obj_t *lab_center = NULL, *lab_span = NULL;
//static lv_obj_t *lab_start, *lab_stop;
lv_obj_t * ta_center = NULL;	//share with spec_start
 lv_obj_t * ta_span = NULL;		//share with spec_stop
 lv_style_t style_ta_center, style_ta_span, style_ta_edit_bg_invert;


//right parameter object's variable
 uint8_t	spec_edit_obj_cnt = 0;	//	0:lab_center;	1:lab_span;	2:lab_ref;	3:lab_rbw;	4:lab_detect;	loop counter
 uint8_t 	spec_edit_obj_cnt_backup = 0;
 lv_obj_t * spec_edit_obj_array[5]  = {NULL};	//	total editable object number: 5;[0]=lab_center;	...	[4]=lab_detect;
 lv_obj_t * lab_name_current = NULL;			//current editable name's label,like 'CENTER','SPAN','REF'...
 static lv_obj_t  * lab_right_detection = NULL;
 static lv_obj_t  * lab_right_reflev = NULL;
 static lv_obj_t  * lab_right_rbw = NULL;
 lv_style_t  style_select_edit_obj;
 lv_style_t  style_unselect_edit_obj;

 lv_obj_t  * lab_right_reflev_val = NULL;
 lv_obj_t  * lab_inchart_refoffset = NULL;
 lv_obj_t  * lab_inchart_refoffset_val = NULL;
 lv_obj_t  * lab_inchart_Gant = NULL;
 lv_obj_t  * lab_inchart_Gant_val = NULL;
 lv_obj_t  * lab_inchart_trg = NULL;
 lv_obj_t  * lab_inchart_trg_val = NULL;
 lv_obj_t  * lab_inchart_peakthreshold = NULL;
 lv_obj_t  * lab_inchart_peakthreshold_val = NULL;
 lv_obj_t  * lab_inchart_peakfreqgap = NULL;
 lv_obj_t  * lab_inchart_peakfreqgap_val = NULL;
 lv_obj_t  * lab_inchart_peakOFH = NULL;
 lv_obj_t  * lab_inchart_peakOFH_val = NULL;
 lv_obj_t  * lab_inchart_peakOFL = NULL;
 lv_obj_t  * lab_inchart_peakOFL_val = NULL;
 lv_obj_t  * lab_inchart_peakstartfreq = NULL;
 lv_obj_t  * lab_inchart_peakstartfreq_val = NULL;
 lv_obj_t  * lab_inchart_peakspacefreq = NULL;
 lv_obj_t  * lab_inchart_peakspacefreq_val = NULL;
static lv_obj_t  * lab_inchart_preatt = NULL;
static lv_obj_t  * lab_inchart_preatt_val = NULL;
static lv_obj_t  * lab_inchart_preamp = NULL;
static lv_obj_t  * lab_inchart_preamp_val = NULL;
 lv_obj_t  * lab_right_detection_val = NULL;
 lv_obj_t  * lab_right_rbw_val = NULL;
 lv_obj_t  * lab_right_sweeptime = NULL;
 lv_obj_t  * lab_right_sweeptime_val = NULL;
static lv_obj_t  * lab_right_trace_A = NULL;
static lv_obj_t  * lab_right_trace_B = NULL;
static lv_obj_t * lab_bottom_per_div = NULL;

static lv_style_t style_right_param_traceA;
static lv_style_t style_right_param_traceB;
static lv_style_t style_right_param_val;
lv_style_t style_lab_edit_bg_invert;
 lv_style_t style_right_rbw_val;
 lv_style_t style_right_rbw_val_auto;
 lv_style_t style_right_detection_val;
 lv_style_t style_right_sweeptime_val;
 lv_style_t style_right_reflev_val;
 lv_style_t style_inchart_refoffset_val;
 lv_style_t style_inchart_Gant_val;
 lv_style_t style_inchart_trg_val;
 lv_style_t style_inchart_peakthreshold_val;
 lv_style_t style_inchart_peakfreqgap_val;
 lv_style_t style_inchart_peakOFH_val;
 lv_style_t style_inchart_peakOFL_val;
 lv_style_t style_inchart_peakstartfreq_val;
 lv_style_t style_inchart_peakspacefreq_val;

 uint8_t reflev_watt_unit_flag = 0;
 uint8_t reflev_volt_unit_flag = 0;


extern const char *cp_center[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT];
extern const char *cp_span[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT];
extern const char *cp_start[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT];
extern const char *cp_stop[LANGUAGE_COUNT][APP_SPEC_LAN_COUNT];
extern void spec_detect_method_menu_background_update(SPEC_DETECT cur);


#include "../common/statusBar.h"
warnStr spec_warn_overflow =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};
warnStr spec_warn_prompt=
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};
warnStr spec_warn_warning=
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};
warnStr spec_warn_error=
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};

static void fresh_bottom_param_val(void);
void statueBar_spec_warn_Set_real(warnStr *pstr_warn, char * txt, int loop_times, int beep_type)
{
	pstr_warn->str_dis.str_disBase.i8_loopCount =  loop_times;
	strfunc_statusBar.warn_on(pstr_warn, txt);
	itf_beep_sound(beep_type);
}

/**
 * @brief initial scale ruler
 * @param Ref:Reference level
 * @param dB_per_div: dB/div    1/2/5/10/20
 * @param obj_parent:parent object
 */
static void spec_update_scale_lab_pos(void)
{
	uint16_t pos_start = spec_chart_height / (CHART_HDIV_LINES + 1) - CHART_SCALE_LAB_FONTS_OFFSET;
	uint16_t pos_mid = spec_chart_height / (CHART_HDIV_LINES + 1);
	uint16_t pos_mid_end = spec_chart_height / (CHART_HDIV_LINES + 1) - 1;
	uint16_t pos_end = spec_chart_height / (CHART_HDIV_LINES + 1) - 2;

	lv_obj_set_pos(scale_lab[0], 5, pos_start);
	lv_obj_set_pos(scale_lab[1], 5, pos_start + pos_mid_end);
	lv_obj_set_pos(scale_lab[2], 5, pos_start + pos_mid + pos_mid_end);
	lv_obj_set_pos(scale_lab[3], 5, pos_start + pos_mid + pos_mid + pos_mid_end);
	lv_obj_set_pos(scale_lab[4], 5, pos_start + pos_mid + pos_mid + pos_mid + pos_mid_end);
	lv_obj_set_pos(scale_lab[5], 5, pos_start + pos_mid + pos_mid + pos_mid + pos_mid + pos_mid_end);
	lv_obj_set_pos(scale_lab[6], 5, pos_start + pos_mid + pos_mid + pos_mid + pos_mid + pos_mid + pos_end);

}
void spec_init_scale_ruler(float Ref,float dB_per_div,lv_obj_t *obj_parent)
{
	int i;
	static lv_style_t style_ruler;
	lv_style_copy(&style_ruler, &lv_style_plain);
	style_ruler.text.font = &kcfont16_genp;//arial_18
	style_ruler.text.letter_space = 1;
	style_ruler.text.line_space = 1;
	style_ruler.text.color = LV_COLOR_WHITE;

	if(scale_lab[0] == NULL)
		scale_lab[0] = lv_label_create(obj_parent,NULL);
	lv_obj_set_style(scale_lab[0], &style_ruler);
	lv_obj_set_top(scale_lab[0],true);
	for(i=1; i<7; i++)
	{
		if(scale_lab[i] == NULL)
			scale_lab[i] = lv_label_create(obj_parent,scale_lab[i-1]);
		lv_obj_set_style(scale_lab[i], &style_ruler);
		lv_obj_set_top(scale_lab[i],true);
	}
	float temp_i;
	char itoa[7];
	temp_i = Ref - dB_per_div;
	sprintf(itoa,"%.0f",temp_i);
	lv_label_set_text(scale_lab[0],itoa);

	spec_update_scale_lab_pos();

	for(i=1; i<7; i++)
	{
		temp_i = temp_i - dB_per_div;
		sprintf(itoa,"%.0f",temp_i);
		lv_label_set_text(scale_lab[i],itoa);
	}
	lv_chart_get_div_obj(spec_chart,scale_lab);
}

void spec_chart_height_change(uint16_t new_h)
{
	if( new_h < 180 || new_h > 360 || (new_h % (CHART_HDIV_LINES + 1) != 0) ){
		return;	}
	else
	{
		spec_chart_height = new_h;
	}

	lv_obj_set_size(spec_chart, CHART_WIDTH, spec_chart_height);
	spec_update_scale_lab_pos();

//	uint16_t pos_xy = (uint16_t)(((float)spec_chart_height - 0.5) - (spec_trig_percent * ((float)(spec_chart_height - 1)/100)));
//	draw_dotted_line(&hor_tri_line1, LV_COLOR_RED, pos_xy,  pos_xy);
}
/**
 * @brief update scale ruler when the unit is modified
 */
static void spec_reflev_limit(void);
static void spec_ref_offset_dB_limit(void);
static void spec_reflev_update(void)
{
	spec_ref_offset_dB_limit();
	switch(spec_unit)
	{
		case SPEC_dBm:	{
			switch(spec_last_unit){
				case SPEC_dBm:		break;//the last is dBm, do nothing
				case SPEC_dBuV:	spec_reflev_dis = spec_reflev_dis - 107;	break;	//the last is dBuV,dBm = dBuV - 107
				case SPEC_dBuA:	spec_reflev_dis = spec_reflev_dis - 73;	break;	//the last is dBuA,dBm = dBuV - 73
				case SPEC_VOLT:	spec_reflev_dis = 20*log10(spec_reflev_dis) - 107; break;	//the last is uV,dBm = dBuV -107 = 20log(uV)+0 -107
				case SPEC_WATT:	spec_reflev_dis = 10*log10(spec_reflev_dis);	break;	//the last is mW,dBm = 10*log(mW)
				case SPEC_dBuV_m: spec_reflev_dis = spec_reflev_dis - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB;	break;	//the last is dBuV/m, dBm = dBuVm - 77.2 - 20*log10((double)freq/1000000) + GantdB;
				case SPEC_dBW_mm: spec_reflev_dis = spec_reflev_dis + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB;	break;	//the last is dBW/mm, dBuVm = dBW_mm +145.8,So,dBWmm to dBuVm to dBm
				default:	break;}
			break;}
		case SPEC_dBuV:	{
			switch(spec_last_unit){
				case SPEC_dBm:	spec_reflev_dis = spec_reflev_dis + 107;	break;	//the last is dBm,dBuV = dBm + 107
				case SPEC_dBuV:		break;	//the last is dBuV, do nothing
				case SPEC_dBuA:	spec_reflev_dis = spec_reflev_dis + 34;	break;	//the last is dBuA,dBuV = dBuA + 34
				case SPEC_VOLT:	spec_reflev_dis = 20*log10(spec_reflev_dis) +0;	break;	//the last is uV,dBuV = 20log(uV)+0
				case SPEC_WATT:	spec_reflev_dis = 10*log10(spec_reflev_dis) + 107; break;	//the last is mW,dbuV = dBm +107 = 10*log(mW) +107
				case SPEC_dBuV_m: spec_reflev_dis = spec_reflev_dis - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB + 107; 	break;	//the last is dBuV/m, 1,dBuVm to dBm,2,dBm to dBuV;
				case SPEC_dBW_mm: spec_reflev_dis = spec_reflev_dis + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB + 107;	break;	//the last is dBW/mm, 1,dBWmm  to dBuVm to dBm,2,dBm to dBuV;
				default:	break;}
			break;}
		case SPEC_dBuA:	{
			switch(spec_last_unit){
				case SPEC_dBm:	spec_reflev_dis = spec_reflev_dis + 73;	break;	//the last is dBm,dBuA = dBm + 73
				case SPEC_dBuV:	spec_reflev_dis = spec_reflev_dis - 34;	break;	//the last is dBuV,dBuA = dBuV -34
				case SPEC_dBuA:		break;	//the last is dBuA, do nothing
				case SPEC_VOLT:	spec_reflev_dis = 20*log10(spec_reflev_dis) -34;	break;	//the last is uV,dBuA = dBuV-34 = 20log(uV)+0 -34
				case SPEC_WATT:	spec_reflev_dis = 10*log10(spec_reflev_dis) + 73; break;	//the last is mW,dbuA = dBm +107 = 10*log(mW) +73
				case SPEC_dBuV_m:	spec_reflev_dis = spec_reflev_dis - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB + 73; 	break;	//the last is dBuV/m, dBuA =
				case SPEC_dBW_mm:	spec_reflev_dis = spec_reflev_dis + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB + 73;	break;	//the last is dBW/mm, dBuA =
				default:	break;}
			break;}
		case SPEC_VOLT:	{	//spec_reflev's default unit is "uV", example:1234.567mV
			switch(spec_last_unit){
				case SPEC_dBm:	spec_reflev_dis = pow(10,(spec_reflev_dis +107)/20);	break;	//the last is dBm,uV = 10 exp((dBm +107)/20)
				case SPEC_dBuV:	spec_reflev_dis = pow(10,(spec_reflev_dis)/20);	break;	//the last is dBuV,uV =10 exp((dBuV)/20)
				case SPEC_dBuA:	spec_reflev_dis = pow(10,(spec_reflev_dis +34)/20);	break;	//the last is dBuA,uV =10 exp(((dBuA +34))/20)
				case SPEC_VOLT:	break;	//the last is volt, do nothing
				case SPEC_WATT:	spec_reflev_dis = pow(10,(10*log10(spec_reflev_dis) +107)/20);break;	//the last is mW, uV =SQRT(P/R) or uV = 10 exp((dBuV)/20) = 10 exp(((dBm +107))/20)
				case SPEC_dBuV_m:	spec_reflev_dis = pow(10,((spec_reflev_dis - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB) + 107)/20);	break;	//the last is dBuV/m, dBuVm to dBm,dBm to uV
				case SPEC_dBW_mm:	spec_reflev_dis = pow(10,((spec_reflev_dis + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB) + 107)/20);	break;	//the last is dBW/mm, dBWmm to dBuVm to dBm,dBm to uV
				default:	break;}
			break;}
		case SPEC_WATT:{	//spec_reflev's default unit is "mW", example:12.34567mW
			switch(spec_last_unit){
				case SPEC_dBm:	spec_reflev_dis = pow(10,spec_reflev_dis/10);	break;	//the last is dBm,mW = 10 exp(dBm/10)
				case SPEC_dBuV:	spec_reflev_dis = pow(10,(spec_reflev_dis -107)/10);	break;	//the last is dBuV,mW =10 exp((dBuV) - 107/10)
				case SPEC_dBuA:	spec_reflev_dis = pow(10,(spec_reflev_dis -73)/10);	break;	//the last is dBuA,mW =10 exp((dBuA - 73)/10)
				case SPEC_VOLT:	spec_reflev_dis = pow(10,(20*log10(spec_reflev_dis) -107)/10);	break;	//the last is uV, P(mW) = 10 exp(dBm/10)
				case SPEC_WATT:	break;	//the last is mW, do nothing
				case SPEC_dBuV_m:	spec_reflev_dis = pow(10,(spec_reflev_dis - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB)/10); 	break;	//the last is dBuV/m, dBuVm to dBm,dBm to mw
				case SPEC_dBW_mm:	spec_reflev_dis = pow(10,(spec_reflev_dis +145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB)/10);break;	//the last is dBW/mm, dBW_mm to dBuVm to dBm,dBm to mw
				default:	break;}
			break;}
		case SPEC_dBuV_m:{	//field strength unit:dBuV/m
			switch(spec_last_unit){
				case SPEC_dBm:		spec_reflev_dis = spec_reflev_dis + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;	//the last is dBm,dBm to dBuV/m
				case SPEC_dBuV:		spec_reflev_dis = spec_reflev_dis - 107 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;	//the last is dBuV,dBuV to dBm to dBuV/m
				case SPEC_dBuA:		spec_reflev_dis = spec_reflev_dis - 73 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;break;	//the last is dBuA,dBuA to dBm to dBuV/m
				case SPEC_VOLT:		spec_reflev_dis = (20*log10(spec_reflev_dis) - 107) + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;	//the last is volt, uV to dBm to dBuV/m
				case SPEC_WATT:		spec_reflev_dis = (10*log10(spec_reflev_dis)) + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;	//the last is mW, mW to dBm to dBuV/m
				case SPEC_dBuV_m:	break;	//the last is dBuV/m, do nothing
				case SPEC_dBW_mm:	spec_reflev_dis = spec_reflev_dis + 145.8;	break;	//the last is dBW/mm, dBW/mm to dBuV_m
				default:	break;}
			break;}
		case SPEC_dBW_mm:{	//field strength unit:dBW/mm
			switch(spec_last_unit){
				case SPEC_dBm:		spec_reflev_dis = spec_reflev_dis + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;			break;	//the last is dBm,dBm to dBuV/m to dBW/mm
				case SPEC_dBuV:		spec_reflev_dis = spec_reflev_dis - 107 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;	break;	//the last is dBuV,dBuV to dBm to dBuV/m to dBW/mm
				case SPEC_dBuA:		spec_reflev_dis = spec_reflev_dis - 73 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;		break;	//the last is dBuA,dBuA to dBm to dBuV/m to dBW/mm
				case SPEC_VOLT:		spec_reflev_dis = (20*log10(spec_reflev_dis) - 107) + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;	break;	//the last is volt, uV to dBm to dBuV/m to dBW/mm
				case SPEC_WATT:		spec_reflev_dis = (10*log10(spec_reflev_dis)) + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB  - 145.8;	break;	//the last is mW, mW to dBm to dBuV/m to dBW/mm
				case SPEC_dBuV_m:	spec_reflev_dis = spec_reflev_dis - 145.8;	break;	//the last is dBuV/m, dBuV_m to dBW/mm
				case SPEC_dBW_mm:		break;	//the last is dBW/mm, do nothing
				default:	break;}
			break;}
		default:	break;
	}
	spec_last_unit = spec_unit;
	switch(spec_unit)	//update reflev limit range
	{
		case SPEC_dBm: {spec_reflev_limit_max = SPEC_REFLEV_MAX; 			spec_reflev_limit_min = SPEC_REFLEV_MIN;}	break;
		case SPEC_dBuV: {spec_reflev_limit_max = SPEC_REFLEV_MAX + 107; 	spec_reflev_limit_min = SPEC_REFLEV_MIN + 107;}	break;
		case SPEC_dBuA: {spec_reflev_limit_max = SPEC_REFLEV_MAX + 73; 		spec_reflev_limit_min = SPEC_REFLEV_MIN + 73;}	break;
		case SPEC_dBuV_m: 	spec_reflev_limit_max = SPEC_REFLEV_MAX + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;
							spec_reflev_limit_min = SPEC_REFLEV_MIN + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;
		case SPEC_dBW_mm: 	spec_reflev_limit_max = SPEC_REFLEV_MAX + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB - 145.8;
							spec_reflev_limit_min = SPEC_REFLEV_MIN + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB - 145.8;	break;
//		case SPEC_VOLT: {spec_reflev_limit_max = pow(10,(float)(SPEC_REFLEV_MAX +47)/20); spec_reflev_limit_min = pow(10,(float)(SPEC_REFLEV_MIN +8 +47)/20);}	break;	//+8dB=-132, 8lines *1dB
//		case SPEC_WATT: {spec_reflev_limit_max = pow(10, SPEC_REFLEV_MAX/10); spec_reflev_limit_min = pow(10, (float)(SPEC_REFLEV_MIN +8)/10);}	break;	//-8dB=-132, 8lines *1dB
		default:{spec_reflev_limit_max = SPEC_REFLEV_MAX; spec_reflev_limit_min = SPEC_REFLEV_MIN;} break;
	}
}
void spec_reflev_maxmin_update(void)
{
	switch(spec_unit)	//update reflev limit range
	{
		case SPEC_dBm: {spec_reflev_limit_max = SPEC_REFLEV_MAX; spec_reflev_limit_min = SPEC_REFLEV_MIN;}	break;
		case SPEC_dBuV: {spec_reflev_limit_max = SPEC_REFLEV_MAX + 107; spec_reflev_limit_min = SPEC_REFLEV_MIN + 107;}	break;
		case SPEC_dBuA: {spec_reflev_limit_max = SPEC_REFLEV_MAX + 73; spec_reflev_limit_min = SPEC_REFLEV_MIN + 73;}	break;
		case SPEC_dBuV_m: 	spec_reflev_limit_max = SPEC_REFLEV_MAX + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;
							spec_reflev_limit_min = SPEC_REFLEV_MIN + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;
		case SPEC_dBW_mm: 	spec_reflev_limit_max = SPEC_REFLEV_MAX + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB - 145.8;
							spec_reflev_limit_min = SPEC_REFLEV_MIN + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB - 145.8;	break;
//		case SPEC_VOLT: {spec_reflev_limit_max = pow(10,(float)(SPEC_REFLEV_MAX +47)/20); spec_reflev_limit_min = pow(10,(float)(SPEC_REFLEV_MIN +8 +47)/20);}	break;	//+8dB=-132, 8lines *1dB
//		case SPEC_WATT: {spec_reflev_limit_max = pow(10, SPEC_REFLEV_MAX/10); spec_reflev_limit_min = pow(10, (float)(SPEC_REFLEV_MIN +8)/10);}	break;	//-8dB=-132, 8lines *1dB
		default:{spec_reflev_limit_max = SPEC_REFLEV_MAX; spec_reflev_limit_min = SPEC_REFLEV_MIN;} break;
	}
}

static void update_reflev_and_unit(void);
static void spec_reflev_refresh_if_stop_change(void)
{
	float old_reflev_limit_max = spec_reflev_limit_max;
	if(spec_unit == SPEC_dBuV_m)
	{
		spec_reflev_limit_max = SPEC_REFLEV_MAX + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;
		spec_reflev_limit_min = SPEC_REFLEV_MIN + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;
	}
	else if(spec_unit == SPEC_dBW_mm)
	{
		spec_reflev_limit_max = SPEC_REFLEV_MAX + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB - 145.8;
		spec_reflev_limit_min = SPEC_REFLEV_MIN + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB - 145.8;
	}
	else
	{	return ;}
	if(spec_reflev_limit_max  == old_reflev_limit_max)
		return;
	spec_reflev_dis = spec_reflev_dis + (spec_reflev_limit_max - old_reflev_limit_max);	//because field strength value will change when the frequency was changed
	//refresh reflev display
	spec_reflev_limit();

//	char a_reflev[7];
//	sprintf(a_reflev,"%.2f",spec_reflev_dis);
//	lv_label_set_text(lab_right_reflev_val, a_reflev);

	update_reflev_and_unit();
}

static void reflev_volt_unit_process(double reflev_val,char * a_reflev, uint8_t *ref_linear_unit_flag)
{
	float f_ref_temp;
	//reflev_val:uV
	if(reflev_val >= 1000000000)	// >= 1kV
	{
		f_ref_temp = (reflev_val)/1000000000;		//round off:
		sprintf(a_reflev,"%.2f",f_ref_temp);
		*ref_linear_unit_flag = 4;	//unit:"kV"	4
	}
	else if(reflev_val >= 100000000)	// >= 100V
	{
		f_ref_temp = (reflev_val)/1000000;		//round off:
		sprintf(a_reflev,"%.2f",f_ref_temp);
		*ref_linear_unit_flag = 0;	//unit:"V"
	}
	else if(reflev_val >= 10000000)	// >= 10V
	{
		f_ref_temp = (reflev_val)/1000000;		//round off:(10020000uV + 0.5)/1000000 = 10.02 V
		sprintf(a_reflev,"%.2f",f_ref_temp);
		*ref_linear_unit_flag = 0;	//unit:"V"
	}
	else if(reflev_val >= 1000000)	// >= 1V
	{
		f_ref_temp = (reflev_val)/1000000;		//round off:(1002000uV + 0.5)/1000000 = 1.002 V
		sprintf(a_reflev,"%.3f",f_ref_temp);
		*ref_linear_unit_flag = 0;	//unit:"V"
	}
	else if(reflev_val >= 100000)	// >= 100mV
	{
		f_ref_temp = (reflev_val)/1000;		//round off:(100200uV + 0.5)/1000 = 100.2 mV
		sprintf(a_reflev,"%.1f",f_ref_temp);
		*ref_linear_unit_flag = 1;	//unit:"mV"
	}
	else if(reflev_val >= 10000)	// >= 10mV
	{
		f_ref_temp = (reflev_val)/1000;		//round off:(10020uV + 0.5)/1000 = 10.02 mV
		sprintf(a_reflev,"%.2f",f_ref_temp);
		*ref_linear_unit_flag = 1;	//unit:"mV"
	}
	else if(reflev_val >= 1000)	// >= 1mV
	{
		f_ref_temp = (reflev_val)/1000;		//round off:
		sprintf(a_reflev,"%.3f",f_ref_temp);
		*ref_linear_unit_flag = 1;	//unit:"mV"
	}
	else if(reflev_val >= 1)	//>= 1uV
	{
		if(reflev_val >= 100)	//>100uV
			sprintf(a_reflev,"%.1f",reflev_val);
		else
			sprintf(a_reflev,"%.2f",(reflev_val));
		*ref_linear_unit_flag = 2;//unit:"uV"
	}
	else
	{
		sprintf(a_reflev,"%.1f",(reflev_val * 1000));
		*ref_linear_unit_flag = 3;//unit:"nV"
	}
}
static void reflev_watt_unit_process(double reflev_val,char * a_reflev, uint8_t *ref_linear_unit_flag)
{
	double d_ref_temp;
	//reflev_val:mW
	if(reflev_val >= 1000000000000)	// >= 1GW
	{
		sprintf(a_reflev,"%.2f",reflev_val / 1000000000000);
		*ref_linear_unit_flag = 8;	//unit:"GW"
	}
	if(reflev_val >= 1000000000)	// >= 1MW
	{
		sprintf(a_reflev,"%.2f",reflev_val / 1000000000);
		*ref_linear_unit_flag = 7;	//unit:"MW"
	}
	else if(reflev_val >= 1000000)	// >= 1kW
	{
		sprintf(a_reflev,"%.2f",reflev_val / 1000000);
		*ref_linear_unit_flag = 6;	//unit:"kW"
	}
	else if(reflev_val >= 1000)	// >= 1W
	{
		sprintf(a_reflev,"%.2f",reflev_val / 1000);
		*ref_linear_unit_flag = 5;	//unit:"W"
	}
	else if(reflev_val >= 1)	// >= 1mW
	{
		sprintf(a_reflev,"%.2f",reflev_val);	//12.34mW 100.12mW
		*ref_linear_unit_flag = 0;	//unit:"mW"
	}
	else if((reflev_val*1000) >= 1)	//>= 1uW
	{
		d_ref_temp = (reflev_val * 1000);	//123.34uW
		sprintf(a_reflev,"%.2f",d_ref_temp);
		*ref_linear_unit_flag = 1;//unit:"uW"
	}
	else if((reflev_val*1000000) >= 1)	//>= 1nW
	{
		d_ref_temp = (reflev_val * 1000000);	//123.34nW
		sprintf(a_reflev,"%.2f",d_ref_temp);
		*ref_linear_unit_flag = 2;//unit:"nW"
	}
	else if((reflev_val*1000000000) >= 1)	//>= 1pW
	{
		d_ref_temp = (reflev_val * 1000000000);	//123.34nW
		sprintf(a_reflev,"%.2f",d_ref_temp);
		*ref_linear_unit_flag = 3;//unit:"nW"
	}
	else 	//>= 1pW
	{
		d_ref_temp = (reflev_val * 1000000000000);	//123.34fW
		sprintf(a_reflev,"%.2f",d_ref_temp);
		*ref_linear_unit_flag = 4;//unit:"pW"
	}
}
static void update_reflev_and_unit(void)
{
	char a_reflev[22];

	uint8_t ref_linear_unit_flag;
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV || spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
	{
		if((int)((spec_reflev_dis) * 100 + 0.5) % 10 != 0)
			sprintf(a_reflev,"%.2f",spec_reflev_dis);
		else if((int)((spec_reflev_dis) * 10 + 0.5) % 10 != 0)
			sprintf(a_reflev,"%.1f",spec_reflev_dis);
		else
			sprintf(a_reflev,"%.0f",spec_reflev_dis);
//		lv_label_set_text(lab_right_reflev_val, a_reflev);
	}
	else if(spec_unit == SPEC_VOLT)
	{
		reflev_volt_unit_process(spec_reflev_dis, a_reflev, &ref_linear_unit_flag);
		reflev_volt_unit_flag = ref_linear_unit_flag;
//		lv_label_set_text(lab_right_reflev_val, a_reflev);
	}
	else	//unit: SPEC_WATT
	{
		reflev_watt_unit_process(spec_reflev_dis, a_reflev, &ref_linear_unit_flag);
		reflev_watt_unit_flag = ref_linear_unit_flag;
//		lv_label_set_text(lab_right_reflev_val, a_reflev);
	}
	char unit[20];

	switch(spec_unit)
	{
		case SPEC_dBm:	snprintf(unit,20,"%s"," dBm"); break;
		case SPEC_dBuV:	snprintf(unit,20,"%s"," dBμV"); break;
		case SPEC_dBuA:	snprintf(unit,20,"%s"," dBμA"); break;
		case SPEC_dBuV_m:	snprintf(unit,20,"%s"," dBμV/m"); break;
		case SPEC_dBW_mm:	snprintf(unit,20,"%s"," dBW/m²"); break;
		case SPEC_VOLT:	{
			switch(ref_linear_unit_flag)
			{
				case 0:snprintf(unit,20,"%s"," V"); break;
				case 1:snprintf(unit,20,"%s"," mV"); break;
				case 2:snprintf(unit,20,"%s"," μV"); break;
				case 3:snprintf(unit,20,"%s"," nV"); break;
				case 4:snprintf(unit,20,"%s"," kV"); break;
				default:break;
			}
		}break;
		case SPEC_WATT:	{
			switch(ref_linear_unit_flag)
			{
				case 0:snprintf(unit,20,"%s"," mW"); break;
				case 1:snprintf(unit,20,"%s"," μW"); break;
				case 2:snprintf(unit,20,"%s"," nW"); break;
				case 3:snprintf(unit,20,"%s"," pW"); break;
				case 4:snprintf(unit,20,"%s"," fW"); break;
				case 5:snprintf(unit,20,"%s"," W"); break;
				case 6:snprintf(unit,20,"%s"," kW"); break;
				case 7:snprintf(unit,20,"%s"," MW"); break;
				case 8:snprintf(unit,20,"%s"," GW"); break;
				default:break;
			}
		}break;
		default:break;
	}
	char disp_buf[40];
	snprintf(disp_buf,40,"%s%s",a_reflev,unit);
	lv_label_set_text(lab_right_reflev_val, disp_buf);
}

static void spec_update_scale_ruler(void)
{
	int i;
	float temp_i;
	char itoa[22];
	uint8_t dBdiv_unit_flag;
	spec_ref_offset_dB_limit();
	spec_reflev_limit();
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV || spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)	//if it is the logarithm unit
	{
		temp_i = spec_reflev_dis;
		for(i=0; i<CHART_HDIV_LINES; i++)
		{
			temp_i = temp_i - spec_dBdiv;
			if(((int)((spec_reflev_dis) *100)) % 10 != 0)
				sprintf(itoa,"%.2f",temp_i);
			else if(((int)((spec_reflev_dis) *10)) % 10 != 0)
				sprintf(itoa,"%.1f",temp_i);
			else
				sprintf(itoa,"%.0f",temp_i);
			lv_label_set_text(scale_lab[i],itoa);
		}
	}
	else	//if it is the linear unit,
	{
		if(spec_unit == SPEC_VOLT)	//the spec_dBdiv is auto,the V,mV and uV is  converted automatic, when the unit is SPEC_VOLT(unit:spec_reflev = uV) or SPEC_WATT
		{
			temp_i = spec_reflev_dis / (CHART_HDIV_LINES + 1);	//dB/div step value

			float cur_dBdiv_val = spec_reflev_dis;
			for(i=0; i<CHART_HDIV_LINES; i++)
			{
				cur_dBdiv_val = cur_dBdiv_val - temp_i;
				reflev_volt_unit_process(cur_dBdiv_val,itoa, &dBdiv_unit_flag);
				lv_label_set_text(scale_lab[i],itoa);
				switch(dBdiv_unit_flag)
				{
					case 0:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"V"); break;
					case 1:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"m"); break;
					case 2:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"μ"); break;
					case 3:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"n"); break;
					case 4:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"k"); break;
					default:break;
				}
			}
		}
		else	//spec_unit == SPEC_WATT
		{
			temp_i = spec_reflev_dis / (CHART_HDIV_LINES + 1);	//dB/div step value
			float cur_dBdiv_val = spec_reflev_dis;
			for(i=0; i<CHART_HDIV_LINES; i++)
			{
				cur_dBdiv_val = cur_dBdiv_val - temp_i;
				reflev_watt_unit_process(cur_dBdiv_val,itoa, &dBdiv_unit_flag);
				lv_label_set_text(scale_lab[i],itoa);
				switch(dBdiv_unit_flag)
				{
					case 0:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"m"); break;
					case 1:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"μ"); break;
					case 2:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"n"); break;
					case 3:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"p"); break;
					case 4:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"f"); break;
					case 5:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"W"); break;
					case 6:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"k"); break;
					case 7:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"M"); break;
					case 8:lv_label_ins_text(scale_lab[i],LV_LABEL_POS_LAST,"G"); break;
					default:break;
				}
			}
		}
	}

	lv_chart_get_div_obj(spec_chart,scale_lab);

	if(spec_unit == SPEC_VOLT)
	{
		lv_coord_t temp_range_max;
		switch(reflev_volt_unit_flag)
		{
			case 0:lv_chart_set_range(spec_chart, 0, spec_reflev_dis/1000000); break;
			case 1:lv_chart_set_range(spec_chart, 0, spec_reflev_dis/1000); break;
			case 2:lv_chart_set_range(spec_chart, 0, spec_reflev_dis); break;
			case 3:	temp_range_max = spec_reflev_dis*1000;
					if(temp_range_max < 1)
						temp_range_max = 1;
					lv_chart_set_range(spec_chart, 0, temp_range_max); break;
			case 4:lv_chart_set_range(spec_chart, 0, spec_reflev_dis / 1000000000); break;
			default:break;
		}
	}
	else if(spec_unit == SPEC_WATT)
	{
		lv_coord_t temp_range_max;
		switch(reflev_watt_unit_flag)
		{
			case 0:lv_chart_set_range(spec_chart, 0, spec_reflev_dis); break;
			case 1:lv_chart_set_range(spec_chart, 0, spec_reflev_dis*1000); break;
			case 2:lv_chart_set_range(spec_chart, 0, spec_reflev_dis*1000000); break;
			case 3:lv_chart_set_range(spec_chart, 0, spec_reflev_dis*1000000000); break;
			case 4:	temp_range_max = spec_reflev_dis*1000000000000;
					if(temp_range_max < 1)
						temp_range_max = 1;
					lv_chart_set_range(spec_chart, 0, temp_range_max); break;
			case 5:lv_chart_set_range(spec_chart, 0, spec_reflev_dis/1000); break;	//W
			case 6:lv_chart_set_range(spec_chart, 0, spec_reflev_dis/1000000); break;	//kW
			case 7:lv_chart_set_range(spec_chart, 0, spec_reflev_dis/1000000000); break;	//MW
			case 8:lv_chart_set_range(spec_chart, 0, spec_reflev_dis/1000000000000); break;	//GW
			default:break;
		}
	}
	else
	{
		lv_chart_set_range(spec_chart, spec_reflev_dis - spec_dBdiv*(CHART_HDIV_LINES + 1), spec_reflev_dis);
	}

	spec_peak_threshold_and_line_update();
	spec_trigger_and_line_update();
}

/**
 * @brief fresh display scale ruler
 * @param Ref:Reference level
 * @param dB_per_div: dB/div    1/2/5/10/20
 * @param obj_parent:parent object
 */
static void spec_dis_scale_ruler(float Ref,float dB_per_div)
{
	int i;
	float temp_f;
	char itoa[7];

	temp_f = Ref - dB_per_div;
	sprintf(itoa,"%.0f",temp_f);
	lv_label_set_text(scale_lab[0],itoa);

	for(i=1; i<CHART_HDIV_LINES; i++)
	{
		temp_f = temp_f - dB_per_div;
		sprintf(itoa,"%.0f",temp_f);
		lv_label_set_text(scale_lab[i],itoa);
	}
}

/**
 * @brief add a marker(hollow triangle)
 * @param xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 */
static void spec_add_hollow_marker(lv_point_t xy)
{
	uint8_t temp_px;
	if(marker_cnt > 3)
	{
		return;
	}

	// init display a marker label "1",...
	spec_mk_lab[marker_cnt] = lv_label_create(spec_chart,NULL);
	lv_style_copy(&style_marker_lab[marker_cnt], &lv_style_plain);
	switch(marker_cnt)
	{
		case 0:	style_marker_lab[marker_cnt].text.color = LV_COLOR_MRK1; break;	//marker1 color
		case 1:	style_marker_lab[marker_cnt].text.color = LV_COLOR_MRK2;	break; //marker2 color
		case 2:	style_marker_lab[marker_cnt].text.color = LV_COLOR_MRK3;	break; //marker3 color
		case 3:	style_marker_lab[marker_cnt].text.color = LV_COLOR_MRK4;	break; //marker4 color
		default:break;	//marker1 color
	}
	style_marker_lab[marker_cnt].text.font = &lv_font16;
//	style_marker_lab[marker_cnt].text.font = &arial_18;
	style_marker_lab[marker_cnt].text.letter_space = 1;
	style_marker_lab[marker_cnt].text.line_space = 1;
	lv_obj_set_style(spec_mk_lab[marker_cnt], &style_marker_lab[marker_cnt]);

	sprintf(spec_mk_lab_text[marker_cnt],"%d",marker_cnt+1);

	lv_label_set_text(spec_mk_lab[marker_cnt],spec_mk_lab_text[marker_cnt]);

	if(xy.y > 18)
	{
		xy.y = xy.y - 2;
		lv_obj_set_pos(spec_mk_lab[marker_cnt],xy.x-3,xy.y - 13 - SPEC_MK_HEIGHT_PX);	//lab:'1','2',...

		if(marker_points[marker_cnt] == NULL)
		{
			marker_points[marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t)*4);//lv_point_t = 4 points,hollow triangle, because it isn't repeat malloc,no free.
			marker_points_fill[marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t)*17);//lv_point_t = 17 points,solid triangle,because it isn't repeat malloc,no free.
		}
//		// init draw a holow triangle, down triangle
//		marker_points[marker_cnt][0].x = xy.x-SPEC_MK_WIDTH_PX;
//		marker_points[marker_cnt][0].y = xy.y-SPEC_MK_HEIGHT_PX;
//		marker_points[marker_cnt][1].x = xy.x;
//		marker_points[marker_cnt][1].y = xy.y;
//		marker_points[marker_cnt][2].x = xy.x+SPEC_MK_WIDTH_PX;
//		marker_points[marker_cnt][2].y = xy.y-SPEC_MK_HEIGHT_PX;
//		marker_points[marker_cnt][3].x = xy.x-SPEC_MK_WIDTH_PX;
//		marker_points[marker_cnt][3].y = xy.y-SPEC_MK_HEIGHT_PX;
		// init draw a solid triangle, down triangle
		for(temp_px=0; temp_px<SPEC_MK_HEIGHT_PX; temp_px++)
		{
			// initial triangle coordinate, down triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			marker_points_fill[marker_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_WIDTH_PX - temp_px);
			marker_points_fill[marker_cnt][temp_px*2+0].y = xy.y-(SPEC_MK_HEIGHT_PX - temp_px);
			marker_points_fill[marker_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_WIDTH_PX - temp_px);
			marker_points_fill[marker_cnt][temp_px*2+1].y = xy.y-(SPEC_MK_HEIGHT_PX - temp_px);
		}
		marker_points_fill[marker_cnt][16].x = xy.x;
		marker_points_fill[marker_cnt][16].y = xy.y;
	}
	else
	{
		xy.y = xy.y + 2;
		lv_obj_set_pos(spec_mk_lab[marker_cnt],xy.x-3,xy.y + SPEC_MK_HEIGHT_PX);	//lab:'1','2',...

		if(marker_points[marker_cnt] == NULL)
		{
			marker_points[marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t)*4);//lv_point_t = 4 points,hollow triangle
			marker_points_fill[marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t)*17);//lv_point_t = 12 points,solid triangle
		}
		// init draw a holow triangle,up triangle
//		marker_points[marker_cnt][0].x = xy.x-SPEC_MK_WIDTH_PX;
//		marker_points[marker_cnt][0].y = xy.y+SPEC_MK_HEIGHT_PX;
//		marker_points[marker_cnt][1].x = xy.x;
//		marker_points[marker_cnt][1].y = xy.y;
//		marker_points[marker_cnt][2].x = xy.x+SPEC_MK_WIDTH_PX;
//		marker_points[marker_cnt][2].y = xy.y+SPEC_MK_HEIGHT_PX;
//		marker_points[marker_cnt][3].x = xy.x-SPEC_MK_WIDTH_PX;
//		marker_points[marker_cnt][3].y = xy.y+SPEC_MK_HEIGHT_PX;
		// init draw a solid triangle, down triangle
		for(temp_px=0; temp_px<SPEC_MK_HEIGHT_PX; temp_px++)
		{
			// initial triangle coordinate ,up triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			marker_points_fill[marker_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_WIDTH_PX - temp_px);
			marker_points_fill[marker_cnt][temp_px*2+0].y = xy.y+(SPEC_MK_HEIGHT_PX - temp_px);
			marker_points_fill[marker_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_WIDTH_PX - temp_px);
			marker_points_fill[marker_cnt][temp_px*2+1].y = xy.y+(SPEC_MK_HEIGHT_PX - temp_px);
		}
		marker_points_fill[marker_cnt][16].x = xy.x;
		marker_points_fill[marker_cnt][16].y = xy.y;
	}

	spec_marker[marker_cnt] = lv_line_create(spec_chart,NULL);

	lv_style_copy(&style_marker[marker_cnt], &lv_style_plain);
	switch(marker_cnt)
	{
		case 0:	style_marker[marker_cnt].line.color = LV_COLOR_MRK1; break;	//marker1 color
		case 1:	style_marker[marker_cnt].line.color = LV_COLOR_MRK2;	break; //marker2 color
		case 2:	style_marker[marker_cnt].line.color = LV_COLOR_MRK3;	break; //marker3 color
		case 3:	style_marker[marker_cnt].line.color = LV_COLOR_MRK4;	break; //marker4 color
		default:break;	//marker1 color
	}
	style_marker[marker_cnt].line.width = 1;
	lv_obj_set_style(spec_marker[marker_cnt], &style_marker[marker_cnt]);
	// draw hollow triangle
//	lv_line_set_points(spec_marker[marker_cnt], marker_points[marker_cnt], 4);
	// draw solid triangle
	lv_line_set_points(spec_marker[marker_cnt], marker_points_fill[marker_cnt], 17);
}
/**
 * @brief 	display a marker on the coordinate(hollow triangle)
 * @param 	xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 * @param	mx_cnt:which one the marker
 */
static void spec_dis_hollow_marker(lv_point_t xy,uint8_t mx_cnt)
{
	if(marker_cnt > 3)
	{
		return;
	}
	xy.y = get_coordt_y(spec_chart,p_mrk_plot_array[mx_cnt]->amp[xy.x<<1]);
//	debug("xy.y=%d\n",xy.y);

	if(xy.y > 18)
	{
		xy.y = xy.y - 2;
		lv_obj_set_pos(spec_mk_lab[mx_cnt], xy.x-3, xy.y - 13 - SPEC_MK_HEIGHT_PX);	//lab:'1','2',...
		// initial hollow triangle coordinate
		marker_points[mx_cnt][0].x = xy.x-SPEC_MK_WIDTH_PX;
		marker_points[mx_cnt][0].y = xy.y-SPEC_MK_HEIGHT_PX;
		marker_points[mx_cnt][1].x = xy.x;
		marker_points[mx_cnt][1].y = xy.y;
		marker_points[mx_cnt][2].x = xy.x+SPEC_MK_WIDTH_PX;
		marker_points[mx_cnt][2].y = xy.y-SPEC_MK_HEIGHT_PX;
		marker_points[mx_cnt][3].x = xy.x-SPEC_MK_WIDTH_PX;
		marker_points[mx_cnt][3].y = xy.y-SPEC_MK_HEIGHT_PX;
	}
	else
	{
		xy.y = xy.y + 2;
		lv_obj_set_pos(spec_mk_lab[mx_cnt], xy.x-3, xy.y + SPEC_MK_HEIGHT_PX);	//lab:'1','2',...
		// initial hollow triangle coordinate
		marker_points[mx_cnt][0].x = xy.x-SPEC_MK_WIDTH_PX;
		marker_points[mx_cnt][0].y = xy.y+SPEC_MK_HEIGHT_PX;
		marker_points[mx_cnt][1].x = xy.x;
		marker_points[mx_cnt][1].y = xy.y;
		marker_points[mx_cnt][2].x = xy.x+SPEC_MK_WIDTH_PX;
		marker_points[mx_cnt][2].y = xy.y+SPEC_MK_HEIGHT_PX;
		marker_points[mx_cnt][3].x = xy.x-SPEC_MK_WIDTH_PX;
		marker_points[mx_cnt][3].y = xy.y+SPEC_MK_HEIGHT_PX;
	}
	// draw triangle
	lv_line_set_points(spec_marker[mx_cnt], marker_points[mx_cnt], 4);
}
/**
 * @brief 	display a solid marker on the coordinate(fill triangle)
 * @param 	xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 * @param	mx_cnt:which one the marker
 */
static void spec_dis_solid_marker(lv_point_t xy, uint8_t mx_cnt)
{
	if(marker_cnt > 3)
	{
		return;
	}
	xy.y = get_coordt_y(spec_chart,p_mrk_plot_array[mx_cnt]->amp[xy.x<<1]);
//	debug("xy.y=%d\n",xy.y);
	uint8_t temp_px;
	if(xy.y > 18)
	{
		xy.y = xy.y - 2;
		lv_obj_set_pos(spec_mk_lab[mx_cnt], xy.x-3, xy.y - 13 - SPEC_MK_HEIGHT_PX);	//lab:'1','2',...

		for(temp_px=0; temp_px<SPEC_MK_HEIGHT_PX; temp_px++)
		{
			// initial triangle coordinate, down triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			marker_points_fill[mx_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_WIDTH_PX - temp_px);
			marker_points_fill[mx_cnt][temp_px*2+0].y = xy.y-(SPEC_MK_HEIGHT_PX - temp_px);
			marker_points_fill[mx_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_WIDTH_PX - temp_px);
			marker_points_fill[mx_cnt][temp_px*2+1].y = xy.y-(SPEC_MK_HEIGHT_PX - temp_px);
		}
		marker_points_fill[mx_cnt][16].x = xy.x;
		marker_points_fill[mx_cnt][16].y = xy.y;
		// draw triangle
		lv_line_set_points(spec_marker[mx_cnt], marker_points_fill[mx_cnt], 17);
	}
	else
	{
		xy.y = xy.y + 2;
		lv_obj_set_pos(spec_mk_lab[mx_cnt], xy.x-3, xy.y + SPEC_MK_HEIGHT_PX);	//lab:'1','2',...
		for(temp_px=0; temp_px<SPEC_MK_HEIGHT_PX; temp_px++)
		{
			// initial triangle coordinate ,up triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			marker_points_fill[mx_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_WIDTH_PX - temp_px);
			marker_points_fill[mx_cnt][temp_px*2+0].y = xy.y+(SPEC_MK_HEIGHT_PX - temp_px);
			marker_points_fill[mx_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_WIDTH_PX - temp_px);
			marker_points_fill[mx_cnt][temp_px*2+1].y = xy.y+(SPEC_MK_HEIGHT_PX - temp_px);
		}
		marker_points_fill[mx_cnt][16].x = xy.x;
		marker_points_fill[mx_cnt][16].y = xy.y;
		// draw triangle
		lv_line_set_points(spec_marker[mx_cnt], marker_points_fill[mx_cnt], 17);
	}
}
/**
 * @brief  initial current marker delta lab symbol
 */
static void refresh_mrk_delta_symbol(void);
static void init_mrk_delta_symbol(void)
{
#ifdef MARKER_DELTA_SYMBOL
	for(uint8_t i=0; i<4; i++)
	{
		if(spec_mrk_delta_lab[i] == NULL)
		{
			uint8_t mrk_t = i;
			spec_mrk_delta_lab[mrk_t] = lv_label_create(spec_chart, NULL);
			debug("create delta symbol\n");
			lv_style_copy(&style_mrk_delta_sym[mrk_t], &lv_style_plain);
			style_mrk_delta_sym[mrk_t].text.font = &lv_font_dejavu_20;
			switch(mrk_t)
			{
				case 0:	style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK1; break;
				case 1:	style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK2; break;
				case 2:	style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK3; break;
				case 3:	style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK4; break;
				default: break;
			}
			lv_obj_set_style(spec_mrk_delta_lab[mrk_t], &style_mrk_delta_sym[mrk_t]);
			lv_obj_set_pos(spec_mrk_delta_lab[mrk_t], SPEC_MRK_DELTA_POS_X, (i)*24  + SPEC_MRK_POS_Y_OFFSET + SPEC_MRK_DELTA_POS_Y_OFFSET);
			lv_label_set_text(spec_mrk_delta_lab[mrk_t], SYMBOL_VIDEO);
		}
	}
#endif
	refresh_mrk_delta_symbol();
}
/**
 * @brief  refresh current marker delta lab symbol
 */
static void refresh_mrk_delta_symbol(void)
{
#ifdef MARKER_DELTA_SYMBOL
	uint8_t i;
	for(i=0; i<4; i++)
	{
		if(mrk_onoff[i] == ON && spec_mrk_delta_enable[i] == false && (spec_mrk_delta_enable[0] == true || spec_mrk_delta_enable[1] == true || spec_mrk_delta_enable[2] == true || spec_mrk_delta_enable[3] == true))	//spec_mrk_delta_lab[i] != NULL
		{
			lv_obj_set_hidden(spec_mrk_delta_lab[i],spec_mrk_delta_enable[i]);
			lv_obj_set_pos(spec_mrk_delta_lab[i], SPEC_MRK_DELTA_POS_X, lv_obj_get_y(spec_mrkx_lab[i]) + SPEC_MRK_DELTA_POS_Y_OFFSET);
			lv_label_set_text(spec_mrk_delta_lab[i], SYMBOL_VIDEO);
		}
		else
		{
			if(spec_mrk_delta_lab[i] != NULL)
				lv_obj_set_hidden(spec_mrk_delta_lab[i],true);
		}
	}
#endif
}
/**
 * @brief  delete current marker delta lab symbol
 */
//static void delete_mrk_delta_symbol(uint8_t mrk_x)
//{
//#ifdef MARKER_DELTA_SYMBOL
//	if(spec_mrk_delta_mode == true)
//	{
//		if(mrk_x > 0 && spec_mrk_delta_lab[mrk_x-1] != NULL)
//		{
//			lv_obj_del(spec_mrk_delta_lab[mrk_x - 1]);
//			spec_mrk_delta_lab[mrk_x - 1] = NULL;
//		}
//	}
//#endif
//}
/**
 * @brief  initial current marker arrow lab symbol
 * @param
 */
static void init_mrkx_arrow_lab(uint8_t mrk_x)
{
//	if(mrk_onoff[0] == OFF && mrk_onoff[1] == OFF && mrk_onoff[2] == OFF && mrk_onoff[3] == OFF)
	if(spec_mrkx_arrow_lab == NULL)
	{
		spec_mrkx_arrow_lab = lv_label_create(spec_chart, NULL);
	}
	else
	{
		lv_obj_set_hidden(spec_mrkx_arrow_lab, false);
	}

	lv_obj_set_style(spec_mrkx_arrow_lab, &style_Mx_lab[mrk_x]);
	lv_obj_set_pos(spec_mrkx_arrow_lab,SPEC_MRK_ARROW_POS_X,lv_obj_get_y(spec_mrkx_lab[mrk_x]) + SPEC_MRK_ARROW_POS_Y_OFFSET);
	lv_label_set_text(spec_mrkx_arrow_lab, "*");
}

/**
 * @brief  move current marker arrow lab symbol
 * @param
 */
static void move_mrkx_arrow_lab(void)
{
	if(lv_obj_get_hidden(spec_mrkx_arrow_lab) == true)
	{
		lv_obj_set_hidden(spec_mrkx_arrow_lab,false);
	}
	lv_obj_set_style(spec_mrkx_arrow_lab, &style_Mx_lab[marker_cnt]);
	lv_obj_set_pos(spec_mrkx_arrow_lab,SPEC_MRK_ARROW_POS_X,lv_obj_get_y(spec_mrkx_lab[marker_cnt]) + SPEC_MRK_ARROW_POS_Y_OFFSET);
	add_hotkey_status_display(ta_mrkx[marker_cnt],&style_ta_mrkx[marker_cnt]);
}
/**
 * @brief  hidden current marker arrow lab symbol
 * @param
 */
static void hidden_mrkx_arrow_lab(void)
{
	lv_obj_set_hidden(spec_mrkx_arrow_lab,true);
}

static void update_mrkx_amp_and_unit(uint8_t mrk_x,float amp)
{
	char str_mrk_amp[11];	//[7]='\0'
	uint8_t unit_flag;
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV || spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
	{
		sprintf(str_mrk_amp,"%7.2f",amp);
	}
	else	//SPEC_VOLT || SPEC_WATT
	{
		if(spec_unit == SPEC_VOLT)
		{
			float amp_nV;
			switch(reflev_volt_unit_flag)
			{
				case 0:	amp_nV = amp * 1000000000;break;		//1V
				case 1:	amp_nV = amp * 1000000;break;
				case 2:	amp_nV = amp * 1000;break;
				case 3:	amp_nV = amp * 1;break;	//1nV
				case 4:	amp_nV = amp * 1000000000000;break;		//1kV
				default:break;
			}
			if(amp_nV >= 1000000000000 || amp_nV <= -1000000000000)	// amp > 1kV,delta mode: -/+
			{
				sprintf(str_mrk_amp,"%7.1f",amp_nV/1000000000000);
				unit_flag = 4;
			}
			else if(amp_nV >= 100000000000 || amp_nV <= -100000000000)	// amp > 100V,delta mode: -/+
			{
				sprintf(str_mrk_amp,"%7.1f",amp_nV/1000000000);
				unit_flag = 0;
			}
			else if(amp_nV >= 10000000000 || amp_nV <= -10000000000)	// amp > 10V,delta mode: -/+
			{
				sprintf(str_mrk_amp,"%7.2f",amp_nV/1000000000);
				unit_flag = 0;
			}
			else if(amp_nV >= 1000000000 || amp_nV <= -1000000000)	// amp > 1V,delta mode: -/+
			{
				sprintf(str_mrk_amp,"%7.3f",amp_nV/1000000000);
				unit_flag = 0;
			}
			else if(amp_nV >= 100000000 || amp_nV <= -100000000)	// amp > 100mV,delta mode: -/+
			{
				sprintf(str_mrk_amp,"%7.1f",amp_nV/1000000);
				unit_flag = 1;
			}
			else if(amp_nV >= 10000000 || amp_nV <= -10000000)	// amp > 10mV,delta mode: -/+
			{
				sprintf(str_mrk_amp,"%7.2f",amp_nV/1000000);
				unit_flag = 1;
			}
			else if(amp_nV >= 1000000 || amp_nV <= -1000000)	// amp > 1mV,delta mode: -/+
			{
				sprintf(str_mrk_amp,"%7.3f",amp_nV/1000000);
				unit_flag = 1;
			}
			else if(amp_nV >= 100000 || amp_nV <= -100000)	// amp > 100uV
			{
				sprintf(str_mrk_amp,"%7.1f",amp_nV/1000);
				unit_flag = 2;
			}
			else if(amp_nV >= 1000  || amp_nV <= -1000)	// amp > 1uV
			{
				sprintf(str_mrk_amp,"%7.2f",amp_nV/1000);
				unit_flag = 2;
			}
			else if(amp_nV >= 100  || amp_nV <= -100)	// amp > 100nV
			{
				sprintf(str_mrk_amp,"%7.1f",amp_nV);
				unit_flag = 3;
			}
			else				// amp > 1nV
			{
				sprintf(str_mrk_amp,"%7.2f",amp_nV);
				unit_flag = 3;
			}
		}
		else
		{
			float amp_fw;
			switch(reflev_watt_unit_flag)
			{
				case 0:	amp_fw = amp * 1000000000000;break;		//1mW = 1000000000000fW
				case 1:	amp_fw = amp * 1000000000;break;
				case 2:	amp_fw = amp * 1000000;break;
				case 3:	amp_fw = amp * 1000;break;
				case 4:	amp_fw = amp * 1;break;
				case 5:	amp_fw = amp * 1000000000000000;break;	//W
				case 6:	amp_fw = amp * 1000000000000000000;break;	//kW
				case 7:	amp_fw = amp * 1000000000000000000000.0;break;	//MW	:integer constant is too large for its type,so + .0
				case 8:	amp_fw = amp * 1000000000000000000000000.0;break;	//GW	:integer constant is too large for its type,so + .0
				default:break;
			}
			float amp_w = amp_fw / 1000000000000000;	//:integer constant is too large for its type,so add temp amp_w
			if(amp_w/1000000000 > 1 || amp_w/1000000000 < -1)	//> 1GW;delta :-/+GW
			{
				sprintf(str_mrk_amp,"%7.1f",amp_w / 1000000000);
				unit_flag = 8;
			}
			else if(amp_w/1000000 > 1 || amp_w/1000000 < -1)	//> 1MW;delta :-/+MW
			{
				sprintf(str_mrk_amp,"%7.1f",amp_w / 1000000);
				unit_flag = 7;
			}
			else if(amp_w/1000 > 1 || amp_w/1000 < -1)	//> 1kW;delta :-/+kW
			{
				sprintf(str_mrk_amp,"%7.1f",amp_w / 1000);
				unit_flag = 6;
			}
			else if(amp_fw/1000000000000000 > 1 || amp_fw/1000000000000000 < -1)	//> 1W;delta :-/+W
			{
				sprintf(str_mrk_amp,"%7.1f",amp_fw / 1000000000000000);
				unit_flag = 5;
			}
			else if(amp_fw/1000000000000 > 1 || amp_fw/1000000000000 < -1)	//> 1mW;delta :-/+mW
			{
				sprintf(str_mrk_amp,"%7.2f",amp_fw / 1000000000000);
				unit_flag = 0;
			}
			else if(amp_fw/1000000000 > 1 || amp_fw/1000000000 < -1)	//> 1uW
			{
				sprintf(str_mrk_amp,"%7.2f",amp_fw / 1000000000);
				unit_flag = 1;
			}
			else if(amp_fw / 1000000 > 1 || amp_fw/1000000 < -1)	//> 1nW
			{
				sprintf(str_mrk_amp,"%7.2f",amp_fw / 1000000);
				unit_flag = 2;
			}
			else if(amp_fw / 1000 > 1 || amp_fw/1000 < -1)	//> 1pW
			{
				sprintf(str_mrk_amp,"%7.2f",amp_fw / 1000);
				unit_flag = 3;
			}
			else	//> 1fW
			{
				sprintf(str_mrk_amp,"%7.2f",amp_fw);
				unit_flag = 4;
			}
		}
	}
	lv_label_set_text(spec_mrkx_amp_lab[mrk_x], str_mrk_amp);

	if(spec_mrk_delta_enable[mrk_x] == true || (spec_mrk_delta_enable[0] == false && spec_mrk_delta_enable[1] == false && spec_mrk_delta_enable[2] == false && spec_mrk_delta_enable[3] == false))	//ref mx || have not delta
	{
		switch(spec_unit)
		{
			case SPEC_dBm:	lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "dBm"); break;
			case SPEC_dBuV:	lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "dBμV"); break;
			case SPEC_dBuA: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "dBμA"); break;
			case SPEC_dBuV_m:	lv_label_set_text(spec_mrkx_dBm_lab[mrk_x],"dBμV/m"); break;
			case SPEC_dBW_mm:	lv_label_set_text(spec_mrkx_dBm_lab[mrk_x],"dBW/m²"); break;
			case SPEC_VOLT:
				switch(unit_flag)
				{
					case 0: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], " V"); break;
					case 1: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "mV"); break;
					case 2: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "μV"); break;
					case 3: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "nV"); break;
					case 4: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "kV"); break;
					default:break;
				}break;
			case SPEC_WATT:
				switch(unit_flag)
				{
					case 0: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "mW"); break;
					case 1: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "μW"); break;
					case 2: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "nW"); break;
					case 3: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "pW"); break;
					case 4: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "fW"); break;
					case 5: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "W"); break;
					case 6: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "kW"); break;
					case 7: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "MW"); break;
					case 8: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "GW"); break;
					default:break;
				}break;
			default: break;
		}
	}
	else
	{
		if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV || spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
		{
			lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "dB");
		}
		else if(spec_unit == SPEC_VOLT)
		{
			switch(unit_flag)
			{
				case 0: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], " V"); break;
				case 1: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "mV"); break;
				case 2: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "μV"); break;
				case 3: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "nV"); break;
				case 4: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "kV"); break;
				default:break;
			}
		}
		else
		{
			switch(unit_flag)
			{
				case 0: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "mW"); break;
				case 1: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "μW"); break;
				case 2: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "nW"); break;
				case 3: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "pW"); break;
				case 4: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "fW"); break;
				case 5: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "W"); break;
				case 6: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "kW"); break;
				case 7: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "MW"); break;
				case 8: lv_label_set_text(spec_mrkx_dBm_lab[mrk_x], "GW"); break;
				default:break;
			}
		}

	}
}
/**
 * @brief  initial marker x lab
 * @param
 */
static void init_mrkx_lab(uint8_t mrk_x)
{
	uint8_t i,j=0;
//	char str_mrk_amp[8];	//[7]='\0'
	spec_mrkx_lab[mrk_x] = lv_label_create(spec_chart, NULL);
	spec_mrkx_Hz_lab[mrk_x] = lv_label_create(spec_chart, NULL);
	spec_mrkx_amp_lab[mrk_x] = lv_label_create(spec_chart, NULL);
	spec_mrkx_dBm_lab[mrk_x] = lv_label_create(spec_chart, NULL);

	for(i=0; i<4; i++)
	{
		lv_style_copy(&style_Mx_lab[i], &lv_style_plain);
		style_Mx_lab[i].text.font = &kcfont24equaldgt;	//kcfont24_genp,arial_18
		style_Mx_lab[i].text.letter_space = 1;
		style_Mx_lab[i].text.line_space = 1;
		switch(i)
		{
			case 0:	style_Mx_lab[i].text.color = LV_COLOR_MRK1;	break;
			case 1:	style_Mx_lab[i].text.color = LV_COLOR_MRK2;	break;
			case 2:	style_Mx_lab[i].text.color = LV_COLOR_MRK3;break;
			case 3:	style_Mx_lab[i].text.color = LV_COLOR_MRK4;	break;
			default:break;
		}
	}
	lv_obj_set_style(spec_mrkx_lab[mrk_x], &style_Mx_lab[mrk_x]);
	lv_obj_set_style(spec_mrkx_Hz_lab[mrk_x], &style_Mx_lab[mrk_x]);
	lv_obj_set_style(spec_mrkx_amp_lab[mrk_x], &style_Mx_lab[mrk_x]);
	lv_obj_set_style(spec_mrkx_dBm_lab[mrk_x], &style_Mx_lab[mrk_x]);

	for(i=0; i<4; i++)
	{
		if(mrk_onoff[i] == ON)
		{
			lv_obj_set_pos(spec_mrkx_lab[i],SPEC_MRK_MX_POS_X, j*24 + SPEC_MRK_POS_Y_OFFSET);	//marker coordinate set
			lv_obj_set_pos(spec_mrkx_Hz_lab[i],SPEC_MRK_HZ_POS_X, j*24 + SPEC_MRK_POS_Y_OFFSET);
			lv_obj_set_pos(spec_mrkx_amp_lab[i],SPEC_MRK_AMP_POS_X, j*24 + SPEC_MRK_POS_Y_OFFSET);
			lv_obj_set_pos(spec_mrkx_dBm_lab[i],SPEC_MRK_DBM_POS_X, j*24 + SPEC_MRK_POS_Y_OFFSET);
			j++;
		}
	}
	switch(mrk_x)
	{
		case 0:	lv_label_set_text(spec_mrkx_lab[mrk_x], "M1");	break;
		case 1:	lv_label_set_text(spec_mrkx_lab[mrk_x], "M2");	break;
		case 2:	lv_label_set_text(spec_mrkx_lab[mrk_x], "M3");	break;
		case 3:	lv_label_set_text(spec_mrkx_lab[mrk_x], "M4");	break;
		default:break;
	}
	lv_label_set_text(spec_mrkx_Hz_lab[mrk_x], "Hz");
	update_mrkx_amp_and_unit(mrk_x, p_mrk_plot_array[mrk_x]->amp[((mrk_x+1)*30)<<1]);
}

/**
 * @brief  update marker x lab
 * @param
 */
static void update_mrkx_unit_lab(void)
{
	uint8_t i;
	for(i=0; i<4; i++)
	{
		if(mrk_onoff[i] == ON)
		{
			if(spec_mrk_delta_enable[i] == true || (spec_mrk_delta_enable[0] == false && spec_mrk_delta_enable[1] == false && spec_mrk_delta_enable[2] == false && spec_mrk_delta_enable[3] == false))	//ref mx || have not delta
			{
				switch(spec_unit)
				{
					case SPEC_dBm:	lv_label_set_text(spec_mrkx_dBm_lab[i], "dBm"); break;
					case SPEC_dBuV:	lv_label_set_text(spec_mrkx_dBm_lab[i], "dBμV"); break;
					case SPEC_dBuA: lv_label_set_text(spec_mrkx_dBm_lab[i], "dBμA"); break;
					case SPEC_dBuV_m:	lv_label_set_text(spec_mrkx_dBm_lab[i],"dBμV/m"); break;
					case SPEC_dBW_mm:	lv_label_set_text(spec_mrkx_dBm_lab[i],"dBW/m²"); break;
					case SPEC_VOLT: lv_label_set_text(spec_mrkx_dBm_lab[i], "μV"); break;
					case SPEC_WATT: lv_label_set_text(spec_mrkx_dBm_lab[i], "mW"); break;
					default: break;
				}
			}
			else
				lv_label_set_text(spec_mrkx_dBm_lab[i], "dB");
		}
	}
}

static void spec_edit_obj_name_background_color(bool invert_color,lv_obj_t * cur_lab)
{
	if(cur_lab == NULL)
	{
		debug("cur_lab== NULL\n");
		return;
	}
	if(invert_color == true)
		lv_label_set_style(cur_lab, &style_select_edit_obj);
	else
		lv_label_set_style(cur_lab, &style_unselect_edit_obj);

}
void spec_init_edit_obj_bg_color(void)
{
	cancel_hotkey_status_display();
	spec_edit_obj_name_background_color(true,spec_edit_obj_array[spec_edit_obj_cnt]);
	lab_name_current = spec_edit_obj_array[spec_edit_obj_cnt];
	spec_edit_obj_can_type = false;
	spec_switch_edit_obj_enable(true);
	switch(spec_edit_obj_cnt)
	{
		case 0:	spec_edit_flag = 3; break;
		case 1:	spec_edit_flag = 5; break;
		case 2:	spec_edit_flag = 7; break;
		case 3:	spec_edit_flag = 9; break;
		case 4:	spec_edit_flag = 27; break;
		default:break;
	}

}
void spec_sync_edit_obj_cnt(lv_obj_t * cur_obj)
{
	spec_edit_obj_name_background_color(false,spec_edit_obj_array[spec_edit_obj_cnt]);	//cancel lab background color
	if(cur_obj == ta_center)
	{
		spec_edit_obj_cnt = 0;
	}
	else if(cur_obj == ta_span)
	{
		spec_edit_obj_cnt = 1;
	}
	else if(cur_obj == lab_right_reflev_val)
	{
		spec_edit_obj_cnt = 2;
	}
	else if(cur_obj == lab_right_rbw_val)
	{
		spec_edit_obj_cnt = 3;
	}
	else if(cur_obj == lab_right_detection_val)
	{
		spec_edit_obj_cnt = 4;
	}
	else
	{
		spec_edit_obj_cnt_backup = spec_edit_obj_cnt;
	}

	if(cur_obj == ta_center || cur_obj == ta_span || cur_obj == lab_right_reflev_val || cur_obj == lab_right_rbw_val || cur_obj == lab_right_detection_val)
	{
		spec_edit_obj_name_background_color(true,spec_edit_obj_array[spec_edit_obj_cnt]);
	}
	spec_edit_obj_can_type = true;
	spec_switch_edit_obj_enable(false);

}
void spec_disable_switch_edit(void)
{
	spec_edit_obj_name_background_color(false,spec_edit_obj_array[spec_edit_obj_cnt]);
	spec_edit_obj_can_type = true;
	spec_switch_edit_obj_enable(false);
}
void spec_switch_addsub_and_type_true(void)
{
	spec_edit_obj_name_background_color(true,spec_edit_obj_array[spec_edit_obj_cnt]);
	spec_edit_obj_can_type = true;
	spec_switch_edit_obj_enable(true);
}
void spec_recovery_edit_bg_color(void)
{
	cancel_hotkey_status_display();
	spec_edit_obj_name_background_color(true,spec_edit_obj_array[spec_edit_obj_cnt]);
	spec_edit_obj_can_type = false;
	spec_switch_edit_obj_enable(true);
	switch(spec_edit_obj_cnt)
	{
		case 0:	spec_edit_flag = 3; break;
		case 1:	spec_edit_flag = 5; break;
		case 2:	spec_edit_flag = 7; break;
		case 3:	spec_edit_flag = 9; break;
		case 4:	spec_edit_flag = 27; break;
		default:break;
	}
}
void spec_switch_edit_obj_enable(bool en)
{
	spec_switch_edit_obj = en;
}
void spec_edit_obj_swtich_add(void)
{
	spec_edit_obj_can_type = false;
	spec_edit_obj_name_background_color(false,spec_edit_obj_array[spec_edit_obj_cnt]);
	if(spec_edit_obj_cnt == 4)
	{
		spec_edit_obj_cnt = 0;
	}
	else
	{
		spec_edit_obj_cnt ++;
	}
	spec_edit_obj_name_background_color(true,spec_edit_obj_array[spec_edit_obj_cnt]);
	cancel_hotkey_status_display();
	switch(spec_edit_obj_cnt)
	{
		case 0:	spec_edit_flag = 3; break;
		case 1:	spec_edit_flag = 5; break;
		case 2:	spec_edit_flag = 7; break;
		case 3:	spec_edit_flag = 9; break;
		case 4:	spec_edit_flag = 27; break;
		default:break;
	}
}

void spec_edit_obj_swtich_sub(void)
{
	spec_edit_obj_can_type = false;
	for(uint8_t i =0; i<5; i++)
	{
		spec_edit_obj_name_background_color(false,spec_edit_obj_array[i]);
	}
	if(spec_edit_obj_cnt == 0)
	{
		spec_edit_obj_cnt = 4;
	}
	else
	{
		spec_edit_obj_cnt --;
	}
	spec_edit_obj_name_background_color(true,spec_edit_obj_array[spec_edit_obj_cnt]);
	cancel_hotkey_status_display();
	switch(spec_edit_obj_cnt)
	{
		case 0:	spec_edit_flag = 3; break;
		case 1:	spec_edit_flag = 5; break;
		case 2:	spec_edit_flag = 7; break;
		case 3:	spec_edit_flag = 9; break;
		case 4:	spec_edit_flag = 27; break;
		default:break;
	}
}

void invert_edit_val_background_color(bool invert)
{
	if(invert == true)
	{
		switch(spec_edit_obj_cnt)
		{
			case 0	:	spec_rfcf_func(NULL); break;
			case 1	:	if(spec_cs_ss_flag == 0)
							spec_af_func(NULL);
						else
							spec_stop_enterInit();
						break;
			case 2	:	spec_lev_func(NULL); break;
			case 3	:	spec_rbw_manual_enterInit(); break;
			case 4	:	detect_manual_func(); break;
//			case 5	:	break;
			default:break;
		}
	}
	else
	{
		switch(spec_edit_obj_cnt)
		{
			case 0	:	lv_ta_set_style(ta_center,LV_TA_STYLE_BG, &style_ta_center); break;
			case 1	:	lv_ta_set_style(ta_span,LV_TA_STYLE_BG, &style_ta_span); break;
			case 2	:	lv_label_set_style(lab_right_reflev_val, &style_right_reflev_val); break;
			case 3	:	lv_label_set_style(lab_right_rbw_val, &style_right_rbw_val); break;
			case 4	:	lv_label_set_style(lab_right_detection_val, &style_right_detection_val); break;
			default:break;
		}
	}
}
void invert_edit_val_background_color_inchart(bool invert)
{
	if(invert == true)
	{
		switch(spec_edit_flag)
		{
			case 15	:	amp_refoffset_custom_func(); break;
			case 19	:	field_Gant_custom_func();	break;
			case 21	:	if(str_trig_video_Menu.background_color_index == 4)
							spec_trig_video_enterInit();
						else
							spec_trig_ifpower_enterInit();	break;
			case 23	:	spec_peak_freqgap_func();	break;
			case 29	:	spec_peakset_threshold_enterInit();	break;
			case 35	:	spec_peak_highoccuset_func();	break;
			case 37	:	spec_peak_lowoccuset_func();	break;
			case 39	:	spec_peak_startfreq_func();	break;
			case 41	:	spec_peak_spacefreq_func();	break;
			default:break;
		}
	}
	else
	{
//		switch(spec_edit_obj_cnt)
//		{
//			case 0	:	lv_ta_set_style(ta_center,LV_TA_STYLE_BG, &style_ta_center); break;
//			case 1	:	lv_ta_set_style(ta_span,LV_TA_STYLE_BG, &style_ta_span); break;
//			case 2	:	lv_label_set_style(lab_right_reflev_val, &style_right_reflev_val); break;
//			case 3	:	lv_label_set_style(lab_right_rbw_val, &style_right_rbw_val); break;
//			case 4	:	lv_label_set_style(lab_right_detection_val, &style_right_detection_val); break;
//			default:break;
//		}
	}
}

void init_lab_set_step(lv_obj_t * cur_lab,lv_style_t *cur_lab_style)
{
	if(cur_lab == NULL)
	{
		return;
	}
	strcpy(backup_text,lv_label_get_text(cur_lab));
	cur_lab_style->body.main_color = SPEC_COLOR_EDIT_BG;
	cur_lab_style->body.grad_color = SPEC_COLOR_EDIT_BG;
	cur_lab_style->text.color = SPEC_COLOR_EDIT_TEXT;
	debug("backup_text=%s\n",backup_text);
	lab_current = cur_lab;
	add_hotkey_status_display(cur_lab,cur_lab_style);
}
void into_lab_set_edit(lv_obj_t * cur_lab,lv_style_t *cur_lab_style)
{
	if(cur_lab == NULL)
	{
		return;
	}
	cur_lab_style->body.main_color = SPEC_COLOR_EDIT_BG;
	cur_lab_style->body.grad_color = SPEC_COLOR_EDIT_BG;
	cur_lab_style->text.color = SPEC_COLOR_EDIT_TEXT;
//	lv_label_set_body_draw(cur_lab,true);
	strcpy(backup_text,lv_label_get_text(cur_lab));
	debug("backup_text=%s\n",backup_text);
	lv_label_set_text(cur_lab,"");
	lab_current = cur_lab;
	spec_edit_numcnt = 0;
}
void exit_lab_set_step(lv_style_t *cur_lab_style)
{
	if(lab_current == NULL)	return;
	const char * a_setval = lv_label_get_text(lab_current);
	lv_label_set_text(lab_current,a_setval);
	cur_lab_style->body.main_color = LV_COLOR_BLACK;
	cur_lab_style->body.grad_color = LV_COLOR_BLACK;
	cur_lab_style->text.color = LV_COLOR_WHITE;
	lab_current = NULL;
}
void spec_lab_edit_cancel(lv_style_t *cur_lab_style)
{
	lv_label_set_text(lab_current,backup_text);
	cur_lab_style->body.main_color = LV_COLOR_BLACK;
	cur_lab_style->body.grad_color = LV_COLOR_BLACK;
	cur_lab_style->text.color = LV_COLOR_WHITE;
	lab_current = NULL;
	spec_edit_flag_clear();
}

/**
 * @brief  exit text area edit and exit reference level set
 * @param
 */
static int prev_reflev = -5000;
static void spec_reflev_limit(void)
{
	float temp_ref_dis_dB;
	float delta_range = spec_dBdiv*8;

	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV || spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
	{
		spec_reflev = spec_reflev_dis - spec_ref_offset_dB;

		if((spec_reflev - delta_range) < spec_reflev_limit_min)
		{
			spec_reflev = spec_reflev_limit_min + delta_range;
			spec_reflev_dis = spec_reflev + spec_ref_offset_dB;
		}
		else if(spec_reflev > spec_reflev_limit_max)
		{
			spec_reflev = spec_reflev_limit_max;
			spec_reflev_dis = spec_reflev + spec_ref_offset_dB;
		}
	}
//	else if(spec_unit == SPEC_dBuV_m || spec_unit == SPEC_dBW_mm)
//	{
//
//	}
	else if(spec_unit == SPEC_VOLT)
	{
		temp_ref_dis_dB = (20*log10(spec_reflev_dis) - 107 + 0);	//rounding
		spec_reflev = temp_ref_dis_dB - spec_ref_offset_dB;
		if((spec_reflev ) < -120)	//about 223.8nV
		{
			spec_reflev = -120;
			temp_ref_dis_dB = spec_reflev + spec_ref_offset_dB;
			spec_reflev_dis = pow(10,(temp_ref_dis_dB+107)/20);
		}
		else if(spec_reflev > spec_reflev_limit_max)
		{
			spec_reflev = spec_reflev_limit_max;
			temp_ref_dis_dB = spec_reflev + spec_ref_offset_dB;
			spec_reflev_dis = pow(10,(temp_ref_dis_dB+107)/20);
		}
	}
	else
	{
		temp_ref_dis_dB = (10*log10(spec_reflev_dis) + 0);	//rounding
		spec_reflev = temp_ref_dis_dB - spec_ref_offset_dB;
		if((spec_reflev ) < -120)	//about 1fW
		{
			spec_reflev = -120;
			temp_ref_dis_dB = spec_reflev + spec_ref_offset_dB;
			spec_reflev_dis = pow(10,(temp_ref_dis_dB)/10);
		}
		else if(spec_reflev > spec_reflev_limit_max)
		{
			spec_reflev = spec_reflev_limit_max;
			temp_ref_dis_dB = spec_reflev + spec_ref_offset_dB;
			spec_reflev_dis = pow(10,(temp_ref_dis_dB)/10);
		}
	}
}
static void spec_reflev_send_cal(void)	//dBxx convert to dBm or linear convert to dBm
{
	switch(spec_unit)
	{
		case SPEC_dBm: spec_reflev_send = spec_reflev;	break;
		case SPEC_dBuV: spec_reflev_send = spec_reflev - 107;	break;
		case SPEC_dBuA: spec_reflev_send = spec_reflev - 73;	break;
		case SPEC_dBuV_m: spec_reflev_send = spec_reflev - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB;	break;
		case SPEC_dBW_mm: spec_reflev_send = spec_reflev + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB;	break;
//		case SPEC_VOLT: spec_reflev_send = 20*log10(spec_reflev) - 47;	break;	//volt = "mV"
//		case SPEC_WATT: spec_reflev_send = 10*log10(spec_reflev);	break;	//watt = "mW"
		default: spec_reflev_send = spec_reflev; break;
	}
}
static void spec_reflev_return_cal_update(void)	//dBm convert to dBxx or dBm convert to linear
{
	float temp_dis_dB;
	spec_reflev_send = spec_ret_reflev_send;
	switch(spec_unit)
	{
		case SPEC_dBm:	spec_reflev_dis = spec_reflev_send + spec_ref_offset_dB; spec_reflev = spec_reflev_dis - spec_ref_offset_dB;	break;
		case SPEC_dBuV:	spec_reflev_dis = spec_reflev_send + 107 + spec_ref_offset_dB; spec_reflev = spec_reflev_dis - spec_ref_offset_dB;	break;
		case SPEC_dBuA:	spec_reflev_dis = spec_reflev_send +73 + spec_ref_offset_dB; spec_reflev = spec_reflev_dis - spec_ref_offset_dB;	break;
		case SPEC_dBuV_m: spec_reflev_dis = spec_reflev_send + spec_ref_offset_dB + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;
		case SPEC_dBW_mm: spec_reflev_dis = spec_reflev_send + spec_ref_offset_dB - 145.8 + 77.2 + 20*log10((double)spec_stop/1000000) - spec_GantdB;	break;
		case SPEC_VOLT:	{
							if(spec_ref_offset_dB > 0)
								spec_reflev_dis = pow(10,(spec_reflev_send+107)/20) * spec_ref_offset_volt;	//dBm to linear
							else
								spec_reflev_dis = pow(10,(spec_reflev_send+107)/20) / spec_ref_offset_volt;	//dBm to linear
							temp_dis_dB = 20*log10(spec_reflev_dis) - 107;//linear to dBm
							spec_reflev = temp_dis_dB - spec_ref_offset_dB;
						}; break;
		case SPEC_WATT:	{
							if(spec_ref_offset_dB > 0)
								spec_reflev_dis = pow(10,(spec_reflev_send)/10) * spec_ref_offset_watt;
							else
								spec_reflev_dis = pow(10,(spec_reflev_send)/10) / spec_ref_offset_watt;
							temp_dis_dB = 10*log10(spec_reflev_dis);//linear to dBm
							spec_reflev = temp_dis_dB - spec_ref_offset_dB;
						}break;
		default:break;
	}
//	spec_reflev = spec_reflev_dis - spec_ref_offset_dB;
	update_reflev_and_unit();
}
static void reflev_overflow_check_warning(void)
{
	if(get_spec_preamp_xxdB() == 3)
		statueBar_spec_warn_Set_real(&spec_warn_prompt, spec_cp_pre_amp_40dB[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
}
void exit_reflev_lab_set_text(uint8_t uint_dbm)
{
	if(lab_current == NULL)	return ;
	const char * a_setval = lv_label_get_text(lab_current);
	if(a_setval[0] == '.')
	{
		lv_label_ins_text(lab_current, 0, "0");
		a_setval = lv_label_get_text(lab_current);
	}
	uint8_t i = 0;
	while(a_setval[i] != '\0' )
	{
		if(a_setval[i] == '.' && a_setval[i+1] == '\0')
		{
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, "0");	//add char '0' if the tail is '.'
			break;
		}
		else
		{
			i++;
		}
	}
//	int cus_reflev = atoi(a_setval);
//	spec_reflev_dis = (float)cus_reflev;
	spec_reflev_dis =  atof(a_setval);

	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m ||spec_unit == SPEC_dBW_mm)
	{
		if(uint_dbm == 1)	//0:dBm;	1:-dBm
		{
			spec_reflev_dis = 0 - spec_reflev_dis;
		}
	}
	else if(spec_unit == SPEC_VOLT)	// default: 0:'mV';1:'V';2:'uV';
	{
		//order:1,linear(uV) to dBm;2,integer(dBm+0.5;3,dBm to linear(uV)
		switch(uint_dbm)
		{
			case 0: spec_reflev_dis = spec_reflev_dis * 1000; break;		//"mV"
			case 1: spec_reflev_dis = spec_reflev_dis * 1000000; break;	//"V"
			case 2: break;	//"uV"
			case 3: spec_reflev_dis = spec_reflev_dis / 1000;break;	//"nV"
			case 4: spec_reflev_dis = spec_reflev_dis * 1000000000;break;	//"kV"
			default:break;
		}
	}
	else
	{
		//order:1,linear(mW) to dBm;2,integer(dBm+0.5);3,dBm to linear(mW)
		switch(uint_dbm)
		{
			case 0:  break;	//"mW"
			case 1: spec_reflev_dis = spec_reflev_dis / 1000; break;	//"uW"
			case 2: spec_reflev_dis = spec_reflev_dis / 1000000; break;	//"nW"
			case 3: spec_reflev_dis = spec_reflev_dis / 1000000000; break;	//"pW"
			case 4: spec_reflev_dis = spec_reflev_dis / 1000000000000; break;	//"fW"
			case 5: spec_reflev_dis = spec_reflev_dis * 1000; break;	//"W"
			case 6: spec_reflev_dis = spec_reflev_dis * 1000000; break;	//"kW"
			case 7: spec_reflev_dis = spec_reflev_dis * 1000000000; break;	//"MW"
			case 8: spec_reflev_dis = spec_reflev_dis * 1000000000000; break;	//"GW"
			default:break;
		}
	}

	spec_reflev_limit();

	if(prev_reflev != spec_reflev)
	{
		spec_reflev_send_cal();
		itf_set_spec_param(spec_start, spec_stop, spec_port, spec_reflev_send < 0? (spec_reflev_send - 0.005):(spec_reflev_send + 0.005), &spec_ret_reflev_send);
		if(fabs(spec_ret_reflev_send - spec_reflev_send) > 0.05)	//reflev has changed
		{
			spec_reflev_return_cal_update();
		}
		debug("send reflev=%f\n",spec_reflev_send);
	}
	prev_reflev = spec_reflev;
	reflev_overflow_check_warning();

	spec_update_scale_ruler();
	spec_marker_refresh();

	style_right_reflev_val.body.main_color = LV_COLOR_BLACK;
	style_right_reflev_val.body.grad_color = LV_COLOR_BLACK;
	style_right_reflev_val.text.color = LV_COLOR_WHITE;
	lab_current = NULL;

	update_reflev_and_unit();
}


void spec_reflev_set(double reflev_dis)
{
	printf_str("-----ref--> = %f\n",reflev_dis);

	spec_reflev_dis = reflev_dis;
	spec_reflev_limit();
	update_reflev_and_unit();
	if(prev_reflev != spec_reflev)
	{
		spec_reflev_send_cal();
		itf_set_spec_param(spec_start, spec_stop, spec_port, spec_reflev_send < 0? (spec_reflev_send - 0.005):(spec_reflev_send + 0.005), &spec_ret_reflev_send);
		if(fabs(spec_ret_reflev_send - spec_reflev_send) > 0.05)	//reflev has changed
		{
			spec_reflev_return_cal_update();
		}
		debug("send reflev=%f\n",spec_reflev_send);
	}
	prev_reflev = spec_reflev;
	reflev_overflow_check_warning();

	spec_update_scale_ruler();
	spec_marker_refresh();
}


void spec_reflev_set_for_autoset(double reflev_dis)
{
	printf_str("-----ref--> = %f\n",reflev_dis);

	spec_reflev_dis = reflev_dis;
	spec_reflev_limit();

//	if(prev_reflev != spec_reflev)
	{
		spec_reflev_send_cal();
		itf_set_spec_param(spec_start, spec_stop, spec_port, spec_reflev_send < 0? (spec_reflev_send - 0.005):(spec_reflev_send + 0.005), &spec_ret_reflev_send);
//		if(fabs(spec_ret_reflev_send - spec_reflev_send) > 0.05)	//reflev has changed
		{
			spec_reflev_return_cal_update();
		}
		debug("send reflev=%f\n",spec_reflev_send);
	}
	prev_reflev = spec_reflev;
	reflev_overflow_check_warning();

	spec_update_scale_ruler();
	spec_marker_refresh();
	update_reflev_and_unit();
}

void spec_reflev_add(void)
{
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m ||spec_unit == SPEC_dBW_mm)
	{
		spec_reflev_dis = spec_reflev_dis + spec_dBdiv;
	}
	else if(spec_unit == SPEC_VOLT)
	{
		spec_reflev_dis = spec_reflev_dis * SPEC_REF_OFFSET_VOLT_STEP;	// 1dB:1.122018454;	2dB:1.122018454*1.122018454; ...
	}
	else	//SPEC_WATT
	{
		spec_reflev_dis = spec_reflev_dis * SPEC_REF_OFFSET_WATT_STEP;	// 1dB:1.258925412;	2dB:1.258925412*1.258925412; ...
	}
	spec_reflev_set(spec_reflev_dis);
}


void spec_reflev_sub(void)
{
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m ||spec_unit == SPEC_dBW_mm)
	{
		spec_reflev_dis = spec_reflev_dis - spec_dBdiv;
	}
	else if(spec_unit == SPEC_VOLT)
	{
		spec_reflev_dis = spec_reflev_dis / SPEC_REF_OFFSET_VOLT_STEP;	// 1dB:1.122018454;	2dB:1.122018454*1.122018454; ...
	}
	else	//SPEC_WATT
	{
		spec_reflev_dis = spec_reflev_dis / SPEC_REF_OFFSET_WATT_STEP;	// 1dB:1.258925412;	2dB:1.258925412*1.258925412; ...
	}
	spec_reflev_set(spec_reflev_dis);
}
void update_reflev_dis_by_retvalue(void)
{

}
void update_rbw_text_color(void)
{
	if(spec_rbw_is_manual == true)
		lv_obj_set_style(lab_right_rbw_val, &style_right_rbw_val);
	else
		lv_obj_set_style(lab_right_rbw_val, &style_right_rbw_val_auto);
}

static void dis_lab_text_adduint(int64_t i_freq,lv_obj_t * lab)
{
	double f_temp;
	char *a =(char *)malloc(sizeof(char)*14);

	if(i_freq >= 1000000)
	{
		f_temp = (double)i_freq/1000000;
		if(i_freq%1000000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(a,"%.2f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(a,"%.3f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.4f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.5f",f_temp);
		else
			sprintf(a,"%.6f",f_temp);
		strcat(a," MHz");
	}
	else if(i_freq >= 1000)
	{
		f_temp = (double)i_freq/1000;

		if(i_freq%1000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.2f",f_temp);
		else
			sprintf(a,"%.3f",f_temp);
		strcat(a," kHz");
	}
	else
	{
		sprintf(a,"%d",(int)i_freq);
		strcat(a," Hz");
	}

	lv_label_set_text(lab, a);

	if(lab == lab_right_rbw_val)
	{
		update_rbw_text_color();
	}
	free(a);
}

void exit_rbw_lab_set_text(void)
{
	dis_lab_text_adduint((int64_t)spec_rbw,lab_right_rbw_val);
	style_right_rbw_val.body.main_color = LV_COLOR_BLACK;
	style_right_rbw_val.body.grad_color = LV_COLOR_BLACK;
	style_right_rbw_val.text.color = LV_COLOR_WHITE;


	lab_current = NULL;
	spec_edit_flag_clear();
}


void spec_rbw_add(void)
{
	int32_t i;
	int32_t ret_rbw;
	i = spec_rbw + spec_rbw_step;
	if(i > RBW_MAX)
	{
		debug("error:rbw overflow!\n");
		spec_rbw = RBW_MAX;
	}
	else if(i < RBW_MIN)
	{
		debug("error:rbw overflow!\n");
		spec_rbw = RBW_MIN;
	}
	else
	{
		spec_rbw = i;
		debug("spec_rbw = %dHz\n",spec_rbw);
	}

	rbw_value(&spec_rbw, true);
	rbw_value(&ret_rbw, false);
	if(ret_rbw != spec_rbw)
	{
		spec_rbw = ret_rbw;
		statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_rbw_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
	}
	dis_lab_text_adduint((int64_t)spec_rbw,lab_right_rbw_val);
}
void spec_rbw_sub(void)
{
	int32_t i;
	int32_t ret_rbw;
	i = spec_rbw - spec_rbw_step;
	if(i > RBW_MAX)
	{
		debug("error:rbw overflow!\n");
		spec_rbw = RBW_MAX;
	}
	else if(i < RBW_MIN)
	{
		debug("error:rbw overflow!\n");
		spec_rbw = RBW_MIN;
	}
	else
	{
		spec_rbw = i;
		debug("spec_rbw = %dHz\n",spec_rbw);
	}
	rbw_value(&spec_rbw, true);
	rbw_value(&ret_rbw, false);
	if(ret_rbw != spec_rbw)
	{
		spec_rbw = ret_rbw;
		statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_rbw_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
	}
	dis_lab_text_adduint((int64_t)spec_rbw,lab_right_rbw_val);
}
static void fresh_bottom_param_val(void);
static void reflesh_sweeptime_display(void)
{
	char a_swpt[7];
	uint32_t temp = (spec_sweeptime * 10);
	if(temp % 10 == 0)
		sprintf(a_swpt,"%.0f",spec_sweeptime);
	else
		sprintf(a_swpt,"%.1f",spec_sweeptime);
	lv_label_set_text(lab_right_sweeptime_val, a_swpt);
	lv_label_ins_text(lab_right_sweeptime_val,LV_LABEL_POS_LAST," ms");

	if(b_spec_zero_span_enable == true)
	{
		lv_obj_set_hidden(lab_right_sweeptime,false);
		lv_obj_set_hidden(lab_right_sweeptime_val,false);
	}
	else
	{
		lv_obj_set_hidden(lab_right_sweeptime,true);
		lv_obj_set_hidden(lab_right_sweeptime_val,true);
	}

	fresh_bottom_param_val();
}

void exit_sweeptime_lab_set_text(void)
{
	extern uint16_t seg_N;
	const char * a_setval = lv_label_get_text(lab_current);
	uint8_t i = 0;
	while(a_setval[i] != '\0' )
	{
		if(a_setval[i] == '.' && a_setval[i+1] == '\0')
		{
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, "0");	//add char '0' if the tail is '.'
			break;
		}
		else
		{
			i++;
		}
	}
	float cus_swpt = atof(a_setval);

	uint32_t temp_i = cus_swpt * 10;
	spec_sweeptime = (float)temp_i / 10;	// delete the second number after decimal point(saved one bit after decimal point)
	if(spec_sweeptime > 9999.9)
	{
		spec_sweeptime = 9999.9;
	}
	else if(spec_sweeptime < seg_N)
	{
		spec_sweeptime = seg_N;
	}

//	char a_swpt[7];
//	sprintf(a_swpt,"%.1f",spec_sweeptime);
//	lv_label_set_text(lab_right_sweeptime_val, a_swpt);
//	lv_label_ins_text(lab_right_sweeptime_val,LV_LABEL_POS_LAST," ms");

	ui_data_speed_set(true, spec_sweeptime / seg_N, &spec_sweeptime);
	reflesh_sweeptime_display();

	style_right_sweeptime_val.body.main_color = LV_COLOR_BLACK;
	style_right_sweeptime_val.body.grad_color = LV_COLOR_BLACK;
	style_right_sweeptime_val.text.color = LV_COLOR_WHITE;
	lab_current = NULL;
}
static void spec_ref_offset_dB_limit(void)
{
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV || spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m ||spec_unit == SPEC_dBW_mm)
	{
		if(spec_ref_offset_dB > SPEC_REF_OFFSET_MAX)
		{
			spec_ref_offset_dB = SPEC_REF_OFFSET_MAX;
		}
		else if(spec_ref_offset_dB < SPEC_REF_OFFSET_MIN)
		{
			spec_ref_offset_dB = SPEC_REF_OFFSET_MIN;
		}
	}
	else
	{
		if(spec_ref_offset_dB > SPEC_REF_OFFSET_MAX)	//because lv_chart_set_range coordinate is int32_t
		{
			spec_ref_offset_dB = SPEC_REF_OFFSET_MAX;
		}
		else if(spec_ref_offset_dB < SPEC_REF_OFFSET_MIN)
		{
			spec_ref_offset_dB = SPEC_REF_OFFSET_MIN;
		}
	}
}
void exit_refoffset_lab_set_text(bool sign_db)
{
	if(lab_current == NULL)	return ;
	const char * a_setval = lv_label_get_text(lab_current);
	uint8_t i = 0;
	while(a_setval[i] != '\0' )
	{
		if(a_setval[i] == '.' && a_setval[i+1] == '\0')
		{
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, "0");	//add char '0' if the tail is '.'
			break;
		}
		else
		{
			i++;
		}
	}
	spec_ref_offset_dB = atof(a_setval);
	if(sign_db == false)
		spec_ref_offset_dB = 0 - spec_ref_offset_dB;
	spec_ref_offset_dB_limit();

	spec_ref_offset_volt = pow(SPEC_REF_OFFSET_VOLT_STEP,spec_ref_offset_dB);
	spec_ref_offset_watt = pow(SPEC_REF_OFFSET_WATT_STEP,spec_ref_offset_dB);
	printf_str("spec_ref_offset_volt= %lf\n",spec_ref_offset_volt);
	printf_str("spec_ref_offset_watt= %lf\n",spec_ref_offset_watt);

	char a_refoff[7];
	if((int)(spec_ref_offset_dB * 100) % 10 != 0)
		sprintf(a_refoff,"%.2f",spec_ref_offset_dB);
	else if((int)(spec_ref_offset_dB * 10) % 10 != 0)
		sprintf(a_refoff,"%.1f",spec_ref_offset_dB);
	else
		sprintf(a_refoff,"%.0f",spec_ref_offset_dB);
	lv_label_set_text(lab_inchart_refoffset_val, a_refoff);
	lv_label_ins_text(lab_inchart_refoffset_val,LV_LABEL_POS_LAST," dB");

	style_inchart_refoffset_val.body.main_color = LV_COLOR_BLACK;
	style_inchart_refoffset_val.body.grad_color = LV_COLOR_BLACK;
	style_inchart_refoffset_val.text.color = LV_COLOR_WHITE;
	lab_current = NULL;

	spec_reflev_dis = spec_reflev + spec_ref_offset_dB;
	update_reflev_and_unit();
	spec_update_scale_ruler();
	spec_marker_refresh();
}
void spec_sweeptime_add(void)
{
	extern uint16_t seg_N;
	spec_sweeptime = spec_sweeptime + seg_N;
	if(spec_sweeptime > 9999.9)
	{
		spec_sweeptime = 9999.9;
	}
	else if(spec_sweeptime < seg_N)
	{
		spec_sweeptime = seg_N;
	}

//	char a_swpt[7];
//	sprintf(a_swpt,"%.1f",spec_sweeptime);
//	lv_label_set_text(lab_right_sweeptime_val, a_swpt);
//	lv_label_ins_text(lab_right_sweeptime_val,LV_LABEL_POS_LAST," ms");

	ui_data_speed_set(true, spec_sweeptime / seg_N, &spec_sweeptime);
	reflesh_sweeptime_display();
}
void spec_sweeptime_sub(void)
{
	extern uint16_t seg_N;
	spec_sweeptime = spec_sweeptime - seg_N;
	if(spec_sweeptime > 9999.9)
	{
		spec_sweeptime = 9999.9;
	}
	else if(spec_sweeptime < seg_N)
	{
		spec_sweeptime = seg_N;
	}

//	char a_swpt[7];
//	sprintf(a_swpt,"%.1f",spec_sweeptime);
//	lv_label_set_text(lab_right_sweeptime_val, a_swpt);
//	lv_label_ins_text(lab_right_sweeptime_val,LV_LABEL_POS_LAST," ms");

	ui_data_speed_set(true, spec_sweeptime / seg_N, &spec_sweeptime);
	reflesh_sweeptime_display();
}
void spec_refoffset_add(void)
{
	spec_ref_offset_dB = spec_ref_offset_dB + 1;
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV || spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m ||spec_unit == SPEC_dBW_mm)
	{
		if(spec_ref_offset_dB > SPEC_REF_OFFSET_MAX)
		{
			spec_ref_offset_dB = SPEC_REF_OFFSET_MAX;
			return;
		}
	}
	else
	{
		if(spec_ref_offset_dB > SPEC_REF_OFFSET_MAX)	//because lv_chart_set_range coordinate is int32_t
		{
			spec_ref_offset_dB = SPEC_REF_OFFSET_MAX;
			return;
		}
	}
	spec_ref_offset_volt = spec_ref_offset_volt * SPEC_REF_OFFSET_VOLT_STEP;
	spec_ref_offset_watt = spec_ref_offset_watt * SPEC_REF_OFFSET_WATT_STEP;
	printf_str("spec_ref_offset_volt= %lf\n",spec_ref_offset_volt);
	printf_str("spec_ref_offset_watt= %lf\n",spec_ref_offset_watt);

	char a_refoff[7];
	if((int)(spec_ref_offset_dB * 100) % 10 != 0)
		sprintf(a_refoff,"%.2f",spec_ref_offset_dB);
	else if((int)(spec_ref_offset_dB * 10) % 10 != 0)
		sprintf(a_refoff,"%.1f",spec_ref_offset_dB);
	else
		sprintf(a_refoff,"%.0f",spec_ref_offset_dB);
	lv_label_set_text(lab_inchart_refoffset_val, a_refoff);
	lv_label_ins_text(lab_inchart_refoffset_val,LV_LABEL_POS_LAST," dB");

	//do chart range change and ref change
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m ||spec_unit == SPEC_dBW_mm)
	{
		spec_reflev_dis = spec_reflev_dis + 1;
	}
	else if(spec_unit == SPEC_VOLT)
	{
		spec_reflev_dis = spec_reflev_dis * SPEC_REF_OFFSET_VOLT_STEP;	// 1dB:1.122018454;	2dB:1.122018454*1.122018454; ...
	}
	else	//SPEC_WATT
	{
		spec_reflev_dis = spec_reflev_dis * SPEC_REF_OFFSET_WATT_STEP;	// 1dB:1.258925412;	2dB:1.258925412*1.258925412; ...
	}
	update_reflev_and_unit();
	spec_update_scale_ruler();
	spec_marker_refresh();
}
void spec_refoffset_sub(void)
{
	spec_ref_offset_dB = spec_ref_offset_dB - 1;
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV || spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m ||spec_unit == SPEC_dBW_mm)
	{
		if(spec_ref_offset_dB < SPEC_REF_OFFSET_MIN)
		{
			spec_ref_offset_dB = SPEC_REF_OFFSET_MIN;
			return;
		}
	}
	else
	{
		if(spec_ref_offset_dB < SPEC_REF_OFFSET_MIN)	//because lv_chart_set_range coordinate is int32_t
		{
			spec_ref_offset_dB = SPEC_REF_OFFSET_MIN;
			return;
		}
	}
	spec_ref_offset_volt = spec_ref_offset_volt / SPEC_REF_OFFSET_VOLT_STEP;
	spec_ref_offset_watt = spec_ref_offset_watt / SPEC_REF_OFFSET_WATT_STEP;
	printf_str("spec_ref_offset_volt= %lf\n",spec_ref_offset_volt);
	printf_str("spec_ref_offset_watt= %lf\n",spec_ref_offset_watt);

	char a_refoff[7];
	if((int)(spec_ref_offset_dB * 100) % 10 != 0)
		sprintf(a_refoff,"%.2f",spec_ref_offset_dB);
	else if((int)(spec_ref_offset_dB * 10) % 10 != 0)
		sprintf(a_refoff,"%.1f",spec_ref_offset_dB);
	else
		sprintf(a_refoff,"%.0f",spec_ref_offset_dB);
	lv_label_set_text(lab_inchart_refoffset_val, a_refoff);
	lv_label_ins_text(lab_inchart_refoffset_val,LV_LABEL_POS_LAST," dB");

	//do chart range change and ref change
	if(spec_unit == SPEC_dBm || spec_unit == SPEC_dBuV ||spec_unit == SPEC_dBuA || spec_unit == SPEC_dBuV_m ||spec_unit == SPEC_dBW_mm)
	{
		spec_reflev_dis = spec_reflev_dis - 1;
	}
	else if(spec_unit == SPEC_VOLT)
	{
		spec_reflev_dis = spec_reflev_dis / SPEC_REF_OFFSET_VOLT_STEP;	// 1dB:1.122018454;	2dB:1.122018454*1.122018454; ...
	}
	else	//SPEC_WATT
	{
		spec_reflev_dis = spec_reflev_dis / SPEC_REF_OFFSET_WATT_STEP;	// 1dB:1.258925412;	2dB:1.258925412*1.258925412; ...
	}
	update_reflev_and_unit();
	spec_update_scale_ruler();
	spec_marker_refresh();
}

/**
 * @brief  exit text area edit and exit scale sustom set
 * @param
 */
void exit_scale_ta_set_text(void)
{
	const char * a_setval = lv_ta_get_text(ta_current);
	uint8_t ret_cur_pos = lv_ta_get_cursor_pos(ta_current);
	if(a_setval[ret_cur_pos-1] == '.' || ret_cur_pos == 0)
	{
		lv_ta_add_char(ta_current,'0');	//add char '0' if the tail is '.'
	}
	float cus_spec_dBdiv = atof(a_setval);
	debug("a_setval=%.1f\n",cus_spec_dBdiv);

	int temp_i = cus_spec_dBdiv *(CHART_HDIV_LINES + 1);
	spec_dBdiv = (float)temp_i / (CHART_HDIV_LINES + 1);	// delete the second number after decimal point(saved one bit after decimal point)

	spec_update_scale_ruler();
	lv_chart_set_range(spec_chart, (int16_t)(spec_reflev - spec_dBdiv*(CHART_HDIV_LINES + 1)), (int16_t)spec_reflev);
	spec_marker_refresh();
}
/**
 * @brief  initial mrkx text area style
 * @param
 */
static void init_mrkx_ta_style(uint8_t mrk_x)
{
	lv_style_copy(&style_ta_mrkx[mrk_x], &lv_style_plain);
	style_ta_mrkx[mrk_x].body.empty = false;
	style_ta_mrkx[mrk_x].body.main_color = LV_COLOR_BLACK;
	style_ta_mrkx[mrk_x].body.grad_color = LV_COLOR_BLACK;
	style_ta_mrkx[mrk_x].body.border.color = LV_COLOR_WHITE;
	style_ta_mrkx[mrk_x].body.border.width = 1;
	style_ta_mrkx[mrk_x].body.opa = LV_OPA_0;
	style_ta_mrkx[mrk_x].text.font = &kcfont24equaldgt;	//kcfont24_genp,arial_18
	style_ta_mrkx[mrk_x].text.opa = LV_OPA_100;
	style_ta_mrkx[mrk_x].body.padding.hor = 4;
	style_ta_mrkx[mrk_x].body.padding.ver = 0;
	style_ta_mrkx[mrk_x].body.radius = 2;
	switch(mrk_x)
	{
		case 0:	style_ta_mrkx[0].text.color = LV_COLOR_MRK1;	break;
		case 1:	style_ta_mrkx[1].text.color = LV_COLOR_MRK2;	break;
		case 2:	style_ta_mrkx[2].text.color = LV_COLOR_MRK3;break;
		case 3:	style_ta_mrkx[3].text.color = LV_COLOR_MRK4;	break;
		default:break;
	}
}


/**
 * @brief  insert comma symbol in the string
 * @param
 */
static void insert_comma_symbol(char *str, int64_t freq)
{
	if(freq > 999999999)
	{
		str[3] = str[6];	str[4] = str[7];
		str[5] = ',';
		str[6] = str[8];	str[7] = str[9];	str[8] = str[10];
		str[9] = ',';
		str[10] = str[11];	str[11] = str[12];	str[12] = str[13];
		str[13] = ',';
	}
	else if(freq > 999999)
	{
		str[6] = str[8];	str[7] = str[9];	str[8] = str[10];
		str[9] = ',';
		str[10] = str[11];	str[11] = str[12];	str[12] = str[13];
		str[13] = ',';
	}
	else if(freq > 999)
	{
		str[10] = str[11];	str[11] = str[12];	str[12] = str[13];
		str[13] = ',';
	}
}
/**
 * @brief  initial mrkx text area (freq)
 * @param
 */
static void init_mrkx_ta_text(uint8_t mrk_x)
{
	uint8_t i;
	char str_mrk_freq[18];	//[17]='\0'
	init_mrkx_ta_style(mrk_x);
	ta_mrkx[mrk_x] = lv_ta_create(spec_chart, NULL);
	lv_obj_set_size(ta_mrkx[mrk_x], SPEC_MRK_TA_SIZE, 15);
	lv_obj_set_x(ta_mrkx[mrk_x],SPEC_MRK_FREQ_POS_X);

	for(i=0; i<4; i++)
	{
		if(mrk_onoff[i] == ON)
			lv_obj_set_y(ta_mrkx[i],lv_obj_get_y(spec_mrkx_lab[i]));
	}

	lv_ta_set_one_line(ta_mrkx[mrk_x], true);
	lv_ta_set_style(ta_mrkx[mrk_x],LV_TA_STYLE_BG, &style_ta_mrkx[mrk_x]);                   /*set style*/
	lv_ta_set_cursor_type(ta_mrkx[mrk_x], LV_CURSOR_UNDERLINE);
	sprintf(str_mrk_freq,"%17ld",p_mrk_plot_array[mrk_x]->freq[(mrk_x+1)*30]);
	debug("mrk_freq=%s\n",str_mrk_freq);
	insert_comma_symbol(str_mrk_freq,p_mrk_plot_array[mrk_x]->freq[(mrk_x+1)*30]);
	lv_ta_set_text(ta_mrkx[mrk_x], str_mrk_freq);
	lv_ta_set_cursor_type(ta_mrkx[mrk_x],LV_CURSOR_HIDDEN);
}
/**
 * @brief  marker label and text area position refresh
 * @param
 */
static void spec_mrk_lab_pos_refresh(void)
{
	uint8_t i,j=0;

	for(i=0; i<4; i++)
	{
		if(mrk_onoff[i] == ON)
		{
			lv_obj_set_pos(spec_mrkx_lab[i],SPEC_MRK_MX_POS_X, j*24 + SPEC_MRK_POS_Y_OFFSET);
			lv_obj_set_pos(spec_mrkx_Hz_lab[i],SPEC_MRK_HZ_POS_X, j*24 + SPEC_MRK_POS_Y_OFFSET);
			lv_obj_set_pos(spec_mrkx_amp_lab[i],SPEC_MRK_AMP_POS_X, j*24 + SPEC_MRK_POS_Y_OFFSET);
			lv_obj_set_pos(spec_mrkx_dBm_lab[i],SPEC_MRK_DBM_POS_X, j*24 + SPEC_MRK_POS_Y_OFFSET);
			lv_obj_set_y(ta_mrkx[i],j*24);
			j++;
		}
	}
	spec_marker_refresh();
}

static void spec_auto_unit_judge(lv_obj_t * ta, int64_t i_freq, char *a, uint8_t x)
{
	double f_temp;
	float xs_temp,us_temp;
	if(b_spec_zero_span_enable == false)	//don't zero span 'Hz'
	{
		if(i_freq >= 1000000000 || i_freq <= -1000000000 )
		{
			f_temp = (double)i_freq/1000000000;
			if(i_freq%1000000000 == 0)
				sprintf(a,"%17.9f",f_temp);
			else if(i_freq%100000000 == 0)
				sprintf(a,"%17.9f",f_temp);
			else if(i_freq%10000000 == 0)
				sprintf(a,"%17.9f",f_temp);
			else if(i_freq%1000000 == 0)
				sprintf(a,"%17.9f",f_temp);
			else if(i_freq%100000 == 0)
				sprintf(a,"%17.9f",f_temp);
			else if(i_freq%10000 == 0)
				sprintf(a,"%17.9f",f_temp);
			else if(i_freq%1000 == 0)
				sprintf(a,"%17.9f",f_temp);
			else if(i_freq%100 == 0)
				sprintf(a,"%17.9f",f_temp);
			else if(i_freq%10 == 0)
				sprintf(a,"%17.9f",f_temp);
			else
				sprintf(a,"%17.9f",f_temp);
			lv_obj_set_x(spec_mrkx_Hz_lab[x], SPEC_MRK_HZ_POS_X + 3);
			lv_label_set_text(spec_mrkx_Hz_lab[x], "GHz");
		}
		else if(i_freq >= 1000000 || i_freq <= -1000000)
		{
			f_temp = (double)i_freq/1000000;
			if(i_freq%1000000 == 0)
				sprintf(a,"%17.6f",f_temp);
			else if(i_freq%100000 == 0)
				sprintf(a,"%17.6f",f_temp);
			else if(i_freq%10000 == 0)
				sprintf(a,"%17.6f",f_temp);
			else if(i_freq%1000 == 0)
				sprintf(a,"%17.6f",f_temp);
			else if(i_freq%100 == 0)
				sprintf(a,"%17.6f",f_temp);
			else if(i_freq%10 == 0)
				sprintf(a,"%17.6f",f_temp);
			else
				sprintf(a,"%17.6f",f_temp);
			lv_obj_set_x(spec_mrkx_Hz_lab[x], SPEC_MRK_HZ_POS_X);
			lv_label_set_text(spec_mrkx_Hz_lab[x], "MHz");
		}
		else
		{
			f_temp = (double)i_freq/1000;

			if(i_freq%1000 == 0)
				sprintf(a,"%17.3f",f_temp);
			else if(i_freq%100 == 0)
				sprintf(a,"%17.3f",f_temp);
			else if(i_freq%10 == 0)
				sprintf(a,"%17.3f",f_temp);
			else
				sprintf(a,"%17.3f",f_temp);
			lv_obj_set_x(spec_mrkx_Hz_lab[x], SPEC_MRK_HZ_POS_X + 6);
			lv_label_set_text(spec_mrkx_Hz_lab[x], "kHz");
		}
	}
	else	//at zero span	'us'
	{
//		ms_temp = spec_mrk_xy[x].x * spec_sweeptime / (CHART_WIDTH);
		us_temp = i_freq;
		if(us_temp >= 1000000 || us_temp <= -1000000)	//>=1000ms 's'
		{
			xs_temp = us_temp / 1000000;
			sprintf(a,"%17.3f",xs_temp);
			lv_obj_set_x(spec_mrkx_Hz_lab[x], SPEC_MRK_HZ_POS_X + 3);
			lv_label_set_text(spec_mrkx_Hz_lab[x], "s");
		}
		else if(us_temp >= 1000 || us_temp <= -1000)	//>=1ms 'ms'
		{
			xs_temp = us_temp / 1000;
			sprintf(a,"%17.2f",xs_temp);
			lv_obj_set_x(spec_mrkx_Hz_lab[x], SPEC_MRK_HZ_POS_X + 3);
			lv_label_set_text(spec_mrkx_Hz_lab[x], "ms");
		}
		else if(us_temp >= 1 || us_temp <= -1)	//>=1ms 'us'
		{
			xs_temp = us_temp;
			sprintf(a,"%17.2f",xs_temp);
			lv_obj_set_x(spec_mrkx_Hz_lab[x], SPEC_MRK_HZ_POS_X + 3);
			lv_label_set_text(spec_mrkx_Hz_lab[x], "μs");
		}
		else 	//if(ms_temp >= 0.001)	//>=1ms 'ns'
		{
			xs_temp = us_temp * 1000;
			sprintf(a,"%17.0f",xs_temp);
			lv_obj_set_x(spec_mrkx_Hz_lab[x], SPEC_MRK_HZ_POS_X + 3);
			lv_label_set_text(spec_mrkx_Hz_lab[x], "ns");
		}
	}
	lv_ta_set_text(ta,a);
}
/**
 * @brief  spec display marker's frequency and amplitude
 * @param
 */
static void spec_dis_mrk_freq_amp(uint8_t x, int64_t freq, float amp)
{
	char str_mrk_freq[18];	//[17]='\0'

#if __SIZEOF_POINTER__  == 8
	sprintf(str_mrk_freq,"%17ld",freq);
#else
	sprintf(str_mrk_freq,"%17lld",freq);
#endif

#if SPEC_MRK_AUTO_UNIT == 1
	spec_auto_unit_judge(ta_mrkx[x], freq, str_mrk_freq, x);
#else
	insert_comma_symbol(str_mrk_freq,freq);
	lv_ta_set_text(ta_mrkx[x], str_mrk_freq);
#endif

	update_mrkx_amp_and_unit(x, amp);
	if(spec_mrk_delta_enable[0] == true && (x != 0))	//ref to m1.
	{
		freq = p_mrk_plot_array[x]->freq[spec_mrk_xy[0].x] + freq;	//delta freq ==> abs freq
		amp = p_mrk_plot_array[x]->amp[(spec_mrk_xy[0].x)<<1] + amp;	//delta amp ==> abs freq
	}
	else if(spec_mrk_delta_enable[1] == true && (x != 1))	//ref to m2.
	{
		freq = p_mrk_plot_array[x]->freq[spec_mrk_xy[1].x] + freq;	//delta freq ==> abs freq
		amp = p_mrk_plot_array[x]->amp[(spec_mrk_xy[1].x)<<1] + amp;	//delta amp ==> abs freq
	}
	else if(spec_mrk_delta_enable[2] == true && (x != 2))	//ref to m3.
	{
		freq = p_mrk_plot_array[x]->freq[spec_mrk_xy[2].x] + freq;	//delta freq ==> abs freq
		amp = p_mrk_plot_array[x]->amp[(spec_mrk_xy[2].x)<<1] + amp;	//delta amp ==> abs freq
	}
	else if(spec_mrk_delta_enable[3] == true && (x != 3))	//ref to m4.
	{
		freq = p_mrk_plot_array[x]->freq[spec_mrk_xy[3].x] + freq;	//delta freq ==> abs freq
		amp = p_mrk_plot_array[x]->amp[(spec_mrk_xy[3].x)<<1] + amp;	//delta amp ==> abs freq
	}
	update_fieldx_dBuVm(x, amp, freq, spec_GantdB);
}

/**
 * @brief  initial mrkx text area when any digital key is pressed
 * @param
 */
void into_mrkx_text_edit(void)
{
	style_ta_mrkx[marker_cnt].body.empty = false;
	style_ta_mrkx[marker_cnt].text.color = SPEC_COLOR_EDIT_TEXT;
	style_ta_mrkx[marker_cnt].body.main_color = SPEC_COLOR_EDIT_BG;
	style_ta_mrkx[marker_cnt].body.grad_color = SPEC_COLOR_EDIT_BG;
	style_ta_mrkx[marker_cnt].body.opa = LV_OPA_100;
	lv_ta_set_style(ta_mrkx[marker_cnt],LV_TA_STYLE_BG, &style_ta_mrkx[marker_cnt]);
	lv_ta_set_cursor_type(ta_mrkx[marker_cnt], LV_CURSOR_UNDERLINE);
	lv_ta_set_text(ta_mrkx[marker_cnt],"");
	ta_current = ta_mrkx[marker_cnt];
	lv_obj_set_x(spec_mrkx_Hz_lab[marker_cnt], SPEC_MRK_HZ_POS_X);
	lv_label_set_text(spec_mrkx_Hz_lab[marker_cnt], "MHz");
	spec_edit_numcnt = 0;
}
/**
 *	@brief	function:marker x freq++
 *	@param
 */
void mrkx_freq_add(uint8_t step)
{
	if(b_spec_mrk_autopeak_enable[marker_cnt] == true)
	{
		b_spec_mrk_autopeak_enable[marker_cnt] = false;
		str_mrkx_mrk_autopeak_Menu.background_color_index = 0;
	}
	spec_mrk_xy[marker_cnt].x += step;
	if(spec_mrk_xy[marker_cnt].x > CHART_WIDTH-1)
	{
		spec_mrk_xy[marker_cnt].x = 0;
	}

	spec_marker_refresh();
	debug("spec_mrk_xy[%d]=%d\n",marker_cnt,spec_mrk_xy[marker_cnt].x);
}

/**
 *	@brief	function:marker x freq--
 *	@param
 */
void mrkx_freq_sub(uint8_t step)
{
	if(b_spec_mrk_autopeak_enable[marker_cnt] == true)
	{
		b_spec_mrk_autopeak_enable[marker_cnt] = false;
		str_mrkx_mrk_autopeak_Menu.background_color_index = 0;
	}
	spec_mrk_xy[marker_cnt].x -= step;
	if(spec_mrk_xy[marker_cnt].x < 0)
	{
		spec_mrk_xy[marker_cnt].x = CHART_WIDTH-1;
	}

	spec_marker_refresh();
	debug("spec_mrk_xy[%d]=%d\n",marker_cnt,spec_mrk_xy[marker_cnt].x);
}
void mrkx_delta_direction_toggle(void)
{
	if(ta_current == NULL)
		return;
	const char * a_delta= lv_ta_get_text(ta_current);
	if(a_delta[0] != '-' )	//add '-'
	{
		lv_ta_set_cursor_pos(ta_current,0);
		lv_ta_add_char(ta_current,'-');
		lv_ta_set_cursor_pos(ta_current,LV_TA_CURSOR_LAST);
	}
	else	////cancel '-'
	{
		lv_ta_set_cursor_pos(ta_current,1);
		lv_ta_del_char(ta_current);
		lv_ta_set_cursor_pos(ta_current,LV_TA_CURSOR_LAST);
	}
}
/**
 *	@brief	function:limit mrkx freqency
 *	@param	fmax(min): the maximum(min) freqency of limit,mrk min freq = center - span/2,mrk max freq = center + span/2, unit:Hz
 */
void mrkx_freq_limit(uint32_t mult)
{
	uint32_t n;
	int64_t Fs = spec_span;	//the sample rate
	double f = atof(lv_ta_get_text(ta_current));

	int64_t i = (int64_t)(f * mult);
	debug("i=%ld\n",i);

	if(spec_mrk_delta_enable[0] == true && marker_cnt != 0)		//delta enable and ref to m1
	{
		i = p_mrk_plot_array[0]->freq[spec_mrk_xy[0].x] + i;	//delta reference of marker 1 frequency
	}
	else if(spec_mrk_delta_enable[1] == true && marker_cnt != 1)		//delta enable and ref to m2
	{
		i = p_mrk_plot_array[1]->freq[spec_mrk_xy[1].x] + i;	//delta reference of marker 2 frequency
	}
	else if(spec_mrk_delta_enable[2] == true && marker_cnt != 2)		//delta enable and ref to m3
	{
		i = p_mrk_plot_array[2]->freq[spec_mrk_xy[2].x] + i;	//delta reference of marker 3 frequency
	}
	else if(spec_mrk_delta_enable[3] == true && marker_cnt != 3)		//delta enable and ref to m4
	{
		i = p_mrk_plot_array[3]->freq[spec_mrk_xy[3].x] + i;	//delta reference of marker 4 frequency
	}

	if(i <= p_mrk_plot_array[marker_cnt]->freq[0])
	{
		debug("error:freq overwindow!\n");
		spec_mrk_xy[marker_cnt].x = 0;
		spec_dis_hollow_marker(spec_mrk_xy[marker_cnt],marker_cnt);
	}
	else if(i > p_mrk_plot_array[marker_cnt]->freq[CHART_WIDTH-1])
	{
		debug("error:freq overwindow!\n");
		spec_mrk_xy[marker_cnt].x = CHART_WIDTH-1;
		spec_dis_hollow_marker(spec_mrk_xy[marker_cnt],marker_cnt);
	}
	else
	{
		n = (uint16_t)((float)(i-spec_start)*CHART_WIDTH/Fs);
		debug("n=%d\n",n);
		if(n > (CHART_WIDTH -1))
		{
			spec_mrk_xy[marker_cnt].x = 0;
			spec_dis_hollow_marker(spec_mrk_xy[marker_cnt],marker_cnt);
		}
		else if(n <= 0)
		{
			spec_mrk_xy[marker_cnt].x = 0;
			spec_dis_hollow_marker(spec_mrk_xy[marker_cnt],marker_cnt);
		}
		else
		{
			uint32_t delta1,delta2,delta3;
			delta1 = i - p_mrk_plot_array[marker_cnt]->freq[n-1];
			if(i > p_mrk_plot_array[marker_cnt]->freq[n])
				delta2 = i - p_mrk_plot_array[marker_cnt]->freq[n];
			else
				delta2 = p_mrk_plot_array[marker_cnt]->freq[n] - i;
			delta3 = p_mrk_plot_array[marker_cnt]->freq[n+1] - i;
			if(delta1 < delta2)
			{
				if(delta1 < delta3)
				{
					spec_mrk_xy[marker_cnt].x = n-1;
					spec_dis_hollow_marker(spec_mrk_xy[marker_cnt],marker_cnt);
					debug("marker to [%d]\n",n-1);
				}
				else
				{
					spec_mrk_xy[marker_cnt].x = n+1;
					spec_dis_hollow_marker(spec_mrk_xy[marker_cnt],marker_cnt);
					debug("marker to [%d]\n",n+1);
				}
			}
			else
			{
				if(delta2 < delta3)
				{
					spec_mrk_xy[marker_cnt].x = n;
					spec_dis_hollow_marker(spec_mrk_xy[marker_cnt],marker_cnt);
					debug("marker to [%d]\n",n);
				}
				else
				{
					spec_mrk_xy[marker_cnt].x = n+1;
					spec_dis_hollow_marker(spec_mrk_xy[marker_cnt],marker_cnt);
					debug("marker to [%d]\n",n+1);
				}
			}
		}
	}
}
/**
 * @brief  initial mrkx text area when the enter key pressed
 * @param
 */
void exit_mrkx_text_edit(uint32_t mult)
{
	TA_CURRENT_ISNULL;

	style_ta_mrkx[marker_cnt].body.grad_color = LV_COLOR_BLACK;
	style_ta_mrkx[marker_cnt].body.main_color = LV_COLOR_BLACK;
	style_ta_mrkx[marker_cnt].body.opa = LV_OPA_0;
	switch(marker_cnt)
	{
		case 0:	style_ta_mrkx[0].text.color = LV_COLOR_MRK1;	break;
		case 1:	style_ta_mrkx[1].text.color = LV_COLOR_MRK2;	break;
		case 2:	style_ta_mrkx[2].text.color = LV_COLOR_MRK3;	break;
		case 3:	style_ta_mrkx[3].text.color = LV_COLOR_MRK4;	break;
		default:break;
	}
	lv_ta_set_style(ta_mrkx[marker_cnt],LV_TA_STYLE_BG, &style_ta_mrkx[marker_cnt]);                   /*set style*/
	lv_ta_set_cursor_type(ta_mrkx[marker_cnt], LV_CURSOR_HIDDEN);
	mrkx_freq_limit(mult);
	spec_dis_mrk_freq_amp(marker_cnt,p_mrk_plot_array[marker_cnt]->freq[spec_mrk_xy[marker_cnt].x],p_mrk_plot_array[marker_cnt]->amp[(spec_mrk_xy[marker_cnt].x)<<1]);
	ta_current = NULL;
	spec_edit_flag = 1;
}
/**
 * @brief  initial mrkx text area when the enter key pressed
 * @param
 */
static void mrkx_text_edit_cancel(void)
{
	style_ta_mrkx[marker_cnt].body.grad_color = LV_COLOR_BLACK;
	style_ta_mrkx[marker_cnt].body.main_color = LV_COLOR_BLACK;
	style_ta_mrkx[marker_cnt].body.opa = LV_OPA_0;
	lv_ta_set_style(ta_mrkx[marker_cnt],LV_TA_STYLE_BG, &style_ta_mrkx[marker_cnt]);
	switch(marker_cnt)
	{
		case 0:	style_ta_mrkx[0].text.color = LV_COLOR_MRK1;	break;
		case 1:	style_ta_mrkx[1].text.color = LV_COLOR_MRK2;	break;
		case 2:	style_ta_mrkx[2].text.color = LV_COLOR_MRK3;	break;
		case 3:	style_ta_mrkx[3].text.color = LV_COLOR_MRK4;	break;
		default:break;
	}
	lv_ta_set_style(ta_mrkx[marker_cnt],LV_TA_STYLE_BG, &style_ta_mrkx[marker_cnt]);                   /*set style*/
	lv_ta_set_cursor_type(ta_mrkx[marker_cnt], LV_CURSOR_HIDDEN);
	spec_dis_mrk_freq_amp(marker_cnt,p_mrk_plot_array[marker_cnt]->freq[spec_mrk_xy[marker_cnt].x],p_mrk_plot_array[marker_cnt]->amp[(spec_mrk_xy[marker_cnt].x)<<1]);
	ta_current = NULL;
	spec_edit_flag = 1;
}
/**
 * @brief  marker refresh display
 * @param
 */
void spec_marker_refresh(void)
{
	uint8_t i;
	int64_t delta_freq;
	float delta_amp;
	for(i=0; i<4; i++)
	{
		if(mrk_onoff[i] == ON)
		{
			if(i == marker_cnt)
			{
				spec_dis_solid_marker(spec_mrk_xy[i],i);
			}
			else
			{
				spec_dis_hollow_marker(spec_mrk_xy[i],i);
			}

			if(spec_edit_flag != 2)	//if freq is on editable,freq and amp is ignore refresh
			{
				if(spec_mrk_delta_enable[i] == true || \
				  (spec_mrk_delta_enable[0] == false && spec_mrk_delta_enable[1] == false && spec_mrk_delta_enable[2] == false && spec_mrk_delta_enable[3] == false) )
					spec_dis_mrk_freq_amp(i,p_mrk_plot_array[i]->freq[spec_mrk_xy[i].x],p_mrk_plot_array[i]->amp[(spec_mrk_xy[i].x)<<1]);	//refresh the absolute value
				else
				{
					if(spec_mrk_delta_enable[0] == true)	// ref to m1
					{
						delta_freq = p_mrk_plot_array[i]->freq[spec_mrk_xy[i].x] - p_mrk_plot_array[0]->freq[spec_mrk_xy[0].x];
						delta_amp =p_mrk_plot_array[i]->amp[(spec_mrk_xy[i].x)<<1] - p_mrk_plot_array[0]->amp[(spec_mrk_xy[0].x)<<1];
					}
					else if(spec_mrk_delta_enable[1] == true)	// ref to m2
					{
						delta_freq = p_mrk_plot_array[i]->freq[spec_mrk_xy[i].x] - p_mrk_plot_array[1]->freq[spec_mrk_xy[1].x];
						delta_amp =p_mrk_plot_array[i]->amp[(spec_mrk_xy[i].x)<<1] - p_mrk_plot_array[1]->amp[(spec_mrk_xy[1].x)<<1];
					}
					else if(spec_mrk_delta_enable[2] == true)	// ref to m3
					{
						delta_freq = p_mrk_plot_array[i]->freq[spec_mrk_xy[i].x] - p_mrk_plot_array[2]->freq[spec_mrk_xy[2].x];
						delta_amp =p_mrk_plot_array[i]->amp[(spec_mrk_xy[i].x)<<1] - p_mrk_plot_array[2]->amp[(spec_mrk_xy[2].x)<<1];
					}
					else if(spec_mrk_delta_enable[3] == true)	// ref to m4
					{
						delta_freq = p_mrk_plot_array[i]->freq[spec_mrk_xy[i].x] - p_mrk_plot_array[3]->freq[spec_mrk_xy[3].x];
						delta_amp =p_mrk_plot_array[i]->amp[(spec_mrk_xy[i].x)<<1] - p_mrk_plot_array[3]->amp[(spec_mrk_xy[3].x)<<1];
					}

					spec_dis_mrk_freq_amp(i,delta_freq,delta_amp);	//refresh the relative value
				}
			}
		}
	}
}

/**
 * @brief spec mode: chart reflesh
 */
void spec_chart_reflesh(void)
{
//	if(peak_start_jump_flag == 0)	//jump unormal data when switch UI
	{
		if(spec_trace == A)
		{
			lv_chart_set_points(spec_chart,traceA_ser,str_plot_array->amp);
			if(maxholdA_ser != NULL)
			{
				cal_maxhold_array(str_plot_array,p_traceAmaxhold_plot_array,DB_CHART_WIDTH);
				lv_chart_set_points(spec_chart,maxholdA_ser,p_traceAmaxhold_plot_array->amp);
			}
			if(minholdA_ser != NULL)
			{
				cal_minhold_array(str_plot_array,p_traceAminhold_plot_array,DB_CHART_WIDTH);
				lv_chart_set_points(spec_chart,minholdA_ser,p_traceAminhold_plot_array->amp);
			}
		}
		else
		{
			lv_chart_set_points(spec_chart,traceB_ser,str_plot_array->amp);
			if(maxholdB_ser != NULL)
			{
				cal_maxhold_array(str_plot_array,p_traceBmaxhold_plot_array,DB_CHART_WIDTH);
				lv_chart_set_points(spec_chart,maxholdB_ser,p_traceBmaxhold_plot_array->amp);
			}
			if(minholdB_ser != NULL)
			{
				cal_minhold_array(str_plot_array,p_traceBminhold_plot_array,DB_CHART_WIDTH);
				lv_chart_set_points(spec_chart,minholdB_ser,p_traceBminhold_plot_array->amp);
			}
		}
		if(b_spec_mrk_autopeak_enable[0] == true)
		{
			tomaxiamp_current_mrk(0);
		}
		if(b_spec_mrk_autopeak_enable[1] == true)
		{
			tomaxiamp_current_mrk(1);
		}
		if(b_spec_mrk_autopeak_enable[2] == true)
		{
			tomaxiamp_current_mrk(2);
		}
		if(b_spec_mrk_autopeak_enable[3] == true)
		{
			tomaxiamp_current_mrk(3);
		}
		if(b_spec_peak_record_enable == true)
		{
			uint16_t search_peak_record(float * amp_array,int64_t *freq);
			search_peak_record(str_plot_array->amp,str_plot_array->freq);
			peak_record_table_reflesh();

		}
	}
}

void spec_chart_marker_fill(void) {
	for(int marker_index = 0; marker_index < 4; marker_index++){
		for(int freq_index = 0; freq_index < CHART_WIDTH; freq_index++){			
			p_mrk_plot_array[marker_index]->freq[freq_index] = str_plot_array->freq[freq_index];
		}
		for(int amp_index = 0; amp_index < DB_CHART_WIDTH; amp_index++){
			p_mrk_plot_array[marker_index]->amp[amp_index] = str_plot_array->amp[amp_index];
		}
	}
}

void spec_chart_marker_refresh(void)
{
//	if(spec_trigger_mode == SPEC_FREERUN)
//	{
//		spec_chart_reflesh();
//		spec_marker_refresh();
//	}
	if(spec_trigger_mode == SPEC_VIDEO)
	{
		if(spec_trigger_compare() == 1)	//Meet the trigger conditions
		{
			spec_chart_marker_fill();
			spec_chart_reflesh();
			spec_marker_refresh();
		}
	}
	else	//spec_trigger_mode == SPEC_FREERUN || SPEC_IFPOWER
	{
		spec_chart_marker_fill();
		spec_chart_reflesh();
		spec_marker_refresh();
	}
}

/**
 * @brief  draw one frame spectrum waveform on chart
 * @param y_array:the Y coordinate point (fft amplitude value)
 */
void draw_spec_oneframe(float * y_array,lv_chart_series_t * series)
{
	lv_chart_set_points(spec_chart,series,y_array);
}

/**
 * @brief  array[x] decimation to array[y],decimation on fixed position(not Maximum,get first dot on per divnum.decdot dot)
 * @param  xdot,ydot:the array of points,for example:2048 dot decimation to CHART_WIDTH dot
 * 			default:ydot=CHART_WIDTH, xdot > ydot.
 */
void decimation_xtoy(float * x_array,float *y_array,uint32_t xdot,uint16_t ydot)
{
	uint32_t i;
	uint32_t x = 0;
	uint16_t y = 0;
	uint32_t divnum,modnum;
	float decdot,dec_sum;
	divnum = xdot/ydot;	//the decimation number of integer dot
	modnum = xdot%ydot;	//the decimation number of remainder dot
	decdot = (float)modnum/ydot;	//decimals
	dec_sum = 0.0;
	for(y=0; y<ydot; y++)
	{
		y_array[y] = x_array[x];
		for(i=0; i<divnum; i++)
		{
			x++;
		}
		dec_sum = dec_sum + decdot;
		if(dec_sum >= 1.0)	//if decdot >= 1.0, one more lost point
		{
			x++;
			dec_sum = dec_sum -1.0;
		}
	}
}

/**
 * @brief  array[x] decimation to array[y],decimation on floating position(search Maximum on per divnum.decdot dot)
 * @param  xdot,ydot:the array of points,for example:2048 dot decimation to CHART_WIDTH dot
 * 			default:ydot=CHART_WIDTH, xdot > ydot.
 */
void decimation_xtoy_max(float * x_array,float *y_array,uint32_t xdot,uint16_t ydot)
{
	uint32_t i;
	uint32_t x = 0;
	uint16_t y = 0;
	uint32_t divnum,modnum;
	float decdot,dec_sum;
	float temp_max = x_array[0];
	divnum = xdot/ydot;	//the decimation number of integer dot
	modnum = xdot%ydot;	//the decimation number of remainder dot
	decdot = (float)modnum/ydot;	//decimals
	dec_sum = 0.0;
	for(y=0; y<ydot; y++)
	{
		for(i=0; i<divnum; i++)
		{
			if(x_array[x] > temp_max)
			{
				temp_max = x_array[x];
			}
			x++;
		}
		dec_sum = dec_sum + decdot;
		if(dec_sum >= 1.0)	//if decdot >= 1.0, one more lost point
		{

			if(x_array[x] > temp_max)
			{
				temp_max = x_array[x];
			}
			dec_sum = dec_sum -1.0;
			x++;
		}
		y_array[y] = temp_max;
		temp_max = x_array[x];
	}
}
/**
 * @brief	search a maximum value on a array.
 * @param	x_array:array
 * @param	xdot:number of the point
 * @return	x_pos:the maximum position on array.
 */
static uint16_t cur_next_index;
static uint16_t search_maxamp(float * x_array, int64_t * f_array, uint32_t xdot)
{
	uint32_t i;
	float temp_max = x_array[0];
	uint16_t x_pos = 0;
	uint16_t zereslope_cnt = 0;

	for(i=2; i<xdot; i++,i++)

	{
		if(x_array[i] > temp_max)
		{
			temp_max = x_array[i];
			x_pos = i;
			zereslope_cnt = 0;
		}
		else if(x_array[i] == temp_max && (x_pos+2) == i)	//adjacent 2points's amp is the same
		{
			zereslope_cnt += 1;
			temp_max = x_array[i - zereslope_cnt/2];
			x_pos = i;
		}
	}
	cur_next_index = 0;
	return (x_pos>>1);
}
/**
 * @brief	search a next maximum value on a array.
 * @param	x_array:array
 * @param	cur_mrk_amp:current marker amplitude value;
 * @param	new_or_next_flag: =1: turn on a marker, =2:search the next peak;
 * @return	the position on array.
 */
uint16_t peak_list[400];
static uint16_t search_next_maxamp(float * x_array, int64_t *f_array, float cur_mrk_amp, uint8_t new_or_next_flag)
{
	uint16_t index;
	uint16_t pl_index = 0;	//peak list index
	uint16_t valley_index;
	uint16_t crest_index;
	uint8_t found_crest_flag = 0;	//=1:has been a wave crest
	uint8_t found_valley_flag = 0;	//=1:has been a wave valley
	uint16_t zeroslope_flag = 0;		//slope == 0 cnt flag
	uint8_t positive_slope_flag = 0;	//slope flag "/"
	uint8_t negative_slope_flag = 0;	//slope flag "\"
	if(x_array[0] > x_array[2])
	{
		crest_index = 0;
		found_crest_flag = 1;
		negative_slope_flag = 1;
	}
	else
	{
		valley_index = 0;
		found_valley_flag = 1;
		positive_slope_flag = 1;
	}
	for(index = 2; index <= CHART_WIDTH-2; index++)
	{
		if(x_array[(index-1)<<1] > x_array[index<<1])	//negative slope flag "\"
		{
			negative_slope_flag = 1;
			if(positive_slope_flag == 1)
			{
				found_crest_flag = 1;
				positive_slope_flag = 0;
				crest_index = index-1 - zeroslope_flag/2;
				if(found_valley_flag == 1)
				{
					if((x_array[crest_index<<1] - x_array[valley_index<<1]) > 1.0)	//crest - valley >1dB	or 1mV
					{
						peak_list[pl_index++] = crest_index;	//crest valid
						found_crest_flag = 0;
					}
				}
				found_valley_flag = 0;
			}
			zeroslope_flag = 0;
		}
		else if(x_array[(index-1)<<1] < x_array[index<<1])	//positive slope flag "/"
		{
			positive_slope_flag = 1;
			if(negative_slope_flag == 1)
			{
				found_valley_flag = 1;
				negative_slope_flag = 0;
				valley_index = index-1 - zeroslope_flag/2;
				if(found_crest_flag == 1)
				{
					if((x_array[crest_index<<1] - x_array[valley_index<<1]) > 1.0)	//crest - valley >1dB	or 1mV
					{
						peak_list[pl_index++] = crest_index;	//crest valid
					}
				}
				found_crest_flag = 0;
			}
			zeroslope_flag = 0;
		}
		else			//slope == 0 cnt flag
		{
			zeroslope_flag += 1;
		}
	}

	uint16_t i,j;
	float temp;
	//bubble sort
	for(i=0; i<pl_index; i++)
	{
		for(j= i+1; j<pl_index; j++)
		{

			if(x_array[peak_list[i]<<1] < x_array[peak_list[j]<<1])
			{
				temp = peak_list[i];
				peak_list[i] = peak_list[j];
				peak_list[j] = temp;
			}
		}
	}
	for(i=0; i<10; i++)
	{
//		debug("peak_list[%d] = %d, amp=%f\n",i , peak_list[i], x_array[peak_list[i]<<1]);
	}

	uint8_t k;
	if(new_or_next_flag == 1)	//turn on the new marker
	{

		uint8_t l = 0;
		uint8_t move_next_flag = 0;
		if(pl_index > 0)
		{
			cur_next_index = 0;
			debug("cur_next_index = %d\n",cur_next_index);
			for(l=0; l<4; l++)
			{
				if(l == pl_index)
				{
					l = pl_index-1;
					if(f_array[peak_list[l]] < spec_rbw)
						return peak_list[l+1];
					else
						return (peak_list[l]);
				}
				for(k=0; k<4; k++)
				{
					if( mrk_onoff[k] == ON && spec_mrk_xy[k].x == peak_list[l] && k != marker_cnt)
					{
						move_next_flag = 1;
					}
				}
				if(move_next_flag == 1)
				{
					move_next_flag = 0;
				}
				else
				{
					if(f_array[peak_list[l]] < spec_rbw)
						return peak_list[l+1];
					else
						return (peak_list[l]);
				}
			}
		}
		else
		{
			return (399);
		}
		debug("return peak_list[%d] =%d\n",l,peak_list[l]);
		if(f_array[peak_list[l]] < spec_rbw)
			return peak_list[l+1];
		else
			return (peak_list[l]);
	}
	else	//to next peak
	{
		for(k=cur_next_index; k<pl_index; k++)
		{
			if(cur_mrk_amp == x_array[peak_list[k]<<1])
			{
				if(spec_mrk_xy[marker_cnt].x != peak_list[k])
				{
					debug("return peak_list[%d] =%d\n",k,peak_list[k]);
					cur_next_index = k;
					debug("cur_next_index = %d\n",cur_next_index);
					if(f_array[peak_list[k]] < spec_rbw)
						return peak_list[k+1];
					else
						return (peak_list[k]);
				}
			}
			else if(cur_mrk_amp > x_array[peak_list[k]<<1])
			{
				debug("return peak_list[%d] =%d\n",k,peak_list[k]);
				if(f_array[peak_list[k]] < spec_rbw)
					return peak_list[k+1];
				else
					return (peak_list[k]);
			}
		}
	}
	return  0;
}
uint16_t peak_list_r[400];
uint16_t search_peak_record(float * amp_array,int64_t *freq)
{
	uint16_t index;
	uint16_t pl_index = 0;	//peak list index
	uint16_t valley_index;
	uint16_t crest_index;
	uint8_t found_crest_flag = 0;	//=1:have a wave crest
	uint8_t found_valley_flag = 0;	//=1:have a wave valley
	uint16_t zeroslope_flag = 0;		//slope == 0 cnt flag
	uint8_t positive_slope_flag = 0;	//slope flag "/"
	uint8_t negative_slope_flag = 0;	//slope flag "\"
	uint16_t l;
	float spec_peak_threshold_dBm;
	float x_array[800];	//dBm
	int64_t freq_array[800];
	extern pthread_mutex_t mutex1;
	pthread_mutex_lock(&mutex1);
	for(l=0; l<800; l++)
	{
		freq_array[l] = freq[l];
	}
	switch(spec_unit)
	{
		case SPEC_dBm:	{
			spec_peak_threshold_dBm = spec_peak_threshold;
			for(l=0; l<800; l++)
			{
				x_array[l] = amp_array[l<<1];
			}
		}	break;
		case SPEC_dBuV:	{
			spec_peak_threshold_dBm = spec_peak_threshold - 107;
			for(l=0; l<800; l++)
			{
				x_array[l] = amp_array[l<<1] - 107;
			}
		}	break;
		case SPEC_dBuA:	{
			spec_peak_threshold_dBm = spec_peak_threshold - 73;
			for(l=0; l<800; l++)
			{
				x_array[l] = amp_array[l<<1] - 73;
			}
		}	break;
		case SPEC_dBuV_m:	{
			spec_peak_threshold_dBm = spec_peak_threshold - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB;
			for(l=0; l<800; l++)
			{
				x_array[l] = amp_array[l<<1] - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB;
			}
		}	break;
		case SPEC_dBW_mm:	{
			spec_peak_threshold_dBm = spec_peak_threshold + 145.8- 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB;
			for(l=0; l<800; l++)
			{
				x_array[l] = amp_array[l<<1] + 145.8 - 77.2 - 20*log10((double)spec_stop/1000000) + spec_GantdB;
			}
		}	break;
		case SPEC_VOLT:	{
			spec_peak_threshold_dBm = 20*log10(spec_peak_threshold) - 107;
			for(l=0; l<800; l++)
			{
				x_array[l] = 20*log10(amp_array[l<<1]) - 107;
			}
		}	break;
		case SPEC_WATT:	{
			spec_peak_threshold_dBm = 10*log10(spec_peak_threshold);
			for(l=0; l<800; l++)
			{
				x_array[l] = 10*log10(amp_array[l<<1]);
			}
		}	break;
		default:	{
			for(l=0; l<800; l++)
			{
				x_array[l] = amp_array[l<<1];
			}
		} break;
	}
	pthread_mutex_unlock(&mutex1);

	if(x_array[0] > x_array[1])
	{
		crest_index = 0;
		found_crest_flag = 1;
		negative_slope_flag = 1;
	}
	else
	{
		valley_index = 0;
		found_valley_flag = 1;
		positive_slope_flag = 1;
	}
	for(index = 1; index <= CHART_WIDTH-2; index++)
	{
		if(x_array[(index-1)] > x_array[index])	//negative slope flag "\"
		{
			negative_slope_flag = 1;
			if(positive_slope_flag == 1)
			{
				found_crest_flag = 1;
				positive_slope_flag = 0;
				crest_index = index-1 - zeroslope_flag/2;
				if(found_valley_flag == 1)
				{		//((x_array[crest_index] - x_array[valley_index]) > peak_VppdB) && 															
					if((x_array[crest_index] >= spec_peak_threshold_dBm) && freq_array[crest_index] > spec_rbw && freq_array[crest_index] > 9000)
					{
						peak_list_r[pl_index++] = crest_index;	//crest valid
						found_crest_flag = 0;
					}
				}
				found_valley_flag = 0;
			}
			zeroslope_flag = 0;
		}
		else if(x_array[(index-1)] < x_array[index])	//positive slope flag "/"
		{
			positive_slope_flag = 1;
			if(negative_slope_flag == 1)
			{
				found_valley_flag = 1;
				negative_slope_flag = 0;
				valley_index = index-1 - zeroslope_flag/2;
				if(found_crest_flag == 1)
				{	//((x_array[crest_index] - x_array[valley_index]) > peak_VppdB)	&&									
					if((x_array[crest_index] >= spec_peak_threshold_dBm) && freq_array[crest_index] > spec_rbw && freq_array[crest_index] > 9000)
					{
						peak_list_r[pl_index++] = crest_index;	//crest valid
					}
				}
				found_crest_flag = 0;
			}
			zeroslope_flag = 0;
		}
		else			//slope == 0 cnt flag
		{
			zeroslope_flag += 1;
		}
	}

	uint16_t i,j;
	float temp;
	//bubble sort
	if(pl_index > 1)
	{
		for(i=0; i<pl_index; i++)
		{
			for(j= i+1; j<pl_index; j++)
			{
				if(x_array[peak_list_r[i]] < x_array[peak_list_r[j]])
				{
					temp = peak_list_r[i];
					peak_list_r[i] = peak_list_r[j];
					peak_list_r[j] = temp;
				}
			}
		}
	}
//	for(i=0; i<pl_index; i++)
//	{
//		debug("peak_list_r[%d] = %d, amp=%f, freq=%ld\n",i , peak_list_r[i], x_array[peak_list_r[i]<<1],freq[peak_list_r[i]]);
//	}

#if	OCCURRENCE_PROBABILITY
	for(i=0; i<pl_index; i++)
	{
		peak_occur_per_frame.peak_freq_per_frame[i] = freq_array[peak_list_r[i]];
		peak_occur_per_frame.peak_amp_per_frame[i] = x_array[peak_list_r[i]];
	}
	pl_index_per_frame = pl_index;
#endif

	uint8_t k;
	j = 0;
	//array cat:peak_record200 = peak_record200(100) + peak_list_r(100)
	uint8_t cat_index;
	for(cat_index = 0; cat_index<100; cat_index++)
	{
		if(peak_record200.amp[cat_index]< -299 && peak_record200.freq[cat_index] == 0)
			break;
	}
	if(pl_index > (SPEC_PEAKLIST_NUM - 11))
	{
		for(i=0; i<(SPEC_PEAKLIST_NUM - 10); i++)
		{
			peak_record200.amp[cat_index+i] = x_array[peak_list_r[i]];
			peak_record200.freq[cat_index+i] = freq_array[peak_list_r[i]];
		}
//		for(i=0; i<50; i++)
//			debug("1:peak_record20.freq[%d] = %ld, peak_record20.amp[%d]=%f\n", i, peak_record20.freq[i], i, peak_record20.amp[i]);
	}
	else
	{
		for(i=0; i<pl_index; i++)
		{
			peak_record200.amp[cat_index+i] = x_array[peak_list_r[i]];
			peak_record200.freq[cat_index+i] = freq_array[peak_list_r[i]];
		}
//		for(i=0; i<(10+pl_index); i++)
//			debug("2:peak_record20.freq[%d] = %ld, peak_record20.amp[%d]=%f\n", i, peak_record20.freq[i], i, peak_record20.amp[i]);
	}
	//amplitude bubble sort
	float amp_temp;
	int64_t freq_temp;
	for(i=0; i<SPEC_PEAKLIST_NUM200-1; i++)
	{
		for(j= i+1; j<SPEC_PEAKLIST_NUM200; j++)
		{
			if(peak_record200.amp[i] < peak_record200.amp[j])
			{
				amp_temp = peak_record200.amp[i];
				freq_temp = peak_record200.freq[i];
				peak_record200.amp[i] = peak_record200.amp[j];
				peak_record200.freq[i] = peak_record200.freq[j];
				peak_record200.amp[j] = amp_temp;
				peak_record200.freq[j] = freq_temp;
			}
		}
	}
//	for(i=0; i<50; i++)
//		debug("3:peak_record20.freq[%d] = %ld, peak_record20.amp[%d]=%f\n", i, peak_record20.freq[i], i, peak_record20.amp[i]);
	//remove the array element less than the freqgap
	for(i=0; i<(SPEC_PEAKLIST_NUM200 - 1); i++)
	{
		for(j= i+1; j<SPEC_PEAKLIST_NUM200; j++)
		{
			if(peak_record200.freq[i] > peak_record200.freq[j])
			{
				if(peak_record200.freq[j] == 0 && peak_record200.amp[j] == SPEC_PEAKLIST_AMP_INF)
					break;
				if(peak_record200.freq[i] - peak_record200.freq[j] < peak_freq_gap)
				{
					for(k=j; k<(SPEC_PEAKLIST_NUM200-1); k++)
					{
						peak_record200.freq[k] = peak_record200.freq[k+1];
						peak_record200.amp[k] = peak_record200.amp[k+1];
					}
					peak_record200.freq[SPEC_PEAKLIST_NUM200-1] = 0;
					peak_record200.amp[SPEC_PEAKLIST_NUM200-1] = SPEC_PEAKLIST_AMP_INF;
					j -= 1;
				}
			}
			else
			{
				if(peak_record200.freq[j] == 0 && peak_record200.amp[j] == SPEC_PEAKLIST_AMP_INF)
					break;
				if(peak_record200.freq[j] - peak_record200.freq[i] < peak_freq_gap )
				{
					for(k=j; k<(SPEC_PEAKLIST_NUM200-1); k++)
					{
						peak_record200.freq[k] = peak_record200.freq[k+1];
						peak_record200.amp[k] = peak_record200.amp[k+1];
					}
					peak_record200.freq[SPEC_PEAKLIST_NUM200-1] = 0;
					peak_record200.amp[SPEC_PEAKLIST_NUM200-1] = SPEC_PEAKLIST_AMP_INF;
					j -= 1;
				}
			}
		}
	}
//	for(i=0; i<50; i++)
//		debug("4:peak_record20.freq[%d] = %ld, peak_record20.amp[%d]=%f\n", i, peak_record20.freq[i], i, peak_record20.amp[i]);
	peak_record_spam_modify_refresh(spec_peak_threshold_dBm);
#if	OCCURRENCE_PROBABILITY
	peak_occurrence_probability_counter(spec_peak_threshold_dBm);
#endif
	j = 0;
	for(i=0; i<200; i++)
	{
		if(peak_record200.amp[i] > spec_peak_threshold_dBm )
		{
			peak_record20.amp[j] = peak_record200.amp[i];
//			printf_str("peak_record.amp1 = %lf\n",peak_record20.amp[i]);
			peak_record20.freq[j] = peak_record200.freq[i];
			peak_record20.occur_prob[j] = peak_record200.occur_prob[i];
			peak_record20.occur_start_time[j] =peak_record200.occur_start_time[i];
			peak_record20.occur_end_time[j] = peak_record200.occur_end_time[i];
			peak_record20.monitor_time[j] = peak_record200.monitor_time[i];
			j++;
			if(j == 100)
				break;
		}
	}
	if(j < 100)
	{
		for(;j<100; j++)
		{
			peak_record20.amp[j] = SPEC_PEAKLIST_AMP_INF;
			peak_record20.freq[j] = 0;
			peak_record20.occur_prob[j] = 0;

		}
	}

	peak_record20Str peak_record20_temp;
	//------occupancy filter---------------
	if(peak_occufilter_onoff_enable == true)
	{
		j = 0;
		if(peak_occufilter_mid_enable == true)
		{
			for(i=0; i<100; i++)
			{
				if(peak_record20.occur_prob[i] <= peak_occufilter_h && peak_record20.occur_prob[i] >= peak_occufilter_l && peak_record20.freq[i] != 0)
				{
					peak_record20_temp.amp[j] = peak_record20.amp[i];
					peak_record20_temp.freq[j] = peak_record20.freq[i];
					peak_record20_temp.occur_prob[j] = peak_record20.occur_prob[i];
					peak_record20_temp.occur_start_time[j] =peak_record20.occur_start_time[i];
					peak_record20_temp.occur_end_time[j] = peak_record20.occur_end_time[i];
					peak_record20_temp.monitor_time[j] = peak_record20.monitor_time[i];
					j++;
				}
			}
		}
		else
		{
			for(i=0; i<100; i++)
			{
				if((peak_record20.occur_prob[i] > peak_occufilter_h || peak_record20.occur_prob[i] < peak_occufilter_l) && peak_record20.freq[i] != 0)
				{
					peak_record20_temp.amp[j] = peak_record20.amp[i];
					peak_record20_temp.freq[j] = peak_record20.freq[i];
					peak_record20_temp.occur_prob[j] = peak_record20.occur_prob[i];
					peak_record20_temp.occur_start_time[j] =peak_record20.occur_start_time[i];
					peak_record20_temp.occur_end_time[j] = peak_record20.occur_end_time[i];
					peak_record20_temp.monitor_time[j] = peak_record20.monitor_time[i];
					j++;
				}
			}
		}

		for(i=0; i<j; i++)
		{
			peak_record20.amp[i] = peak_record20_temp.amp[i];
//			printf_str("peak_record.amp2 = %lf\n",peak_record20.amp[i]);
			peak_record20.freq[i] = peak_record20_temp.freq[i];
			peak_record20.occur_prob[i] = peak_record20_temp.occur_prob[i];
			peak_record20.occur_start_time[i] = peak_record20_temp.occur_start_time[i];
			peak_record20.occur_end_time[i] = peak_record20_temp.occur_end_time[i];
			peak_record20.monitor_time[i] = peak_record20_temp.monitor_time[i];
		}
		for(;j<100; j++)
		{
			peak_record20.amp[j] = SPEC_PEAKLIST_AMP_INF;
			peak_record20.freq[j] = 0;
			peak_record20.occur_prob[j] = 0;
		}
	}
//	printf_str("peak_record.amp = %lf\n",peak_record20.amp[0]);
	//-------frequency round--------------------------------------peak_freqround_space
	if(spec_peak_freqround_onoff_enable == true)
	{
		for(i=0; i<100; i++)
		{
			if(peak_record20.freq[i] == 0 || peak_record20.amp[i] < (SPEC_PEAKLIST_AMP_INF+1))
			{
				break;
			}
			else
			{
				if(peak_record20.freq[i] >= peak_freqround_start)
					peak_record20.freq[i] = peak_freqround_start + (int64_t)((float)(peak_record20.freq[i] - peak_freqround_start)/peak_freqround_space + 0.5) * peak_freqround_space;
				else
					peak_record20.freq[i] = peak_freqround_start - (int64_t)((float)(peak_freqround_start - peak_record20.freq[i])/peak_freqround_space + 0.5) * peak_freqround_space;
			}
		}
	}

	//copy peak_record20(10) to peak_record(10)
	if(b_peak_list_read_display == false)
	{
		for(i=0; i<10; i++)
		{
			peak_record.amp[i] = peak_record20.amp[i];
			peak_record.freq[i] = peak_record20.freq[i];
			peak_record.occur_prob[i] = peak_record20.occur_prob[i];
		}
	}
	return  0;
}
/**
 * @brief	array[x] decimation to array[y], decimation format: Maximum
 * @brief	and Via N(number of points) and  sample rate calculate freqency on per max amplitude value. epuation: (Fn = (n-1)*Fs/N).(0,1,2,...dot)
 * @param	xdot,ydot:the array of points,for example:2048 dot decimation to CHART_WIDTH dot, default:ydot=CHART_WIDTH, xdot > ydot.
 * @param	Fs:sample rates.unit:Hz
 */
void decmax_xtoy_cal_freq(float * x_array,float *y_array,uint32_t xdot,uint16_t ydot,int64_t *f_array,uint32_t Fs)
{
	uint32_t i;
	uint32_t divnum,modnum;
	float decdot,dec_sum;
	uint32_t n = 0;
	uint32_t x = 0;
	uint16_t y = 0;
	float temp_max = x_array[0];
//	maxamp_dot.amp = x_array[0];
	float FsdivN = (float)Fs/xdot;
	divnum = xdot/ydot;	//the decimation number of integer dot
	modnum = xdot%ydot;	//the decimation number of remainder dot
	decdot = (float)modnum/ydot;	//decimals
	dec_sum = 0.0;
	for(y=0; y<ydot; y++)
	{
		for(i=0; i<divnum; i++)
		{
			if(x_array[x] > temp_max)
			{
				temp_max = x_array[x];
				n = x;
			}
			x++;
		}
		dec_sum = dec_sum + decdot;
		if(dec_sum >= 1.0)	//if decdot >= 1.0, one more lost point
		{
			if(x_array[x] > temp_max)
			{
				temp_max = x_array[x];
				n = x;
			}
			dec_sum = dec_sum -1.0;
			x++;
		}
		y_array[y] = temp_max;
		f_array[y] = (int64_t)((n)*FsdivN);
//		debug("x = %d, freq[%d] = %ldHz\r\n",n,y,f_array[y]);//for debug
//		if(temp_max > maxamp_dot.amp)
//		{
//			maxamp_dot.amp = temp_max;
//			maxamp_dot.freq = f_array[y];
//			maxamp_dot.x = y;
//		}
		temp_max = x_array[x];
		n = x;
	}
}
/**
 * @brief	array[x] decimation to array[y], decimation format: Maximum,
 * @brief	and Via N(number of points) and  sample rate calculate freqency on per max amplitude value. epuation: (Fn = (n-1)*Fs/N).(0,1,2,...dot)
 * @param	xdot,ydot:the array of points,for example:2048 dot decimation to CHART_WIDTH dot, default:ydot=DB_CHART_WIDTH, xdot > ydot.
 * @param	Fs:sample rates.unit:Hz
 */
void decmaxmin_xtoy_cal_freq(float * x_array,float *y_array,uint32_t xdot,uint16_t ydot,int64_t *f_array,uint32_t Fs)
{
	uint32_t i;
	uint32_t divnum,modnum;
	float decdot,dec_sum;
	uint32_t n = 0;
	uint32_t x = 0;
	uint16_t y = 0;
	float temp_max = x_array[0];
	float temp_min = x_array[0];
//	maxamp_dot.amp = x_array[0];
	float FsdivN = (float)Fs/xdot;
	divnum = xdot/(ydot>>1);	//the decimation number of integer dot
	modnum = xdot%(ydot>>1);	//the decimation number of remainder dot
	decdot = (float)modnum/(ydot>>1);	//decimals
	dec_sum = 0.0;
	for(y=0; y<ydot; y++)
	{
		for(i=0; i<divnum; i++)
		{
			if(x_array[x] > temp_max)
			{
				temp_max = x_array[x];
				n = x;
			}
			else if(x_array[x] < temp_min)
			{
				temp_min = x_array[x];
//				n = x;
			}
			x++;
		}
		dec_sum = dec_sum + decdot;
		if(dec_sum >= 1.0)	//if decdot >= 1.0, one more lost point
		{
			if(x_array[x] > temp_max)
			{
				temp_max = x_array[x];
				n = x;
			}
			else if(x_array[x] < temp_min)
			{
				temp_min = x_array[x];
//				n = x;
			}
			dec_sum = dec_sum -1.0;
			x++;
		}
		y_array[y++] = temp_max;
		y_array[y] = temp_min;
		f_array[y>>1] = (int64_t)((n)*FsdivN);
//		debug("x = %d, freq[%d] = %ldHz\r\n",n,y>>1,f_array[y>>1]);//for debug
//		if(temp_max > maxamp_dot.amp)
//		{
//			maxamp_dot.amp = temp_max;
//			maxamp_dot.freq = f_array[y>>1];
//			maxamp_dot.x = y>>1;
//		}
		temp_max = x_array[x];
		temp_min = x_array[x];
		n = x;
	}
}

/**
 * @brief	calculate maximum value and save to y_array
 * @param	x_array:source; y_array:target; dots:DB_CHART_WIDTH
 */
void init_maxhold_array(plot_arrayStr * x_array, plot_arrayStr * y_array,uint16_t dot)
{
	uint16_t i;

	for(i=0; i<dot; i+=2)	//DB_CHART_WIDTHdots
	{
		y_array->amp[i] = x_array->amp[i];
		y_array->amp[i+1] = x_array->amp[i];
		y_array->freq[i>>1] = x_array->freq[i>>1];
	}
}
/**
 * @brief	calculate maximum value and save to y_array
 * @param	x_array:source; y_array:target
 */
void cal_maxhold_array(plot_arrayStr * x_array,plot_arrayStr * y_array,uint16_t dot)
{
	uint16_t i;

	for(i=0; i<dot; i+=2)
	{
		if(x_array->amp[i] > y_array->amp[i])
		{
			y_array->amp[i] = x_array->amp[i];
			y_array->amp[i+1] = x_array->amp[i];
			y_array->freq[i>>1] = x_array->freq[i>>1];
		}
	}
}

/**
 * @brief	calculate maximum value and save to y_array
 * @param	x_array:source; y_array:target; dots:DB_CHART_WIDTH
 */
void init_minhold_array(plot_arrayStr * x_array, plot_arrayStr * y_array,uint16_t dot)
{
	uint16_t i;

	for(i=1; i<dot; i += 2)	//DB_CHART_WIDTH dots
	{
		y_array->amp[i-1] = x_array->amp[i];
		y_array->amp[i] = x_array->amp[i];
		y_array->freq[i>>1] = x_array->freq[i>>1];
	}
}
/**
 * @brief	calculate maximum value and save to y_array
 * @param	x_array:source; y_array:target
 */
void cal_minhold_array(plot_arrayStr * x_array,plot_arrayStr * y_array,uint16_t dot)
{
	uint16_t i;

	for(i=1; i<dot; i+=2)
	{
		if(x_array->amp[i] < y_array->amp[i])
		{
			y_array->amp[i-1] = x_array->amp[i];
			y_array->amp[i] = x_array->amp[i];
			y_array->freq[i>>1] = x_array->freq[i>>1];
		}
	}
}

/**
 * @brief	calculate maximum value and save to y_array
 * @param	x_array:source; y_array:target; dots:DB_CHART_WIDTH
 */
void init_view_array(plot_arrayStr * x_array, plot_arrayStr * y_array,uint16_t dot)
{
	uint16_t i;

	for(i=0; i<dot; i++)	//DB_CHART_WIDTHdots
	{
		y_array->amp[i] = x_array->amp[i];
		i++;
		y_array->amp[i] = x_array->amp[i];
		y_array->freq[i>>1] = x_array->freq[i>>1];
	}
}

/**
 * @brief  get y coordinate by y_amplitude
 * @param  y_amp:amplitude, chart:current chart object.
 */
lv_coord_t get_coordt_y(lv_obj_t * chart,float y_amp)
{
	lv_coord_t coord_y;
	float y_tmp;

	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
//    lv_coord_t y1_ofs = chart->coords.y1;
//    lv_coord_t y2_ofs = chart->coords.y2;

	y_tmp = ( y_amp - ext->ymin) * spec_chart_height;
	y_tmp = y_tmp / (ext->ymax - ext->ymin);
	coord_y = (lv_coord_t)(spec_chart_height - y_tmp + 0.5);// +0.5:rounding off

	if(coord_y < 1)
	{
		coord_y = 0;
	}
	else if(coord_y > spec_chart_height)
	{
		coord_y = spec_chart_height;
	}

	return coord_y;
}

/**
 *	@brief	update and display ta text and add unit; frequency's unit adjust, MHz:>=1000000Hz; KHz:<1000000Hz;(use to:center, span, etc...)
 *	@param
 */
static void dis_ta_text_adduint(int64_t i_freq,lv_obj_t * ta)
{
	char *a = (char *)malloc(sizeof(char)*20);
	double f_temp;

	if(i_freq >= 1000000000)
	{
		f_temp = (double)i_freq/1000000000;
		if(i_freq%1000000000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100000000 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10000000 == 0)
			sprintf(a,"%.2f",f_temp);
		else if(i_freq%1000000 == 0)
			sprintf(a,"%.3f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(a,"%.4f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(a,"%.5f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(a,"%.6f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.7f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.8f",f_temp);
		else
			sprintf(a,"%.9f",f_temp);
		strcat(a," GHz");
		//debug("a=%s\n",a);
	}
	else if(i_freq >= 1000000 || i_freq <= -1000000)
	{
		f_temp = (double)i_freq/1000000;
		if(i_freq%1000000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100000 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10000 == 0)
			sprintf(a,"%.2f",f_temp);
		else if(i_freq%1000 == 0)
			sprintf(a,"%.3f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.4f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.5f",f_temp);
		else
			sprintf(a,"%.6f",f_temp);
		strcat(a," MHz");
		//debug("a=%s\n",a);
	}
	else
	{
		f_temp = (double)i_freq/1000;

		if(i_freq%1000 == 0)
			sprintf(a,"%.0f",f_temp);
		else if(i_freq%100 == 0)
			sprintf(a,"%.1f",f_temp);
		else if(i_freq%10 == 0)
			sprintf(a,"%.2f",f_temp);
		else
			sprintf(a,"%.3f",f_temp);
		strcat(a," kHz");
		//debug("a=%s\n",a);
	}
	lv_ta_set_text(ta,a);
	free(a);
}

/**
 * @brief  span parameter align to right of chart
 * @param	ta: text area
 */
 void span_param_align_right(lv_obj_t * ta)
{
	uint16_t ret_pos;
	ret_pos = lv_ta_get_cursor_pos(ta);
//	debug("cursor_pos = %d\n",ret_pos);
	const char * p_ret_char;
	p_ret_char = lv_ta_get_text(ta);
//	debug("ret_ta_char = %s\n",p_ret_char);
	uint8_t i,pos_ofs = 0;
	for(i=0; i<ret_pos; i++)
	{
		if(p_ret_char[i] == '.')			//'.' w_px = 3
			pos_ofs += 3;
		else if(p_ret_char[i] == '1')		//'1' w_px = 5
			pos_ofs += 5;
		else if(p_ret_char[i] == ' ')
			pos_ofs += 7;
		else if(p_ret_char[i] == 'z')
			pos_ofs += 9;
		else if(p_ret_char[i] == 'k')
			pos_ofs += 10;
		else if(p_ret_char[i] == '4')
			pos_ofs += 12;
		else
			pos_ofs += 11;
	}
	pos_ofs += ret_pos * style_ta_span.text.letter_space;	//letter space = 2
	pos_ofs += 4;	//The actual calibration +4 pix
	lv_obj_set_pos(ta_span,SPEC_SPAN_TA_LAST_POS_X - pos_ofs,SPEC_SPAN_TA_POS_Y);
	lv_obj_set_size(ta_span, pos_ofs,28);
	lv_ta_set_style(ta_span,LV_TA_STYLE_BG, &style_ta_span);
	if(spec_cs_ss_flag == 0)
	{
		if(str_lan_theme.en_lan == ENGLISH)
			lv_obj_set_pos(lab_span,SPEC_SPAN_TA_LAST_POS_X - pos_ofs - 53,SPEC_SPAN_LAB_POS_Y);
		else
			lv_obj_set_pos(lab_span,SPEC_SPAN_TA_LAST_POS_X - pos_ofs - 47,SPEC_SPAN_LAB_POS_Y);
	}
	else
	{
		if(str_lan_theme.en_lan == ENGLISH)
			lv_obj_set_pos(lab_span,SPEC_SPAN_TA_LAST_POS_X - pos_ofs - 52,SPEC_SPAN_LAB_POS_Y);
		else
			lv_obj_set_pos(lab_span,SPEC_SPAN_TA_LAST_POS_X - pos_ofs - 47,SPEC_SPAN_LAB_POS_Y);
	}
}
/**
 * @brief  center parameter align to left of chart
 * @param	ta: text area
 */
void center_param_align_left(lv_obj_t * ta)
{
	uint16_t ret_pos;
	ret_pos = lv_ta_get_cursor_pos(ta);
	const char * p_ret_char;
	p_ret_char = lv_ta_get_text(ta);
	uint8_t i,pos_ofs = 0;
	for(i=0; i<ret_pos; i++)
	{
		if(p_ret_char[i] == '.')			//'.' w_px = 3
			pos_ofs += 3;
		else if(p_ret_char[i] == '1')		//'1' w_px = 5
			pos_ofs += 5;
		else if(p_ret_char[i] == ' ')
			pos_ofs += 7;
		else if(p_ret_char[i] == 'z')
			pos_ofs += 9;
		else if(p_ret_char[i] == 'k')
			pos_ofs += 10;
		else if(p_ret_char[i] == '4')
			pos_ofs += 12;
		else
			pos_ofs += 11;
	}
	pos_ofs += ret_pos*style_ta_center.text.letter_space;	//letter space = 2

	if(spec_cs_ss_flag == 0)
	{
		if(str_lan_theme.en_lan == ENGLISH)
			lv_obj_set_pos(ta_center,SPEC_CENTER_TA_POS_X, SPEC_CENTER_TA_POS_Y);
		else
			lv_obj_set_pos(ta_center,SPEC_CENTER_TA_POS_X - 29, SPEC_CENTER_TA_POS_Y);
	}
	else
	{
		if(str_lan_theme.en_lan == ENGLISH)
			lv_obj_set_pos(ta_center,SPEC_CENTER_TA_POS_X - 14, SPEC_CENTER_TA_POS_Y);
		else
			lv_obj_set_pos(ta_center,SPEC_CENTER_TA_POS_X - 27, SPEC_CENTER_TA_POS_Y);
	}
	lv_obj_set_size(ta_center, pos_ofs + 4, 28);

}
/**
 * @brief  initial center unit: (GHz MHz kHz Hz)
 * @param
 */
void init_param_center_uint(void)
{
	if(spec_cs_ss_flag == 0)
	{
		dis_ta_text_adduint(spec_center,ta_center);
	}
	else
	{
		dis_ta_text_adduint(spec_start,ta_center);
	}
	center_param_align_left(ta_center);
}
/**
 * @brief  initial span unit: (GHz MHz kHz Hz)
 * @param
 */
void init_param_span_uint(void)
{
	if(spec_cs_ss_flag == 0)
	{
		dis_ta_text_adduint(spec_span,ta_span);
	}
	else
	{
		dis_ta_text_adduint(spec_stop,ta_span);
	}
	span_param_align_right(ta_span);
}

/**
 * @brief  initial bottom param display bar. include:Freq center, Span
 * @param
 */
void init_center_span_paramBar(void)
{
	if(lab_center == NULL)
		lab_center = lv_label_create(app_father_obj_lab, NULL);
	if(lab_span == NULL)
		lab_span = lv_label_create(app_father_obj_lab, NULL);

	/*Create anew style*/
	lv_style_copy(&style_param_lab_center, &lv_style_plain);
	style_param_lab_center.text.font = LV_FONT_DEFAULT;
	style_param_lab_center.text.letter_space = 2;
	style_param_lab_center.text.line_space = 1;
	style_param_lab_center.line.width = 1;
	style_param_lab_center.text.color = LV_COLOR_HEX(0xffffff);
	style_param_lab_center.body.empty = false;
	style_param_lab_center.body.main_color = LV_COLOR_TEAL;
	style_param_lab_center.body.grad_color = LV_COLOR_TEAL;
//	style_param_lab_center.body.border.color = LV_COLOR_WHITE;
	style_param_lab_center.body.border.opa = LV_OPA_100;
	style_param_lab_center.body.border.width = 0;
	style_param_lab_center.body.padding.hor = 3;
	style_param_lab_center.body.padding.ver = 3;
	style_param_lab_center.body.radius = 2;
	lv_style_copy(&style_param_lab_span, &style_param_lab_center);

	lv_obj_set_style(lab_center, &style_param_lab_center);
	lv_obj_set_style(lab_span, &style_param_lab_span);
	lv_label_set_body_draw(lab_center,true);
	lv_label_set_body_draw(lab_span,true);

	if(spec_cs_ss_flag == 0)	//center and span mode
	{
		lv_obj_set_pos(lab_center,SPEC_CENTER_LAB_POS_X,SPEC_CENTER_LAB_POS_Y);
		lv_obj_set_pos(lab_span,SPEC_SPAN_LAB_POS_X,SPEC_SPAN_LAB_POS_Y);

		lv_label_set_text(lab_center, cp_center[str_lan_theme.en_lan][APP_SPEC_NAME]);
		lv_label_set_text(lab_span, cp_span[str_lan_theme.en_lan][APP_SPEC_NAME]);
	}
	else	//start and stop mode
	{
		lv_obj_set_pos(lab_center,SPEC_CENTER_LAB_POS_X,SPEC_CENTER_LAB_POS_Y);
		lv_obj_set_pos(lab_span,SPEC_SPAN_LAB_POS_X,SPEC_SPAN_LAB_POS_Y);

		lv_label_set_text(lab_center, cp_start[str_lan_theme.en_lan][APP_SPEC_NAME]);
		lv_label_set_text(lab_span, cp_stop[str_lan_theme.en_lan][APP_SPEC_NAME]);
	}

	init_param_ta_text();

//	cs_ss_switch_func(1);
//	span_param_align_right(ta_span);
}

static void fresh_top_param_val(void)
{
//	update_reflev_and_unit();
	dis_lab_text_adduint((int64_t)spec_rbw, lab_right_rbw_val);

	reflesh_sweeptime_display();

	switch(spec_detect)
	{
		case SPEC_APEAK:	lv_label_set_text(lab_right_detection_val, "APeak");	break;
		case SPEC_PEAK:		lv_label_set_text(lab_right_detection_val, "Peak");		break;
		case SPEC_NPEAK:	lv_label_set_text(lab_right_detection_val, "NPeak");	break;
		case SPEC_AVERAGE:	lv_label_set_text(lab_right_detection_val, "AVG");	break;
		case SPEC_RMS:		lv_label_set_text(lab_right_detection_val, "RMS");		break;
		case SPEC_SAMPLE:		lv_label_set_text(lab_right_detection_val, "Samp");		break;
		default:break;
	}
//	spec_reflev_dis = spec_reflev + spec_ref_offset_dB;
	update_reflev_and_unit();
	spec_update_scale_ruler();
}
void fresh_inchart_param_pos(void)
{
	uint8_t j=0;
	if(lv_obj_get_hidden(lab_inchart_refoffset) == false)
	{
		lv_obj_set_pos(lab_inchart_refoffset,60,j*20 + 3);
		lv_obj_set_pos(lab_inchart_refoffset_val,120,j*20 + 3);
		j++;
	}
	if(lv_obj_get_hidden(lab_inchart_preatt) == false)
	{
		lv_obj_set_pos(lab_inchart_preatt,60,j*20 + 3);
		lv_obj_set_pos(lab_inchart_preatt_val,93,j*20 + 3);
		j++;
	}
	if(lv_obj_get_hidden(lab_inchart_preamp) == false)
	{
		lv_obj_set_pos(lab_inchart_preamp,60,j*20 + 3);
		lv_obj_set_pos(lab_inchart_preamp_val,93,j*20 + 3);
		j++;
	}
	if(lv_obj_get_hidden(lab_inchart_Gant) == false)
	{
		lv_obj_set_pos(lab_inchart_Gant,60,j*20 + 3);
		lv_obj_set_pos(lab_inchart_Gant_val,93,j*20 + 3);
		j++;
	}
	if(lv_obj_get_hidden(lab_inchart_trg) == false)
	{
		lv_obj_set_pos(lab_inchart_trg,60,j*20 + 3);
		lv_obj_set_pos(lab_inchart_trg_val,93,j*20 + 3);
		j++;
	}
	if(lv_obj_get_hidden(lab_inchart_peakthreshold) == false)
	{
		lv_obj_set_pos(lab_inchart_peakthreshold,60,j*20 + 3);
		lv_obj_set_pos(lab_inchart_peakthreshold_val,93,j*20 + 3);
		j++;
	}
	if(lv_obj_get_hidden(lab_inchart_peakfreqgap) == false)
	{
		lv_obj_set_pos(lab_inchart_peakfreqgap,60,j*20 + 3);
		lv_obj_set_pos(lab_inchart_peakfreqgap_val,100,j*20 + 3);
		j++;
	}
	if(lv_obj_get_hidden(lab_inchart_peakOFH) == false)
	{
		lv_obj_set_pos(lab_inchart_peakOFH,60,j*20 + 3);
		lv_obj_set_pos(lab_inchart_peakOFH_val,93,j*20 + 3);
		j++;
	}
	if(lv_obj_get_hidden(lab_inchart_peakOFL) == false)
	{
		lv_obj_set_pos(lab_inchart_peakOFL,60,j*20 + 3);
		lv_obj_set_pos(lab_inchart_peakOFL_val,93,j*20 + 3);
		j++;
	}
	if(lv_obj_get_hidden(lab_inchart_peakstartfreq) == false)
	{
		lv_obj_set_pos(lab_inchart_peakstartfreq,60,j*20 + 3);
		lv_obj_set_pos(lab_inchart_peakstartfreq_val,93,j*20 + 3);
		j++;
	}
	if(lv_obj_get_hidden(lab_inchart_peakspacefreq) == false)
	{
		lv_obj_set_pos(lab_inchart_peakspacefreq,60,j*20 + 3);
		lv_obj_set_pos(lab_inchart_peakspacefreq_val,93,j*20 + 3);
		j++;
	}
}
void fresh_inchart_param_val(void)
{
	if(lab_inchart_refoffset_val == NULL || lab_inchart_preatt_val == NULL || lab_inchart_preamp_val == NULL || lab_inchart_Gant_val == NULL || \
		lab_inchart_trg_val == NULL || lab_inchart_peakthreshold_val == NULL || lab_inchart_peakfreqgap_val == NULL || lab_inchart_peakOFH_val == NULL || \
		lab_inchart_peakOFL_val == NULL || lab_inchart_peakstartfreq_val == NULL || lab_inchart_peakspacefreq_val == NULL )
		return;
	char a_refoff[7];
	if((int)(spec_ref_offset_dB * 100) % 10 != 0)
		sprintf(a_refoff,"%.2f",spec_ref_offset_dB);
	else if((int)(spec_ref_offset_dB * 10) % 10 != 0)
		sprintf(a_refoff,"%.1f",spec_ref_offset_dB);
	else
		sprintf(a_refoff,"%.0f",spec_ref_offset_dB);
	lv_label_set_text(lab_inchart_refoffset_val, a_refoff);
	lv_label_ins_text(lab_inchart_refoffset_val, LV_LABEL_POS_LAST, " dB");

	char a_att_manual[7];
	sprintf(a_att_manual,"%d",spec_preatt);
	lv_label_set_text(lab_inchart_preatt_val, a_att_manual);
	lv_label_ins_text(lab_inchart_preatt_val, LV_LABEL_POS_LAST," dB");

	if(b_spec_amp_auto ==false)
	{
		if(spec_preamp == 1)
			lv_label_set_text(lab_inchart_preamp_val,"0 dB");
		else if(spec_preamp == 2)
			lv_label_set_text(lab_inchart_preamp_val,"20 dB");
		else
			lv_label_set_text(lab_inchart_preamp_val,"40 dB");
	}

	char a_Gant_dB[7];
	if((int)(spec_GantdB * 100) % 10 != 0)
		sprintf(a_Gant_dB,"%.2f",spec_GantdB);
	else if((int)(spec_GantdB * 10) % 10 != 0)
		sprintf(a_Gant_dB,"%.1f",spec_GantdB);
	else
		sprintf(a_Gant_dB,"%.0f",spec_GantdB);
	lv_label_set_text(lab_inchart_Gant_val, a_Gant_dB);
	lv_label_ins_text(lab_inchart_Gant_val, LV_LABEL_POS_LAST, " dB");

	spec_trigger_display();
	spec_peak_threshold_display();
	spec_peak_freqgap_display();
	spec_peak_highoccuset_display();
	spec_peak_lowoccuset_display();
	spec_peak_startfreq_display();
	spec_peak_spacefreq_display();

	if(spec_ref_offset_dB == 0 && (spec_edit_flag != 15 || spec_edit_flag != 16))
	{
		lv_obj_set_hidden(lab_inchart_refoffset,true);
		lv_obj_set_hidden(lab_inchart_refoffset_val,true);
	}
	else
	{
		lv_obj_set_hidden(lab_inchart_refoffset,false);
		lv_obj_set_hidden(lab_inchart_refoffset_val,false);
	}
	if(b_spec_att_auto == true)
	{
		lv_obj_set_hidden(lab_inchart_preatt,true);
		lv_obj_set_hidden(lab_inchart_preatt_val,true);
	}
	else
	{
		lv_obj_set_hidden(lab_inchart_preatt,false);
		lv_obj_set_hidden(lab_inchart_preatt_val,false);
	}
	if(b_spec_amp_auto == false) // || spec_port == PORT2	not differentiate port
	{
		lv_obj_set_hidden(lab_inchart_preamp,false);
		lv_obj_set_hidden(lab_inchart_preamp_val,false);
	}
	else
	{
		lv_obj_set_hidden(lab_inchart_preamp,true);
		lv_obj_set_hidden(lab_inchart_preamp_val,true);
	}
	if(((field_onoff[0] == OFF && field_onoff[1] == OFF && field_onoff[2] == OFF && field_onoff[3] == OFF) && (spec_edit_flag != 19 || spec_edit_flag != 20)) \
		&& (spec_unit != SPEC_dBuV_m && spec_unit != SPEC_dBW_mm) )
	{
		lv_obj_set_hidden(lab_inchart_Gant,true);
		lv_obj_set_hidden(lab_inchart_Gant_val,true);
	}
	else
	{
		lv_obj_set_hidden(lab_inchart_Gant,false);
		lv_obj_set_hidden(lab_inchart_Gant_val,false);
	}
	if(spec_trigger_mode == SPEC_FREERUN && (spec_edit_flag != 21 || spec_edit_flag != 22))
	{
		spec_display_trigger(false);
	}
	else
	{
		spec_display_trigger(true);
	}
	if(spec_edit_flag == 29 || spec_edit_flag == 30 || spec_peakrecord_hidden == false)
	{
		lv_obj_set_hidden(lab_inchart_peakthreshold,false);
		lv_obj_set_hidden(lab_inchart_peakthreshold_val,false);
	}
	else
	{
		lv_obj_set_hidden(lab_inchart_peakthreshold,true);
		lv_obj_set_hidden(lab_inchart_peakthreshold_val,true);
	}
	if(spec_edit_flag == 23 || spec_edit_flag == 24 || spec_peakrecord_hidden == false)
	{
		lv_obj_set_hidden(lab_inchart_peakfreqgap,false);
		lv_obj_set_hidden(lab_inchart_peakfreqgap_val,false);
	}
	else
	{
		lv_obj_set_hidden(lab_inchart_peakfreqgap,true);
		lv_obj_set_hidden(lab_inchart_peakfreqgap_val,true);
	}
	if(spec_edit_flag == 35 || spec_edit_flag == 36 || (spec_peakrecord_hidden == false && peak_occufilter_onoff_enable == true))
	{
		lv_obj_set_hidden(lab_inchart_peakOFH,false);
		lv_obj_set_hidden(lab_inchart_peakOFH_val,false);
	}
	else
	{
		lv_obj_set_hidden(lab_inchart_peakOFH,true);
		lv_obj_set_hidden(lab_inchart_peakOFH_val,true);
	}
	if(spec_edit_flag == 37 || spec_edit_flag == 38 || (spec_peakrecord_hidden == false && peak_occufilter_onoff_enable == true))
	{
		lv_obj_set_hidden(lab_inchart_peakOFL,false);
		lv_obj_set_hidden(lab_inchart_peakOFL_val,false);
	}
	else
	{
		lv_obj_set_hidden(lab_inchart_peakOFL,true);
		lv_obj_set_hidden(lab_inchart_peakOFL_val,true);
	}
	if((spec_edit_flag > 34 && spec_edit_flag < 39) ||  (spec_peakrecord_hidden == false && peak_occufilter_onoff_enable == true))
	{
		occufilter_rainbow_hidden(false);
	}
	else
	{
		occufilter_rainbow_hidden(true);
	}
	if(spec_edit_flag == 39 || spec_edit_flag == 40 || (spec_peakrecord_hidden == false && spec_peak_freqround_onoff_enable == true))
	{
		lv_obj_set_hidden(lab_inchart_peakstartfreq,false);
		lv_obj_set_hidden(lab_inchart_peakstartfreq_val,false);
	}
	else
	{
		lv_obj_set_hidden(lab_inchart_peakstartfreq,true);
		lv_obj_set_hidden(lab_inchart_peakstartfreq_val,true);
	}
	if(spec_edit_flag == 41 || spec_edit_flag == 42 || (spec_peakrecord_hidden == false && spec_peak_freqround_onoff_enable == true))
	{
		lv_obj_set_hidden(lab_inchart_peakspacefreq,false);
		lv_obj_set_hidden(lab_inchart_peakspacefreq_val,false);
	}
	else
	{
		lv_obj_set_hidden(lab_inchart_peakspacefreq,true);
		lv_obj_set_hidden(lab_inchart_peakspacefreq_val,true);
	}

	fresh_inchart_param_pos();
}
/**
 * @brief  initial top param display bar.
 * @param
 */

void init_top_paramBar(void)
{
	if(lab_right_rbw == NULL)
	{
		lab_right_rbw = lv_label_create(app_father_obj_lab, NULL);
		lab_right_rbw_val = lv_label_create(app_father_obj_lab, NULL);
		lab_right_sweeptime = lv_label_create(app_father_obj_lab, NULL);
		lab_right_sweeptime_val = lv_label_create(app_father_obj_lab, NULL);
		lab_right_detection = lv_label_create(app_father_obj_lab, NULL);
		lab_right_detection_val = lv_label_create(app_father_obj_lab, NULL);
		lab_right_reflev = lv_label_create(app_father_obj_lab, NULL);
		lab_right_reflev_val = lv_label_create(app_father_obj_lab, NULL);
		lab_right_trace_A = lv_label_create(app_father_obj_lab, NULL);
		lab_right_trace_B = lv_label_create(app_father_obj_lab, NULL);
	}

	lv_style_copy(&style_right_param_traceA, &lv_style_plain);
	style_right_param_traceA.text.font = LV_FONT_DEFAULT;	//lv_font10 lv_font16 arial_18
	style_right_param_traceA.text.letter_space = 2;
	style_right_param_traceA.text.line_space = 1;
	style_right_param_traceA.line.width = 2;
	style_right_param_traceA.text.color = SPEC_TRACEA_NORMAL_COLOR;
	style_right_param_traceA.text.opa = LV_OPA_100;
	style_right_param_traceA.body.empty = true;
	style_right_param_traceA.body.border.color = LV_COLOR_WHITE;
	style_right_param_traceA.body.border.opa = LV_OPA_100;
	style_right_param_traceA.body.border.width = 1;
	style_right_param_traceA.body.padding.hor = 2;
	style_right_param_traceA.body.padding.ver = 2;
	lv_style_copy(&style_right_param_traceB, &lv_style_plain);
	style_right_param_traceB.text.font = LV_FONT_DEFAULT;	//lv_font10 lv_font16 arial_18
	style_right_param_traceB.text.letter_space = 2;
	style_right_param_traceB.text.line_space = 1;
	style_right_param_traceB.line.width = 2;
	style_right_param_traceB.text.color = SPEC_TRACEB_NORMAL_COLOR;
	style_right_param_traceB.text.opa = LV_OPA_60;
	style_right_param_traceB.body.empty = true;
	style_right_param_traceB.body.border.color = LV_COLOR_WHITE;
	style_right_param_traceB.body.border.opa = LV_OPA_100;
	style_right_param_traceB.body.border.width = 1;
	style_right_param_traceB.body.padding.hor = 2;
	style_right_param_traceB.body.padding.ver = 2;

	static lv_style_t style_top_param_lab;
	static lv_style_t style_non_edit_param_lab;
	lv_style_copy(&style_top_param_lab, &lv_style_plain);
	style_top_param_lab.text.font = LV_FONT_DEFAULT;	//lv_font10 lv_font16 arial_18
	style_top_param_lab.text.letter_space = 2;
	style_top_param_lab.text.line_space = 1;
	style_top_param_lab.line.width = 1;
	style_top_param_lab.text.color = LV_COLOR_HEX(0xffffff);
	style_top_param_lab.body.empty = false;
	style_top_param_lab.body.main_color = LV_COLOR_TEAL;
	style_top_param_lab.body.grad_color = LV_COLOR_TEAL;
	style_top_param_lab.body.border.opa = LV_OPA_100;
	style_top_param_lab.body.border.width = 0;
	style_top_param_lab.body.padding.hor = 3;
	style_top_param_lab.body.padding.ver = 3;
	style_top_param_lab.body.radius = 2;
	lv_style_copy(&style_non_edit_param_lab, &style_top_param_lab);
	style_non_edit_param_lab.body.main_color = LV_COLOR_MAKE(0x0F,0x4C,0x8A);
	style_non_edit_param_lab.body.grad_color = LV_COLOR_MAKE(0x0F,0x4C,0x8A);

	lv_style_copy(&style_unselect_edit_obj, &style_top_param_lab);
	lv_style_copy(&style_select_edit_obj, &style_top_param_lab);
//	style_select_edit_obj.text.color = LV_COLOR_WHITE;
//	style_select_edit_obj.body.main_color = LV_COLOR_BLUE;
//	style_select_edit_obj.body.grad_color = LV_COLOR_BLUE;

	style_select_edit_obj.text.color = LV_COLOR_BLACK;
	style_select_edit_obj.body.main_color = LV_COLOR_WHITE;
	style_select_edit_obj.body.grad_color = LV_COLOR_WHITE;

	spec_edit_obj_array[0] = lab_center;
	spec_edit_obj_array[1] = lab_span;
	spec_edit_obj_array[2] = lab_right_reflev;
	spec_edit_obj_array[3] = lab_right_rbw;
	spec_edit_obj_array[4] = lab_right_detection;

	lv_style_copy(&style_right_param_val, &lv_style_plain);
	style_right_param_val.text.font = LV_FONT_DEFAULT;	//lv_font10 lv_font16 arial_18
	style_right_param_val.text.letter_space = 2;
	style_right_param_val.text.line_space = 1;
	style_right_param_val.line.width = 2;
	style_right_param_val.text.color = LV_COLOR_WHITE;
	style_right_param_val.text.opa = LV_OPA_100;
	style_right_param_val.body.empty = false;
	style_right_param_val.body.main_color = LV_COLOR_BLACK;
	style_right_param_val.body.grad_color = LV_COLOR_BLACK;
	style_right_param_val.body.border.color = LV_COLOR_BLACK;
	style_right_param_val.body.border.opa = LV_OPA_90;
	style_right_param_val.body.border.width = 1;
	style_right_param_val.body.padding.hor = 3;
	style_right_param_val.body.padding.ver = 3;
	style_right_param_val.body.radius = 2;
	lv_style_copy(&style_right_reflev_val, &style_right_param_val);
	lv_style_copy(&style_right_sweeptime_val, &style_right_param_val);
	lv_style_copy(&style_right_rbw_val, &style_right_param_val);
	lv_style_copy(&style_right_rbw_val_auto, &style_right_rbw_val);
	style_right_rbw_val_auto.body.main_color = LV_COLOR_BLACK;
	style_right_rbw_val_auto.body.grad_color = LV_COLOR_BLACK;
	style_right_rbw_val_auto.text.color = LV_COLOR_YELLOW;


	lv_style_copy(&style_right_detection_val, &style_right_param_val);
	lv_style_copy(&style_lab_edit_bg_invert, &style_right_param_val);
	style_right_param_val.text.color = LV_COLOR_BLACK;
	style_right_param_val.body.main_color = LV_COLOR_WHITE;
	style_right_param_val.body.grad_color = LV_COLOR_WHITE;

//	lv_obj_set_style(lab_right_trace_A, &style_right_param_traceA);
//	lv_obj_set_style(lab_right_trace_B, &style_right_param_traceB);

	spec_statusBarABChange();



//	lv_label_set_body_draw(lab_right_trace_A,true);
	lv_label_set_style(lab_right_sweeptime, &style_non_edit_param_lab);
	lv_label_set_body_draw(lab_right_sweeptime,true);
	lv_label_set_style(lab_right_sweeptime_val, &style_right_sweeptime_val);
	lv_label_set_body_draw(lab_right_sweeptime_val,true);
	lv_obj_set_style(lab_right_detection, &style_unselect_edit_obj);
	lv_label_set_body_draw(lab_right_detection,true);
	lv_label_set_style(lab_right_detection_val, &style_right_detection_val);
//	lv_label_set_body_draw(lab_right_sweeptime_val,true);
	lv_label_set_style(lab_right_reflev, &style_unselect_edit_obj);
	lv_label_set_body_draw(lab_right_reflev,true);
	lv_label_set_style(lab_right_reflev_val, &style_right_reflev_val);
	lv_label_set_body_draw(lab_right_reflev_val,true);
	lv_obj_set_style(lab_right_rbw, &style_unselect_edit_obj);
	lv_label_set_body_draw(lab_right_rbw,true);
	if(spec_rbw_is_manual == true)
		lv_obj_set_style(lab_right_rbw_val, &style_right_rbw_val);
	else
		lv_obj_set_style(lab_right_rbw_val, &style_right_rbw_val_auto);
	lv_label_set_body_draw(lab_right_rbw_val,true);

	lv_obj_set_pos(lab_right_trace_A, 770, 3);
	lv_label_set_text(lab_right_trace_A, "A");
	lv_obj_set_pos(lab_right_trace_B, 785, 3);
	lv_label_set_text(lab_right_trace_B, "B");

	lv_obj_set_pos(lab_right_sweeptime,500,3);
	lv_label_set_text(lab_right_sweeptime, "SWT");
	lv_obj_set_pos(lab_right_sweeptime_val,547,3);

	lv_obj_set_pos(lab_right_detection,663,3);
	lv_label_set_text(lab_right_detection, "DET");
	lv_obj_set_pos(lab_right_detection_val,705,3);

	lv_obj_set_pos(lab_right_reflev,3,3);
	lv_label_set_text(lab_right_reflev, "REF");
	lv_obj_set_pos(lab_right_reflev_val,45,3);

	lv_obj_set_pos(lab_right_rbw,320-50,3);
	lv_label_set_text(lab_right_rbw, "RBW");
	lv_obj_set_pos(lab_right_rbw_val,320,3);
//	lv_label_set_text(lab_right_rbw_val, "1MHz");



	fresh_top_param_val();

//	for(uint8_t i =0; i<5; i++)
//	{
//		spec_edit_obj_name_background_color(false,spec_edit_obj_array[i]);
//	}
}

static void fresh_bottom_param_val(void)
{
	char a_per_div[15];

	if(b_spec_zero_span_enable == true)
	{
//		float st_div10 = spec_sweeptime / 10;
//		sprintf(a_per_div,"%f",st_div10);
//		lv_label_set_text(lab_bottom_per_div, a_per_div);
//		lv_label_ins_text(lab_bottom_per_div, LV_LABEL_POS_LAST," ms/");
		float us_temp = spec_sweeptime * 100;	//us/div
		float xs_temp;
		if(us_temp >= 1000000)	//>=1000ms 's'
		{
			xs_temp = us_temp / 1000000;
			sprintf(a_per_div,"%.2f",xs_temp);
			lv_label_set_text(lab_bottom_per_div, a_per_div);
			lv_label_ins_text(lab_bottom_per_div, LV_LABEL_POS_LAST," ms/");
		}
		else if(us_temp >= 1000)	//>=1ms 'ms'
		{
			xs_temp = us_temp / 1000;
			sprintf(a_per_div,"%.2f",xs_temp);
			lv_label_set_text(lab_bottom_per_div, a_per_div);
			lv_label_ins_text(lab_bottom_per_div, LV_LABEL_POS_LAST," ms/");
		}
		else if(us_temp >= 1)	//>=1ms 'us'
		{
			xs_temp = us_temp;
			sprintf(a_per_div,"%.1f",xs_temp);
			lv_label_set_text(lab_bottom_per_div, a_per_div);
			lv_label_ins_text(lab_bottom_per_div, LV_LABEL_POS_LAST," us/");
		}
		else 	//if(ms_temp >= 0.001)	//>=1ms 'ns'
		{
			xs_temp = us_temp * 1000;
			sprintf(a_per_div,"%.0f",xs_temp);
			lv_label_set_text(lab_bottom_per_div, a_per_div);
			lv_label_ins_text(lab_bottom_per_div, LV_LABEL_POS_LAST," ns/");
		}
		lv_obj_align(lab_bottom_per_div, NULL, LV_ALIGN_CENTER,0, SPEC_CENTER_TA_POS_Y/2);
	}
	else
	{
//		float st_div10 = spec_span / 10;
//		sprintf(a_per_div,"%f",st_div10);
//		lv_label_set_text(lab_bottom_per_div, a_per_div);
//		lv_label_ins_text(lab_bottom_per_div, LV_LABEL_POS_LAST," Hz/");
//		lv_obj_align(lab_bottom_per_div, NULL, LV_ALIGN_CENTER,0, SPEC_CENTER_TA_POS_Y/2);
	}
}
/**
 * @brief  initial top param display bar.
 * @param
 */
void init_bottom_paramBar(void)
{
	if(lab_bottom_per_div == NULL)
		lab_bottom_per_div = lv_label_create(app_father_obj_lab, NULL);

	static lv_style_t style_bottom_param_lab;
	lv_style_copy(&style_bottom_param_lab, &lv_style_plain);
	style_bottom_param_lab.text.font = LV_FONT_DEFAULT;	//lv_font10 lv_font16 arial_18
	style_bottom_param_lab.text.letter_space = 2;
	style_bottom_param_lab.text.line_space = 1;
	style_bottom_param_lab.line.width = 1;
	style_bottom_param_lab.text.color = LV_COLOR_HEX(0xffffff);
	style_bottom_param_lab.body.empty = true;
	style_bottom_param_lab.body.main_color = LV_COLOR_BLACK;
	style_bottom_param_lab.body.grad_color = LV_COLOR_BLACK;
	style_bottom_param_lab.body.border.opa = LV_OPA_100;
	style_bottom_param_lab.body.border.width = 1;
	style_bottom_param_lab.body.padding.hor = 3;
	style_bottom_param_lab.body.padding.ver = 2;
	style_bottom_param_lab.body.radius = 2;

	lv_label_set_style(lab_bottom_per_div,&style_bottom_param_lab);
	lv_label_set_text(lab_bottom_per_div, "1 ms/");
	lv_obj_align(lab_bottom_per_div, NULL, LV_ALIGN_CENTER,0, SPEC_CENTER_TA_POS_Y/2);

	fresh_bottom_param_val();
	lv_obj_set_hidden(lab_bottom_per_div, true);
}
/**
 * @brief  initial some of the param display in chart.
 * @param
 */
void init_in_chart_paramBar(void)
{
	if(lab_inchart_refoffset == NULL)
	{
		lab_inchart_refoffset = lv_label_create(spec_chart, NULL);
		lab_inchart_refoffset_val = lv_label_create(spec_chart, NULL);
		lab_inchart_preatt = lv_label_create(spec_chart, NULL);
		lab_inchart_preatt_val = lv_label_create(spec_chart, NULL);
		lab_inchart_preamp = lv_label_create(spec_chart, NULL);
		lab_inchart_preamp_val = lv_label_create(spec_chart, NULL);
		lab_inchart_Gant = lv_label_create(spec_chart, NULL);
		lab_inchart_Gant_val = lv_label_create(spec_chart, NULL);
		lab_inchart_trg = lv_label_create(spec_chart, NULL);
		lab_inchart_trg_val = lv_label_create(spec_chart, NULL);
		lab_inchart_peakthreshold = lv_label_create(spec_chart, NULL);
		lab_inchart_peakthreshold_val = lv_label_create(spec_chart, NULL);
		lab_inchart_peakfreqgap = lv_label_create(spec_chart, NULL);
		lab_inchart_peakfreqgap_val = lv_label_create(spec_chart, NULL);
		lab_inchart_peakOFH = lv_label_create(spec_chart, NULL);
		lab_inchart_peakOFH_val = lv_label_create(spec_chart, NULL);
		lab_inchart_peakOFL = lv_label_create(spec_chart, NULL);
		lab_inchart_peakOFL_val = lv_label_create(spec_chart, NULL);
		lab_inchart_peakstartfreq = lv_label_create(spec_chart, NULL);
		lab_inchart_peakstartfreq_val = lv_label_create(spec_chart, NULL);
		lab_inchart_peakspacefreq = lv_label_create(spec_chart, NULL);
		lab_inchart_peakspacefreq_val = lv_label_create(spec_chart, NULL);
		occufilter_rainbow_init();
	}
	static lv_style_t style_inchart_param_lab;
	lv_style_copy(&style_inchart_param_lab, &lv_style_plain);	//lv_style_plain
	style_inchart_param_lab.text.font = &kcfont16_genp;	//lv_font10 lv_font16 arial_18 LV_FONT_DEFAULT arial_18
	style_inchart_param_lab.text.letter_space = 2;
	style_inchart_param_lab.text.line_space = 1;
	style_inchart_param_lab.line.width = 1;
	style_inchart_param_lab.text.color = LV_COLOR_WHITE;
	style_inchart_param_lab.text.opa = LV_OPA_90;
	style_inchart_param_lab.body.empty = false;
//	style_inchart_param_lab.body.main_color = LV_COLOR_CYAN;
//	style_inchart_param_lab.body.grad_color = LV_COLOR_CYAN;
	style_inchart_param_lab.body.main_color = LV_COLOR_SILVER;
	style_inchart_param_lab.body.grad_color = LV_COLOR_SILVER;
	style_inchart_param_lab.body.border.color = LV_COLOR_CYAN;
	style_inchart_param_lab.body.opa = LV_OPA_30;
	style_inchart_param_lab.body.border.opa = LV_OPA_10;
	style_inchart_param_lab.body.border.width = 0;
	style_inchart_param_lab.body.padding.hor = 1;
	style_inchart_param_lab.body.padding.ver = 1;
	style_inchart_param_lab.body.radius = 2;

	static lv_style_t style_inchart_param_val;
	lv_style_copy(&style_inchart_param_val, &lv_style_plain);
	style_inchart_param_val.text.font = &kcfont16_genp;	//lv_font10 lv_font16 arial_18 LV_FONT_DEFAULTarial_18
	style_inchart_param_val.text.letter_space = 2;
	style_inchart_param_val.text.line_space = 1;
	style_inchart_param_val.line.width = 1;
	style_inchart_param_val.text.color = LV_COLOR_WHITE;
	style_inchart_param_val.text.opa = LV_OPA_100;
	style_inchart_param_val.body.empty = false;
	style_inchart_param_val.body.main_color = LV_COLOR_BLACK;
	style_inchart_param_val.body.grad_color = LV_COLOR_BLACK;
	style_inchart_param_val.body.border.color = LV_COLOR_BLACK;
	style_inchart_param_val.body.border.opa = LV_OPA_90;
	style_inchart_param_val.body.border.width = 1;
	style_inchart_param_val.body.padding.hor = 2;
	style_inchart_param_val.body.padding.ver = 1;
	style_inchart_param_val.body.radius = 2;
	lv_style_copy(&style_inchart_refoffset_val, &style_inchart_param_val);
	lv_style_copy(&style_inchart_Gant_val, &style_inchart_param_val);
	lv_style_copy(&style_inchart_trg_val, &style_inchart_param_val);
	lv_style_copy(&style_inchart_peakthreshold_val, &style_inchart_param_val);
	lv_style_copy(&style_inchart_peakfreqgap_val, &style_inchart_param_val);
	lv_style_copy(&style_inchart_peakOFH_val, &style_inchart_param_val);
	lv_style_copy(&style_inchart_peakOFL_val, &style_inchart_param_val);
	lv_style_copy(&style_inchart_peakstartfreq_val, &style_inchart_param_val);
	lv_style_copy(&style_inchart_peakspacefreq_val, &style_inchart_param_val);

	lv_label_set_style(lab_inchart_refoffset, &style_inchart_param_lab);
	lv_label_set_body_draw(lab_inchart_refoffset,true);
	lv_label_set_style(lab_inchart_refoffset_val, &style_inchart_refoffset_val);

	lv_label_set_style(lab_inchart_preatt, &style_inchart_param_lab);
	lv_label_set_body_draw(lab_inchart_preatt,true);
	lv_label_set_style(lab_inchart_preatt_val, &style_inchart_param_val);

	lv_label_set_style(lab_inchart_preamp, &style_inchart_param_lab);
	lv_label_set_body_draw(lab_inchart_preamp,true);
	lv_label_set_style(lab_inchart_preamp_val, &style_inchart_param_val);

	lv_label_set_style(lab_inchart_Gant, &style_inchart_param_lab);
	lv_label_set_body_draw(lab_inchart_Gant,true);
	lv_label_set_style(lab_inchart_Gant_val, &style_inchart_Gant_val);

	lv_label_set_style(lab_inchart_trg, &style_inchart_param_lab);
	lv_label_set_body_draw(lab_inchart_trg,true);
	lv_label_set_style(lab_inchart_trg_val, &style_inchart_trg_val);

	lv_label_set_style(lab_inchart_peakthreshold, &style_inchart_param_lab);
	lv_label_set_body_draw(lab_inchart_peakthreshold,true);
	lv_label_set_style(lab_inchart_peakthreshold_val, &style_inchart_peakthreshold_val);
	lv_label_set_style(lab_inchart_peakfreqgap, &style_inchart_param_lab);
	lv_label_set_body_draw(lab_inchart_peakfreqgap,true);
	lv_label_set_style(lab_inchart_peakfreqgap_val, &style_inchart_peakfreqgap_val);
	lv_label_set_style(lab_inchart_peakOFH, &style_inchart_param_lab);
	lv_label_set_body_draw(lab_inchart_peakOFH,true);
	lv_label_set_style(lab_inchart_peakOFH_val, &style_inchart_peakOFH_val);
	lv_label_set_style(lab_inchart_peakOFL, &style_inchart_param_lab);
	lv_label_set_body_draw(lab_inchart_peakOFL,true);
	lv_label_set_style(lab_inchart_peakOFL_val, &style_inchart_peakOFL_val);
	lv_label_set_style(lab_inchart_peakstartfreq, &style_inchart_param_lab);
	lv_label_set_body_draw(lab_inchart_peakstartfreq,true);
	lv_label_set_style(lab_inchart_peakstartfreq_val, &style_inchart_peakspacefreq_val);
	lv_label_set_style(lab_inchart_peakspacefreq, &style_inchart_param_lab);
	lv_label_set_body_draw(lab_inchart_peakspacefreq,true);
	lv_label_set_style(lab_inchart_peakspacefreq_val, &style_inchart_peakspacefreq_val);

	lv_obj_set_pos(lab_inchart_refoffset,60,3);
	lv_label_set_text(lab_inchart_refoffset, "Offset");
	lv_obj_set_pos(lab_inchart_refoffset_val,120,3);

	lv_obj_set_pos(lab_inchart_preatt,60,23);
	lv_label_set_text(lab_inchart_preatt, "ATT");
	lv_obj_set_pos(lab_inchart_preatt_val,93,23);

	lv_obj_set_pos(lab_inchart_preamp,60,43);
	lv_label_set_text(lab_inchart_preamp, "AMP");
	lv_obj_set_pos(lab_inchart_preamp_val,93,43);

	lv_obj_set_pos(lab_inchart_Gant,60,63);
	lv_label_set_text(lab_inchart_Gant, "ANT");
	lv_obj_set_pos(lab_inchart_Gant_val,93,63);

	lv_obj_set_pos(lab_inchart_trg,60,83);
	lv_label_set_text(lab_inchart_trg, "TRG");
	lv_obj_set_pos(lab_inchart_trg_val,93,83);

	lv_obj_set_pos(lab_inchart_peakthreshold,60,103);
	lv_label_set_text(lab_inchart_peakthreshold, "THR");
	lv_obj_set_pos(lab_inchart_peakthreshold_val,93,103);
	lv_obj_set_pos(lab_inchart_peakfreqgap,60,123);
	lv_label_set_text(lab_inchart_peakfreqgap, "FGap");
	lv_obj_set_pos(lab_inchart_peakfreqgap_val,100,123);
	lv_obj_set_pos(lab_inchart_peakOFH,60,143);
	lv_label_set_text(lab_inchart_peakOFH, "OFH");
	lv_obj_set_pos(lab_inchart_peakOFH_val,93,143);
	lv_obj_set_pos(lab_inchart_peakOFL,60,163);
	lv_label_set_text(lab_inchart_peakOFL, "OFL");
	lv_obj_set_pos(lab_inchart_peakOFL_val,93,163);
	lv_obj_set_pos(lab_inchart_peakstartfreq,60,183);
	lv_label_set_text(lab_inchart_peakstartfreq, "FST");
	lv_obj_set_pos(lab_inchart_peakstartfreq_val,93,183);
	lv_obj_set_pos(lab_inchart_peakspacefreq,60,203);
	lv_label_set_text(lab_inchart_peakspacefreq, "FSP");
	lv_obj_set_pos(lab_inchart_peakspacefreq_val,93,203);

	fresh_inchart_param_val();
}

static void cal_centerspan_startstop_freq(uint8_t set_start)
{
	if(spec_cs_ss_flag == 0)
	{
		spec_start = spec_center - (spec_span>>1);
		spec_stop = spec_center + (spec_span>>1);
	}
	else
	{
		if(spec_span != 0)
			last_spec_span = spec_span;
		if(set_start == 1)	// current set:start
		{
			if(spec_stop - spec_start < SPAN_MIN)
			{
				if(spec_stop + spec_span > spec_freq_max)
					spec_stop = spec_freq_max;
				else
					spec_stop = spec_start + spec_span;
				dis_ta_text_adduint(spec_stop,ta_span);
				span_param_align_right(ta_span);
			}
			spec_span = spec_stop - spec_start;
			spec_center = spec_start + (spec_span>>1);
		}
		else	// current set:stop
		{
			if(spec_stop - spec_start < SPAN_MIN)
			{
				if(spec_stop - spec_span < -(SPAN_MIN>>1))
					spec_start = -(SPAN_MIN>>1);
				else
					spec_start = spec_stop - spec_span;
				dis_ta_text_adduint(spec_start,ta_center);
				center_param_align_left(ta_center);
			}
			spec_span = spec_stop - spec_start;
			spec_center = spec_start + (spec_span>>1);
		}
	}
//	peak_record_clear();
}

/**
 * @brief  initial center and span text area style
 * @param
 */
void init_centerspan_ta_style(void)
{
	lv_style_copy(&style_ta_center, &lv_style_plain);
	style_ta_center.body.empty = true;
	style_ta_center.body.main_color = LV_COLOR_WHITE;
	style_ta_center.body.grad_color = LV_COLOR_WHITE;
	style_ta_center.body.opa = LV_OPA_100;
	style_ta_center.body.border.opa = LV_OPA_90;
	style_ta_center.text.font = LV_FONT_DEFAULT;
	style_ta_center.text.letter_space = 2;
	style_ta_center.text.color = LV_COLOR_HEX(0xdcdcdc);
	style_ta_center.body.border.width = 1;
	style_ta_center.body.padding.hor = 2;
	style_ta_center.body.padding.ver = 2;
	style_ta_center.body.radius = 2;

	lv_style_copy(&style_ta_span, &style_ta_center);
	lv_style_copy(&style_ta_edit_bg_invert, &style_ta_center);
	style_ta_center.body.main_color = LV_COLOR_BLACK;
	style_ta_center.body.grad_color = LV_COLOR_BLACK;
	style_ta_center.text.color = LV_COLOR_WHITE;
//	style_ta_span.body.empty = true;
//	style_ta_span.body.main_color = LV_COLOR_WHITE;
//	style_ta_span.body.grad_color = LV_COLOR_WHITE;
//	style_ta_span.body.opa = LV_OPA_100;
//	style_ta_span.body.border.opa = LV_OPA_90;
//	style_ta_span.text.font = LV_FONT_DEFAULT;
//	style_ta_span.text.letter_space = 2;
//	style_ta_span.text.color = LV_COLOR_HEX(0xdcdcdc);
//	style_ta_span.body.border.width = 1;
//	style_ta_span.body.padding.hor = 2;
//	style_ta_span.body.padding.ver = 2;
//	style_ta_span.body.radius = 2;
}

/**
 * @brief  initial center text area
 * @param
 */
void init_param_center_text(void)
{
	/*Create a normal Text area*/
	if(ta_center == NULL)
		ta_center = lv_ta_create(app_father_obj_lab, NULL);
	lv_obj_set_size(ta_center, 160, 28);
	lv_obj_set_pos(ta_center,SPEC_CENTER_TA_POS_X,SPEC_CENTER_TA_POS_Y);
	lv_ta_set_one_line(ta_center, true);
	lv_ta_set_style(ta_center,LV_TA_STYLE_BG, &style_ta_center);                   /*set style*/
	lv_ta_set_cursor_type(ta_center,LV_CURSOR_HIDDEN);
}
void cancel_hotkey_status_display(void)
{
	if(style_ta_center.body.border.color.full == 0xffffffff)
	{
		style_ta_center.body.border.color = LV_COLOR_BLACK;
		lv_ta_set_style(ta_center,LV_TA_STYLE_BG, &style_ta_center);
	}
	else if(style_ta_span.body.border.color.full == 0xffffffff)
	{
		style_ta_span.body.border.color = LV_COLOR_BLACK;
		lv_ta_set_style(ta_span,LV_TA_STYLE_BG, &style_ta_span);
	}
	else if(style_right_reflev_val.body.border.color.full == 0xffffffff)
	{
		style_right_reflev_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_right_reflev_val, &style_right_reflev_val);
	}
	else if(style_right_rbw_val.body.border.color.full == 0xffffffff)
	{
		style_right_rbw_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_right_rbw_val, &style_right_rbw_val);
	}
	else if(style_right_detection_val.body.border.color.full == 0xffffffff)
	{
		style_right_detection_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_right_detection_val, &style_right_detection_val);
	}
	else if(style_right_sweeptime_val.body.border.color.full == 0xffffffff)
	{
		style_right_sweeptime_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_right_sweeptime_val, &style_right_sweeptime_val);
	}
	else if(style_inchart_refoffset_val.body.border.color.full == 0xffffffff)
	{
		style_inchart_refoffset_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_inchart_refoffset_val, &style_inchart_refoffset_val);
		if(spec_ref_offset_dB == 0 && (spec_edit_flag != 15 || spec_edit_flag != 16))
		{
			lv_obj_set_hidden(lab_inchart_refoffset,true);
			lv_obj_set_hidden(lab_inchart_refoffset_val,true);
			fresh_inchart_param_pos();
		}
		lv_label_set_body_draw(lab_inchart_refoffset_val,false);
	}
	else if(style_inchart_Gant_val.body.border.color.full == 0xffffffff)
	{
		style_inchart_Gant_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_inchart_Gant_val, &style_inchart_Gant_val);
		if(field_onoff[0] == OFF && field_onoff[1] == OFF && field_onoff[2] == OFF && field_onoff[3] == OFF && (spec_edit_flag != 19 || spec_edit_flag != 20))
		{
			lv_obj_set_hidden(lab_inchart_Gant,true);
			lv_obj_set_hidden(lab_inchart_Gant_val,true);
		}
		lv_label_set_body_draw(lab_inchart_Gant_val,false);
	}
	else if(style_inchart_trg_val.body.border.color.full == 0xffffffff)
	{
		style_inchart_trg_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_inchart_trg_val, &style_inchart_trg_val);
		if(spec_trigger_mode == SPEC_FREERUN && (spec_edit_flag != 21 || spec_edit_flag != 22))
		{
			lv_obj_set_hidden(lab_inchart_trg,true);
			lv_obj_set_hidden(lab_inchart_trg_val,true);
			fresh_inchart_param_pos();
		}
		lv_label_set_body_draw(lab_inchart_trg_val,false);
	}
	else if(style_inchart_peakthreshold_val.body.border.color.full == 0xffffffff)
	{
		style_inchart_peakthreshold_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_inchart_peakthreshold_val, &style_inchart_peakthreshold_val);
		if(spec_peakrecord_hidden == true)
		{
			lv_obj_set_hidden(lab_inchart_peakthreshold,true);
			lv_obj_set_hidden(lab_inchart_peakthreshold_val,true);
			hidden_dotted_line(&hor_peakthreshold_line1,true);
			fresh_inchart_param_pos();
		}
		lv_label_set_body_draw(lab_inchart_peakthreshold_val,false);
	}
	else if(style_inchart_peakfreqgap_val.body.border.color.full == 0xffffffff)
	{
		style_inchart_peakfreqgap_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_inchart_peakfreqgap_val, &style_inchart_peakfreqgap_val);
		if(spec_peakrecord_hidden == true)
		{
			lv_obj_set_hidden(lab_inchart_peakfreqgap,true);
			lv_obj_set_hidden(lab_inchart_peakfreqgap_val,true);
			fresh_inchart_param_pos();
		}
		lv_label_set_body_draw(lab_inchart_peakfreqgap_val,false);
	}
	else if(style_inchart_peakOFH_val.body.border.color.full == 0xffffffff)
	{
		style_inchart_peakOFH_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_inchart_peakOFH_val, &style_inchart_peakOFH_val);
		if(spec_peakrecord_hidden == true || peak_occufilter_onoff_enable ==false)
		{
			lv_obj_set_hidden(lab_inchart_peakOFH,true);
			lv_obj_set_hidden(lab_inchart_peakOFH_val,true);
			occufilter_rainbow_hidden(true);
			fresh_inchart_param_pos();
		}
		lv_label_set_body_draw(lab_inchart_peakOFH_val,false);
	}
	else if(style_inchart_peakOFL_val.body.border.color.full == 0xffffffff)
	{
		style_inchart_peakOFL_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_inchart_peakOFL_val, &style_inchart_peakOFL_val);
		if(spec_peakrecord_hidden == true || peak_occufilter_onoff_enable ==false)
		{
			lv_obj_set_hidden(lab_inchart_peakOFL,true);
			lv_obj_set_hidden(lab_inchart_peakOFL_val,true);
			occufilter_rainbow_hidden(true);
			fresh_inchart_param_pos();
		}
		lv_label_set_body_draw(lab_inchart_peakOFL_val,false);
	}
	else if(style_inchart_peakstartfreq_val.body.border.color.full == 0xffffffff)
	{
		style_inchart_peakstartfreq_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_inchart_peakstartfreq_val, &style_inchart_peakstartfreq_val);
		if(spec_peakrecord_hidden == true || spec_peak_freqround_onoff_enable == false)
		{
			lv_obj_set_hidden(lab_inchart_peakstartfreq,true);
			lv_obj_set_hidden(lab_inchart_peakstartfreq_val,true);
			fresh_inchart_param_pos();
		}
		lv_label_set_body_draw(lab_inchart_peakstartfreq_val,false);
	}
	else if(style_inchart_peakspacefreq_val.body.border.color.full == 0xffffffff)
	{
		style_inchart_peakspacefreq_val.body.border.color = LV_COLOR_BLACK;
		lv_label_set_style(lab_inchart_peakspacefreq_val, &style_inchart_peakspacefreq_val);
		if(spec_peakrecord_hidden == true  || spec_peak_freqround_onoff_enable == false)
		{
			lv_obj_set_hidden(lab_inchart_peakspacefreq,true);
			lv_obj_set_hidden(lab_inchart_peakspacefreq_val,true);
			fresh_inchart_param_pos();
		}
		lv_label_set_body_draw(lab_inchart_peakspacefreq_val,false);
	}
	else
	{
		for(int i=0; i<4; i++)
		{
			if(mrk_onoff[i] == ON && style_ta_mrkx[i].body.border.color.full == 0xffffffff)
			{
				style_ta_mrkx[i].body.border.color = LV_COLOR_BLACK;
				style_ta_mrkx[i].body.border.opa = LV_OPA_0;
				lv_ta_set_style(ta_mrkx[i],LV_TA_STYLE_BG, &style_ta_mrkx[i]);
			}
		}
	}
}
void add_hotkey_status_display(lv_obj_t * cur_obj,lv_style_t * cur_style)
{
	if(cur_obj == NULL)	return;
	cancel_hotkey_status_display();
	cur_style->body.border.color = LV_COLOR_WHITE;
	if(cur_obj == ta_center || cur_obj == ta_span)
	{
		lv_ta_set_style(cur_obj,LV_TA_STYLE_BG, cur_style);
	}
	else if(cur_obj == ta_mrkx[0] || cur_obj == ta_mrkx[1] || cur_obj == ta_mrkx[2] || cur_obj == ta_mrkx[3])
	{
		cur_style->body.border.opa = LV_OPA_100;
		lv_ta_set_style(cur_obj,LV_TA_STYLE_BG, cur_style);
	}
	else
	{
		lv_label_set_style(cur_obj, cur_style);
		lv_label_set_body_draw(cur_obj,true);
	}

	spec_sync_edit_obj_cnt(cur_obj);
}
/**
 * @brief  initial center text area when the center key pressed
 * @param
 */
void into_freq_text_step(void)
{
	style_ta_center.body.empty = false;
	style_ta_center.body.main_color = SPEC_COLOR_EDIT_BG;
	style_ta_center.body.grad_color = SPEC_COLOR_EDIT_BG;
	style_ta_center.text.color = SPEC_COLOR_EDIT_TEXT;
	lv_ta_set_style(ta_center,LV_TA_STYLE_BG, &style_ta_center);                   /*set style*/
	const char * text = lv_ta_get_text(ta_center);
	strcpy(backup_text,text);
	debug("backup_text = %s\n",backup_text);
	ta_current = ta_center;
	spec_edit_flag = 3;	//center into step
	add_hotkey_status_display(ta_center,&style_ta_center);
}
void into_freq_text_edit(void)
{
	style_ta_center.body.empty = false;
	style_ta_center.body.main_color = SPEC_COLOR_EDIT_BG;
	style_ta_center.body.grad_color = SPEC_COLOR_EDIT_BG;
	style_ta_center.text.color = SPEC_COLOR_EDIT_TEXT;
	lv_ta_set_style(ta_center,LV_TA_STYLE_BG, &style_ta_center);                   /*set style*/
	const char * text = lv_ta_get_text(ta_center);
	strcpy(backup_text,text);
	debug("backup_text = %s\n",backup_text);
	lv_ta_set_text(ta_center, "");
	ta_current = ta_center;
	spec_edit_numcnt = 0;
}
/**
 * @brief  initial span text area when the center key pressed
 * @param
 */
void into_span_text_step(void)
{
	style_ta_span.body.empty = false;
	style_ta_span.body.main_color = SPEC_COLOR_EDIT_BG;
	style_ta_span.body.grad_color = SPEC_COLOR_EDIT_BG;
	style_ta_span.text.color = SPEC_COLOR_EDIT_TEXT;
	lv_ta_set_style(ta_span,LV_TA_STYLE_BG, &style_ta_span);                   /*set style*/
	const char * text = lv_ta_get_text(ta_span);
	strcpy(backup_text,text);
	debug("backup_text = %s\n",backup_text);
	ta_current = ta_span;
	lv_obj_set_pos(ta_span,SPEC_SPAN_TA_POS_X ,SPEC_SPAN_TA_POS_Y);
	lv_obj_set_pos(lab_span,SPEC_SPAN_LAB_POS_X,SPEC_SPAN_LAB_POS_Y);
	span_param_align_right(ta_span);
	spec_edit_flag = 5;
	add_hotkey_status_display(ta_span,&style_ta_span);
}
void into_span_text_edit(void)
{
	style_ta_span.body.empty = false;
	style_ta_span.body.main_color = SPEC_COLOR_EDIT_BG;
	style_ta_span.body.grad_color = SPEC_COLOR_EDIT_BG;
	style_ta_span.text.color = SPEC_COLOR_EDIT_TEXT;
	lv_ta_set_style(ta_span,LV_TA_STYLE_BG, &style_ta_span);                   /*set style*/
	const char * text = lv_ta_get_text(ta_span);
	strcpy(backup_text,text);
	debug("backup_text = %s\n",backup_text);
	lv_ta_set_text(ta_span, "");
	ta_current = ta_span;
	lv_obj_set_pos(ta_span,SPEC_SPAN_TA_POS_X ,SPEC_SPAN_TA_POS_Y);
	lv_obj_set_pos(lab_span,SPEC_SPAN_LAB_POS_X,SPEC_SPAN_LAB_POS_Y);
	spec_edit_numcnt = 0;
}
/**
 * @brief  initial center text area when the center key pressed
 * @param
 */
void exit_freq_text_edit(void)
{
//	style_ta_center.body.empty = true;
	style_ta_center.body.main_color = LV_COLOR_BLACK;
	style_ta_center.body.grad_color = LV_COLOR_BLACK;
	style_ta_center.text.color = LV_COLOR_HEX(0xdcdcdc);
	lv_ta_set_style(ta_center,LV_TA_STYLE_BG, &style_ta_center);                   /*set style*/
	lv_ta_set_cursor_type(ta_center, LV_CURSOR_HIDDEN);

	center_param_align_left(ta_center);
	ta_current = NULL;

	spec_semi_transp_input_hidden();
	spec_edit_flag_clear();
}
/**
 * @brief  initial span text area when the span key pressed
 * @param
 */
void exit_span_text_edit(void)
{
	style_ta_span.body.empty = true;
	style_ta_span.text.color = LV_COLOR_HEX(0xdcdcdc);
	lv_ta_set_style(ta_span,LV_TA_STYLE_BG, &style_ta_span);                   /*set style*/
	lv_ta_set_cursor_type(ta_span, LV_CURSOR_HIDDEN);

	span_param_align_right(ta_span);
	ta_current = NULL;

	spec_semi_transp_input_hidden();
	spec_edit_flag_clear();
}

/**
 * @brief  initial span text area
 * @param
 */
void init_param_span_text(void)
{
	/*Create a normal Text area*/
	if(ta_span == NULL)
		ta_span = lv_ta_create(app_father_obj_lab, NULL);
	lv_obj_set_size(ta_span, 160, 28);
//	lv_obj_align(ta_span, NULL, LV_ALIGN_IN_BOTTOM_MID, 227, 2);		/*set position*/
	lv_obj_set_pos(ta_span,SPEC_SPAN_TA_POS_X,SPEC_SPAN_TA_POS_Y);
	lv_ta_set_one_line(ta_span, true);
	lv_ta_set_style(ta_span,LV_TA_STYLE_BG, &style_ta_span);                   /*set style*/
//	lv_ta_set_cursor_type(ta_span, LV_CURSOR_UNDERLINE);
	lv_ta_set_text(ta_span, "100");    								/*Set an initial text*/
	lv_ta_set_cursor_type(ta_span,LV_CURSOR_HIDDEN);
}

/**
 * @brief  initial all param text area
 * @param
 */
void init_param_ta_text(void)
{
	init_centerspan_ta_style();
	init_param_center_text();
	init_param_span_text();
	init_param_center_uint();
	init_param_span_uint();
	cal_centerspan_startstop_freq(0);
}

/**
 * @brief  	function:delete one char in the text area
 * @param	ta: the pointer of text area
 */
void delete_ta_char(void)
{
//	if(spec_edit_flag == 2 ||spec_edit_flag == 4 || spec_edit_flag == 6 || spec_edit_flag == 8 || spec_edit_flag == 10 ||
//	   spec_edit_flag == 16 || spec_edit_flag == 18 || spec_edit_flag == 24 || spec_edit_flag == 30 || spec_edit_flag == 34)
	{
		if(ta_current != NULL)
		{
			lv_ta_del_char(ta_current);
		}
		else if(lab_current != NULL)
		{
			lv_label_set_text(lab_current, "");
		}
		spec_edit_numcnt = 0;
	}
}

/**
 * @brief  	function:delete all text in the text area
 * @param	ta: the pointer of text area
 */
void delete_ta_text(void)
{
	uint16_t j,i;
	TA_CURRENT_ISNULL;
	i = lv_ta_get_cursor_pos(ta_current);
	for(j=0; j<i; j++)
	{
		lv_ta_del_char(ta_current);
	}
}

static uint8_t spec_freq_border_check(int8_t variable,int64_t freq)
{
	uint8_t ret = 0;
	int32_t spec_freq_extend_p = 0,spec_freq_extend_n = 0;	//spec_freq_extend_p:up extend; spec_freq_extend_n:down extend;
	if(variable == 1)	//variable	:center
	{
		if(freq < 0)
		{
			freq = 0;
			ret = 2;
		}
		else if(freq > spec_freq_max)
		{
			freq = spec_freq_max;
			ret = 2;
		}
		spec_center = freq;

		if(spec_center < SPEC_FREQ_BORDER_EXTEND)
			spec_freq_extend_n = SPEC_FREQ_BORDER_EXTEND;
		else if(spec_center > spec_freq_max - SPEC_FREQ_BORDER_EXTEND)
			spec_freq_extend_p = SPEC_FREQ_BORDER_EXTEND;

		if((freq - (spec_span>>1)) < -spec_freq_extend_n)
		{
			spec_start = -spec_freq_extend_n;
			spec_span = (spec_center + spec_freq_extend_n) << 1;
			spec_stop = spec_start + spec_span;
			ret = 1;
		}
		else if((freq + (spec_span>>1)) > spec_freq_max + spec_freq_extend_p)
		{
			spec_stop = spec_freq_max + spec_freq_extend_p;
			spec_span = (spec_stop - spec_center) << 1;
			spec_start = spec_stop - spec_span;
			ret = 1;
		}
	}
	else if(variable == 2)	//variable	:span
	{
		if(freq < SPAN_MIN)
		{
			freq = SPAN_MIN;
			ret = 2;
		}
		else if(freq > spec_freq_max + SPEC_FREQ_BORDER_EXTEND)
		{
			freq = spec_freq_max + SPEC_FREQ_BORDER_EXTEND;
		}

		if(spec_center < SPEC_FREQ_BORDER_EXTEND)
			spec_freq_extend_n = SPEC_FREQ_BORDER_EXTEND;
		else if(spec_center > spec_freq_max - SPEC_FREQ_BORDER_EXTEND)
			spec_freq_extend_p = SPEC_FREQ_BORDER_EXTEND;

		if(spec_center - (freq>>1) < -spec_freq_extend_n)
		{
			last_spec_span = spec_span;
			spec_span = (spec_center + spec_freq_extend_n) << 1;
			spec_start = -spec_freq_extend_n;
			spec_stop = spec_start + spec_span;
			ret = 1;
		}
		else if(spec_center + (freq>>1) > spec_freq_max + spec_freq_extend_p)
		{
			last_spec_span = spec_span;
			spec_span = (spec_freq_max + spec_freq_extend_p - spec_center) << 1;
			spec_stop = spec_freq_max + spec_freq_extend_p;
			spec_start = spec_stop - spec_span;
			ret = 1;
		}

		else
		{
			if(spec_span != 0)
				last_spec_span = spec_span;
			spec_span = freq;
		}
	}
	else if(variable == 3)	//variable	:start
	{
		if(freq + (SPAN_MIN>>1) > spec_freq_max)
		{
			spec_start = spec_freq_max - (SPAN_MIN>>1);
			spec_stop = spec_start + SPAN_MIN;
			spec_span = SPAN_MIN;
			spec_center = spec_freq_max;
			ret = 1;
		}
		else if(freq < -SPEC_FREQ_BORDER_EXTEND)
		{
			spec_start = -SPEC_FREQ_BORDER_EXTEND;
			spec_span = spec_stop - spec_start;
			spec_center = spec_start + (spec_span>>1);
			ret = 1;
		}
	}
	else	//variable	:stop
	{
		if(freq > spec_freq_max + SPEC_FREQ_BORDER_EXTEND)
		{
			freq = spec_freq_max + SPEC_FREQ_BORDER_EXTEND;
			ret = 2;
		}

		if((spec_start + ((freq - spec_start)>>1)) > spec_freq_max)
		{
			spec_stop = freq;
			spec_span = (spec_stop - spec_center)<<1;
			spec_start = spec_stop - spec_span;
			ret = 1;
		}
		else
		{
			spec_stop = freq;
		}
	}

	if(ret == 1 || ret == 2)
	{
//		debug("freq overflow!\n");
//		printf_str("ret = %d; variable=%d\n",ret,variable);
		statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_freq_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
	}
	return ret;
}
/**
 *	@brief	function:limit center frequency
 *	@param	mult: the multiple is determined by the current unit
 *	@param	fmax: the maximum frequency of limit,set center_freq + 1/2 span <= the max allow frequency(12000000000Hz), unit:Hz
 */
int center_freq_limit(uint32_t mult)
{
	int64_t i;
	const char * a_freq = lv_ta_get_text(ta_current);
	uint8_t ret_cur_pos = lv_ta_get_cursor_pos(ta_current);
	if(a_freq[ret_cur_pos-1] == '.')
	{
		lv_ta_add_char(ta_current,'0');	//add char '0' if the tail is '.'
	}
	if(a_freq[0] == '.')
	{
		lv_ta_set_cursor_pos(ta_current,0);
		lv_ta_add_char(ta_current,'0');	//add char '0' if the head is '.'
		lv_ta_set_cursor_pos(ta_current,LV_TA_CURSOR_LAST);
	}

	double f = atof(a_freq);

	i = (int64_t)(f*mult + 0.5);	//round off
	if(spec_cs_ss_flag == 0)	//center span mode
	{
		if(spec_freq_border_check(1,i)  == 1)
		{
			dis_ta_text_adduint(spec_span,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_center,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
		}
		else
		{
			cal_centerspan_startstop_freq(0);
			dis_ta_text_adduint(spec_center,ta_center);
			cal_seg_N();
			debug("spec_center = %ldHz\n",spec_center);
		}
	}
	else	//start stop mode:start press
	{
		if(b_spec_zero_span_enable == true && i < spec_start)
		{
			spec_span_zero_func(false);	//the first is exit zero span
		}
//		if(i + SPAN_MIN > spec_freq_max)
//		{
//			debug("error:freq overflow!\n");
//			lv_ta_set_text(ta_current,backup_text);
//			statueBar_warn_Set_real("freq overflow!",SPEC_WARN_TIME);
//			return 1;
//		}
		if(spec_freq_border_check(3,i) == 1)
		{
			dis_ta_text_adduint(spec_stop,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_start,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
		}
		else
		{
			spec_start = i;
			cal_centerspan_startstop_freq(1);
			dis_ta_text_adduint(spec_start,ta_center);
			cal_seg_N();
			debug("spec_center = %ldHz\n",spec_start);
		}
	}
	return 0;
}
/**
 *	@brief	function:limit center frequency
 *	@param	mult: the multiple is determined by the current unit
 *	@param	fmax: the maximum frequency of limit,set center_freq + 1/2 span <= the max allow frequency(12000000000Hz), unit:Hz
 */
int span_bandwidth_limit(uint32_t mult)
{
	int64_t i;

	const char * a_span = lv_ta_get_text(ta_current);
	uint8_t ret_cur_pos = lv_ta_get_cursor_pos(ta_current);
	if(a_span[ret_cur_pos-1] == '.')
	{
		lv_ta_add_char(ta_current,'0');	//add char '0' if the tail is '.'
	}
	if(a_span[0] == '.')
	{
		lv_ta_set_cursor_pos(ta_current,0);
		lv_ta_add_char(ta_current,'0');	//add char '0' if the head is '.'
		lv_ta_set_cursor_pos(ta_current,LV_TA_CURSOR_LAST);
	}

	double f = atof(a_span);

	i = (int64_t)(f*mult + 0.5);	//round off
	if(spec_cs_ss_flag == 0)	//center span mode
	{
		if(b_spec_zero_span_enable == true && i != 0)
		{
			spec_span_zero_func(false);	//the first is exit zero span
		}
		if(i == 0)	//into zero span
		{
			spec_span_zero_func(false);	//exit zero span
//			return 1;
		}
		if(spec_freq_border_check(2,i)  == 1)
		{
			dis_ta_text_adduint(spec_span,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_center,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
			return 0;
		}
		else
		{
			cal_centerspan_startstop_freq(0);
			dis_ta_text_adduint(spec_span,ta_span);
			cal_seg_N();
			debug("spec_span = %ldHz\n",spec_span);
		}
	}
	else	//start stop mode:stop press
	{
		if(b_spec_zero_span_enable == true && i > spec_start)
		{
			spec_span_zero_func(false);	//the first is exit zero span
		}

//		if(i > spec_freq_max || (i - SPAN_MIN) < 0)
//		{
//			debug("error:span overflow!\n");
//			if(i > spec_freq_max)
//				i = spec_freq_max;
//			else
//				i = SPAN_MIN;
//			statueBar_warn_Set_real("freq overflow!",SPEC_WARN_TIME);
//		}
		if(spec_freq_border_check(4,i) == 1)
		{
			dis_ta_text_adduint(spec_stop,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_start,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
		}
		else
		{
			cal_centerspan_startstop_freq(0);
			dis_ta_text_adduint(spec_stop,ta_span);
			cal_seg_N();
			debug("spec_span = %ldHz\n",spec_stop);
		}
	}
	return 0;
}
/**
 *	@brief	function:limit rbw freqency
 *	@param	mult: the multiple is determined by the current unit
 *	@param	rbw_max/rbw_min: the maximum/minimum rbw frequency of limit, unit:Hz
 */
void rbw_bandwidth_limit(uint32_t mult)
{
	uint32_t i;
//	uint32_t backup_rbw = spec_rbw;
	int32_t ret_rbw;

//	const char * a_rbw = lv_ta_get_text(ta_current);
//	uint8_t ret_cur_pos = lv_ta_get_cursor_pos(ta_current);
//	if(a_rbw[ret_cur_pos-1] == '.')
//	{
//		lv_ta_add_char(ta_current,'0');	//add char '0' if the tail is '.'
//	}
	const char * a_rbw = lv_label_get_text(lab_current);
	uint8_t j = 0;
	while(a_rbw[j] != '\0' )
	{
		if(a_rbw[j] == '.' && a_rbw[j+1] == '\0')
		{
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, "0");	//add char '0' if the tail is '.'
			break;
		}
		else
		{
			j++;
		}
	}

	double f = atof(a_rbw);
	i = (int64_t)(f*mult + 0.5);	//round off
	if(i > RBW_MAX)
	{
		debug("error:rbw overflow!\n");
		spec_rbw = RBW_MAX;
	}
	else if(i < RBW_MIN)
	{
		debug("error:rbw overflow!\n");
		spec_rbw = RBW_MIN;
	}
	else
	{
		spec_rbw = i;
		debug("spec_rbw = %dHz\n",spec_rbw);
	}
	rbw_value(&spec_rbw,true);
	rbw_value(&ret_rbw,false);
	if(ret_rbw != spec_rbw)
	{
		spec_rbw = ret_rbw;
		statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_rbw_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
	}
}

void freq_step_limit(uint32_t mult)
{
	uint64_t i;
	uint8_t j = 0;
	const char * a_step = lv_label_get_text(lab_current);
	if(a_step[j] == 'I')
		return;
	while(a_step[j] != '\0' )
	{
		if(a_step[j] == '.' && a_step[j+1] == '\0')
		{
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, "0");	//add char '0' if the tail is '.'
			break;
		}
		else
		{
			j++;
		}
	}

	double f = atof(a_step);
//	printf("f = %lf\n",f);
	i = (int64_t)(f * mult + 0.5);
//	debug("spec_center_step %s= %lldHz\n",a_step,i);
//	printf("GHZ = %lld\n",mult);
	if(i > FREQ_STEP_MAX)
	{
		debug("error:step overflow!\n");
		if(spec_step_flag == 0)
			spec_center_step = FREQ_STEP_MAX;
		else if(spec_step_flag == 1)
			spec_span_step = FREQ_STEP_MAX;
		else if(spec_step_flag == 2)
			spec_start_step = FREQ_STEP_MAX;
		else
			spec_stop_step = FREQ_STEP_MAX;
	}
	else if(i < FREQ_STEP_MIN)
	{
		debug("error:step overflow!\n");
		if(spec_step_flag == 0)
			spec_center_step = FREQ_STEP_MIN;
		else if(spec_step_flag == 1)
			spec_span_step = FREQ_STEP_MIN;
		else if(spec_step_flag == 2)
			spec_start_step = FREQ_STEP_MIN;
		else
			spec_stop_step = FREQ_STEP_MIN;
	}
	else
	{
		if(spec_step_flag == 0)
			spec_center_step = i;
		else if(spec_step_flag == 1)
			spec_span_step = i;
		else if(spec_step_flag == 2)
			spec_start_step = i;
		else
			spec_stop_step = i;

		if(spec_step_flag == 0)
			debug("spec_center_step = %ldHz\n",spec_center_step);
		else if(spec_step_flag == 1)
			debug("spec_span_step = %ldHz\n",spec_span_step);
		else if(spec_step_flag == 2)
			debug("spec_start_step = %ldHz\n",spec_start_step);
		else
			debug("spec_stop_step = %ldHz\n",spec_stop_step);
	}
}

void rbw_step_limit(uint32_t mult)
{
	uint32_t i;
	uint8_t j = 0;
	const char * a_step = lv_label_get_text(lab_current);
	if(a_step[j] == 'I')
		return;
	while(a_step[j] != '\0' )
	{
		if(a_step[j] == '.' && a_step[j+1] == '\0')
		{
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, "0");	//add char '0' if the tail is '.'
			break;
		}
		else
		{
			j++;
		}
	}
	double f = atof(a_step);
	i = (int64_t)(f*mult);
	if(i > RBW_MAX)
	{
		debug("error:step overflow!\n");
		spec_rbw_step = RBW_MAX;
	}
	else if(i < RBW_MIN)
	{
		debug("error:step overflow!\n");
		spec_rbw_step = RBW_MIN;
	}
	else
	{
		spec_rbw_step = i;
		debug("spec_rbw_step = %dHz\n",spec_rbw_step);
	}
}

void peak_freqgap_limit(uint32_t mult)
{
	uint32_t i;
	uint8_t j = 0;
	if(lab_current == NULL)
		return;
	const char * a_step = lv_label_get_text(lab_current);

	while(a_step[j] != '\0' )
	{
		if(a_step[j] == '.' && a_step[j+1] == '\0')
		{
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, "0");	//add char '0' if the tail is '.'
			break;
		}
		else
		{
			j++;
		}
	}
	double f = atof(a_step);
	i = (int64_t)(f*mult);
	if(i > PEAK_FREQGAP_MAX)
	{
		debug("error:gap overflow!\n");
		peak_freq_gap = PEAK_FREQGAP_MAX;
	}
	else if(i < FREQ_STEP_MIN)
	{
		debug("error:gap overflow!\n");
		peak_freq_gap = FREQ_STEP_MIN;
	}
	else
	{
		peak_freq_gap = i;
		debug("peak_freq_gap = %dHz\n",peak_freq_gap);
	}
}
void peak_startfreq_limit(uint32_t mult)
{
	int64_t i;
	uint8_t j = 0;
	if(lab_current == NULL)
		return;
	const char * a_step = lv_label_get_text(lab_current);

	while(a_step[j] != '\0' )
	{
		if(a_step[j] == '.' && a_step[j+1] == '\0')
		{
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, "0");	//add char '0' if the tail is '.'
			break;
		}
		else
		{
			j++;
		}
	}
	double f = atof(a_step);
	i = (int64_t)(f*mult);
	if(i > PEAK_ROUNDFREQ_START_MAX)
	{
		debug("error:start overflow!\n");
		peak_freqround_start = PEAK_ROUNDFREQ_START_MAX;
	}
	else if(i < 0)
	{
		debug("error:start overflow!\n");
		peak_freqround_start = 0;
	}
	else
	{
		peak_freqround_start = i;
		debug("peak_freq_start = %ldHz\n",peak_freqround_start);
	}
}
void peak_spacefreq_limit(uint32_t mult)
{
	int32_t i;
	uint8_t j = 0;
	if(lab_current == NULL)
		return;
	const char * a_step = lv_label_get_text(lab_current);

	while(a_step[j] != '\0' )
	{
		if(a_step[j] == '.' && a_step[j+1] == '\0')
		{
			lv_label_ins_text(lab_current, LV_LABEL_POS_LAST, "0");	//add char '0' if the tail is '.'
			break;
		}
		else
		{
			j++;
		}
	}
	double f = atof(a_step);
	i = (int64_t)(f*mult);
	if(i > PEAK_FREQGAP_MAX)
	{
		debug("error:start overflow!\n");
		peak_freqround_space = PEAK_FREQGAP_MAX;
	}
	else if(i < FREQ_STEP_MIN)
	{
		debug("error:space overflow!\n");
		peak_freqround_space = FREQ_STEP_MIN;
	}
	else
	{
		peak_freqround_space = i;
		debug("peak_freq_space = %dHz\n",peak_freqround_space);
	}
}
/**
 *	@brief	function:switch the step object
 *	@param
 */
void step_switch_enter_func(void)
{
}


/**
 *	@brief	function:switch center_span and start_stop mode
 *	@param
 */
extern specStr str_lan_theme;
void cs_ss_switch_func(uint8_t cur_mode)
{
	if(cur_mode == 0)
	{
		spec_cs_ss_flag = 1;	//start and stop mode
		lv_obj_set_pos(lab_center,SPEC_CENTER_LAB_POS_X,SPEC_CENTER_LAB_POS_Y);
		lv_obj_set_pos(lab_span,SPEC_SPAN_LAB_POS_X,SPEC_SPAN_LAB_POS_Y);
		lv_obj_set_pos(ta_center,SPEC_CENTER_TA_POS_X-15,SPEC_CENTER_TA_POS_Y);

		lv_label_set_text(lab_center,cp_start[str_lan_theme.en_lan][APP_SPEC_NAME]);
		lv_label_set_text(lab_span, cp_stop[str_lan_theme.en_lan][APP_SPEC_NAME]);
		dis_ta_text_adduint(spec_start,ta_center);
		dis_ta_text_adduint(spec_stop,ta_span);
		span_param_align_right(ta_span);
		center_param_align_left(ta_center);
	}
	else
	{
		spec_cs_ss_flag = 0;	//center and span mode
		lv_obj_set_pos(lab_center,SPEC_CENTER_LAB_POS_X,SPEC_CENTER_LAB_POS_Y);
		lv_obj_set_pos(lab_span,SPEC_SPAN_LAB_POS_X,SPEC_SPAN_LAB_POS_Y);
		lv_obj_set_pos(ta_center,SPEC_CENTER_TA_POS_X,SPEC_CENTER_TA_POS_Y);

		lv_label_set_text(lab_center, cp_center[str_lan_theme.en_lan][APP_SPEC_NAME]);
		lv_label_set_text(lab_span, cp_span[str_lan_theme.en_lan][APP_SPEC_NAME]);
		dis_ta_text_adduint(spec_center,ta_center);
		dis_ta_text_adduint(spec_span,ta_span);
		span_param_align_right(ta_span);
		center_param_align_left(ta_center);
	}
}

/*style
 * 0->by step
 * 1-> by GHz
 * 2-> by MHz
 * 3-> by kHz
 */

void spec_step_round(uint8_t style)
{
	int64_t i;
	int64_t temp_mod;
	int64_t sure_step = 1e9;
	if(spec_span == 0)
		return;
	if(spec_step_flag == 0)	//round center
	{
		if(style == 0)
		{
			if(b_spec_step_center_div10 == 1)
			{
				temp_mod = ((spec_center + ((spec_span/10)>>1)) % (spec_span/10));
				i = (spec_center + ((spec_span/10)>>1)) - temp_mod;
			}
			else if(b_spec_step_center_div10 == 2)
			{
				temp_mod = ((spec_center + ((spec_span/20)>>1)) % (spec_span/20));
				i = (spec_center + ((spec_span/20)>>1)) - temp_mod;
			}
			else if(b_spec_step_center_div10 == 3)
			{
				temp_mod = ((spec_center + ((spec_span/50)>>1)) % (spec_span/50));
				i = (spec_center + ((spec_span/50)>>1)) - temp_mod;
			}
			else
			{
				temp_mod = ((spec_center + (spec_center_step>>1)) % spec_center_step);
				i = (spec_center + (spec_center_step>>1)) - temp_mod;
			}
		}
		else if(style == 1)
		{
			sure_step = 1e9;
			temp_mod = ((spec_center + (sure_step>>1)) % sure_step);
			i = (spec_center + (sure_step>>1)) - temp_mod;
			if(i == 0)i = sure_step;
		}
		else if(style == 2)
		{
			sure_step = 1e6;
			temp_mod = ((spec_center + (sure_step>>1)) % sure_step);
			i = (spec_center + (sure_step>>1)) - temp_mod;
			if(i == 0)i = sure_step;
		}
		else if(style == 3)
		{
			sure_step = 1e3;
			temp_mod = ((spec_center + (sure_step>>1)) % sure_step);
			i = (spec_center + (sure_step>>1)) - temp_mod;
			if(i == 0)i = sure_step;
		}


//		if((i<<1 < spec_span) || ((spec_span>>1)+i > spec_freq_max))
		if(i + (spec_span>>1) > (spec_freq_max + SPEC_FREQ_BORDER_EXTEND) || i - (spec_span>>1) < -SPEC_FREQ_BORDER_EXTEND)
		{
			debug("error:freq overflow!\n");
			statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_freq_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
			return;
		}
		else
		{
			dis_ta_text_adduint(i,ta_center);
			center_param_align_left(ta_center);
			spec_center = i;
			cal_centerspan_startstop_freq(0);
			cal_seg_N();
			debug("spec_center = %ldHz\n",spec_center);
		}
	}
	else if(spec_step_flag == 1)	//round span
	{
		if(style == 0)
		{
			if(b_spec_step_span_div10 == 1)
			{
				temp_mod = ((spec_span + ((spec_span/10)>>1)) % (spec_span/10));
				i = (spec_span + ((spec_span/10)>>1)) - temp_mod;
			}
			else if(b_spec_step_span_div10 == 2)
			{
				temp_mod = ((spec_span + ((spec_span/20)>>1)) % (spec_span/20));
				i = (spec_span + ((spec_span/20)>>1)) - temp_mod;
			}
			else if(b_spec_step_span_div10 == 3)
			{
				temp_mod = ((spec_span + ((spec_span/50)>>1)) % (spec_span/50));
				i = (spec_span + ((spec_span/50)>>1)) - temp_mod;
			}
			else
			{
				temp_mod = ((spec_span + (spec_span_step>>1)) % spec_span_step);
				i = (spec_span + (spec_span_step>>1)) - temp_mod;
			}
		}
		else if(style == 1)
		{
			sure_step = 1e9;
			temp_mod = ((spec_span + (sure_step>>1)) % sure_step);
			i = (spec_span + (sure_step>>1)) - temp_mod;
			if(i == 0)i = sure_step;
		}
		else if(style == 2)
		{
			sure_step = 1e6;
			temp_mod = ((spec_span + (sure_step>>1)) % sure_step);
			i = (spec_span + (sure_step>>1)) - temp_mod;
			if(i == 0)i = sure_step;
		}
		else if(style == 3)
		{
			sure_step = 1e3;
			temp_mod = ((spec_span + (sure_step>>1)) % sure_step);
			i = (spec_span + (sure_step>>1)) - temp_mod;
			if(i == 0)i = sure_step;
		}
//		else if(style == 4)
//		{
//			printf_str("(spec_span + ((spec_span/10)>>1) == %d\n",spec_span + ((spec_span/10)>>1));
//			temp_mod = ((spec_span + ((spec_span/10)>>1)) % (spec_span/10));
//			printf_str("temp_mod == %d\n",temp_mod);
//			i = (spec_span + ((spec_span/10)>>1)) - temp_mod;
//		}

		if(spec_center + (i>>1) > (spec_freq_max + SPEC_FREQ_BORDER_EXTEND) || spec_center - (i>>1) < -SPEC_FREQ_BORDER_EXTEND)
		{
			debug("error:freq overflow!\n");
			statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_freq_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
			return;
		}
		else
		{
			dis_ta_text_adduint(i,ta_span);
			span_param_align_right(ta_span);
			spec_span = i;
			cal_centerspan_startstop_freq(0);
			cal_seg_N();
			debug("spec_span = %ldHz\n",spec_span);
		}
	}
	else if(spec_step_flag == 2)	//round start
	{
		if(style == 0)
		{
			if(b_spec_step_start_div10 == 1)
			{
				temp_mod = ((spec_start + ((spec_span/10)>>1)) % (spec_span/10));
				i = (spec_start + ((spec_span/10)>>1)) - temp_mod;
			}
			else if(b_spec_step_start_div10 == 2)
			{
				temp_mod = ((spec_start + ((spec_span/20)>>1)) % (spec_span/20));
				i = (spec_start + ((spec_span/20)>>1)) - temp_mod;
			}
			else if(b_spec_step_start_div10 == 3)
			{
				temp_mod = ((spec_start + ((spec_span/50)>>1)) % (spec_span/50));
				i = (spec_start + ((spec_span/50)>>1)) - temp_mod;
			}
			else
			{
				temp_mod = ((spec_start + (spec_start_step>>1)) % spec_start_step);
				i = (spec_start + (spec_start_step>>1)) - temp_mod;
			}
		}
		else if(style == 1)
		{
			sure_step = 1e9;
			temp_mod = ((spec_start + (sure_step>>1)) % sure_step);
			i = (spec_start + (sure_step>>1)) - temp_mod;
			if(i == 0)i = sure_step;
		}
		else if(style == 2)
		{
			sure_step = 1e6;
			temp_mod = ((spec_start + (sure_step>>1)) % sure_step);
			i = (spec_start + (sure_step>>1)) - temp_mod;
			if(i == 0)i = sure_step;
		}
		else if(style == 3)
		{
			sure_step = 1e3;
			temp_mod = ((spec_start + (sure_step>>1)) % sure_step);
			i = (spec_start + (sure_step>>1)) - temp_mod;
			if(i == 0)i = sure_step;
		}

		if(spec_stop - i < SPAN_MIN ||  i < -SPEC_FREQ_BORDER_EXTEND)
		{
			debug("error:freq overflow!\n");
			statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_freq_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
			return;
		}
		else
		{
			dis_ta_text_adduint(i,ta_center);
			center_param_align_left(ta_center);
			spec_start = i;
			cal_centerspan_startstop_freq(1);
			cal_seg_N();
			debug("spec_start = %ldHz\n",spec_start);
		}
	}
	else //round stop
	{
		if(style == 0)
		{
			if(b_spec_step_stop_div10 == 1)
			{
				temp_mod = ((spec_stop + ((spec_span/10)>>1)) % (spec_span/10));
				i = (spec_stop + ((spec_span/10)>>1)) - temp_mod;
			}
			else if(b_spec_step_stop_div10 == 2)
			{
				temp_mod = ((spec_stop + ((spec_span/20)>>1)) % (spec_span/20));
				i = (spec_stop + ((spec_span/20)>>1)) - temp_mod;
			}
			else if(b_spec_step_stop_div10 == 3)
			{
				temp_mod = ((spec_stop + ((spec_span/50)>>1)) % (spec_span/50));
				i = (spec_stop + ((spec_span/50)>>1)) - temp_mod;
			}
			else
			{
				temp_mod = ((spec_stop + (spec_stop_step>>1)) % spec_stop_step);
				i = (spec_stop + (spec_stop_step>>1)) - temp_mod;
			}
		}
		else if(style == 1)
		{
			sure_step = 1e9;
			temp_mod = ((spec_stop + (sure_step>>1)) % sure_step);
			i = (spec_stop + (sure_step>>1)) - temp_mod;
			if(i == 0)i = sure_step;
		}
		else if(style == 2)
		{
			sure_step = 1e6;
			temp_mod = ((spec_stop + (sure_step>>1)) % sure_step);
			i = (spec_stop + (sure_step>>1)) - temp_mod;
			if(i == 0)i = sure_step;
		}
		else if(style == 3)
		{
			sure_step = 1e3;
			temp_mod = ((spec_stop + (sure_step>>1)) % sure_step);
			i = (spec_stop + (sure_step>>1)) - temp_mod;
			if(i == 0)i = sure_step;
		}

		if(i - spec_start < SPAN_MIN ||  i > (spec_freq_max + SPEC_FREQ_BORDER_EXTEND))
		{
			debug("error:freq overflow!\n");
			statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_freq_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
			return;
		}
		else
		{
			dis_ta_text_adduint(i,ta_span);
			span_param_align_right(ta_span);
			spec_stop = i;
			cal_centerspan_startstop_freq(1);
			cal_seg_N();
			debug("spec_stop = %ldHz\n",spec_stop);
		}
	}

	spec_semi_transp_input_hidden();
}
void spec_rbw_step_round(void)
{
	int32_t i;
	int32_t temp_mod;
	int32_t ret_rbw;
	temp_mod = ((spec_rbw + (spec_rbw_step>>1)) % spec_rbw_step);
	i = (spec_rbw + (spec_rbw_step>>1)) - temp_mod;
	if(i > RBW_MAX)
	{
		debug("error:rbw overflow!\n");
		spec_rbw = RBW_MAX;
	}
	else if(i < RBW_MIN)
	{
		debug("error:rbw overflow!\n");
		spec_rbw = RBW_MIN;
	}
	else
	{
		spec_rbw = i;
		debug("spec_rbw = %dHz\n",spec_rbw);
	}

	rbw_value(&spec_rbw, true);
	rbw_value(&ret_rbw, false);
	if(ret_rbw != spec_rbw)
	{
		spec_rbw = ret_rbw;
		statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_rbw_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
	}
	dis_lab_text_adduint((int64_t)spec_rbw,lab_right_rbw_val);
	debug("rbw step round\n");
	spec_semi_transp_input_hidden();
}

void spec_center_add(void)
{
	int64_t i;

	if(spec_cs_ss_flag == 0)
	{
		if(b_spec_step_center_div10 == 1)
			i = spec_center + spec_span/10;
		else if(b_spec_step_center_div10 == 2)
			i = spec_center + spec_span/20;
		else if(b_spec_step_center_div10 == 3)
			i = spec_center + spec_span/50;
		else
			i = spec_center + spec_center_step;

		if(spec_freq_border_check(1,i) == 1)
		{
			dis_ta_text_adduint(spec_span,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_center,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
//			debug("freq overflow!\n");
//			statueBar_warn_Set_real("freq overflow!",SPEC_WARN_TIME);
		}
		else
		{
			dis_ta_text_adduint(spec_center,ta_center);
			center_param_align_left(ta_center);
			cal_centerspan_startstop_freq(0);
			cal_seg_N();
			debug("spec_center = %ldHz\n",spec_center);
		}
	}
	else	//start add
	{
		if(b_spec_step_start_div10 == 1)
			i = spec_start + spec_span/10;
		else if(b_spec_step_start_div10 == 2)
			i = spec_start + spec_span/20;
		else if(b_spec_step_start_div10 == 3)
			i = spec_start + spec_span/50;
		else
			i = spec_start + spec_start_step;
		if(spec_freq_border_check(3,i) == 1)
		{
			dis_ta_text_adduint(spec_stop,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_start,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
		}
		else
		{
			dis_ta_text_adduint(i,ta_center);
			center_param_align_left(ta_center);
			spec_start = i;
			cal_centerspan_startstop_freq(1);
			cal_seg_N();
			debug("spec_center = %ldHz\n",spec_start);
		}
	}
	spec_semi_transp_input_hidden();
}
void spec_center_set(int64_t i)
{

	if(spec_cs_ss_flag == 0)
	{

		if(spec_freq_border_check(1,i) == 1)
		{
			dis_ta_text_adduint(spec_span,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_center,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
//			debug("freq overflow!\n");
//			statueBar_warn_Set_real("freq overflow!",SPEC_WARN_TIME);
		}
		else
		{
			dis_ta_text_adduint(spec_center,ta_center);
			center_param_align_left(ta_center);
			cal_centerspan_startstop_freq(0);
			cal_seg_N();
			debug("spec_center = %ldHz\n",spec_center);
		}
	}
	else	//start add
	{
		if(spec_freq_border_check(3,i) == 1)
		{
			dis_ta_text_adduint(spec_stop,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_start,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
		}
		else
		{
			dis_ta_text_adduint(i,ta_center);
			center_param_align_left(ta_center);
			spec_start = i;
			cal_centerspan_startstop_freq(1);
			cal_seg_N();
			debug("spec_center = %ldHz\n",spec_start);
		}
	}
	spec_semi_transp_input_hidden();
}
/**
 *	@brief	function:center freq--,	(spec_center = spec_center + spec_span/10)
 *	@param
 */
void spec_center_sub(void)
{
	int64_t i;

	if(spec_cs_ss_flag == 0)
	{
		if(b_spec_step_center_div10 == 1)
			i = spec_center - spec_span/10;
		else if(b_spec_step_center_div10 == 2)
			i = spec_center - spec_span/20;
		else if(b_spec_step_center_div10 == 3)
			i = spec_center - spec_span/50;
		else
			i = spec_center - spec_center_step;

		if(spec_freq_border_check(1,i) == 1)
		{
			dis_ta_text_adduint(spec_span,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_center,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
//			debug("freq overflow!\n");
//			statueBar_warn_Set_real("freq overflow!",SPEC_WARN_TIME);
		}
		else
		{
			dis_ta_text_adduint(spec_center,ta_center);
			center_param_align_left(ta_center);
			cal_centerspan_startstop_freq(0);
			cal_seg_N();
			debug("spec_center = %ldHz\n",spec_center);
		}
	}
	else	//start subtract
	{
		if(b_spec_zero_span_enable == true)
		{
			spec_span_zero_func(false);	//the first is exit zero span
		}
		if(b_spec_step_start_div10 == 1 && spec_span != 0)
			i = spec_start - spec_span/10;
		else if(b_spec_step_start_div10 == 2 && spec_span != 0)
			i = spec_start - spec_span/20;
		else if(b_spec_step_start_div10 == 3 && spec_span != 0)
			i = spec_start - spec_span/50;
		else
			i = spec_start - spec_start_step;

		if(spec_freq_border_check(3,i) == 1)
		{
			dis_ta_text_adduint(spec_stop,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_start,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
		}
		else
		{
			dis_ta_text_adduint(i,ta_center);
			center_param_align_left(ta_center);
			spec_start = i;
			cal_centerspan_startstop_freq(1);
			cal_seg_N();
			debug("spec_center = %ldHz\n",spec_start);
		}
	}
	spec_semi_transp_input_hidden();
}

/*
 * is_add
 *   1 ->add
 * other-> sub
 */

uint64_t spec_span_addSubRound(uint64_t now_span,uint8_t is_add)
{

	char buf[30];
	snprintf(buf,30,"%"PRIu64,now_span);
	int len = strlen(buf);
//	printf_str("len = %d\n",len);
	for(int i = 2;i < len;i++)
	{
		buf[i] = '0';
	}
	printf_str("buf = %s\n",buf);

	uint64_t span = now_span;
	uint64_t temp = 0;
	sscanf(buf,"%"PRIu64, &temp);
	if(is_add == 1)
	{
		span = temp;
	}
	else
	{
		span = temp + pow(10,len-2);
	}
	return span;
}
/**
 *	@brief	function:span++;	(spec_span = spec_span + spec_span/10),
 *	@param
 */
void spec_span_add(void)
{
	int64_t temp;
	if(spec_cs_ss_flag == 0)
	{
		if(b_spec_zero_span_enable == true)
		{
			spec_span_zero_func(false);	//the first is exit zero span
			temp = SPAN_MIN;
		}
		else if(spec_span < 10)
		{
			temp = spec_span + 1;
		}
		else
		{
			if(b_spec_step_span_div10 == 1)
				temp = spec_span + spec_span/10;
			else if(b_spec_step_span_div10 == 2)
				temp = spec_span + spec_span/20;
			else if(b_spec_step_span_div10 == 3)
				temp = spec_span + spec_span/50;
			else
				temp = spec_span + spec_span_step;
		}

		uint64_t temp1 = spec_span_addSubRound((uint64_t)temp,1);
		temp = (int64_t)temp1;

		if(spec_freq_border_check(2,temp)  == 1)
		{
			dis_ta_text_adduint(spec_span,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_center,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
		}
		else
		{
			dis_ta_text_adduint(spec_span,ta_span);
			span_param_align_right(ta_span);
			cal_centerspan_startstop_freq(0);
			cal_seg_N();
			debug("spec_span = %ldHz\n",spec_span);
		}
	}
	else	//stop add
	{
		if(b_spec_zero_span_enable == true)
		{
			spec_span_zero_func(false);	//the first is exit zero span
		}
		if(b_spec_step_stop_div10 == 1 && spec_span != 0)
			temp = spec_stop + spec_span/10;
		else if(b_spec_step_stop_div10 == 2 && spec_span != 0)
			temp = spec_stop + spec_span/20;
		else if(b_spec_step_stop_div10 == 3 && spec_span != 0)
			temp = spec_stop + spec_span/50;
		else
			temp = spec_stop + spec_stop_step;


//		printf_str("temp == %lld;stop = %lld\n",temp,spec_stop);
//		uint64_t temp1 = spec_span_addSubRound((uint64_t)temp,1);
//		temp = (int64_t)temp1;


		if(spec_freq_border_check(4,temp) == 1 || spec_freq_border_check(4,temp) == 2)
		{
			dis_ta_text_adduint(spec_stop,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_start,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
		}
		else
		{
			dis_ta_text_adduint(temp,ta_span);
			span_param_align_right(ta_span);
			spec_stop = temp;
			cal_centerspan_startstop_freq(0);
			cal_seg_N();
			debug("spec_center = %ldHz\n",spec_stop);
		}
	}
	spec_semi_transp_input_hidden();
}
void spec_span_set(int64_t temp)
{
	if(spec_cs_ss_flag == 0)
	{
		if(spec_freq_border_check(2,temp)  == 1)
		{
			dis_ta_text_adduint(spec_span,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_center,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
		}
		else
		{
			dis_ta_text_adduint(spec_span,ta_span);
			span_param_align_right(ta_span);
			cal_centerspan_startstop_freq(0);
			cal_seg_N();
			debug("spec_span = %ldHz\n",spec_span);
		}
	}
	else	//stop add
	{
		if(spec_freq_border_check(4,temp) == 1)
		{
			dis_ta_text_adduint(spec_stop,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_start,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
		}
		else
		{
			dis_ta_text_adduint(temp,ta_span);
			span_param_align_right(ta_span);
			spec_stop = temp;
			cal_centerspan_startstop_freq(0);
			cal_seg_N();
			debug("spec_center = %ldHz\n",spec_stop);
		}
	}
	spec_semi_transp_input_hidden();
}
/**
 *	@brief	function:span--;	(spec_span = spec_span - spec_span/10),
 *	@param
 */
void spec_span_sub(void)
{
	int64_t temp;
	if(spec_cs_ss_flag == 0)
	{
		if(spec_span < SPAN_MIN)	//minimum bandwidth:1kHz
		{
			debug("error:freq overflow!\n");
			statueBar_spec_warn_Set_real(&spec_warn_overflow,spec_cp_freq_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
			return;
		}
		else
		{
			if(b_spec_step_span_div10 == 1)
				{
					temp = spec_span - spec_span/10;

				}
			else if(b_spec_step_span_div10 == 2)
				temp = spec_span - spec_span/20;
			else if(b_spec_step_span_div10 == 3)
				temp = spec_span - spec_span/50;
			else
				temp = spec_span - spec_span_step;
		}
		uint64_t temp1 = spec_span_addSubRound((uint64_t)temp,0);
		temp = (int64_t)temp1;
		if(spec_freq_border_check(2,temp)  == 1)
		{
			dis_ta_text_adduint(spec_span,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_center,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
		}
		else
		{
			dis_ta_text_adduint(spec_span,ta_span);
			span_param_align_right(ta_span);
			cal_centerspan_startstop_freq(0);
			cal_seg_N();
			debug("spec_span = %ldHz\n",spec_span);
		}
	}
	else	//stop subtract
	{
		if(b_spec_step_stop_div10 == 1)
			temp = spec_stop - spec_span/10;
		else if(b_spec_step_stop_div10 == 2)
			temp = spec_stop - spec_span/20;
		else if(b_spec_step_stop_div10 == 3)
			temp = spec_stop - spec_span/50;
		else
			temp = spec_stop - spec_stop_step;
//		uint64_t temp1 = spec_span_addSubRound((uint64_t)temp,0);
//		temp = (int64_t)temp1;
		if(spec_freq_border_check(4,temp) == 1)
		{
			dis_ta_text_adduint(spec_stop,ta_span);
			span_param_align_right(ta_span);
			dis_ta_text_adduint(spec_start,ta_center);
			center_param_align_left(ta_center);
			cal_seg_N();
		}
		else
		{
			dis_ta_text_adduint(temp,ta_span);
			span_param_align_right(ta_span);
			spec_stop = temp;
			cal_centerspan_startstop_freq(0);
			cal_seg_N();
			debug("spec_center = %ldHz\n",spec_stop);
		}
	}
	spec_semi_transp_input_hidden();
}

void spec_span_full_func(void)
{
	int64_t temp;
	if(b_spec_zero_span_enable == true)
	{
		spec_span_zero_func(false);	//the first is exit zero span
	}

	if(spec_center <= 0 || spec_center == spec_freq_max)
	{
		temp = SPEC_FREQ_BORDER_EXTEND << 1;
	}
	else if(spec_center < spec_freq_max >> 1)
	{
		temp = spec_center << 1;
	}
	else
	{
		temp = (spec_freq_max - spec_center) << 1;
		if(temp < SPAN_MIN)
			temp = SPAN_MIN;
	}
	dis_ta_text_adduint(temp,ta_span);
	span_param_align_right(ta_span);
	last_spec_span = spec_span;
	spec_span = temp;
	cal_centerspan_startstop_freq(0);
	cal_seg_N();
	debug("spec_span = %ldHz\n",spec_span);
}

void spec_span_otherSet_func(int64_t span)
{
	int64_t temp = span;

	if(b_spec_zero_span_enable == true)
	{
		spec_span_zero_func(false);	//the first is exit zero span
	}

	dis_ta_text_adduint(temp,ta_span);
	span_param_align_right(ta_span);
	last_spec_span = spec_span;
	spec_span = temp;
	cal_centerspan_startstop_freq(0);
	cal_seg_N();
	debug("spec_span = %ldHz\n",spec_span);
}

void spec_span_last_func(void)
{
	int64_t temp;
	if(b_spec_zero_span_enable == true)
	{
		spec_span_zero_func(false);	//the first is exit zero span
	}

	if((spec_center<<1) < last_spec_span || ((last_spec_span>>1)+spec_center > spec_freq_max))
	{
		if(spec_center <= spec_freq_max >> 1)
		{
			last_spec_span = spec_center << 1;
		}
		else
		{
			last_spec_span = (spec_freq_max - spec_center) << 1;
		}
	}
	temp = spec_span;
	spec_span = last_spec_span;
	if(temp != 0)
		last_spec_span = temp;

	dis_ta_text_adduint(spec_span,ta_span);
	span_param_align_right(ta_span);
	cal_centerspan_startstop_freq(0);
	debug("spec_span = %ldHz\n",spec_span);
	cal_seg_N();
}

//flag:true:into zero span; false:exit zero span
void spec_span_zero_func(bool is_into)
{
	if(is_into == b_spec_zero_span_enable)
		return;
	else
		b_spec_zero_span_enable = is_into;

	into_or_exit_spec_zero_span(b_spec_zero_span_enable);

	if(b_spec_zero_span_enable == false)	//exit zero span
	{
		lv_obj_set_hidden(lab_bottom_per_div, true);
		str_span_zero_Menu.background_color_index = 0;
		if(b_spec_sweep_time_manual == true)
		{
			str_sweep_manual_Menu.background_color_index = 0;
			str_sweep_auto_Menu.background_color_index = 5;
			sweep_auto_func();
		}

		if(spec_trigger_mode == SPEC_IFPOWER)
		{
			str_trig_ifpower_Menu.background_color_index = 0;
			str_trig_freerun_Menu.background_color_index = 4;
			spec_trig_freerun_func();
		}

		if(spec_backup_rbw_inzerospan == true)
		{
			spec_rbw_is_manual = true;
			spec_rbw = spec_backup_rbwvalue_inzerospan;
			str_bw_rbwmanual_Menu.background_color_index = 2;
			str_bw_rbwauto_Menu.background_color_index = 0;

			rbw_mode_set(spec_rbw_is_manual);
			rbw_value(&spec_rbw,true);
			dis_lab_text_adduint((int64_t)spec_rbw,lab_right_rbw_val);
		}
		else
		{
			str_bw_rbwmanual_Menu.background_color_index = 0;
			str_bw_rbwauto_Menu.background_color_index = 5;

			rbw_mode_set(spec_rbw_is_manual);
			rbw_value(&spec_rbw,false);
			dis_lab_text_adduint((int64_t)spec_rbw,lab_right_rbw_val);
		}
	}
	else	// into zero span
	{
//		if(spec_detect == SPEC_APEAK)
//		{
//			detect_method_func(SPEC_PEAK);
//			spec_detect_method_menu_background_update(SPEC_PEAK);
//		}

		spec_backup_rbw_inzerospan = spec_rbw_is_manual;
		spec_backup_rbwvalue_inzerospan = spec_rbw;

		if(spec_rbw_is_manual == true)
		{
			spec_rbw_is_manual = false;
		}

		rbw_mode_set(spec_rbw_is_manual);
		rbw_value(&spec_rbw,false);
		dis_lab_text_adduint((int64_t)spec_rbw,lab_right_rbw_val);
		str_bw_rbwmanual_Menu.background_color_index = 0;
		str_bw_rbwauto_Menu.background_color_index = 5;

		fresh_bottom_param_val();
		lv_obj_set_hidden(lab_bottom_per_div, false);
		if(spec_span != 0)
			last_spec_span = spec_span;
		spec_span = 0;
		cal_centerspan_startstop_freq(0);
		lv_ta_set_text(ta_span,"0 kHz");
		str_span_zero_Menu.background_color_index = 4;
		cal_seg_N();
	}
}

void marker_into_func(void)
{
	uint8_t i;

	if(mrk_onoff[0] == OFF && mrk_onoff[1] == OFF && mrk_onoff[2] == OFF && mrk_onoff[3] == OFF)
	{
		mx_enter_func(1);
	}
	else
	{
		for(i=0; i<4; i++)
		{
			if(mrk_onoff[i] == ON)
			{
				spec_edit_flag = 1;
				add_hotkey_status_display(ta_mrkx[marker_cnt],&style_ta_mrkx[marker_cnt]);
				break;
			}
		}
	}
}

void spec_init_marker_atleast_one(void)
{
	uint8_t i;
	if(spec_mk_lab[0] == NULL && spec_mk_lab[1] == NULL && spec_mk_lab[2] == NULL && spec_mk_lab[3] == NULL)	//judge power on at the first
	{
		ONOFF_flag read_mrk_onoff[4] = {mrk_onoff[0], mrk_onoff[1], mrk_onoff[2], mrk_onoff[3]};
		mrk_onoff[0] = OFF; mrk_onoff[1] = OFF; mrk_onoff[2] = OFF; mrk_onoff[3] = OFF;
		if(read_mrk_onoff[0] == OFF && read_mrk_onoff[1] == OFF && read_mrk_onoff[2] == OFF && read_mrk_onoff[3] == OFF)
		{
			mx_enter_func(1);//default :m1 on
		}
		else
		{
			for(i=0; i<4; i++)
			{
				if(read_mrk_onoff[i] == ON)
				{
					mx_enter_func(i + 1);
					spec_mrk_xy[i].x = read_spec_mrk_xy_x[i];
				}
			}
		}
	}
	init_mrk_delta_symbol();
}
/**
 *	@brief	function: markerx enter function
 *	@param	mx:1(m1),2(m2),3(m3),4(m4)...
 */
void mx_enter_func(uint8_t mx)
{

	uint8_t i;
	for(i=0; i<4; i++)
	{
		if(mrk_onoff[i] == ON)
		{
			switch(i)
			{
				case 0:	str_m1_Menu.background_color_index = 3;	break;
				case 1:	str_m2_Menu.background_color_index = 3;	break;
				case 2:	str_m3_Menu.background_color_index = 3;	break;
				case 3:	str_m4_Menu.background_color_index = 3;	break;
				default:break;
			}
		}
	}

	marker_cnt = mx-1;
	if(mrk_onoff[marker_cnt] == OFF)
	{
		mrk_onoff[marker_cnt] = ON;
		spec_mrk_xy[marker_cnt].x = (marker_cnt+1)*30;
		spec_mrk_xy[marker_cnt].x = search_next_maxamp(p_mrk_plot_array[marker_cnt]->amp, p_mrk_plot_array[marker_cnt]->freq, 0, 1);
		spec_mrk_xy[marker_cnt].y = get_coordt_y(spec_chart,p_mrk_plot_array[marker_cnt]->amp[(spec_mrk_xy[marker_cnt].x)<<1]);
		spec_add_hollow_marker(spec_mrk_xy[marker_cnt]);
		init_mrkx_lab(marker_cnt);
		init_mrkx_ta_text(marker_cnt);
		init_mrkx_arrow_lab(marker_cnt);
//		init_mrk_delta_symbol(marker_cnt);
		spec_edit_flag = 1;
		debug("m%d on\n",marker_cnt+1);
		on_current_field(marker_cnt);
	}
	if(mrk_onoff[marker_cnt] == ON)
	{
		spec_edit_flag = 1;
		move_mrkx_arrow_lab();
		spec_marker_refresh();
		switch(marker_cnt)
		{
			case 0:	str_m1_Menu.background_color_index = 4;	break;
			case 1:	str_m2_Menu.background_color_index = 4;	break;
			case 2:	str_m3_Menu.background_color_index = 4;	break;
			case 3:	str_m4_Menu.background_color_index = 4;	break;
			default:break;
		}
	}
	refresh_mrk_delta_symbol();
	spec_field_lab_pos_refresh();
}
/**
 *	@brief	function: markerx back function
 *	@param	mx:1(m1),2(m2),3(m3),4(m4)...
 */
void mx_back_func(void)
{
	if(mrk_onoff[marker_cnt] == ON)
	{
		hidden_mrkx_arrow_lab();
	}
//	marker_cnt = 0xff;
//	debug("marker_cnt=%d\n",marker_cnt);
}

void spec_mrk_alloff_func(void)
{
	uint8_t i;
	for(i=0; i<4; i++)
	{
		if(mrk_onoff[i] == ON)
		{
			lv_obj_del(spec_mk_lab[i]);
			lv_obj_del(spec_marker[i]);
			lv_obj_del(spec_mrkx_lab[i]);
			lv_obj_del(spec_mrkx_Hz_lab[i]);
			lv_obj_del(ta_mrkx[i]);
			lv_obj_del(spec_mrkx_amp_lab[i]);
			lv_obj_del(spec_mrkx_dBm_lab[i]);
//			delete_mrk_delta_symbol(i);
			mrk_onoff[i] = OFF;
			if(mrk_onoff[0] == OFF && mrk_onoff[1] == OFF && mrk_onoff[2] == OFF && mrk_onoff[3] == OFF)
			{
				lv_obj_del(spec_mrkx_arrow_lab);
				spec_mrkx_arrow_lab = NULL;
				spec_edit_flag = 0;
			}
			else
			{
				lv_obj_set_hidden(spec_mrkx_arrow_lab,true);
				spec_mrk_lab_pos_refresh();
			}
//			debug("m%d off\n",marker_cnt+1);
			switch(i)
			{
				case 0:	str_m1_Menu.background_color_index = 0;	break;
				case 1:	str_m2_Menu.background_color_index = 0;	break;
				case 2:	str_m3_Menu.background_color_index = 0;	break;
				case 3:	str_m4_Menu.background_color_index = 0;	break;
				default:break;
			}
		}
	}
	//disable all delta
	{
		spec_mrk_delta_enable[0] = false;	spec_mrk_delta_enable[1] = false;	spec_mrk_delta_enable[2] = false; 	spec_mrk_delta_enable[3] = false;
		str_delta_ref_m1_Menu.background_color_index = 0;	str_delta_ref_m2_Menu.background_color_index = 0;
		str_delta_ref_m3_Menu.background_color_index = 0;	str_delta_ref_m4_Menu.background_color_index = 0;
		refresh_mrk_delta_symbol();
	}
	spec_mrk_field_alloff();
}
void spec_mrk_delta_alloff(void)
{
	spec_mrk_delta_enable[0] = false;	spec_mrk_delta_enable[1] = false;	spec_mrk_delta_enable[2] = false;	spec_mrk_delta_enable[3] = false;
	b_spec_mrk_autopeak_enable[0] = false;	b_spec_mrk_autopeak_enable[1] = false;	b_spec_mrk_autopeak_enable[2] = false;	b_spec_mrk_autopeak_enable[3] = false;
	str_delta_ref_m1_Menu.background_color_index = 0;	str_delta_ref_m2_Menu.background_color_index = 0;
	str_delta_ref_m3_Menu.background_color_index = 0;	str_delta_ref_m4_Menu.background_color_index = 0;
	refresh_mrk_delta_symbol();
}
/**
 * @brief on/off marker x (current_mrk)(hollow triangle)
 * @param xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 */
void on_off_current_mrk(void)
{
	if(mrk_onoff[marker_cnt] == ON)
	{
		off_current_field(marker_cnt);
		lv_obj_del(spec_mk_lab[marker_cnt]);
		lv_obj_del(spec_marker[marker_cnt]);
		lv_obj_del(spec_mrkx_lab[marker_cnt]);
		lv_obj_del(spec_mrkx_Hz_lab[marker_cnt]);
		lv_obj_del(ta_mrkx[marker_cnt]);
		lv_obj_del(spec_mrkx_amp_lab[marker_cnt]);
		lv_obj_del(spec_mrkx_dBm_lab[marker_cnt]);
		b_spec_mrk_autopeak_enable[marker_cnt] = false;
		if(marker_cnt == 0)	//m1
		{
			if(spec_mrk_delta_enable[0] == true)
			{
				spec_mrk_delta_enable[0] = false;
				str_delta_ref_m1_Menu.background_color_index = 0;
			}
		}
		else if(marker_cnt == 1)	//m2
		{
			if(spec_mrk_delta_enable[1] == true)
			{
				spec_mrk_delta_enable[1] = false;
				str_delta_ref_m2_Menu.background_color_index = 0;
			}
		}
		else if(marker_cnt == 2)	//m3
		{
			if(spec_mrk_delta_enable[2] == true)
			{
				spec_mrk_delta_enable[2] = false;
				str_delta_ref_m3_Menu.background_color_index = 0;
			}

		}
		else if(marker_cnt == 3)	//m4
		{
			if(spec_mrk_delta_enable[3] == true)
			{
				spec_mrk_delta_enable[3] = false;
				str_delta_ref_m4_Menu.background_color_index = 0;
			}
		}

		mrk_onoff[marker_cnt] = OFF;
		if(mrk_onoff[0] == OFF && mrk_onoff[1] == OFF && mrk_onoff[2] == OFF && mrk_onoff[3] == OFF)
		{
			lv_obj_del(spec_mrkx_arrow_lab);
			spec_mrkx_arrow_lab = NULL;
			spec_edit_flag = 0;
		}
		else
		{
			lv_obj_set_hidden(spec_mrkx_arrow_lab,true);
			spec_mrk_lab_pos_refresh();
			spec_field_lab_pos_refresh();
		}
		switch(marker_cnt)
		{
			case 0:	str_m1_Menu.background_color_index = 0;	break;
			case 1:	str_m2_Menu.background_color_index = 0;	break;
			case 2:	str_m3_Menu.background_color_index = 0;	break;
			case 3:	str_m4_Menu.background_color_index = 0;	break;
			default:break;
		}
	}

	refresh_mrk_delta_symbol();

	uint8_t i;
	for(i=0; i<4; i++)
	{
		if(mrk_onoff[i] == ON)
		{
			spec_edit_flag = 1;
			marker_cnt = i;
			switch(marker_cnt)
			{
				case 0:	str_m1_Menu.background_color_index = 4;	break;
				case 1:	str_m2_Menu.background_color_index = 4;	break;
				case 2:	str_m3_Menu.background_color_index = 4;	break;
				case 3:	str_m4_Menu.background_color_index = 4;	break;
				default:break;
			}
			move_mrkx_arrow_lab();
			return;
		}
	}

}
/**
 * @brief delta marker (all of reference to marker 1)
 * @param	for example:delta = m1-m2 or m1-m3 or m1-m4
 */
void spec_mrk_delta_ref_mx(uint8_t mx_mx,bool *delta_enable)
{
	uint8_t i;
	*delta_enable = !(*delta_enable);
	//delta mutex:m3_m1 and m3_m2; m4_m1, m4_m2 and m4_m3
	if(*delta_enable ==true)
	{

		if(mx_mx == SPEC_MRK_DELTA_REF_M1)
		{
			spec_mrk_delta_enable[1] = false; spec_mrk_delta_enable[2] = false; spec_mrk_delta_enable[3] = false;
			str_delta_ref_m2_Menu.background_color_index = 0; str_delta_ref_m3_Menu.background_color_index = 0; str_delta_ref_m4_Menu.background_color_index = 0;
			str_delta_ref_m1_Menu.background_color_index = 4;
		}
		else if(mx_mx == SPEC_MRK_DELTA_REF_M2)
		{
			spec_mrk_delta_enable[0] = false; spec_mrk_delta_enable[2] = false; spec_mrk_delta_enable[3] = false;
			str_delta_ref_m1_Menu.background_color_index = 0; str_delta_ref_m3_Menu.background_color_index = 0; str_delta_ref_m4_Menu.background_color_index = 0;
			str_delta_ref_m2_Menu.background_color_index = 4;
		}
		else if(mx_mx == SPEC_MRK_DELTA_REF_M3)
		{
			spec_mrk_delta_enable[0] = false; spec_mrk_delta_enable[1] = false; spec_mrk_delta_enable[3] = false;
			str_delta_ref_m1_Menu.background_color_index = 0; str_delta_ref_m2_Menu.background_color_index = 0; str_delta_ref_m4_Menu.background_color_index = 0;
			str_delta_ref_m3_Menu.background_color_index = 4;
		}
		else if(mx_mx == SPEC_MRK_DELTA_REF_M4)
		{
			spec_mrk_delta_enable[0] = false; spec_mrk_delta_enable[1] = false; spec_mrk_delta_enable[2] = false;
			str_delta_ref_m1_Menu.background_color_index = 0; str_delta_ref_m2_Menu.background_color_index = 0; str_delta_ref_m3_Menu.background_color_index = 0;
			str_delta_ref_m4_Menu.background_color_index = 4;
		}
	}
	//open the delta
	if(*delta_enable == true)
	{
		for(i=0; i<4; i++)
		{
			if(mrk_onoff[i] == ON)
			{
				switch(i)
				{
					case 0:	str_m1_Menu.background_color_index = 3;	break;
					case 1:	str_m2_Menu.background_color_index = 3;	break;
					case 2:	str_m3_Menu.background_color_index = 3;	break;
					case 3:	str_m4_Menu.background_color_index = 3;	break;
					default:break;
				}
			}
		}
		//open the minus marker
		if(mx_mx == SPEC_MRK_DELTA_REF_M1)
		{
			if(mrk_onoff[0] == OFF)	//ensure marker m1 is on
			{
				marker_cnt = 0;
				mrk_onoff[0] = ON;
				spec_mrk_xy[0].x = (0+1)*30;
				spec_mrk_xy[0].x = search_next_maxamp(p_mrk_plot_array[0]->amp, p_mrk_plot_array[0]->freq, 0, 1);
				spec_mrk_xy[0].y = get_coordt_y(spec_chart,p_mrk_plot_array[0]->amp[(spec_mrk_xy[0].x)<<1]);
				spec_add_hollow_marker(spec_mrk_xy[0]);
				init_mrkx_lab(0);
				init_mrkx_ta_text(0);
				init_mrkx_arrow_lab(0);
				spec_edit_flag = 1;
				str_m1_Menu.background_color_index = 4;
				on_current_field(0);
			}
		}
		else if(mx_mx == SPEC_MRK_DELTA_REF_M2)
		{
			if(mrk_onoff[1] == OFF)	//ensure marker m2 is on
			{
				marker_cnt = 1;
				mrk_onoff[1] = ON;
				spec_mrk_xy[1].x = (1+1)*30;
				spec_mrk_xy[1].x = search_next_maxamp(p_mrk_plot_array[1]->amp, p_mrk_plot_array[1]->freq, 0, 1);
				spec_mrk_xy[1].y = get_coordt_y(spec_chart,p_mrk_plot_array[1]->amp[(spec_mrk_xy[1].x)<<1]);
				spec_add_hollow_marker(spec_mrk_xy[1]);
				init_mrkx_lab(1);
				init_mrkx_ta_text(1);
				init_mrkx_arrow_lab(1);
				spec_edit_flag = 1;
				str_m2_Menu.background_color_index = 4;
				on_current_field(1);
			}
		}
		else if(mx_mx == SPEC_MRK_DELTA_REF_M3)
		{
			if(mrk_onoff[2] == OFF)	//ensure marker m3 is on
			{
				marker_cnt = 2;
				mrk_onoff[2] = ON;
				spec_mrk_xy[2].x = (2+1)*30;
				spec_mrk_xy[2].x = search_next_maxamp(p_mrk_plot_array[2]->amp, p_mrk_plot_array[2]->freq, 0, 1);
				spec_mrk_xy[2].y = get_coordt_y(spec_chart,p_mrk_plot_array[2]->amp[(spec_mrk_xy[2].x)<<1]);
				spec_add_hollow_marker(spec_mrk_xy[2]);
				init_mrkx_lab(2);
				init_mrkx_ta_text(2);
				init_mrkx_arrow_lab(2);
				spec_edit_flag = 1;
				str_m3_Menu.background_color_index = 4;
				on_current_field(2);
			}
		}
		else if(mx_mx == SPEC_MRK_DELTA_REF_M4)
		{
			if(mrk_onoff[3] == OFF)	//ensure marker m3 is on
			{
				marker_cnt = 3;
				mrk_onoff[3] = ON;
				spec_mrk_xy[3].x = (3+1)*30;
				spec_mrk_xy[3].x = search_next_maxamp(p_mrk_plot_array[3]->amp, p_mrk_plot_array[3]->freq, 0, 1);
				spec_mrk_xy[3].y = get_coordt_y(spec_chart,p_mrk_plot_array[3]->amp[(spec_mrk_xy[3].x)<<1]);
				spec_add_hollow_marker(spec_mrk_xy[3]);
				init_mrkx_lab(3);
				init_mrkx_ta_text(3);
				init_mrkx_arrow_lab(3);
				spec_edit_flag = 1;
				str_m4_Menu.background_color_index = 4;
				on_current_field(3);
			}
		}

		//open the subtracted marker
		if(mx_mx == SPEC_MRK_DELTA_REF_M1)
		{
			if(mrk_onoff[1] == OFF && mrk_onoff[2] == OFF && mrk_onoff[3] == OFF)		//open the marker m2
			{
				marker_cnt = 1;
				mrk_onoff[1] = ON;
				spec_mrk_xy[1].x = (1+1)*30;
				spec_mrk_xy[1].x = search_next_maxamp(p_mrk_plot_array[1]->amp, p_mrk_plot_array[1]->freq, 0, 1);
				spec_mrk_xy[1].y = get_coordt_y(spec_chart,p_mrk_plot_array[1]->amp[(spec_mrk_xy[1].x)<<1]);
				spec_add_hollow_marker(spec_mrk_xy[1]);
				init_mrkx_lab(1);
				init_mrkx_ta_text(1);
				init_mrkx_arrow_lab(1);
				spec_edit_flag = 1;
				str_m2_Menu.background_color_index = 4;
				on_current_field(1);
			}
		}
		else if((mx_mx == SPEC_MRK_DELTA_REF_M2 && (mrk_onoff[0] == OFF && mrk_onoff[2] == OFF && mrk_onoff[3] == OFF)) || \
				(mx_mx == SPEC_MRK_DELTA_REF_M3 && (mrk_onoff[0] == OFF && mrk_onoff[1] == OFF && mrk_onoff[3] == OFF)) || \
				(mx_mx == SPEC_MRK_DELTA_REF_M4 && (mrk_onoff[0] == OFF && mrk_onoff[1] == OFF && mrk_onoff[2] == OFF)) )
		{
//			if(mrk_onoff[0] == OFF)		//open the marker m1
			{
				marker_cnt = 0;
				mrk_onoff[0] = ON;
				spec_mrk_xy[0].x = (0+1)*30;
				spec_mrk_xy[0].x = search_next_maxamp(p_mrk_plot_array[0]->amp, p_mrk_plot_array[0]->freq, 0, 1);
				spec_mrk_xy[0].y = get_coordt_y(spec_chart,p_mrk_plot_array[0]->amp[(spec_mrk_xy[0].x)<<1]);
				spec_add_hollow_marker(spec_mrk_xy[0]);
				init_mrkx_lab(0);
				init_mrkx_ta_text(0);
				init_mrkx_arrow_lab(0);
				spec_edit_flag = 1;
				str_m1_Menu.background_color_index = 4;
				on_current_field(0);
			}
		}

		if(mrk_onoff[marker_cnt] == ON)
		{
			spec_edit_flag = 1;
			switch(marker_cnt)
			{
				case 0:	str_m1_Menu.background_color_index = 4;	break;
				case 1:	str_m2_Menu.background_color_index = 4;	break;
				case 2:	str_m3_Menu.background_color_index = 4;	break;
				case 3:	str_m4_Menu.background_color_index = 4;	break;
				default:break;
			}
		}
	}
	refresh_mrk_delta_symbol();
	spec_field_lab_pos_refresh();
	update_mrkx_unit_lab();
	move_mrkx_arrow_lab();
	spec_marker_refresh();
}
/**
 * @brief marker x(current_mrk) to  center frequency,(hollow triangle)
 * @param xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 */
void tocenter_current_mrk(void)
{
	if(mrk_onoff[marker_cnt] == OFF)
		return;
	if(b_spec_mrk_autopeak_enable[marker_cnt] == true)
	{
		b_spec_mrk_autopeak_enable[marker_cnt] = false;
		str_mrkx_mrk_autopeak_Menu.background_color_index = 0;
	}
	int64_t i = p_mrk_plot_array[marker_cnt]->freq[spec_mrk_xy[marker_cnt].x];
	if(i < 0)
	{
		statueBar_spec_warn_Set_real(&spec_warn_warning, spec_cp_center_invalid[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
		return;
	}
	while((i - (spec_span>>1) < -7500000) || ((spec_span>>1)+i > (spec_freq_max + SPEC_FREQ_BORDER_EXTEND)))
	{
		last_spec_span = spec_span;
		spec_span = spec_span >> 1;
	}
	spec_center = i;
	spec_start = spec_center - (spec_span>>1);
	spec_stop = spec_center + (spec_span>>1);
	cal_seg_N();

	if(spec_cs_ss_flag == 0)
	{
		dis_ta_text_adduint(spec_center,ta_center);
		center_param_align_left(ta_center);
		dis_ta_text_adduint(spec_span,ta_span);
		span_param_align_right(ta_span);
	}
	else	//start add
	{
		dis_ta_text_adduint(spec_start,ta_center);
		center_param_align_left(ta_center);
		dis_ta_text_adduint(spec_stop,ta_span);
		span_param_align_right(ta_span);
	}

	uint32_t delta1,delta2;
	delta1 = spec_center - p_mrk_plot_array[marker_cnt]->freq[(CHART_WIDTH>>1)-1];
	delta2 = p_mrk_plot_array[marker_cnt]->freq[CHART_WIDTH>>1] - spec_center;

	debug("marker_cnt=%d\n",marker_cnt);
	if(delta1 < delta2)
	{
		spec_mrk_xy[marker_cnt].x = (CHART_WIDTH>>1)-1;
		debug("marker to [%d]\n",(CHART_WIDTH>>1)-1);
	}
	else
	{
		spec_mrk_xy[marker_cnt].x = (CHART_WIDTH>>1);
		debug("marker to [%d]\n",CHART_WIDTH>>1);
	}
	spec_dis_solid_marker(spec_mrk_xy[marker_cnt],marker_cnt);
	spec_dis_mrk_freq_amp(marker_cnt,p_mrk_plot_array[marker_cnt]->freq[spec_mrk_xy[marker_cnt].x],p_mrk_plot_array[marker_cnt]->amp[(spec_mrk_xy[marker_cnt].x)<<1]);

}

/**
 * @brief create trace array one-way loop list,list head -> str_plot_array
 */
list_trace_array * create_trace_array_list(plot_arrayStr * trace_plot_array)
{
	list_trace_array * p_head = (list_trace_array *)malloc(sizeof(list_trace_array));
	if(p_head == NULL)	return NULL;

	p_head->p_trace_plot_array = trace_plot_array;
	p_head->next = p_head;
	return p_head;
}
/**
 * @brief add tail on the list,list head -> str_plot_array
 * @param trace_plot_array:it was added content on the add node
 */
static void addtail_trace_array_list(list_trace_array * pHead, plot_arrayStr * trace_plot_array)
{
	list_trace_array * p_new = NULL;
	list_trace_array * temp_pHead = pHead;
	p_new = (list_trace_array *)malloc(sizeof(list_trace_array));
	if (p_new == NULL)	return;

	while (temp_pHead->next != pHead)
	{
		temp_pHead = temp_pHead->next;
	}
	temp_pHead->next = p_new;
	p_new->p_trace_plot_array = trace_plot_array;
	p_new->next = pHead;
}
/**
 * @brief add tail on the list,list head -> str_plot_array
 * @param trace_plot_array:it was deleted content on the delete node
 */
static void del_trace_array_list(list_trace_array * pHead, plot_arrayStr * trace_plot_array)
{
	list_trace_array * temp_p;
	list_trace_array * temp_pHead = pHead;
	while (temp_pHead->next->p_trace_plot_array != trace_plot_array)
	{
		temp_pHead = temp_pHead->next;
	}
	temp_p = temp_pHead->next;
	temp_pHead->next = temp_pHead->next->next;
	trace_list_poll = trace_array_list_head;
	free(temp_p);
}

/**
 * @brief marker x(current_mrk) to  other trace(min/max/view),(hollow triangle)
 * @param
 */
//static uint8_t trace_poll = 0;
void toother_current_mrk(void)
{	printf("toother_current_mrk\n");
	if(mrk_onoff[marker_cnt] == OFF)	return;

	p_mrk_plot_array[marker_cnt] = trace_list_poll->next->p_trace_plot_array;
	debug("list->array=%p\n",trace_list_poll->next->p_trace_plot_array);
	trace_list_poll = trace_list_poll->next;

	spec_dis_solid_marker(spec_mrk_xy[marker_cnt],marker_cnt);
	spec_dis_mrk_freq_amp(marker_cnt,p_mrk_plot_array[marker_cnt]->freq[spec_mrk_xy[marker_cnt].x],p_mrk_plot_array[marker_cnt]->amp[(spec_mrk_xy[marker_cnt].x)<<1]);
}

/**
 * @brief marker x(current_mrk) to maximum amplitude,(hollow triangle)
 * @param xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 */
void tomaxiamp_current_mrk(uint8_t marker_x)
{
	static uint8_t cnt = 0;
	if(++cnt > cfg_autoPeakDelayMax())
	{
		cnt = 0;
	}
	else
	{
		return;
	}

	if(mrk_onoff[marker_x] == OFF)
		return;
	spec_mrk_xy[marker_x].x = search_maxamp(p_mrk_plot_array[marker_x]->amp, p_mrk_plot_array[marker_x]->freq, DB_CHART_WIDTH);
	spec_dis_solid_marker(spec_mrk_xy[marker_x],marker_x);
	spec_dis_mrk_freq_amp(marker_x,p_mrk_plot_array[marker_x]->freq[spec_mrk_xy[marker_x].x],p_mrk_plot_array[marker_x]->amp[(spec_mrk_xy[marker_x].x)<<1]);

	if(((p_mrk_plot_array[marker_x]->freq[spec_mrk_xy[marker_x].x] < spec_rbw || p_mrk_plot_array[marker_x]->freq[spec_mrk_xy[marker_x].x] < 9000) && p_mrk_plot_array[marker_x]->freq[spec_mrk_xy[marker_x].x] >= 0)  || \
	   (p_mrk_plot_array[marker_x]->freq[spec_mrk_xy[marker_x].x] < 0 && (p_mrk_plot_array[marker_x]->freq[spec_mrk_xy[marker_x].x] > -spec_rbw || p_mrk_plot_array[marker_x]->freq[spec_mrk_xy[marker_x].x] > -9000))	)		//skip 0Hz and 9kHz,and jump to next peak
	{
		spec_mrk_xy[marker_x].x = search_next_maxamp(p_mrk_plot_array[marker_x]->amp, p_mrk_plot_array[marker_x]->freq, p_mrk_plot_array[marker_x]->amp[(spec_mrk_xy[marker_x].x)<<1], 2);
		spec_dis_solid_marker(spec_mrk_xy[marker_x],marker_x);
		spec_dis_mrk_freq_amp(marker_x,p_mrk_plot_array[marker_x]->freq[spec_mrk_xy[marker_x].x],p_mrk_plot_array[marker_x]->amp[(spec_mrk_xy[marker_x].x)<<1]);
	}
}
float spec_get_max_value(void)
{
	lv_coord_t x = search_maxamp(str_plot_array->amp, 0, DB_CHART_WIDTH);

	if(((str_plot_array->freq[x] < spec_rbw || str_plot_array->freq[x] < 9000) && str_plot_array->freq[x] >= 0)  || \
	   (str_plot_array->freq[x] < 0 && (str_plot_array->freq[x] > -spec_rbw || str_plot_array->freq[x] > -9000)))
		//skip 0Hz and 9kHz,and jump to next peak
	{
		x = search_next_maxamp(str_plot_array->amp, str_plot_array->freq, str_plot_array->amp[(x)<<1], 2);
	}
	x = x << 1;
//	printf_str("float spec_get_max_value = %f\n;",str_plot_array->amp[x]);
	return str_plot_array->amp[x];
}
void marktomaxamp_func(void)
{
	if(mrk_onoff[marker_cnt] == OFF)
		return;
	b_spec_mrk_autopeak_enable[marker_cnt] = false;
	str_mrkx_mrk_autopeak_Menu.background_color_index = 0;
	tomaxiamp_current_mrk(marker_cnt);
	if(((p_mrk_plot_array[marker_cnt]->freq[spec_mrk_xy[marker_cnt].x] < spec_rbw || p_mrk_plot_array[marker_cnt]->freq[spec_mrk_xy[marker_cnt].x] < 9000)&& p_mrk_plot_array[marker_cnt]->freq[spec_mrk_xy[marker_cnt].x] >= 0)  || \
	   (p_mrk_plot_array[marker_cnt]->freq[spec_mrk_xy[marker_cnt].x] < 0 && (p_mrk_plot_array[marker_cnt]->freq[spec_mrk_xy[marker_cnt].x] > -spec_rbw || p_mrk_plot_array[marker_cnt]->freq[spec_mrk_xy[marker_cnt].x] > -9000))	)		//skip 0Hz
		to_nextpeak_current_mrk(marker_cnt);
}

void to_nextpeak_current_mrk(uint8_t marker_x)
{
	if(mrk_onoff[marker_x] == OFF)
		return;
	b_spec_mrk_autopeak_enable[marker_x] = false;
	str_mrkx_mrk_autopeak_Menu.background_color_index = 0;
	spec_mrk_xy[marker_x].x = search_next_maxamp(p_mrk_plot_array[marker_x]->amp, p_mrk_plot_array[marker_x]->freq, p_mrk_plot_array[marker_x]->amp[(spec_mrk_xy[marker_x].x)<<1], 2);
	spec_dis_solid_marker(spec_mrk_xy[marker_x],marker_x);
	spec_dis_mrk_freq_amp(marker_x,p_mrk_plot_array[marker_x]->freq[spec_mrk_xy[marker_x].x],p_mrk_plot_array[marker_x]->amp[(spec_mrk_xy[marker_x].x)<<1]);
}

void auto_peak_mrk(void)
{
	b_spec_mrk_autopeak_enable[marker_cnt] = !b_spec_mrk_autopeak_enable[marker_cnt];
	if(b_spec_mrk_autopeak_enable[marker_cnt] == true)
	{
		str_mrkx_mrk_autopeak_Menu.background_color_index = 4;
	}
	else
	{
		str_mrkx_mrk_autopeak_Menu.background_color_index = 0;
	}
}

void toreceiver_current_mrk(void)
{
	toreceiver_comfirm_freq(p_mrk_plot_array[marker_cnt]->freq[spec_mrk_xy[marker_cnt].x]);
}
void toreceiver_comfirm_freq(int64_t freq_Hz)
{
	apprecv_base_chan = 0;

	extern apprecvSaveValue_t * apprecv_fromCenterGetChanStr(int64_t freq);
	apprecvSaveValue[0] = *apprecv_fromCenterGetChanStr(freq_Hz);

	if(apprecvSaveValue[0].use_ref_or_alc == 0)
	{
		apprecvSaveValue[0].Att_byRef = spec_preatt;
		apprecvSaveValue[0].Att_manual_byRef = !b_spec_att_auto;
	}
	else if(apprecvSaveValue[0].use_ref_or_alc == 1)
	{
		apprecvSaveValue[0].Att_byAlc = spec_preatt;
		apprecvSaveValue[0].Att_manual_byAlc = !b_spec_att_auto;
	}

	apprecvSaveValue[0].RefLev = spec_reflev_send;
	if(apprecvSaveValue[0].use_ref_or_alc == 0)
	{
		if(b_spec_amp_auto == true)
		{
			apprecvSaveValue[0].Amp_manual_byRef = false;
			if(spec_preamp == 1)
				apprecvSaveValue[0].Amp_byRef = 0;
			else if(spec_preamp == 2)
			{
				apprecvSaveValue[0].Amp_byRef = 20;
			}
			else if(spec_preamp == 3)
			{
				apprecvSaveValue[0].Amp_byRef = 40;
			}
		}
		else
		{
			apprecvSaveValue[0].Amp_manual_byRef = true;
			if(spec_preamp == 1)
				apprecvSaveValue[0].Amp_byRef_manual = 0;
			else if(spec_preamp == 2)
			{
				apprecvSaveValue[0].Amp_byRef_manual = 20;
			}
			else if(spec_preamp == 3)
			{
				apprecvSaveValue[0].Amp_byRef_manual = 40;
			}
		}

	}
	else if(apprecvSaveValue[0].use_ref_or_alc == 1)
	{
		if(b_spec_amp_auto == true)
		{
			apprecvSaveValue[0].Amp_manual_byAlc = false;
			if(spec_preamp == 1)
				apprecvSaveValue[0].Amp_byAlc = 0;
			else if(spec_preamp == 2)
			{
				apprecvSaveValue[0].Amp_byAlc = 20;
			}
			else if(spec_preamp == 3)
			{
				apprecvSaveValue[0].Amp_byAlc = 40;
			}
		}
		else
		{
			apprecvSaveValue[0].Amp_manual_byAlc = true;
			if(spec_preamp == 1)
				apprecvSaveValue[0].Amp_byAlc_manual = 0;
			else if(spec_preamp == 2)
			{
				apprecvSaveValue[0].Amp_byAlc_manual = 20;
			}
			else if(spec_preamp == 3)
			{
				apprecvSaveValue[0].Amp_byAlc_manual = 40;
			}
		}

	}
extern void recv_is_spec_peakList_to_recv_init(void);
recv_is_spec_peakList_to_recv_init();

	apprecvSaveValue[0].center  = (double)freq_Hz/1000000;	//uint (MHz)

//	apprecvSaveValue[0].demodbw	= 150;	//uint（kHZ）
	apprecvSaveValue[0].input_port	= spec_port;//port number：1 or 2,1:0-14.5G,2:0-6G
//	apprecvSaveValue[0].RBW_manual = false;
//	apprecvSaveValue[0].rbw = 1;
//	apprecvSaveValue[0].span = 10;	//uint（MHz）
	apprecvSaveValue[0].soundsql_flag = 0;
	apprecvSaveValue[0].levsql_flag = false;
	apprecvSaveValue[0].tone_flag = false;

	program_generate_keyvalue(KEY_NOR_MODE_DOWN);
	program_generate_keyvalue(KEY_NOR_F1_DOWN);
}


/**
 *	@brief	function: back to spec menu bar function
 *	@param
 */
void back_to_spec_func(void)
{
	//freq/span back
//	if(spec_step_flag == 3)
//	{
//		lv_obj_set_style(lab_center, &style_param_lab);
//		lv_label_set_body_draw(lab_center,false);
//	}
//	else
//	{
//		lv_obj_set_style(lab_span, &style_param_lab);
//		lv_label_set_body_draw(lab_span,false);
//	}
//	spec_step_flag = 0;
	spec_edit_flag_clear();
}

extern menuStr str_maxhold_Menu;
extern menuStr str_view_Menu;
extern menuStr str_minhold_Menu;
int trace_a_maxhold_flag = 0;
int trace_b_maxhold_flag = 0;
int trace_a_minhold_flag = 0;
int trace_b_minhold_flag = 0;
int trace_a_view_flag = 0;
int trace_b_view_flag = 0;
/**
 *	@brief	function: traceA and traceB switch
 *	@param
 */
void spec_statusBarABChange(void)
{
	if(spec_trace == A)
	{
		style_right_param_traceA.text.opa = LV_OPA_100;
		lv_obj_set_style(lab_right_trace_A, &style_right_param_traceA);
		style_right_param_traceB.text.opa = LV_OPA_40;
		lv_obj_set_style(lab_right_trace_B, &style_right_param_traceB);
	}
	else
	{
		style_right_param_traceA.text.opa = LV_OPA_40;
		lv_obj_set_style(lab_right_trace_A, &style_right_param_traceA);
		style_right_param_traceB.text.opa = LV_OPA_100;
		lv_obj_set_style(lab_right_trace_B, &style_right_param_traceB);
	}

}
void traceAB_switch_func(void)
{
	if(spec_trace == A)
	{
		spec_trace = B;
		if(traceB_ser != NULL)	return;
		traceB_ser = lv_chart_add_series_opa(spec_chart, SPEC_TRACEB_NORMAL_COLOR, LV_OPA_100, 1);		//add series to list tail
		lv_chart_init_points(spec_chart,traceB_ser,-80);	//initial traceB_ser data
		traceA_ser = lv_chart_del_series(spec_chart,traceA_ser);

		spec_statusBarABChange();

		str_maxhold_Menu.background_color_index = trace_b_maxhold_flag;
		str_view_Menu.background_color_index = trace_b_view_flag;
		str_minhold_Menu.background_color_index = trace_b_minhold_flag;
	}
	else
	{
		spec_trace = A;
		if(traceA_ser != NULL)	return;
		traceA_ser = lv_chart_add_series_opa(spec_chart, SPEC_TRACEA_NORMAL_COLOR, LV_OPA_100, 1);	//add series to list tail
		lv_chart_init_points(spec_chart,traceA_ser,-80);	//initial traceA_ser data
		traceB_ser = lv_chart_del_series(spec_chart,traceB_ser);

		spec_statusBarABChange();

		str_maxhold_Menu.background_color_index = trace_a_maxhold_flag;
		str_view_Menu.background_color_index = trace_a_view_flag;
		str_minhold_Menu.background_color_index = trace_a_minhold_flag;
	}
}

static void mrk_is_on_del_trace(plot_arrayStr * trace_array)
{
	uint8_t i;
	for(i=0; i<4; i++)
	{
		if(p_mrk_plot_array[i] == trace_array)
		{
			if(mrk_onoff[i] == ON)
			{
				p_mrk_plot_array[i] = str_plot_array;
				spec_dis_hollow_marker(spec_mrk_xy[i],i);
				if(spec_edit_flag != 2)	//if freq is on editable,freq and amp is not refresh
					spec_dis_mrk_freq_amp(i,p_mrk_plot_array[i]->freq[spec_mrk_xy[i].x],p_mrk_plot_array[i]->amp[(spec_mrk_xy[i].x)<<1]);
			}
		}
	}
}
/**
 *	@brief	function: traceA or traceB maxhold
 *	@param
 */
void trace_maxhold_func(void)
{
	if(spec_trace == A)
	{
		if(maxholdA_ser != NULL)
		{
			maxholdA_ser = lv_chart_del_series(spec_chart, maxholdA_ser);
			mrk_is_on_del_trace(p_traceAmaxhold_plot_array);
			del_trace_array_list(trace_array_list_head, p_traceAmaxhold_plot_array);
			free(p_traceAmaxhold_plot_array);
			p_traceAmaxhold_plot_array = NULL;

			trace_a_maxhold_flag = 0;
		}
		else
		{
			p_traceAmaxhold_plot_array =(plot_arrayStr *)malloc(sizeof(plot_arrayStr));
			if(p_traceAmaxhold_plot_array == NULL)	return;
			debug("p_traceAmaxhold_plot_array = %p\n",p_traceAmaxhold_plot_array);

			init_maxhold_array(str_plot_array,p_traceAmaxhold_plot_array,DB_CHART_WIDTH);
			maxholdA_ser = lv_chart_add_series_opa(spec_chart, SPEC_TRACEA_MAX_COLOR, LV_OPA_100, 0);	//add series to list head
			lv_chart_set_points(spec_chart,maxholdA_ser,p_traceAmaxhold_plot_array->amp);
			addtail_trace_array_list(trace_array_list_head,p_traceAmaxhold_plot_array);

			trace_a_maxhold_flag = 4;
		}
		str_maxhold_Menu.background_color_index = trace_a_maxhold_flag;
	}
	else
	{
		if(maxholdB_ser != NULL)
		{
			maxholdB_ser = lv_chart_del_series(spec_chart, maxholdB_ser);
			mrk_is_on_del_trace(p_traceBmaxhold_plot_array);
			del_trace_array_list(trace_array_list_head, p_traceBmaxhold_plot_array);
			free(p_traceBmaxhold_plot_array);
			p_traceBmaxhold_plot_array = NULL;

			trace_b_maxhold_flag = 0;
		}
		else
		{
			p_traceBmaxhold_plot_array =(plot_arrayStr *)malloc(sizeof(plot_arrayStr));
			if(p_traceBmaxhold_plot_array == NULL)	return;
			debug("p_traceBmaxhold_plot_array = %p\n",p_traceBmaxhold_plot_array);

			init_maxhold_array(str_plot_array,p_traceBmaxhold_plot_array,DB_CHART_WIDTH);
			maxholdB_ser = lv_chart_add_series_opa(spec_chart, SPEC_TRACEB_MAX_COLOR, LV_OPA_100, 0);	//add series to list head
			lv_chart_set_points(spec_chart,maxholdB_ser,p_traceBmaxhold_plot_array->amp);

			addtail_trace_array_list(trace_array_list_head,p_traceBmaxhold_plot_array);
			trace_b_maxhold_flag = 4;
		}
		str_maxhold_Menu.background_color_index = trace_b_maxhold_flag;
	}
}

/**
 *	@brief	function: traceA or traceB minhold
 *	@param
 */
void trace_minhold_func(void)
{
	if(spec_trace == A)
	{
		if(minholdA_ser != NULL)
		{
			minholdA_ser = lv_chart_del_series(spec_chart, minholdA_ser);
			mrk_is_on_del_trace(p_traceAminhold_plot_array);
			del_trace_array_list(trace_array_list_head, p_traceAminhold_plot_array);
			free(p_traceAminhold_plot_array);
			p_traceAminhold_plot_array = NULL;

			trace_a_minhold_flag = 0;
		}
		else
		{
			p_traceAminhold_plot_array =(plot_arrayStr *)malloc(sizeof(plot_arrayStr));
			if(p_traceAminhold_plot_array == NULL)	return;
			debug("p_traceAminhold_plot_array = %p\n",p_traceAminhold_plot_array);

			init_minhold_array(str_plot_array,p_traceAminhold_plot_array,DB_CHART_WIDTH);
			minholdA_ser = lv_chart_add_series_opa(spec_chart, SPEC_TRACEA_MIN_COLOR, LV_OPA_100, 0);	//add series to list head
			lv_chart_set_points(spec_chart,minholdA_ser,p_traceAminhold_plot_array->amp);

			addtail_trace_array_list(trace_array_list_head,p_traceAminhold_plot_array);

			trace_a_minhold_flag = 4;
		}
		str_minhold_Menu.background_color_index = trace_a_minhold_flag;
	}
	else
	{
		if(minholdB_ser != NULL)
		{
			minholdB_ser = lv_chart_del_series(spec_chart, minholdB_ser);
			mrk_is_on_del_trace(p_traceBminhold_plot_array);
			del_trace_array_list(trace_array_list_head, p_traceBminhold_plot_array);
			free(p_traceBminhold_plot_array);
			p_traceBminhold_plot_array = NULL;

			trace_b_minhold_flag = 0;
		}
		else
		{
			p_traceBminhold_plot_array =(plot_arrayStr *)malloc(sizeof(plot_arrayStr));
			if(p_traceBminhold_plot_array == NULL)	return;
			debug("p_traceBminhold_plot_array = %p\n",p_traceBminhold_plot_array);

			init_minhold_array(str_plot_array,p_traceBminhold_plot_array,DB_CHART_WIDTH);
			minholdB_ser = lv_chart_add_series_opa(spec_chart, SPEC_TRACEB_MIN_COLOR, LV_OPA_100, 0);	//add series to list head
			lv_chart_set_points(spec_chart,minholdB_ser,p_traceBminhold_plot_array->amp);

			addtail_trace_array_list(trace_array_list_head,p_traceBminhold_plot_array);

			trace_b_minhold_flag = 4;
		}
		str_minhold_Menu.background_color_index = trace_b_minhold_flag;
	}
}

/**
  *	@brief	function: traceA or traceB view
  *	@param
  */
void trace_view_func(void)
{
//	uint16_t i;
	 if(spec_trace == A)
	 {
		if(viewA_ser != NULL)
		{
			viewA_ser = lv_chart_del_series(spec_chart, viewA_ser);
			mrk_is_on_del_trace(p_traceAview_plot_array);
			del_trace_array_list(trace_array_list_head, p_traceAview_plot_array);
			free(p_traceAview_plot_array);
			p_traceAview_plot_array = NULL;

			trace_a_view_flag = 0;
		}
		else
		{
			p_traceAview_plot_array =(plot_arrayStr *)malloc(sizeof(plot_arrayStr));
			if(p_traceAview_plot_array == NULL)	return;
			debug("p_traceAview_plot_array = %p\n",p_traceAview_plot_array);

			init_view_array(str_plot_array,p_traceAview_plot_array,DB_CHART_WIDTH);

			viewA_ser = lv_chart_add_series_opa(spec_chart, SPEC_TRACEA_VIEW_COLOR, SPEC_TRACE_VIEW_OPA, 0);	//add series to list head
			lv_chart_set_points(spec_chart,viewA_ser,p_traceAview_plot_array->amp);

			addtail_trace_array_list(trace_array_list_head,p_traceAview_plot_array);

			trace_a_view_flag = 4;
		}
		str_view_Menu.background_color_index = trace_a_view_flag;
	 }
	 else
	 {
		if(viewB_ser != NULL)
		{
			viewB_ser = lv_chart_del_series(spec_chart, viewB_ser);
			mrk_is_on_del_trace(p_traceBview_plot_array);
//			lv_chart_set_series_opa(spec_chart, LV_OPA_100);
			del_trace_array_list(trace_array_list_head, p_traceBview_plot_array);
			free(p_traceBview_plot_array);
			p_traceBview_plot_array = NULL;

			trace_b_view_flag = 0;
		}
		else
		{
			p_traceBview_plot_array =(plot_arrayStr *)malloc(sizeof(plot_arrayStr));
			if(p_traceBview_plot_array == NULL)	return;
			debug("p_traceBview_plot_array = %p\n",p_traceBview_plot_array);

			init_view_array(str_plot_array,p_traceBview_plot_array,DB_CHART_WIDTH);
			viewB_ser = lv_chart_add_series_opa(spec_chart, SPEC_TRACEB_VIEW_COLOR, SPEC_TRACE_VIEW_OPA, 0);		//add series to list head
			lv_chart_set_points(spec_chart,viewB_ser,p_traceBview_plot_array->amp);

			addtail_trace_array_list(trace_array_list_head,p_traceBview_plot_array);

			trace_b_view_flag = 4;
		}
		str_view_Menu.background_color_index = trace_b_view_flag;
	 }

#ifdef	TRACE_VIEW_ON_BOTTOM
	if(spec_trace == A)
	{
		if(traceA_ser != NULL)
			traceA_ser = lv_chart_del_series(spec_chart,traceA_ser);
		if(traceA_ser == NULL)
			traceA_ser = lv_chart_add_series_opa(spec_chart, LV_COLOR_YELLOW);
	}
	else
	{
		if(traceB_ser != NULL)
			traceB_ser = lv_chart_del_series(spec_chart,traceB_ser);
		if(traceB_ser == NULL)
			traceB_ser = lv_chart_add_series_opa(spec_chart, SPEC_TRACEB_NORMAL_COLOR);
	}
#endif
	if(GetRunflag() != RUN)
		spec_chart_reflesh();

}

void spec_close_trace_hold(void)
{
	if(spec_trace == A)
	{
		if(maxholdA_ser != NULL)
		{
			trace_maxhold_func();
		}
		if(minholdA_ser != NULL)
		{
			trace_minhold_func();
		}
		if(viewA_ser != NULL)
		{
			trace_view_func();
		}

		traceAB_switch_func();

		if(maxholdB_ser != NULL)
		{
			trace_maxhold_func();
		}
		if(minholdB_ser != NULL)
		{
			trace_minhold_func();
		}
		if(viewB_ser != NULL)
		{
			trace_view_func();
		}

		traceAB_switch_func();
	}
	else
	{
		if(maxholdB_ser != NULL)
		{
			trace_maxhold_func();
		}
		if(minholdB_ser != NULL)
		{
			trace_minhold_func();
		}
		if(viewB_ser != NULL)
		{
			trace_view_func();
		}

		traceAB_switch_func();

		if(maxholdA_ser != NULL)
		{
			trace_maxhold_func();
		}
		if(minholdA_ser != NULL)
		{
			trace_minhold_func();
		}
		if(viewA_ser != NULL)
		{
			trace_view_func();
		}
	}
}

 /**
   *	@brief	function: trace clear
   *	@param
   */
void trace_clear_func(SPEC_TRACE cur_trace, uint8_t do_fresh)
{
 	if(cur_trace == A)
	{
		if(viewA_ser != NULL)
		{
			viewA_ser = lv_chart_del_series(spec_chart, viewA_ser);
			mrk_is_on_del_trace(p_traceAview_plot_array);
			del_trace_array_list(trace_array_list_head, p_traceAview_plot_array);
			free(p_traceAview_plot_array);
			p_traceAview_plot_array = NULL;
		}
		if(maxholdA_ser != NULL)
		{
			maxholdA_ser = lv_chart_del_series(spec_chart, maxholdA_ser);
			mrk_is_on_del_trace(p_traceAmaxhold_plot_array);
			del_trace_array_list(trace_array_list_head, p_traceAmaxhold_plot_array);
			free(p_traceAmaxhold_plot_array);
			p_traceAmaxhold_plot_array = NULL;
		}
		if(minholdA_ser != NULL)
		{
			minholdA_ser = lv_chart_del_series(spec_chart, minholdA_ser);
			mrk_is_on_del_trace(p_traceAminhold_plot_array);
			del_trace_array_list(trace_array_list_head, p_traceAminhold_plot_array);
			free(p_traceAminhold_plot_array);
			p_traceAminhold_plot_array = NULL;
		}
	}
 	else
	{
		if(viewB_ser != NULL)
		{
			viewB_ser = lv_chart_del_series(spec_chart, viewB_ser);
			mrk_is_on_del_trace(p_traceBview_plot_array);
			del_trace_array_list(trace_array_list_head, p_traceBview_plot_array);
			free(p_traceBview_plot_array);
			p_traceBview_plot_array = NULL;
		}
		if(maxholdB_ser != NULL)
		{
			maxholdB_ser = lv_chart_del_series(spec_chart, maxholdB_ser);
			mrk_is_on_del_trace(p_traceBmaxhold_plot_array);
			del_trace_array_list(trace_array_list_head, p_traceBmaxhold_plot_array);
			free(p_traceBmaxhold_plot_array);
			p_traceBmaxhold_plot_array = NULL;
		}
		if(minholdB_ser != NULL)
		{
			minholdB_ser = lv_chart_del_series(spec_chart, minholdB_ser);
			mrk_is_on_del_trace(p_traceBminhold_plot_array);
			del_trace_array_list(trace_array_list_head, p_traceBminhold_plot_array);
			free(p_traceBminhold_plot_array);
			p_traceBminhold_plot_array = NULL;
		}
	}
	trace_list_poll = trace_array_list_head;
	if(do_fresh)
	{
		spec_chart_reflesh();
		spec_marker_refresh();
	}
}

void spec_init_add_all_series(void)
{
	/*Add TraceA data series*/
	if(spec_trace == A)
	{
		if(traceA_ser == NULL)
			traceA_ser = lv_chart_add_series_opa(spec_chart, SPEC_TRACEA_NORMAL_COLOR, LV_OPA_100, 1);	//add series to list tail
	}
	else
	{
		if(traceB_ser == NULL)
			traceB_ser = lv_chart_add_series_opa(spec_chart, SPEC_TRACEB_NORMAL_COLOR, LV_OPA_100, 1);		//add series to list tail
	}
	if(viewA_ser != NULL)
	{
//		lv_chart_set_series_opa(spec_chart, SPEC_TRACE_VIEW_OPA);
		lv_chart_set_points(spec_chart,viewA_ser,p_traceAview_plot_array->amp);
	}
	if(viewB_ser != NULL)
	{
//		lv_chart_set_series_opa(spec_chart, SPEC_TRACE_VIEW_OPA);
		lv_chart_set_points(spec_chart,viewB_ser,p_traceBview_plot_array->amp);
	}
	debug("add series\n");
}


/**
  *	@brief	function: amp bandwidth set function
  *	@param
  */
void rbw_manual_func(void)
{
	int32_t ret_rbw;
	centerspan_setting_fault_handler();
	init_lab_set_step(lab_right_rbw_val,&style_right_rbw_val);
	spec_edit_flag = 9;
	spec_rbw_is_manual = true;
	rbw_mode_set(spec_rbw_is_manual);
	rbw_value(&spec_rbw, true);
	rbw_value(&ret_rbw, false);
	if(ret_rbw != spec_rbw)
	{
		spec_rbw = ret_rbw;
		statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_rbw_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
	}
	dis_lab_text_adduint((int64_t)spec_rbw,lab_right_rbw_val);
	lv_obj_set_style(lab_right_rbw_val, &style_right_rbw_val);
}
void rbw_auto_func(void)
{
	centerspan_setting_fault_handler();
	spec_rbw_is_manual = false;
	rbw_mode_set(spec_rbw_is_manual);
	itf_set_spec_param(spec_start, spec_stop, spec_port, spec_reflev_send < 0? (spec_reflev_send - 0.005):(spec_reflev_send + 0.005), &spec_ret_reflev_send);
	rbw_value(&spec_rbw,false);
	dis_lab_text_adduint((int64_t)spec_rbw,lab_right_rbw_val);
	lv_obj_set_style(lab_right_rbw_val, &style_right_rbw_val_auto);
	if(style_right_rbw_val.body.border.color.full == 0xffffffff)
	{
		spec_edit_flag = 3;		//default modify the edit flag bind to span
		add_hotkey_status_display(ta_center,&style_ta_center);
	}
}
/**
  *	@brief	function: amp ref level set function
  *	@param
  */
void amp_reflev_custom_func(void)
{
	centerspan_setting_fault_handler();
	init_lab_set_step(lab_right_reflev_val,&style_right_reflev_val);
	spec_edit_flag = 7;
}
void amp_refoffset_custom_func(void)
{
	centerspan_setting_fault_handler();
	init_lab_set_step(lab_inchart_refoffset_val,&style_inchart_refoffset_val);
	lv_obj_set_hidden(lab_inchart_refoffset,false);
	lv_obj_set_hidden(lab_inchart_refoffset_val,false);
	spec_edit_flag = 15;
	fresh_inchart_param_pos();
}
void field_Gant_custom_func(void)
{
	centerspan_setting_fault_handler();
	init_lab_set_step(lab_inchart_Gant_val,&style_inchart_Gant_val);
	lv_obj_set_hidden(lab_inchart_Gant,false);
	lv_obj_set_hidden(lab_inchart_Gant_val,false);
	spec_edit_flag = 19;
	fresh_inchart_param_pos();
}
/**
  *	@brief	function: sweep time set function
  *	@param
  */
void sweep_manual_func(void)
{
	centerspan_setting_fault_handler();
	b_spec_sweep_time_manual = true;
	init_lab_set_step(lab_right_sweeptime_val,&style_right_sweeptime_val);
	spec_edit_flag = 13;
}
void sweep_auto_func(void)
{
	centerspan_setting_fault_handler();
	b_spec_sweep_time_manual = false;
	if(style_right_sweeptime_val.body.border.color.full == 0xffffffff)
	{
		spec_edit_flag = 3;		//default modify the edit flag bind to span
		add_hotkey_status_display(ta_center,&style_ta_center);
	}
}
void sweep_continue_func(void)
{
	b_spec_sweep_single = false;
	if(GetRunflag() != RUN)
	{
		int run = 1;
		runstopfun(&run);
	}
}
void spec_sweep_single_func(void)
{
	extern pthread_mutex_t mutex1;
	pthread_mutex_lock(&mutex1);
	b_spec_sweep_single = true;
	b_spec_one_frame_end = false;
	spec_wr_cnt_clear();
	queue_clear();
	itf_spec_sweep_single_action();
	pthread_mutex_unlock(&mutex1);
}
/**
  *	@brief	function: amp scale xxdB function
  *	@param
  */
void amp_scale_xdB_func(float xdB)
{
	centerspan_setting_fault_handler();
	spec_dBdiv = xdB;
	if(spec_unit == SPEC_VOLT || spec_unit == SPEC_WATT)
		return;
	spec_reflev_limit();
	update_reflev_and_unit();
	if(prev_reflev != spec_reflev)
	{
		spec_reflev_send_cal();
		itf_set_spec_param(spec_start, spec_stop, spec_port, spec_reflev_send < 0? (spec_reflev_send - 0.005):(spec_reflev_send + 0.005), &spec_ret_reflev_send);
		if(fabs(spec_ret_reflev_send - spec_reflev_send) > 0.05)	//reflev has changed
		{
			spec_reflev_return_cal_update();
		}
		debug("send reflev=%f\n",spec_reflev_send);
	}
	prev_reflev = spec_reflev;
	reflev_overflow_check_warning();
	spec_dis_scale_ruler(spec_reflev_dis,spec_dBdiv);
	lv_chart_set_range(spec_chart, (int16_t)(spec_reflev_dis - spec_dBdiv*(CHART_HDIV_LINES + 1)), (int16_t)spec_reflev_dis);
	spec_marker_refresh();
}


/**
  *	@brief	function: amp scale custom function
  *	@param
  */
void amp_scale_custom_func(void)
{
//	init_ta_set_text("Scale");
//	init_lab_set_step(NULL);
//	spec_edit_flag = 11;
}
void amp_attmanual_xdB_func(int32_t xdB)
{
	centerspan_setting_fault_handler();
	spec_preatt = xdB;
	read_or_set_preatt_value(&spec_preatt,true,&spec_ret_reflev_send);
	if(spec_ret_reflev_send != spec_reflev_send)	//reflev has changed
	{
		spec_reflev_return_cal_update();
	}
	fresh_inchart_param_val();
}

void amp_attmanual_func(void)
{
	centerspan_setting_fault_handler();
	b_spec_att_auto = false;
	str_attmanual_0dB_Menu.background_color_index = 0;
	str_attmanual_10dB_Menu.background_color_index = 0;
	str_attmanual_20dB_Menu.background_color_index = 0;
	str_attmanual_30dB_Menu.background_color_index = 0;
	if(spec_port == PORT2)
	{
		if(spec_preatt == 0 || spec_preatt == -10)
		{
			spec_preatt = 0;
			str_attmanual_0dB_Menu.background_color_index = 2;
		}
		else if(spec_preatt == 10)
		{
			str_attmanual_10dB_Menu.background_color_index = 2;
		}
		else if(spec_preatt == 20)
		{
			str_attmanual_20dB_Menu.background_color_index = 2;
		}
		else
		{
			str_attmanual_30dB_Menu.background_color_index = 2;
		}
	}
	else
	{
//		if(spec_preatt == 0 || spec_preatt == -10)
//		{
//			spec_preatt = 0;
//			str_attmanual_0dB_Menu.background_color_index = 4;
//		}
//		else
//		{
//			str_attmanual_10dB_Menu.background_color_index = 0;
//			str_attmanual_20dB_Menu.background_color_index = 4;
//			str_attmanual_30dB_Menu.background_color_index = 0;
//			spec_preatt = 20;
//		}
//		//sheild function:1att 0dB and att 30dB
//		str_attmanual_10dB_Menu.func = NULL;
//		str_attmanual_10dB_Menu.pi8_text = cp_shortline[str_lan_theme.en_lan][APP_SPEC_NAME];
//		str_attmanual_30dB_Menu.func = NULL;
//		str_attmanual_30dB_Menu.pi8_text = cp_shortline[str_lan_theme.en_lan][APP_SPEC_NAME];

		if(spec_preatt == 0 || spec_preatt == -10)
		{
			spec_preatt = 0;
			str_attmanual_0dB_Menu.background_color_index = 2;
		}
		else if(spec_preatt == 10)
		{
			str_attmanual_10dB_Menu.background_color_index = 2;
		}
		else if(spec_preatt == 20)
		{
			str_attmanual_20dB_Menu.background_color_index = 2;
		}
		else
		{
			str_attmanual_30dB_Menu.background_color_index = 2;
		}
	}
	read_or_set_preatt_value(&spec_preatt,true,&spec_ret_reflev_send);
	fresh_inchart_param_val();
}
int32_t att_acc = -10;
void spec_shift_att(void)
{
	extern void spec_enter_func(void);
//	spec_enter_func();
	b_spec_att_auto = false;
	str_attamp_attauto_Menu.background_color_index = 0;
	str_attamp_attmanual_Menu.background_color_index = 2;
	str_attmanual_0dB_Menu.background_color_index = 0;
	str_attmanual_10dB_Menu.background_color_index = 0;
	str_attmanual_20dB_Menu.background_color_index = 0;
	str_attmanual_30dB_Menu.background_color_index = 0;
	spec_preatt = spec_preatt + 10;
	if(spec_port == PORT2)
	{
		if(spec_preatt > 30)
		{
			b_spec_att_auto = true;
			spec_preatt = -10;
			read_or_set_preatt_value(&spec_preatt,false,&spec_ret_reflev_send);
			str_attamp_attauto_Menu.background_color_index = 5;
			str_attamp_attmanual_Menu.background_color_index = 0;
			fresh_inchart_param_val();
			return;
		}
		else if(spec_preatt == 0)
		{
			str_attmanual_0dB_Menu.background_color_index = 2;
		}
		else if(spec_preatt == 10)
		{
			str_attmanual_10dB_Menu.background_color_index = 2;
		}
		else if(spec_preatt == 20)
		{
			str_attmanual_20dB_Menu.background_color_index = 2;
		}
		else
		{
			str_attmanual_30dB_Menu.background_color_index = 2;
		}
		read_or_set_preatt_value(&spec_preatt,true,&spec_ret_reflev_send);
	}
	else //have not att 30dB and att 10dB
	{
//		if(spec_preatt > 20)
//		{
//			b_spec_att_auto = true;
//			spec_preatt = -10;
//			read_or_set_preatt_value(&spec_preatt,false,&spec_ret_reflev_send);
//			str_attamp_attauto_Menu.background_color_index = 1;
//			str_attamp_attmanual_Menu.background_color_index = 0;
//			fresh_inchart_param_val();
//			return;
//		}
//		else if(spec_preatt == 0)
//		{
//			str_attmanual_0dB_Menu.background_color_index = 1;
//		}
//		else
//		{
//			str_attmanual_20dB_Menu.background_color_index = 1;
//			spec_preatt = 20;
//		}
//		read_or_set_preatt_value(&spec_preatt,true,&spec_ret_reflev_send);
		if(spec_preatt > 30)
		{
			b_spec_att_auto = true;
			spec_preatt = -10;
			read_or_set_preatt_value(&spec_preatt,false,&spec_ret_reflev_send);
			str_attamp_attauto_Menu.background_color_index = 5;
			str_attamp_attmanual_Menu.background_color_index = 0;
			fresh_inchart_param_val();
			return;
		}
		else if(spec_preatt == 0)
		{
			str_attmanual_0dB_Menu.background_color_index = 2;
		}
		else if(spec_preatt == 10)
		{
			str_attmanual_10dB_Menu.background_color_index = 2;
		}
		else if(spec_preatt == 20)
		{
			str_attmanual_20dB_Menu.background_color_index = 2;
		}
		else
		{
			str_attmanual_30dB_Menu.background_color_index = 2;
		}
		read_or_set_preatt_value(&spec_preatt,true,&spec_ret_reflev_send);
	}
	if(spec_ret_reflev_send != spec_reflev_send)	//reflev has changed
	{
		spec_reflev_return_cal_update();
	}
	fresh_inchart_param_val();
}
void spec_shift_amp(void)
{
	b_spec_amp_auto = false;
	str_attamp_ampauto_Menu.background_color_index = 0;
	str_attamp_ampmanual_Menu.background_color_index = 2;
	str_ampmanual_on_Menu.background_color_index = 0;
	str_ampmanual_off_Menu.background_color_index = 0;
	str_ampmanual_40dB_Menu.background_color_index = 0;

	spec_preamp = spec_preamp + 1;
//	if(spec_port == PORT2)
	{
		if(spec_preamp > 3)
		{
			b_spec_amp_auto = true;
			spec_preamp = 0;
			set_preamp_auto_or_off(b_spec_amp_auto, spec_preamp);
			str_attamp_ampauto_Menu.background_color_index = 5;
			str_attamp_ampmanual_Menu.background_color_index = 0;
			fresh_inchart_param_val();
			return;
		}
		else if(spec_preamp == 1)
		{
			str_ampmanual_on_Menu.background_color_index = 2;
		}
		else if(spec_preamp == 2)
		{
			str_ampmanual_off_Menu.background_color_index = 2;
		}
		else
		{
			str_ampmanual_40dB_Menu.background_color_index =2;
		}
		set_preamp_auto_or_off(b_spec_amp_auto, spec_preamp);
	}

	fresh_inchart_param_val();
}

void amp_attauto_func(void)
{
	centerspan_setting_fault_handler();
	b_spec_att_auto = true;
	att_acc = -10;
	read_or_set_preatt_value(&spec_preatt,false,&spec_ret_reflev_send);
	fresh_inchart_param_val();
}
void amp_ampon_func(void)
{
	centerspan_setting_fault_handler();
	b_spec_amp_auto = false;
	spec_preamp = 1;	//actual gain: -20dB
	fresh_inchart_param_val();

	set_preamp_auto_or_off(b_spec_amp_auto, spec_preamp);
}
void amp_ampoff_func(void)
{
	centerspan_setting_fault_handler();
	b_spec_amp_auto = false;
	spec_preamp = 2;	//actual gain: 0dB
	fresh_inchart_param_val();

	set_preamp_auto_or_off(b_spec_amp_auto, spec_preamp);
}
void amp_40dB_func(void)
{
	centerspan_setting_fault_handler();
	b_spec_amp_auto = false;
	spec_preamp = 3;	//actual gain: 20dB
	fresh_inchart_param_val();

	set_preamp_auto_or_off(b_spec_amp_auto, spec_preamp);
}
void amp_ampmanual_func(void)
{
	centerspan_setting_fault_handler();
	//	not differentiate port
//	if(spec_port == PORT2)		//the port2 have not amp
//	{
//		return;
//	}

	b_spec_amp_auto = false;
	fresh_inchart_param_val();

	set_preamp_auto_or_off(b_spec_amp_auto, spec_preamp);
}
void amp_ampauto_func(void)
{
	centerspan_setting_fault_handler();
	//	not differentiate port
//	if(spec_port == PORT2)		//the port2 have not amp
//	{
//		return;
//	}

	b_spec_amp_auto = true;
	fresh_inchart_param_val();

	set_preamp_auto_or_off(b_spec_amp_auto, spec_preamp);
}


uint16_t end_seg_dot;		//the points of the remain bandwidth
extern uint16_t seg_w_pos;
extern uint16_t seg_r_pos;
extern int8_t add_time_wr_cnt;	//read:cnt--,write:cnt++
extern uint8_t add_time_r_pos;
extern uint8_t add_time_w_pos;
extern uint8_t overall_w_array_flag;
extern uint8_t add_times;
extern uint8_t writed_valid;
 uint16_t seg_N_set;
 uint32_t ss_BW_set;
 uint32_t one_frame_points_set;
 uint16_t FFT_dot_set;
 extern uint16_t seg_N;
 extern uint32_t ss_BW;
 extern uint32_t one_frame_points;
 extern uint16_t FFT_dot;
extern uint8_t spec_setting_upt_flag;
extern uint8_t spec_invalid_data_flag;
extern int64_t spec_start_upt;
extern int64_t spec_stop_upt;
extern double cic_decimals;
extern double cic_decimals_apeak;

extern float **org_data_array;
extern float * org_plot_array;
extern float * org_get_array;
/**
  *	@brief	function: detect method function
  */
void detect_method_func(SPEC_DETECT dtc_m)
{
	switch(dtc_m)
	{

		case SPEC_PEAK:		// 1
			spec_detect = SPEC_PEAK;
			lv_label_set_text(lab_right_detection_val, "Peak");
			debug("peak func\n");break;
		case SPEC_NPEAK:	// 2
			spec_detect = SPEC_NPEAK;
			lv_label_set_text(lab_right_detection_val, "NPeak");
			debug("npeak func\n");break;
		case SPEC_AVERAGE:	// 3
			spec_detect = SPEC_AVERAGE;
			lv_label_set_text(lab_right_detection_val, "AVG");
			debug("average func\n");break;
		case SPEC_RMS:	// 4
			spec_detect = SPEC_RMS;
			lv_label_set_text(lab_right_detection_val, "RMS");
			debug("rms func\n");break;
		case SPEC_THROUGH:	//default:APEAK 5
//			spec_detect = SPEC_THROUGH;
//			lv_label_set_text(lab_right_detection_val, "through");
			debug("through func\n");break;
		case SPEC_APEAK:	//default:APEAK	6
			spec_detect = SPEC_APEAK;
			lv_label_set_text(lab_right_detection_val, "APeak");
			debug("apeak func\n");break;
		case SPEC_SAMPLE:	//default:APEAK	7
			spec_detect = SPEC_SAMPLE;
			lv_label_set_text(lab_right_detection_val, "Samp");
			debug("sample func\n");break;
		default:break;
	}
	itf_set_spec_detect_method(spec_detect);
	if(GetRunflag() != RUN)
	{
		extern pthread_mutex_t mutex1;
		pthread_mutex_lock(&mutex1);
		spec_detect_cal_func_onstop(spec_detect);
		pthread_mutex_unlock(&mutex1);
		spec_chart_reflesh();
		spec_marker_refresh();
	}
	else
	{
//		spec_detect_cal_func_onstop(spec_detect);
	}
}
void detect_manual_func(void)
{
	init_lab_set_step(lab_right_detection_val,&style_right_detection_val);
	spec_edit_flag = 27;
}
void exit_detect_lab_set_text(void)
{
	style_right_detection_val.body.main_color = LV_COLOR_BLACK;
	style_right_detection_val.body.grad_color = LV_COLOR_BLACK;
	style_right_detection_val.text.color = LV_COLOR_WHITE;
	lab_current = NULL;
	spec_edit_flag_clear();
}
void spec_detect_method_add(void)
{
	int8_t read_det = spec_detect;
	debug("read_det=%d\n",read_det);
	if(read_det == SPEC_SAMPLE)
		read_det = SPEC_PEAK;
	else if(read_det == SPEC_RMS)
		read_det = SPEC_APEAK;
	else
		read_det += 1;
	detect_method_func(read_det);
	spec_detect_method_menu_background_update(read_det);
}
void spec_detect_method_sub(void)
{
	extern void spec_detect_method_menu_background_update(SPEC_DETECT cur);
	int8_t read_det = spec_detect;
	debug("read_det=%d\n",read_det);
	if(read_det == SPEC_PEAK)
		read_det = SPEC_SAMPLE;
	else if(read_det == SPEC_APEAK)
		read_det = SPEC_RMS;
	else
		read_det -= 1;
	detect_method_func(read_det);
	spec_detect_method_menu_background_update(read_det);
}
/**
  *	@brief	function: original data array memory allocate initialize
  */
void org_array_alloc_init(void)
{
	uint8_t i;
	if(org_get_array == NULL)
		org_get_array = (float *)malloc(sizeof(float) * FFT_DOT_ON_SEG_N_MAX);
	if(org_get_array == NULL)
		debug("get array calloc error\n");
	if(org_data_array == NULL)
	{
		org_data_array = (float **)malloc(sizeof(float *)*add_times);
		if(org_data_array == NULL)
			debug("data array malloc error\n");
		for(i=0; i<add_times; i++)
		{
	//		org_data_array[i] = (float *)malloc(sizeof(float)*seg_N*FFT_dot);	//allocation is not initialize
			org_data_array[i] = (float *)calloc(SEG_N_MAX*FFT_DOT_ON_SEG_N_MAX,sizeof(float));	//allocation and initialize '0'
			if(org_data_array[i] == NULL)
				debug("the memory is not enough\n");
		}
	}

	if(org_plot_array == NULL)
		org_plot_array = (float *)calloc(SEG_N_MAX*FFT_DOT_ON_SEG_N_MAX,sizeof(float));
	if(org_plot_array == NULL)
		debug("plot array calloc error\n");
}
/**
  *	@brief	function: calculate seg_N and reset queue array parameter
  *	@param
  */
void cal_seg_N(void)
{
	spec_setting_flag = 1;
	extern pthread_mutex_t mutex1;
	pthread_mutex_lock(&mutex1);

	spec_reflev_refresh_if_stop_change();
	spec_reflev_send_cal();
	if(b_spec_zero_span_enable == true)
	{
		fresh_bottom_param_val();
		lv_obj_set_hidden(lab_bottom_per_div, false);
		into_or_exit_spec_zero_span(b_spec_zero_span_enable);
		set_spec_trigger(spec_trigger_mode, spec_trig_level);
	}
	get_real_spec_span = itf_set_spec_param(spec_start, spec_stop, spec_port, spec_reflev_send < 0? (spec_reflev_send - 0.005):(spec_reflev_send + 0.005), &spec_ret_reflev_send);

	if(b_spec_zero_span_enable == false)
	{
		if(spec_span < SEG_MAX_BW)
		{
			spec_bw = get_real_spec_span->real_seg_BW;
		}
		else
		{
			spec_bw = SEG_MAX_BW;
		}
		seg_N_set = spec_span/spec_bw;	//number of the segment
		ss_BW_set = spec_span%spec_bw;	//start's and(or) stop segment's bandwidth
	}
	else
	{
		seg_N_set = 1;
		ss_BW_set = 0;
	}
		FFT_dot_set = get_real_spec_span->seg_data_len;
		end_seg_dot = (uint16_t)(FFT_dot_set * ((float)ss_BW_set / spec_bw));
		if(end_seg_dot > 0)			//remain bandwidth >= minimum resolution bandwidth
		{
			seg_N_set += 1;
			one_frame_points_set = (FFT_dot_set*(seg_N_set - 1)) + end_seg_dot;
		}
		else
		{
			one_frame_points_set = FFT_dot_set*seg_N_set;
		}

	debug("one_frame_points_set =%d\n",one_frame_points_set);

	if(spec_setting_flag == 1)
	{
		spec_wr_cnt_clear();
		seg_N = seg_N_set;
		ss_BW = ss_BW_set;
		FFT_dot = FFT_dot_set;
		one_frame_points = one_frame_points_set;
		spec_start_upt = spec_start;
		spec_stop_upt = spec_stop;
//		if(spec_detect == SPEC_APEAK)
//		{
			if(one_frame_points_set < DB_CHART_WIDTH)
				interpolation_flag_apeak = 1;
			else
				interpolation_flag_apeak = 0;
			if(interpolation_flag_apeak == 1)
				cic_decimals_apeak =  (double)DB_CHART_WIDTH / one_frame_points;
			else
				cic_decimals_apeak =  (double)one_frame_points / DB_CHART_WIDTH;
//		}
//		else
		{
			if(one_frame_points_set < CHART_WIDTH)
				interpolation_flag = 1;
			else
				interpolation_flag = 0;
			if(interpolation_flag == 1)
				cic_decimals =  (double)CHART_WIDTH / one_frame_points;
			else
				cic_decimals =  (double)one_frame_points / CHART_WIDTH;
		}
		seg_w_pos = 0;
		seg_r_pos = 0;
		add_time_wr_cnt = 0;
		add_time_r_pos = 0;
		add_time_w_pos = 0;
		overall_w_array_flag = 0;
		spec_setting_flag = 0;
		spec_setting_upt_flag =1;
		spec_invalid_data_flag = 0;
		writed_valid = 0;
		queue_clear();
		debug("-------------------------\n");
		debug("seg_N = %d\n",seg_N);
		debug("ss_BW = %d\n",ss_BW);
		debug("FFT_dot = %d\n",FFT_dot);
		debug("one_frame_points = %d\n",one_frame_points);
//		debug("seg_w_pos = %d\n",seg_w_pos);
//		debug("seg_r_pos = %d\n",seg_r_pos);
//		debug("add_time_wr_cnt = %d\n",add_time_wr_cnt);
//		debug("add_time_r_pos = %d\n",add_time_r_pos);
//		debug("add_time_w_pos = %d\n",add_time_w_pos);
//		debug("overall_w_array_flag = %d\n",overall_w_array_flag);
		debug("cic_decimals = %f\n",cic_decimals);
		debug("cic_decimals_a = %f\n",cic_decimals_apeak);
		debug("interpolation_flag = %d\n",interpolation_flag);
		debug("interpolation_flag_a = %d\n",interpolation_flag_apeak);
//		debug("spec_setting_flag = %d\n",spec_setting_flag);
		debug("spec_setting_upt_flag = %d\n",spec_setting_upt_flag);
		debug("-------------------------\n");

		if(fabs(spec_ret_reflev_send - spec_reflev_send) > 0.05)	//reflev has changed
		{
			spec_reflev_return_cal_update();
		}
		reflev_overflow_check_warning();
		rbw_mode_set(spec_rbw_is_manual);
		if(spec_rbw_is_manual == false)
		{
			rbw_value(&spec_rbw,false);
			dis_lab_text_adduint((int64_t)spec_rbw,lab_right_rbw_val);
		}
		else
		{
			int32_t ret_rbw = 0;
			rbw_value(&spec_rbw,true);
			rbw_value(&ret_rbw,false);
			if(ret_rbw != spec_rbw)
			{
				spec_rbw = ret_rbw;
				statueBar_spec_warn_Set_real(&spec_warn_overflow, spec_cp_rbw_overflow[str_lan_theme.en_lan][APP_SPEC_NAME], 2, 1);
			}
			dis_lab_text_adduint((int64_t)spec_rbw,lab_right_rbw_val);
		}
		if(b_spec_att_auto == true)
		{
			read_or_set_preatt_value(&spec_preatt,false,&spec_ret_reflev_send);
		}
		else
		{
			read_or_set_preatt_value(&spec_preatt,true,&spec_ret_reflev_send);
		}
		set_preamp_auto_or_off(b_spec_amp_auto, spec_preamp);
		fresh_inchart_param_val();
		if(b_spec_sweep_time_manual == false)
		{
			ui_data_speed_set(false, spec_sweeptime / seg_N, &spec_sweeptime);
			reflesh_sweeptime_display();
		}
		else
		{
			ui_data_speed_set(true, spec_sweeptime / seg_N, &spec_sweeptime);
			reflesh_sweeptime_display();
		}
		itf_set_spec_detect_method(spec_detect);

	}
	pthread_mutex_unlock(&mutex1);

#ifdef USE_SIMULATION_PARAM
	extern int64_t curseg_f;
	curseg_f = spec_start + (spec_bw>>1);
#endif
}

bool spec_ui_deinit_local(void *none)
{
//	spec_mrk_alloff_func();

//	trace_clear_func(A,0);
//	trace_clear_func(B,0);

//	if(spec_trace == A)
//	{
//		if(traceA_ser != NULL)
//		{
//			traceA_ser = lv_chart_del_series(spec_chart,traceA_ser);
//		}
//	}
//	else
//	{
//		if(traceB_ser != NULL)
//		{
//			traceB_ser = lv_chart_del_series(spec_chart,traceB_ser);
//			spec_trace = A;
//		}
//	}

	spec_shift_step_exit();
//	delete_dotted_line_all();
//	peak_record_table_delete();

//	if(app_father_obj_lab != NULL)
//	{
//		lv_obj_del(app_father_obj_lab);
//		app_father_obj_lab = NULL;
//	}
	return true;
}

/**
  *	@brief	spec_edit_glag clear
  *	@param
  */
void spec_edit_flag_clear(void)
{
	if(spec_edit_flag % 2 == 0 && spec_edit_flag != 0)
	{
		spec_edit_flag -= 1;
	}
}

/**
  *	@brief	center(start) or span(stop) is setting on current UI, and handler it;
  *	@param
  */
void centerspan_setting_fault_handler(void)
{
	if(ta_current != NULL)
	{
		if(ta_current == ta_center)
		{
			if(spec_edit_flag == 4)
			{
				lv_ta_set_text(ta_current,backup_text);
			}
			exit_freq_text_edit();
		}
		else if(ta_current == ta_span)
		{
			if(spec_edit_flag == 6)
			{
				lv_ta_set_text(ta_current,backup_text);
			}
			exit_span_text_edit();
		}
		else if(ta_current == ta_mrkx[marker_cnt])
		{
			if(spec_edit_flag == 2)
			{
				mrkx_text_edit_cancel();
				strfunc_menuBar.changeHead(str_marker_menuBar.pstr_menuHead->next, MENU_LEV2);
			}
		}
	}
	else if(lab_current != NULL)
	{
		if(spec_edit_flag == 7)
		{
			exit_lab_set_step(&style_right_reflev_val);
		}
		else if(spec_edit_flag == 8)
		{
			spec_lab_edit_cancel(&style_right_reflev_val);
		}
		else if(spec_edit_flag == 9)
		{
			exit_lab_set_step(&style_right_rbw_val);
		}
		else if(spec_edit_flag == 10)
		{
			spec_lab_edit_cancel(&style_right_rbw_val);
			strfunc_menuBar.changeHead(str_bw_sweep_menuBar.pstr_menuHead->next, MENU_LEV2);
		}
		else if(spec_edit_flag == 11)
		{

		}
		else if(spec_edit_flag == 12)
		{

		}
		else if(spec_edit_flag == 13)
		{
			exit_lab_set_step(&style_right_sweeptime_val);
		}
		else if(spec_edit_flag == 14)
		{
			exit_sweeptime_lab_set_text();
		}
		else if(spec_edit_flag == 15)
		{
			exit_lab_set_step(&style_inchart_refoffset_val);
		}
		else if(spec_edit_flag == 16)
		{
			spec_lab_edit_cancel(&style_inchart_refoffset_val);
		}
		else if(spec_edit_flag == 17 || spec_edit_flag == 18)
		{
			spec_shift_step_exit();
		}
		else if(spec_edit_flag == 19)
		{
			exit_lab_set_step(&style_inchart_Gant_val);
		}
		else if(spec_edit_flag == 20)
		{
			spec_lab_edit_cancel(&style_inchart_Gant_val);
		}
		else if(spec_edit_flag == 21)
		{
			exit_lab_set_step(&style_inchart_trg_val);
		}
		else if(spec_edit_flag == 22)
		{
			spec_lab_edit_cancel(&style_inchart_trg_val);
		}
		else if(spec_edit_flag == 23)
		{
			exit_lab_set_step(&style_inchart_peakfreqgap_val);
		}
		else if(spec_edit_flag == 24)
		{
			spec_lab_edit_cancel(&style_inchart_peakfreqgap_val);
		}
		else if(spec_edit_flag == 25)
		{
			peak_list_bg_clear();
		}
		else if(spec_edit_flag == 27 || spec_edit_flag == 28)
		{
			exit_lab_set_step(&style_right_detection_val);
		}
		else if(spec_edit_flag == 29)
		{
			exit_lab_set_step(&style_inchart_peakthreshold_val);
		}
		else if(spec_edit_flag == 30)
		{
			spec_lab_edit_cancel(&style_inchart_peakthreshold_val);
		}
		else if(spec_edit_flag == 31)
		{
			peak_filename_bg_clear();
		}
		else if(spec_edit_flag == 33 || spec_edit_flag == 34)
		{
			spec_rbw_step_exit();
		}
		else if(spec_edit_flag == 35)
		{
			exit_lab_set_step(&style_inchart_peakOFH_val);
		}
		else if(spec_edit_flag == 36)
		{
			spec_lab_edit_cancel(&style_inchart_peakOFH_val);
		}
		else if(spec_edit_flag == 37)
		{
			exit_lab_set_step(&style_inchart_peakOFL_val);
		}
		else if(spec_edit_flag == 38)
		{
			spec_lab_edit_cancel(&style_inchart_peakOFL_val);
		}
		else if(spec_edit_flag == 39)
		{
			exit_lab_set_step(&style_inchart_peakstartfreq_val);
		}
		else if(spec_edit_flag == 40)
		{
			spec_lab_edit_cancel(&style_inchart_peakstartfreq_val);
		}
		else if(spec_edit_flag == 41)
		{
			exit_lab_set_step(&style_inchart_peakspacefreq_val);
		}
		else if(spec_edit_flag == 42)
		{
			spec_lab_edit_cancel(&style_inchart_peakspacefreq_val);
		}
		spec_edit_flag_clear();
	}
	else if(spec_into_sft_step_flag == true)
	{
		spec_shift_step_exit();
		spec_edit_flag_clear();
	}
//	else if(spec_into_peak_freqgap_flag == true)
//	{
//		spec_peak_freqgap_exit();
//		spec_edit_flag_clear();
//	}
	else if(spec_edit_flag == 25)
	{
		peak_list_bg_clear();
	}
	else if(spec_edit_flag == 31)
	{
		peak_filename_bg_clear();
		spec_peak_filename_table_hidden(true);
	}
//	else if(spec_into_rbw_step_flag == true)
//	{
//		spec_rbw_step_exit();
//		spec_edit_flag_clear();
//	}
	else
	{}
	fresh_inchart_param_val();
	spec_semi_transp_input_hidden();
	spec_recovery_edit_bg_color();
}
/**
  *	@brief	current marker move to next valid marker
  *	@param
  */
void marker_move_to_next(void)
{
	uint8_t i,j;
	if(ta_current == NULL && lab_current == NULL)
	{
		i = marker_cnt;
		if(i < 4 && mrk_onoff[i] == ON)
		{
			switch(i)
			{
				case 0:str_m1_Menu.background_color_index = 3;	break;
				case 1:str_m2_Menu.background_color_index = 3;	break;
				case 2:str_m3_Menu.background_color_index = 3;	break;
				case 3:str_m4_Menu.background_color_index = 3;	break;
				default:	break;
			}
		}
		for(j=0; j<4; j++)
		{
			i++;
			if(i > 3)	i = 0;

			if(mrk_onoff[i] == ON)
			{
				spec_edit_flag = 1;
				marker_cnt = i;
				move_mrkx_arrow_lab();
				spec_marker_refresh();
				switch(i)
				{
					case 0:str_m1_Menu.background_color_index = 4;	break;
					case 1:str_m2_Menu.background_color_index = 4;	break;
					case 2:str_m3_Menu.background_color_index = 4;	break;
					case 3:str_m4_Menu.background_color_index = 4;	break;
					default:	break;
				}
				return;
			}
		}
	}
}

void init_spec_port_status(void)
{
	if(get_ct_ver_rf_status() == RB_V_4G  || get_ct_ver_rf_status() == RB_V_43G)
	{
		spec_port = PORT2;
	}

	if(spec_port == PORT1)
	{
//		spec_freq_max = PORT1_FREQUENCY_MAX;
		spec_freq_max = spec_port1_freq_max;
		spec_status_port.P1.RX = true;
		spec_status_port.P1.TX = false;
		spec_status_port.P2.RX = false;
		spec_status_port.P2.TX = false;
	}
	else
	{
//		spec_freq_max = PORT2_FREQUENCY_MAX;
		spec_freq_max = spec_port2_freq_max;
		spec_status_port.P1.RX = false;
		spec_status_port.P1.TX = false;
		spec_status_port.P2.RX = true;
		spec_status_port.P2.TX = false;
	}
	status_port = &spec_status_port;
}
/**
  *	@brief	spectrum input port1/2 switch
  *	@param
  */
static void spec_portswitch_freq_range_check(void)
{
	if(spec_stop > spec_freq_max + SPEC_FREQ_BORDER_EXTEND)
	{
		spec_stop = spec_freq_max + SPEC_FREQ_BORDER_EXTEND;
		spec_start = spec_stop - spec_span;
		if(spec_start > spec_stop - (SPEC_FREQ_BORDER_EXTEND<<1))
		{
			spec_start = spec_stop - (SPEC_FREQ_BORDER_EXTEND<<1);
		}
		else if(spec_start < -SPEC_FREQ_BORDER_EXTEND)
		{
			spec_start = -SPEC_FREQ_BORDER_EXTEND;
		}
		spec_span = spec_stop - spec_start;
		last_spec_span = spec_span;
		spec_center = spec_start + (spec_span>>1);
		init_param_center_uint();
		init_param_span_uint();
		cal_seg_N();
	}
}
#include "../common/statusBar.h"
static warnStr warn_not_support =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};


static void do_not_support(void)
{
	strfunc_statusBar.warn_on(&warn_not_support, spec_cp_not_support[str_lan_theme.en_lan][APP_SPEC_NAME]);
	itf_beep_sound(1);
}

void spec_portswitch_func(void)
{
	extern spec_basic_menuBarStr str_attmanual_menuBar;
	extern spec_basic_menuBarStr str_attamp_menuBar;

	if(get_ct_ver_rf_status() == RB_V_4G || get_ct_ver_rf_status() == RB_V_43G )
	{
		spec_port = PORT2;
		do_not_support();
		return;
	}

	if(spec_port == PORT1)
	{
		spec_port = PORT2;
//		spec_freq_max = PORT2_FREQUENCY_MAX;
		spec_freq_max = spec_port2_freq_max;
		spec_portswitch_freq_range_check();
		spec_status_port.P1.RX = false;
		spec_status_port.P1.TX = false;
		spec_status_port.P2.RX = true;
		spec_status_port.P2.TX = false;
	}
	else
	{
		spec_port = PORT1;
//		spec_freq_max = PORT1_FREQUENCY_MAX;
		spec_freq_max = spec_port1_freq_max;
		spec_portswitch_freq_range_check();
		spec_status_port.P1.RX = true;
		spec_status_port.P1.TX = false;
		spec_status_port.P2.RX = false;
		spec_status_port.P2.TX = false;
	}
	status_port = &spec_status_port;

	if(get_str_menubar_menuhead() == str_attmanual_menuBar.pstr_menuHead->next)
	{
		 debug("on the manual att menubar\n");
		 extern void spec_attamp_attmanual_enterInit(void);
		 spec_attamp_attmanual_enterInit();
	}
	else
	{
		debug("not on the manual att menubar\n");
	}
	if(get_str_menubar_menuhead() == str_attamp_menuBar.pstr_menuHead->next)
	{
		 debug("on the att/amp menubar\n");
		 extern void spec_att_amp_enterInit(void);
		 spec_att_amp_enterInit();
		 fresh_inchart_param_val();
	}
	else
	{
		debug("not on the manual att menubar\n");
	}

	itf_set_spec_param(spec_start, spec_stop, spec_port, spec_reflev_send < 0? (spec_reflev_send - 0.005):(spec_reflev_send + 0.005), &spec_ret_reflev_send);
	if(fabs(spec_ret_reflev_send - spec_reflev_send) > 0.05)	//reflev has changed
	{
		spec_reflev_return_cal_update();
		spec_update_scale_ruler();
		spec_marker_refresh();
	}
	reflev_overflow_check_warning();
}

void spec_port_set(uint8_t port)
{
	extern spec_basic_menuBarStr str_attmanual_menuBar;
	extern spec_basic_menuBarStr str_attamp_menuBar;
	if(port == 2)
	{
		spec_port = PORT2;
//		spec_freq_max = PORT2_FREQUENCY_MAX;
		spec_freq_max = spec_port2_freq_max;
		spec_portswitch_freq_range_check();
		spec_status_port.P1.RX = false;
		spec_status_port.P1.TX = false;
		spec_status_port.P2.RX = true;
		spec_status_port.P2.TX = false;
	}
	else if(port == 1)
	{
		spec_port = PORT1;
//		spec_freq_max = PORT1_FREQUENCY_MAX;
		spec_freq_max = spec_port1_freq_max;
		spec_portswitch_freq_range_check();
		spec_status_port.P1.RX = true;
		spec_status_port.P1.TX = false;
		spec_status_port.P2.RX = false;
		spec_status_port.P2.TX = false;
	}
	status_port = &spec_status_port;

	if(get_str_menubar_menuhead() == str_attmanual_menuBar.pstr_menuHead->next)
	{
		 debug("on the manual att menubar\n");
		 extern void spec_attamp_attmanual_enterInit(void);
		 spec_attamp_attmanual_enterInit();
	}
	else
	{
		debug("not on the manual att menubar\n");
	}
	if(get_str_menubar_menuhead() == str_attamp_menuBar.pstr_menuHead->next)
	{
		 debug("on the att/amp menubar\n");
		 extern void spec_att_amp_enterInit(void);
		 spec_att_amp_enterInit();
		 fresh_inchart_param_val();
	}
	else
	{
		debug("not on the manual att menubar\n");
	}

	itf_set_spec_param(spec_start, spec_stop, spec_port, spec_reflev_send < 0? (spec_reflev_send - 0.005):(spec_reflev_send + 0.005), &spec_ret_reflev_send);
	if(fabs(spec_ret_reflev_send - spec_reflev_send) > 0.05)	//reflev has changed
	{
		spec_reflev_return_cal_update();
		spec_update_scale_ruler();
		spec_marker_refresh();
	}
	reflev_overflow_check_warning();
}

/**
  *	@brief	spectrum unit switch function.
  */
void amp_unit_switch_func(SPEC_UNIT set_unit)
{
	spec_unit = set_unit;
	spec_peak_threshold_unit_update();
	spec_trigger_unit_update();
	spec_reflev_update();
	fresh_inchart_param_val();
	spec_reflev_limit();
	update_reflev_and_unit();
	spec_update_scale_ruler();
	update_mrkx_unit_lab();
	spec_peak_threshold_and_line_update();

	extern pthread_mutex_t mutex1;
	pthread_mutex_lock(&mutex1);
	spec_detect_cal_func_onstop(spec_detect);
	pthread_mutex_unlock(&mutex1);
	if(GetRunflag() != RUN)
	{
		spec_chart_reflesh();
		spec_marker_refresh();
	}
}
void spec_poweron_unit_init_func(void)
{
	spec_last_unit = spec_unit;
	spec_reflev_update();
	fresh_inchart_param_val();
	spec_reflev_limit();
	update_reflev_and_unit();
	spec_update_scale_ruler();
	update_mrkx_unit_lab();
}
