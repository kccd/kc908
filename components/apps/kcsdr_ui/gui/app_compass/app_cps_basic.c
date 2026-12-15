#include "app_cps_basic.h"
#include "app_cps_dis.h"

static void refreshAltPress(void)
{
	char buf[120];
	itf_get_pressure(&press_alt);

	sprintf(buf,"%4.2fm",press_alt.altitude);
	lv_label_set_text(Compass->altNum_obj,buf);
	lv_obj_align(Compass->altNum_obj,Compass->altMenu_obj,LV_ALIGN_OUT_RIGHT_MID,0,0);

	sprintf(buf,"%4.2fhPa",press_alt.pressure);
	lv_label_set_text(Compass->pressNum_obj,buf);
	lv_obj_align(Compass->pressNum_obj,Compass->pressMenu_obj,LV_ALIGN_OUT_RIGHT_MID,0,0);
}
//#define USE_TIME_TEST
#ifdef USE_TIME_TEST
#include <sys/time.h>
#endif
static void compass_thread_refresh(void * param)
{
	/************/
#ifdef USE_TIME_TEST
	unsigned long diff;
	struct timeval start,end;
	gettimeofday(&start,NULL);
#endif
	/************/

//	refreshAltPress();
//	imrotate(&img,itf_getCompressAngle(),&imgRot);//旋转原始图像73°
//	refreshdis_pic(imgRot.imageData);
//	bool isNeedCalFlag = itf_GetCompassCalFlag();
	refreshAltPress();
	uint16_t cpsPhase = itf_getCompressAngle();
	cpsRefreshPtrMsg((float)(cpsPhase),false);
	cpsLevCrtObjRefresh(cpsPhase);
	float TiltPhase = itf_getTiltAngle();
	cpsTiltCrtObjRefresh(TiltPhase);
	float rollPhase = itf_getRollAngle();
//	cpsRollCrtObjRefresh(rollPhase);
//	refresh_rollPinObj(rollPhase);
	rollRefreshPtrMsg(rollPhase);



	/************/
#ifdef USE_TIME_TEST
	gettimeofday(&end,NULL);
	diff = 1000000 * (end.tv_sec - start.tv_sec)+end.tv_usec - start.tv_usec;
	printf_str("diff = %ldus\n",diff);
#endif
	/************/
}
void cps_bsc_init(void)
{
	cps_dis_crt_obj();
	refreshAltPress();//更新气压高度
	Compass->compass_task = lv_task_create(compass_thread_refresh, 4, LV_TASK_PRIO_MID, NULL);
}
