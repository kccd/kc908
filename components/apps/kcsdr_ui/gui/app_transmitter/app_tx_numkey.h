#ifndef APP_TX_NUMKEY_H
#define APP_TX_NUMKEY_H

//extern int txFreqSet_enter(void * param);
extern int txEcdFreqSel(void * param);
extern int txEcdAmpSel(void * param);
extern int txEcdAmpTrigSel(void * param);
extern int txEcdAmpTrigModeSel(void * param);
extern int txEcdAmpTrigModeAutoProgSel(void * param);
extern int txEcdAmpTrigModeAutoWpmSel(void * param);
extern int txEcdPortSel(void * param);
extern int txEcdModuONOFFSel(void * param);
extern int txEcdModuTrigSel(void * param);
extern int txEcdModuTrigModeSel(void * param);
extern int txEcdModuTrigModeAutoProgSel(void * param);
extern int txEcdModuTrigModeAutoWpmSel(void * param);
extern int txEcdModuModeSel(void * param);
extern int txEcdModuSignalSel(void * param);
extern int txEcdModuSignalTypeSel(void * param);
extern int txEcdModuAMFreqSel(void * param);
extern int txEcdModuAMDepthSel(void * param);
extern int txEcdModuAMDutySel(void * param);
extern int txEcdModuFMFreqSel(void * param);
extern int txEcdModuFMDevSel(void * param);
extern int txEcdModuFMDutySel(void * param);
extern int txEcdModuPMFreqSel(void * param);
extern int txEcdModuPMDevSel(void * param);
extern int txEcdModuPMDutySel(void * param);
//other file
extern int txAmpTrigMode_enter(void * param);
extern int txAmpTrigModeAutoProg_enter(void * param);
extern int txIfTrigModeAutoMenuButton(void * param);

//extern int tx_ModuMenu(void * param);
extern int txModuONOFF_enter(void * param);
extern int txModuTrig_enter(void * param);
extern int txModuTrigMode_enter(void * param);
extern int txModuTrigModeAutoProg_enter(void * param);
extern int txModuTrigModeAutoMenuButton(void * param);
extern int txModuMode_enter(void * param);
extern int txModuSignal_enter(void * param);
extern int txModuSignalType_enter(void * param);

extern int txModuAmMenuExit(void * param);
extern int txModuFmMenuExit(void * param);
extern int txModuPmMenuExit(void * param);
#endif
