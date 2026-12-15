#ifndef APP_INTERFACE_ITFOMT_H
#define APP_INTERFACE_ITFOMT_H
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "../app_config/app_config.h"
//#include "../app_interferometer/app_interferometer.h"

 typedef struct
 {
	  float itfomtAbsLevelA;
	  float itfomtAbsLevelB;
	  float itfomtRelaLevel;
	  float itfomtRelaPhase;
 }itfmotRealTimeRefresh;

 typedef struct
 {
 	  uint16_t itfomtFFT_len;
 	  double itfomtRealSpan;
 }itfomtRealFFT_data;

 extern void itf_itfomt_mode(uint8_t menu);
 extern void  itf_itfomt_runStop(int menu);
 extern void  itf_itfomt_RefPort(int menu);
 extern void itf_set_itfomt_freq(int64_t freq);
 extern void itf_set_itfomt_LevTrigger(float trigLev,bool swi,uint8_t mode);
 extern void itf_set_itfomt_AverTimes(float averTimes);
 extern void itf_set_itfomt_Ref(float level1,float level2);
 extern	void itf_itfomt_set_bw(uint64_t bw);
 extern void  itf_get_realtime_value(itfmotRealTimeRefresh *realtime);
 /**********************************************************
  *
  *
  *
  **********************************************************/
extern bool itfGetItfomtFFTdata(float * fft_dataA, float * fft_dataB,uint16_t data_len);
extern itfomtRealFFT_data *itf_itfomt_set_basicSpec(float reflev1,float reflev2,	int64_t  centerFreq, int64_t SpanFreq);
extern void ift_itfomt_getDifPhaseLev(int now_SrcPoint,itfmotRealTimeRefresh *param);
extern uint64_t itf_itfomt_set_rbw(uint64_t rbw, bool is_manual);
extern void itf_itfomt_set_Trigger(float trigger_LevA,float trigger_LevB, bool triggerA,bool triggerB,uint8_t mode);
#endif
