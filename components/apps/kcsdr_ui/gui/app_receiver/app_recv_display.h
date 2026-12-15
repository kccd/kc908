#ifndef APP_RECV_DISPLAY_H
#define APP_RECV_DISPLAY_H
#include "app_recv.h"
#include "app_recv_basic.h"
#include "app_receiver.h"
#include "../app_interferometer/app_itfomt_display.h"

typedef struct{
	uint8_t marker_cnt;
	lv_style_t style_ta_mrkx[4];
	lv_style_t style_marker_lab[4];
	lv_style_t style_marker[4];
	lv_obj_t * spec_mk_lab[4];
	lv_obj_t * ta_mrkx[4];
	lv_point_t mrk_xy[4];
	float mrk_yamp[4];
	int64_t mrk_xfreq[4];

	lv_point_t *marker_points[4];
	lv_point_t *marker_points_fill[4];
	lv_obj_t * spec_marker[4];
	ONOFF_fg mrk_onoff[5];
	ONOFF_fg mrkAutoOnOff[4];
	uint8_t mrk_on_list[5];
	int mark_on_cnt;
	uint16_t peak_list[RECVDISLEN];
	lv_obj_t * spec_mrkx_lab[4];
	lv_obj_t * spec_mrkx_Hz_lab[4];
	lv_obj_t * spec_mrkx_amp_lab[4];
	lv_obj_t * spec_mrkx_dBm_lab[4];
	lv_style_t style_Mx_lab[4];

	lv_obj_t * spec_mrkx_arrow_lab;

	lv_obj_t * ta_current;			//current editable text area
	bool edit_mrk_flag[4];
	bool mrk_delta_mode;
	lv_obj_t * mrk_delta_lab[4];
	lv_style_t  style_mrk_delta_sym[4];
}apprecv_display_t;
extern apprecv_display_t * recv_dis;


extern bool recv_apeakMaskEdit_flag;
extern int recv_apeakMaskEdit_index;


//
extern void init_recv_dis(void);
extern void exit_recv_dis(void);
extern void recv_mx_enter_func(uint8_t mx,float *arrayA,lv_obj_t*chart,uint8_t page,uint8_t style,bool refresh_mrk_pos_x);
extern void recv_marker_refresh(lv_obj_t * chart,uint8_t style);
extern void recv_spec_mrk_alloff_func(lv_obj_t * chart,uint8_t style);
extern void recv_on_off_current_mrk(lv_obj_t * chart,uint8_t page,uint8_t style);
extern uint16_t recv_search_next_maxamp(float * x_array,float cur_mrk_amp, uint8_t new_or_next_flag);
extern uint16_t recv_search_Auto_maxamp(float * x_array,float cur_mrk_amp,uint8_t num_mrk);
extern void recv_move_mrkx_arrow_lab(uint8_t style);
extern void recv_init_mrkx_arrow_lab(lv_obj_t *chart,uint8_t style);
extern void refresh_mrk_dis_pos(uint8_t style);

extern void recv_apeak_mask_display_init(lv_obj_t * father_obj);
extern int recv_get_apeakMask_nowEdit_point(void);
extern bool recv_get_apeakMask_nowEdit_flag(void);
extern int recv_get_apeakMask_nowEdit_index(void);
extern int recv_get_apeakMask_nowEdit_MaxNumRange(void);
extern void recv_clear_apeak_mask_list(void);
extern void recv_maskNowAPeak_fun(uint16_t now_point);
extern void recv_clearMaskNowAPeak_fun(uint16_t now_point);
extern void recv_addRangAPeak_fun(uint16_t now_point);
extern void recv_subRangAPeak_fun(uint16_t now_point);
#endif
