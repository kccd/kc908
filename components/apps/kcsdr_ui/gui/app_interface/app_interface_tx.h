#ifndef APP_INTERFACE_TX_H
#define APP_INTERFACE_TX_H
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "../app_config/app_config.h"
//#include "../app_source/app_source.h"
extern void itf_tx_setUsedMode(uint8_t mode);
extern void itf_tx_setPort(uint8_t port);
extern void itf_tx_runStop(uint8_t runStop);
extern void itf_tx_setFreq(int64_t freqvalue);
extern void itf_tx_setAmp(float amp);
extern void itf_tx_AmpTrig(uint8_t mode);
extern void itf_tx_AmpTrigKeyMode(uint8_t mode);
extern void itf_tx_AmpTrigKeyModeAutoProg(uint8_t mode);
extern void itf_tx_AmpTrigKeyModeAutoWpm(uint8_t speed);
extern void itf_tx_ModuONOFF(uint8_t ONOFF);
extern void itf_tx_ModuTrig(uint8_t mode);
extern void itf_tx_ModuTrigKeyMode(uint8_t mode);
extern void itf_tx_ModuTrigKeyModeAutoProg(uint8_t mode);
extern void itf_tx_ModuTrigKeyModeAutoWpm(uint8_t speed);
extern void itf_tx_ModuMode(uint8_t mode);
extern void itf_tx_ModuSigSrc(uint8_t mode);
extern void itf_tx_ModuSigSrcType(uint8_t mode);
extern void itf_tx_setAmFreq(int64_t freqvalue);
extern void itf_tx_setAmDepth(uint8_t depth);
extern void itf_tx_setAmDuty(uint8_t Duty);
extern void itf_tx_setFmFreq(int64_t freqvalue);
extern void itf_tx_setFmDev(int64_t devValue);
extern void itf_tx_setFmDuty(uint8_t Duty);
extern void itf_tx_setPmFreq(int64_t freqvalue);
extern void itf_tx_setPmDev(int64_t devValue);
extern void itf_tx_setPmDuty(uint8_t Duty);
extern bool itf_tx_load_wav_file(char * path,char * status,uint8_t status_en);
#endif
