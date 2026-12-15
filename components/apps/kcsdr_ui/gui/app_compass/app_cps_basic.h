#ifndef APP_CPS_BASIC_H
#define APP_CPS_BASIC_H
#include "app_compass.h"
#include "app_cps.h"

typedef struct{
	lv_obj_t * bck;
	lv_obj_t * num;
}cps_obj_str;

typedef struct{
	lv_obj_t * bck;
	lv_obj_t * H_line;
	lv_obj_t * L_line;
	cps_obj_str NumDisObj[45];
	cps_obj_str  NumDisplayNowObj;
}cps_levObj_str;



typedef struct {
	/////////////////////basic////////////////////////////////
	lv_style_t bck_top_style;
//	lv_obj_t * bck_top_obj;
//	lv_obj_t * txt_top_obj;

	lv_style_t bck_style;
	lv_obj_t * bck_obj1;
	lv_obj_t * bck_obj2;

	lv_obj_t * altMenu_obj;
	lv_obj_t * altNum_obj;
	lv_obj_t * pressMenu_obj;
	lv_obj_t * pressNum_obj;

	lv_img_dsc_t img_style;
	lv_obj_t * img_sym;

	lv_img_dsc_t imgRoll_style;
	lv_obj_t * imgRoll_sym;

	lv_task_t *compass_task;

	lv_obj_t * standarLine_obj;
	lv_obj_t * standarAngle_obj;
	/*  new obj */
	lv_obj_t * canvas_compass_l;
	lv_obj_t * canvas_compass_r;
	lv_style_t cps_style;
	lv_style_t cpsRealMsg_style;
	lv_style_t cpsDegreeMsg_style;
	cps_obj_str  cps_n;
	cps_obj_str  cps_e;
	cps_obj_str  cps_s;
	cps_obj_str  cps_w;
	lv_obj_t * cps_line_obj;
	lv_style_t cps_lineN_style;
	lv_obj_t * cps_line_obj1;
	lv_style_t cps_lineS_style;

	cps_obj_str  cps_degreeMsg;
	cps_obj_str  cps_realMsg;
	cps_obj_str  cps_calMsg;
	cps_levObj_str cps_lev;

	lv_style_t cps_levBckStyle;
	lv_style_t cps_levRealNumStyle;

	lv_obj_t * cps_tiltAngleBck;
	cps_levObj_str cps_TiltAngle;//倾斜角 -180~180
	cps_levObj_str cps_RollAngle;//侧倾角 -90~90

	lv_style_t cps_rollPinStyle;
	lv_obj_t * cps_rollPinGauge;
	cps_obj_str  cps_rollDegreeMsg;
	cps_obj_str  cps_rollMsg;
	lv_obj_t * cps_RollLine_obj;

	lv_style_t cps_mHpa_style;
	lv_obj_t * cps_mBckObj;
	lv_obj_t * cps_phaBckObj;
	lv_obj_t * tilt_HdisBckObj[2];
	lv_style_t tilt_Hdis_style;

}Compass_str_t;
extern Compass_str_t * Compass;
extern void cps_bsc_init(void);
extern lv_font_t kcfont30_genp;
#endif
