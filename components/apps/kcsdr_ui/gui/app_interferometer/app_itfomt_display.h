#ifndef APP_ITFOMT_DISPLAY_H
#define APP_ITFOMT_DISPLAY_H
#include "app_interferometer.h"
#include "app_itfomt_basic.h"

#define ITFOMT_CHART_HEIGHT	180
//#define	ITFOMT_CHART_WIDTH		600
//#define ITFOMT_DB_CHART_WIDTH 	800

#define 	SPEC_MK_H_PX		8
#define 	SPEC_MK_W_PX		8
//typedef struct
//{
//	float amp[ITFOMT_DB_CHART_WIDTH];	//[0],[2],[4]:max; [1],[3],[5]:min;
//	int64_t freq[ITFOMT_CHART_WIDTH];
//}plot_arrayStr;



typedef struct{
	uint8_t marker_cnt;
	lv_style_t style_ta_mrkx[4];
	lv_style_t style_marker_lab[4];
	lv_style_t style_marker[4];
	lv_obj_t * spec_mk_lab[2][4];
	lv_obj_t * ta_mrkx[2][4];
	bool edit_mrk_flag[4];
	lv_point_t mrk_xy[4];
	float mrk_yamp[2][4];
	int64_t mrk_xfreq[2][4];
//	int64_t spec_span;
	lv_obj_t * ta_current;			//current editable text area
	lv_point_t *marker_points[2][4];
	lv_point_t *marker_points_fill[2][4];
	lv_obj_t * spec_marker[2][4];
	ONOFF_fg mrk_onoff[5];
	ONOFF_fg mrkAutoOnOff[4];
	uint8_t mrk_on_list[5];
	int mark_on_cnt;
	uint16_t peak_list[ITFOMTDISLEN];
	lv_obj_t * spec_mrkx_lab[2][4];
	lv_obj_t * spec_mrkx_Hz_lab[2][4];
	lv_obj_t * spec_mrkx_amp_lab[2][4];
	lv_obj_t * spec_mrkx_dBm_lab[2][4];
	lv_style_t style_Mx_lab[4];
	lv_style_t style_MxLabPhase[4];
	lv_style_t style_MxLabPhase_t[4];
	lv_obj_t * spec_mrkx_arrow_lab[2];

	lv_obj_t * specMrkDifPhaseLab[4];
	lv_obj_t * specMrkDifPhaseNum[4];
	lv_obj_t * specMrkDifPhaseUnit[4];
	lv_obj_t * specMrkDifPhaseCLab[4];
	lv_obj_t * specMrkDifPhaseCNumBck[4];
	lv_obj_t * specMrkDifPhaseCNum[4];
	lv_obj_t * specMrkDifPhaseCUnit[4];
	lv_obj_t * specMrkxArrowLab;

	lv_obj_t * specMrkDifLevLab[4];
	lv_obj_t * specMrkDifLevNum[4];
	lv_obj_t * specMrkDifLevUnit[4];
	lv_obj_t * specMrkDifLevCLab[4];
	lv_obj_t * specMrkDifLevCNumBck[4];
	lv_obj_t * specMrkDifLevCNum[4];
	lv_obj_t * specMrkxArrowLevLab;

	float mrk_diffPhase[4];
	float mrk_diffCpstPhase[4];
	float mrk_diffCpstPhase_step[4];
	bool mrk_diffCpstPhase_flag[4];
	float mrk_diffLev[4];
	float mrk_diffCpstLev[4];
	float mrk_diffCpstLev_step[4];
	bool mrk_diffCpstLev_flag[4];

	lv_img_dsc_t img_style;
	lv_obj_t * img_sym;
	lv_obj_t * itfomtdir_line[4];//
	lv_obj_t * itfomtdir_line_mirror[4];//
	lv_point_t phase_line_points[2][4][5];
	bool dir_flag;

	bool mrk_delta_mode;
	lv_obj_t * mrk_delta_lab[2][4];//
	lv_style_t style_mrk_delta_sym[4];
}itfomt_display_t;
extern itfomtSaveValue_t itfomtSaveValue;

#define ITA_CURRENT_ISNULL	if(ta_current == NULL)	return
#define ITA_CURRENT_NONNULL	if(ta_current != NULL)	return 0

extern void init_itfomt_dis(void);
extern void exit_itfomt_dis(void);
extern void add_solid_marker(lv_point_t xy,float now_amp,lv_obj_t * now_chart,float now_amp2,lv_obj_t * now_chart2);
extern void itfomt_marker_refresh(lv_obj_t * chart,lv_obj_t * chart2);
extern uint16_t itfomt_search_next_maxamp(float * x_array,float cur_mrk_amp, uint8_t new_or_next_flag);
extern uint16_t itfomt_search_Auto_maxamp(float * x_array,float cur_mrk_amp,uint8_t num_mrk);
extern void itfomt_init_mrkx_lab(float now_amp,lv_obj_t * chart,float now_amp2,lv_obj_t * chart2);
extern void itfomt_init_mrkx_ta_text(int64_t freq,lv_obj_t * chart,int64_t freq2,lv_obj_t * chart2);
extern void itfomt_init_mrkx_arrow_lab(lv_obj_t *chart,lv_obj_t *chart2);
extern void itfomt_move_mrkx_arrow_lab(void);
extern void itfomt_mx_enter_func(uint8_t mx,float *arrayA,lv_obj_t*chart,float *arrayB,
		lv_obj_t*chart2,uint8_t page,bool refresh_mrk_pos_x);
extern void itfomt_spec_mrk_alloff_func(lv_obj_t * chart,lv_obj_t * chart2);
extern void itfomt_on_off_current_mrk(lv_obj_t * chart,lv_obj_t* chart2,uint8_t page);
#endif
