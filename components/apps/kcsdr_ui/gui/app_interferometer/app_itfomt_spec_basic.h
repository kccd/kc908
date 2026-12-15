#ifndef APP_ITFOMT_SPEC_BASIC_H
#define APP_ITFOMT_SPEC_BASIC_H
#include "app_interferometer.h"

#define ITFOMT_SPECBUFLEN 400
typedef struct{
//	lv_obj_t * obj_bck;
	lv_obj_t * num_bck;
	lv_obj_t * obj_txt;
	lv_obj_t * num_txt;
	lv_obj_t * obj_unit;
}itfomt_menu_grp_t;
#define ITFOMTFFTBUF_LEN 4096
#define ITFOMTDISLEN 600


typedef struct{
	lv_style_t chart_style;
	lv_style_t line_style;
	lv_style_t Pline_style;
	lv_style_t menu_bck_style;
	lv_style_t menu_num_style;
	lv_style_t chartStatus_style;
	lv_obj_t * bsc_chart_obj;
	lv_obj_t * bsc_chart_obj2;

	lv_style_t mrk_chg_style;

	lv_obj_t * bsc_massage_bck[4];
	lv_obj_t * bsc_chart_obj_line[6];

	lv_obj_t * bsc_chartAStatus_obj;
	lv_obj_t * bsc_chartBStatus_obj;

	char itfomt_spec_buf[400];

	lv_obj_t *bsc_scale_lab[14];
	itfomt_menu_grp_t st_top_obj[3];
	itfomt_menu_grp_t st_btm_obj[4];
	lv_obj_t *bsc_bsPort_lab;

	uint8_t itfomtMarkerMenu_step;

	lv_chart_series_t * serObjA;
	lv_chart_series_t * serObjB;

	lv_chart_series_t * TrigSerObjA;
	lv_chart_series_t * TrigSerObjB;
	float fftA_Absdata[ITFOMTFFTBUF_LEN];
	float fftB_Absdata[ITFOMTFFTBUF_LEN];

	float fftA_AbsdataTemp_T[ITFOMTFFTBUF_LEN];
	float fftB_AbsdataTemp_T[ITFOMTFFTBUF_LEN];

	float fftA_AbsdataTemp[ITFOMTFFTBUF_LEN];
	float fftB_AbsdataTemp[ITFOMTFFTBUF_LEN];
	int fftA_AbsPtr[ITFOMTFFTBUF_LEN];
	int fftB_AbsPtr[ITFOMTFFTBUF_LEN];
	lv_task_t *itfomt_crt_task;
	itfmotRealTimeRefresh GetDifPhaseLev;
	bool RBW_manual;
	float TrigA_data[ITFOMTFFTBUF_LEN];
	float TrigB_data[ITFOMTFFTBUF_LEN];

	bool EnterCent_flag;
	bool EnterAF_flag;
	bool EnterModu_flag;
	bool EnterLev_flag;

	uint8_t chanAdBDivMore;
	uint8_t chanBdBDivMore;
	uint8_t chanABdBDivMore;
	lv_obj_t * bsc_RefPortDisA_obj[4];
	lv_obj_t * bsc_RefPortDisB_obj[4];
}itfomt_spec_basic_t;

extern void itfomt_basic_init_spec(void);
extern void run_stop_deal_spec(uint8_t menu);
extern void run_stop_spec(void);
extern void itfomtexitBasic_spec(void);
extern int itfomtRefPortMenu5_spec(void * param);
extern int itfomtPhaseMenu2_spec(void * param);
extern int itfomtMarkerMenu3_spec(void * param);
extern int itfomtTriggerMenu4_spec(void * param);
extern int itfomtCentMenu_spec(void *param);
extern int itfomtModuMenu_spec(void *param);
extern int itfomtLevMenu_spec(void *param);
extern int itfomtCalMenu2_spec(void *param);
extern int itfomtMarkerAdd_spec(void * param);
extern int itfomtMarkerAdd_spec_ctu(void * param);
extern int itfomtMarkerAdd_spec_lang(void * param);
extern int itfomtMarkerSub_spec(void * param);
extern int itfomtMarkerSub_spec_ctu(void * param);
extern int itfomtMarkerSub_spec_lang(void * param);
extern int itfomtMarkerAddEncode_spec(void * param);
extern int itfomtMarkerSubEncode_spec(void * param);
extern  void itfomtCalNowFreqSet(int now_point);
extern void itfomtGetDifPhaseLev_param(uint8_t x);
//extern int itfomtCalSrcPoint(int now_point,int * bufptr);
//extern int64_t itfomtCalNowFreq(double center,double span_t,int now_point,int * bufptr);
#endif
