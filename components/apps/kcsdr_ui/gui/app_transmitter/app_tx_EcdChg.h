#ifndef APP_TX_ECDCHG_H_
#define APP_TX_ECDCHG_H_
extern int txEncodeUpAddCommon(void * param);
extern int txEncodeUpSubCommon(void * param);
extern void txEncodeUpCommonInit(void);
extern void txEcdUpCommonClearStyle(void);
extern uint8_t txEcdGetSelID(void);
extern void txLeaveReturnSetSelID(uint8_t setID);

extern void txFreqEcdEnterInit(void);
extern void txAmpEcdEnterInit(void);
extern void txAmpTrigEcdEnterInit(void);
extern void txAmpTrigModeEcdEnterInit(void);
extern void txAmpTrigModeAutoProgEcdEnterInit(void);
extern void txAmpTrigModeAutoWpmEcdEnterInit(void);
extern void txPortEcdEnterInit(void);
extern void txModuONOFFEcdEnterInit(void);
extern void txModuTrigEcdEnterInit(void);
extern void txModuTrigModeEcdEnterInit(void);
extern void txModuTrigModeAutoProgEcdEnterInit(void);
extern void txModuTrigModeAutoWpmEcdEnterInit(void);
extern void txModuModeEcdEnterInit(void);
extern void txModuSignalEcdEnterInit(void);
extern void txModuSignalTypeEcdEnterInit(void);
extern void txModuAmFreqEcdEnterInit(void);
extern void txModuAmDepthEcdEnterInit(void);
extern void txModuAmDutyEcdEnterInit(void);
extern void txModuFmFreqEcdEnterInit(void);
extern void txModuFmDevEcdEnterInit(void);
extern void txModuFmDutyEcdEnterInit(void);
extern void txModuPmFreqEcdEnterInit(void);
extern void txModuPmDevEcdEnterInit(void);
extern void txModuPmDutyEcdEnterInit(void);
//other file
extern void txEcdModuSetInitChange(uint8_t ID,bool isOld);
#endif
