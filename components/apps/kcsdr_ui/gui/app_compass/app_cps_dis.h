#ifndef APP_CPS_DIS_H
#define APP_CPS_DIS_H
#include "app_compass.h"
#include "app_cps.h"
#include "app_cps_basic.h"
extern void cps_dis_crt_obj(void);
extern cfg_pressure press_alt;
extern void cpsRefreshPtrMsg(float phase,bool isNeedCal);
extern void rollRefreshPtrMsg(float phase);
extern void cpsLevCrtObjRefresh(uint16_t phase);
extern void cpsTiltCrtObjRefresh(float phase);
extern void cpsRollCrtObjRefresh(int16_t phase);
extern void refresh_rollPinObj(int16_t phase);
#endif
