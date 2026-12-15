#include "app_tx_basic.h"
#include "app_tx_EcdChg.h"
#include "../common/statusBar.h"
tx_basic_str * tx_bsc = NULL;


static warnStr warn_Tx =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};
void TxOutMessage(char * txt,int beep_type)
{
	strfunc_statusBar.warn_on(&warn_Tx, txt);
	itf_beep_sound(beep_type);
}

void txStopFun(void)
{
	int enum_data=0;
	runstopfun(&enum_data);
	itf_tx_runStop(0);
}
void txModuFreqRefresh(int64_t freq)
{
	calculate_str((double)(freq)/1e6,6,tx_bsc->common_buf,tx_bsc->common_buf1,true);
	lv_label_set_text(tx_bsc->tx_Freq.num_txt,tx_bsc->common_buf);
	lv_label_set_text(tx_bsc->tx_Freq.obj_unit,tx_bsc->common_buf1);
	lv_obj_align(tx_bsc->tx_Freq.num_txt,tx_bsc->tx_Freq.num_bck ,LV_ALIGN_IN_LEFT_MID,9,0);
	lv_obj_align(tx_bsc->tx_Freq.obj_unit,tx_bsc->tx_Freq.num_txt ,LV_ALIGN_OUT_RIGHT_MID,2,0);
}
void txPortRefresh(uint8_t Port)
{
	itf_tx_setPort(Port);
	if(Port ==PORT1)
	{
		lv_label_set_text(tx_bsc->tx_Port.num_txt,"P1");
	}
	else
	{
		lv_label_set_text(tx_bsc->tx_Port.num_txt,"P2");
	}
	lv_obj_align(tx_bsc->tx_Port.num_txt,tx_bsc->tx_Port.num_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
}
void txAmpRefresh(float amp)
{
	snprintf(tx_bsc->common_buf,100,"%2.0f",amp);
	lv_label_set_text(tx_bsc->tx_Amp.num_txt,tx_bsc->common_buf);
	lv_label_set_text(tx_bsc->tx_Amp.obj_unit,"dBm");
	lv_obj_align(tx_bsc->tx_Amp.num_txt,tx_bsc->tx_Amp.num_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
}
void txAmpTrigObjRefresh(uint8_t mode)
{
	itf_tx_AmpTrig(mode);
	if(mode == 0)
	{
		snprintf(tx_bsc->common_buf,100,"%s",tx_lg_continue[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 1)//
	{
		snprintf(tx_bsc->common_buf,100,"%s",tx_lg_ptt[str_tx.en_lan][APP_TX_NM]);
	}
	else
	{
		snprintf(tx_bsc->common_buf,100,"%s",tx_lg_Pkey[str_tx.en_lan][APP_TX_NM]);
	}

	lv_label_set_text(tx_bsc->tx_AmpTrig.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_AmpTrig.num_txt,tx_bsc->tx_AmpTrig.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
}

void txAmpTrigKeyModeObjRefresh(uint8_t mode)
{
	itf_tx_AmpTrigKeyMode(mode);
	if(mode == 0)
	{
		snprintf(tx_bsc->common_buf,100,"%s",tx_lg_Manual[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 1)//
	{
		snprintf(tx_bsc->common_buf,100,"%s",tx_lg_Auto[str_tx.en_lan][APP_TX_NM]);
	}

	lv_label_set_text(tx_bsc->tx_AmpTrigKeyMode.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_AmpTrigKeyMode.num_txt,tx_bsc->tx_AmpTrigKeyMode.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
}

void txAmpTrigKeyAutoProgObjRefresh(uint8_t mode)
{
	itf_tx_AmpTrigKeyModeAutoProg(mode);
	if(mode == 0)
	{
		snprintf(tx_bsc->common_buf,100,"%s","LLRS");
	}
	else if(mode == 1)
	{
		snprintf(tx_bsc->common_buf,100,"%s","LSRL");
	}

	lv_label_set_text(tx_bsc->tx_AmpTrigKeyAutoProg.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_AmpTrigKeyAutoProg.num_txt,tx_bsc->tx_AmpTrigKeyAutoProg.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
}
void txAmpTrigKeyAutoWpmObjRefresh(uint8_t wpm)
{
	snprintf(tx_bsc->common_buf,100,"%d",wpm);
	lv_label_set_text(tx_bsc->tx_AmpTrigKeyAutoWpm.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_AmpTrigKeyAutoWpm.num_txt,tx_bsc->tx_AmpTrigKeyAutoWpm.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
}
void txModuOnOFFRefresh(uint8_t OnOff)
{
	itf_tx_ModuONOFF(OnOff);
	if(OnOff == 0)//关
	{
		lv_label_set_text(tx_bsc->tx_moduONOFF.num_txt,tx_lg_Off[str_tx.en_lan][APP_TX_NM]);
	}
	else//开
	{
		lv_label_set_text(tx_bsc->tx_moduONOFF.num_txt,tx_lg_On[str_tx.en_lan][APP_TX_NM]);
	}
	lv_obj_align(tx_bsc->tx_moduONOFF.num_txt,tx_bsc->tx_moduONOFF.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
}

void txModuTrigObjRefresh(uint8_t mode)
{
	itf_tx_ModuTrig(mode);
	if(mode == 0)
	{
		snprintf(tx_bsc->common_buf,100,"%s",tx_lg_continue[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 1)//
	{
		snprintf(tx_bsc->common_buf,100,"%s",tx_lg_ptt[str_tx.en_lan][APP_TX_NM]);
	}
	else
	{
		snprintf(tx_bsc->common_buf,100,"%s",tx_lg_Pkey[str_tx.en_lan][APP_TX_NM]);
	}

	lv_label_set_text(tx_bsc->tx_moduTrig.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_moduTrig.num_txt,tx_bsc->tx_moduTrig.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
}

void txModuTrigKeyModeObjRefresh(uint8_t mode)
{
	itf_tx_ModuTrigKeyMode(mode);
	if(mode == 0)
	{
		snprintf(tx_bsc->common_buf,100,"%s",tx_lg_Manual[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 1)//
	{
		snprintf(tx_bsc->common_buf,100,"%s",tx_lg_Auto[str_tx.en_lan][APP_TX_NM]);
	}

	lv_label_set_text(tx_bsc->tx_moduTrigKeyMode.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_moduTrigKeyMode.num_txt,tx_bsc->tx_moduTrigKeyMode.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
}

void txModuTrigKeyAutoProgObjRefresh(uint8_t mode)
{
	itf_tx_ModuTrigKeyModeAutoProg(mode);
	if(mode == 0)
	{
		snprintf(tx_bsc->common_buf,100,"%s","LLRS");
	}
	else if(mode == 1)
	{
		snprintf(tx_bsc->common_buf,100,"%s","LSRL");
	}

	lv_label_set_text(tx_bsc->tx_moduTrigKeyAutoProg.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_moduTrigKeyAutoProg.num_txt,tx_bsc->tx_moduTrigKeyAutoProg.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
}
void txModuTrigKeyAutoWpmObjRefresh(uint8_t wpm)
{
	snprintf(tx_bsc->common_buf,100,"%d",wpm);
	lv_label_set_text(tx_bsc->tx_moduTrigKeyAutoWpm.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_moduTrigKeyAutoWpm.num_txt,tx_bsc->tx_moduTrigKeyAutoWpm.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
}
void txModuModeRefresh(uint8_t mode)//0->AM 1->FM 2->PM 3->IQ
{
	itf_tx_ModuMode(mode);
	if(mode == 0)//
	{
		lv_label_set_text(tx_bsc->tx_moduMode.num_txt,tx_lg_AM[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 1)//
	{
		lv_label_set_text(tx_bsc->tx_moduMode.num_txt,tx_lg_FM[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 2)
	{
		lv_label_set_text(tx_bsc->tx_moduMode.num_txt,tx_lg_PM[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 3)
	{
		lv_label_set_text(tx_bsc->tx_moduMode.num_txt,tx_lg_IQ[str_tx.en_lan][APP_TX_NM]);
	}
//	else if(mode == 4)
//	{
//		lv_label_set_text(tx_bsc->tx_moduMode.num_txt,tx_lg_USB[str_tx.en_lan][APP_TX_NM]);
//	}
//	else if(mode == 5)
//	{
//		lv_label_set_text(tx_bsc->tx_moduMode.num_txt,tx_lg_LSB[str_tx.en_lan][APP_TX_NM]);
//	}
//	else if(mode == 6)
//	{
//		lv_label_set_text(tx_bsc->tx_moduMode.num_txt,tx_lg_IQ[str_tx.en_lan][APP_TX_NM]);
//	}
	lv_obj_align(tx_bsc->tx_moduMode.num_txt,tx_bsc->tx_moduMode.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
}

void txModuSignalSrouceModeRefresh(uint8_t mode)
{
	itf_tx_ModuSigSrc(mode);
	if(mode == 0)//
	{
		lv_label_set_text(tx_bsc->tx_moduSignal.num_txt,tx_lg_local[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 1)//
	{
		lv_label_set_text(tx_bsc->tx_moduSignal.num_txt,tx_lg_mic[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 2)
	{
		lv_label_set_text(tx_bsc->tx_moduSignal.num_txt,tx_lg_file[str_tx.en_lan][APP_TX_NM]);
	}
	lv_obj_align(tx_bsc->tx_moduSignal.num_txt,tx_bsc->tx_moduSignal.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
}

void txModuSignalSrouceTypeRefresh(uint8_t mode)
{
	itf_tx_ModuSigSrcType(mode);
	if(mode == 0)//
	{
		lv_label_set_text(tx_bsc->tx_moduSignalType.num_txt,tx_lg_micExt[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 1)//
	{
		lv_label_set_text(tx_bsc->tx_moduSignalType.num_txt,tx_lg_micLocal[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 2)
	{
		lv_label_set_text(tx_bsc->tx_moduSignalType.num_txt,tx_lg_sine[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 3)
	{
		lv_label_set_text(tx_bsc->tx_moduSignalType.num_txt,tx_lg_square[str_tx.en_lan][APP_TX_NM]);
	}
	else if(mode == 4)
	{
		lv_label_set_text(tx_bsc->tx_moduSignalType.num_txt,tx_lg_triangle[str_tx.en_lan][APP_TX_NM]);
	}
	lv_obj_align(tx_bsc->tx_moduSignalType.num_txt,tx_bsc->tx_moduSignalType.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
}

void txModuAmFreqRefresh(int64_t freq)
{
	calculate_str((double)(freq)/1e6,6,tx_bsc->common_buf,tx_bsc->common_buf1,true);
	lv_label_set_text(tx_bsc->tx_am.Am_Freq.num_txt,tx_bsc->common_buf);
	lv_label_set_text(tx_bsc->tx_am.Am_Freq.obj_unit,tx_bsc->common_buf1);
	lv_obj_align(tx_bsc->tx_am.Am_Freq.num_txt,tx_bsc->tx_am.Am_Freq.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_am.Am_Freq.obj_unit,tx_bsc->tx_am.Am_Freq.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
}
void txModuAmDepthRefresh(uint8_t depth)
{
	snprintf(tx_bsc->common_buf,300,"%d",depth);
	lv_label_set_text(tx_bsc->tx_am.Am_Depth.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_am.Am_Depth.num_txt,tx_bsc->tx_am.Am_Depth.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
}
void txModuAmDutyRefresh(uint8_t duty)
{
	snprintf(tx_bsc->common_buf,300,"%d",duty);
	lv_label_set_text(tx_bsc->tx_am.Am_Duty.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_am.Am_Duty.num_txt,tx_bsc->tx_am.Am_Duty.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
}
void txModuFmFreqRefresh(int64_t freq)
{
	calculate_str((double)(freq)/1e6,6,tx_bsc->common_buf,tx_bsc->common_buf1,true);
	lv_label_set_text(tx_bsc->tx_fm.Fm_Freq.num_txt,tx_bsc->common_buf);
	lv_label_set_text(tx_bsc->tx_fm.Fm_Freq.obj_unit,tx_bsc->common_buf1);
	lv_obj_align(tx_bsc->tx_fm.Fm_Freq.num_txt,tx_bsc->tx_fm.Fm_Freq.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_fm.Fm_Freq.obj_unit,tx_bsc->tx_fm.Fm_Freq.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
}
void txModuFmDeviationRefresh(int64_t dev)
{
	calculate_str((double)(dev)/1e6,6,tx_bsc->common_buf,tx_bsc->common_buf1,true);
	lv_label_set_text(tx_bsc->tx_fm.Fm_Deviation.num_txt,tx_bsc->common_buf);
	lv_label_set_text(tx_bsc->tx_fm.Fm_Deviation.obj_unit,tx_bsc->common_buf1);
	lv_obj_align(tx_bsc->tx_fm.Fm_Deviation.num_txt,tx_bsc->tx_fm.Fm_Deviation.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_fm.Fm_Deviation.obj_unit,tx_bsc->tx_fm.Fm_Deviation.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
}
void txModuFmDutyRefresh(uint8_t duty)
{
	snprintf(tx_bsc->common_buf,300,"%d",duty);
	lv_label_set_text(tx_bsc->tx_fm.Fm_Duty.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_fm.Fm_Duty.num_txt,tx_bsc->tx_fm.Fm_Duty.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
}
void txModuFmMsgRefresh(char * buf)
{
	lv_label_set_text(tx_bsc->tx_fm.Fm_DevMsg,buf);
}
void txModuPmFreqRefresh(int64_t freq)
{
	calculate_str((double)(freq)/1e6,6,tx_bsc->common_buf,tx_bsc->common_buf1,true);
	lv_label_set_text(tx_bsc->tx_pm.Pm_Freq.num_txt,tx_bsc->common_buf);
	lv_label_set_text(tx_bsc->tx_pm.Pm_Freq.obj_unit,tx_bsc->common_buf1);
	lv_obj_align(tx_bsc->tx_pm.Pm_Freq.num_txt,tx_bsc->tx_pm.Pm_Freq.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_pm.Pm_Freq.obj_unit,tx_bsc->tx_pm.Pm_Freq.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
}

void txModuPmDeviationRefresh(int16_t dev)
{
	snprintf(tx_bsc->common_buf,300,"%d",dev);
	lv_label_set_text(tx_bsc->tx_pm.Pm_Deviation.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_pm.Pm_Deviation.num_txt,tx_bsc->tx_pm.Pm_Deviation.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
}
void txModuPmDutyRefresh(uint8_t duty)
{
	snprintf(tx_bsc->common_buf,300,"%d",duty);
	lv_label_set_text(tx_bsc->tx_pm.Pm_Duty.num_txt,tx_bsc->common_buf);
	lv_obj_align(tx_bsc->tx_pm.Pm_Duty.num_txt,tx_bsc->tx_pm.Pm_Duty.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
}
void txModuPmMsgRefresh(char * buf)
{
	lv_label_set_text(tx_bsc->tx_pm.Pm_DevMsg,buf);
}

void tx_bsc_init(void)
{
	itf_tx_setUsedMode(0);//set is tx UI Mode
	tx_display_init();
	tx_dis_refresh();
	txEncodeUpCommonInit();
}


void tx_bsc_exit(void)
{
	tx_display_exit();
}
