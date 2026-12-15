#ifndef APP_INTERFACE_SOURCE_H
#define APP_INTERFACE_SOURCE_H
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "../app_source/app_source.h"
extern void itf_set_src_enter(bool status);
 extern  void itf_set_src_freq(double freqvalue);
 extern  void  itf_set_src_amp(float Ampvalue);
 extern  void  itf_src_runStop(int menu);
 extern  void  itf_src_SwitchPort(uint8_t menu);
 extern  void  itf_src_SetModulation(uint8_t modu);
 extern  void  itf_src_SetAmFreq(float AmFreq);
 extern  void  itf_src_SetAmDepth(uint8_t AmDepth);
 extern  float  itf_src_SetFmFreq(float FmFreq);
 extern  void  itf_src_SetFmDeviation(float FmDeviation);
 extern  uint32_t  itf_src_SetPmFreq(float PmFreq);
 extern  void  itf_src_SetPmDeviation(uint32_t PmDeviation);
 extern  void itf_src_setModSigFrom(uint8_t mode);
 extern  bool itf_get_current_lev(uint8_t port ,uint64_t freq, int8_t *max, int8_t *linear);
// extern  uint8_t itf_iq_rd_load_strat(char * path);
 extern     uint8_t itf_iq_rd_load_strat(char * path,float start_time,float stop_time);
 extern   int8_t itf_Get_iq_rd_load_progress(void);
 extern  int8_t itf_iq_rd_load_progress_rate(void);
 extern   int8_t itf_iq_rd_send_progress(void);
 extern   bool itf_get_load_flag(void);
 extern  void itf_iq_rd_mode(uint8_t mode);
 extern     void itf_iq_rd_mode_iqOrInverted(uint8_t mode);
#endif
