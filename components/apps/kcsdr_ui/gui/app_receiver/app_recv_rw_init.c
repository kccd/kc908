#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"
#include <stdio.h>
#include <stdbool.h>
apprecvSaveValue_t * recvChanPar_ptr[1000];
extern uint8_t AFVol;
extern bool recvMute_Mode;
extern bool recvMute_Mode_status_temp;
extern uint8_t dpx_colorline_onoff;
extern uint8_t dpx_peakline_onoff;
extern uint16_t dpx_color_index;
extern uint16_t dpx_color_width;
extern uint16_t dpx_diff;
extern uint8_t dpx_onoff;
extern const apprecvSaveValue_t recvStrDefaultPara;
static void recvSave_param(FILE *tp);

static void recvWriteParam(char *chanName,char * description,FILE *tp,apprecvSaveValue_t *RecvSave)
{
	fprintf(tp,"[%s%s]=%s;\n",chanName,"DATA_NAME",description);

	if(strcmp(RecvSave->data_ID , recvStrDefaultPara.data_ID) != 0)
	fprintf(tp,"[%s%s]=%s;\n",chanName,"DATA_ID",RecvSave->data_ID);

	if(RecvSave->input_port != recvStrDefaultPara.input_port)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"INPUT_PORT",RecvSave->input_port);

	if(RecvSave->levUnit_mode != recvStrDefaultPara.levUnit_mode)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"LEVUNIT_MODE",RecvSave->levUnit_mode);

	if(RecvSave->modulevUnit_mode != recvStrDefaultPara.modulevUnit_mode)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"MODULEVUNIT_MODE",RecvSave->modulevUnit_mode);

	if(RecvSave->LevOffset != recvStrDefaultPara.LevOffset)
	fprintf(tp,"[%s%s]=%.2f;\n",chanName,"LEVOFFSET",RecvSave->LevOffset);

	if(RecvSave->LevOffset_step != recvStrDefaultPara.LevOffset_step)
	fprintf(tp,"[%s%s]=%.2f;\n",chanName,"LEVOFFSET_STEP",RecvSave->LevOffset_step);

	if((int64_t)(RecvSave->center * 1e6) != (int64_t)(recvStrDefaultPara.center * 1e6))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"CENTER",RecvSave->center);

	if((int64_t)(RecvSave->center_step * 1e6) != (int64_t)(recvStrDefaultPara.center_step * 1e6))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"CENTER_STEP",RecvSave->center_step);//17,//center_step_mode

	if((int64_t)(RecvSave->center_custom * 1e6) != (int64_t)(recvStrDefaultPara.center_custom * 1e6))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"CENTER_CUSTOM",RecvSave->center_custom);//17,//center_step_mode

	if(RecvSave->center_step_mode != recvStrDefaultPara.center_step_mode)
	fprintf(tp,"[%s%s]=%2d;\n",chanName,"CENTER_STEP_MODE",RecvSave->center_step_mode);//

	if((int)(RecvSave->antGain * 100) != (int)(recvStrDefaultPara.antGain * 100))
	fprintf(tp,"[%s%s]=%.2f;\n",chanName,"ANT_GAIN",RecvSave->antGain);

	if((int)(RecvSave->antGain_step * 100) != (int)(recvStrDefaultPara.antGain_step * 100))
	fprintf(tp,"[%s%s]=%.2f;\n",chanName,"ANT_GAIN_STEP",RecvSave->antGain_step);

//	if(RecvSave->style != recvStrDefaultPara.style)
//	fprintf(tp,"[%s%s]=%1d;\n",chanName,"STYLE",RecvSave->style);

	if(RecvSave->Amp_manual_byRef != recvStrDefaultPara.Amp_manual_byRef)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"AMP_MANUAL_BYREF",RecvSave->Amp_manual_byRef);

//if(RecvSave->Amp_manual_byRef == true)
//{
	if(RecvSave->Amp_byRef != recvStrDefaultPara.Amp_byRef)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"AMP_BYREF",RecvSave->Amp_byRef);
//}

	if(RecvSave->Amp_byRef_manual != recvStrDefaultPara.Amp_byRef_manual)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"AMP_BYREF_MANUAL",RecvSave->Amp_byRef_manual);

	if(RecvSave->Amp_manual_byAlc != recvStrDefaultPara.Amp_manual_byAlc)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"AMP_MANUAL_BYALC",RecvSave->Amp_manual_byAlc);

//if(RecvSave->Amp_manual_byAlc == true)
//{
	if(RecvSave->Amp_byAlc != recvStrDefaultPara.Amp_byAlc)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"AMP_BYALC",RecvSave->Amp_byAlc);

	if(RecvSave->Amp_byAlc_manual != recvStrDefaultPara.Amp_byAlc_manual)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"AMP_BYALC_MANUAL",RecvSave->Amp_byAlc_manual);

	if(RecvSave->Amp_chg_status_alc != recvStrDefaultPara.Amp_chg_status_alc)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"AMP_CHG_STATUS_ALC",RecvSave->Amp_chg_status_alc);

	if(RecvSave->Amp_chg_status_ref != recvStrDefaultPara.Amp_chg_status_ref)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"AMP_CHG_STATUS_REF",RecvSave->Amp_chg_status_ref);

	if(RecvSave->amp_auto_value_alc != recvStrDefaultPara.amp_auto_value_alc)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"AMP_AUTO_VALUE_ALC",RecvSave->amp_auto_value_alc);

	if(RecvSave->amp_manual_value_alc != recvStrDefaultPara.amp_manual_value_alc)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"AMP_MANUAL_VALUE_ALC",RecvSave->amp_manual_value_alc);

	if(RecvSave->amp_manual_flag_alc != recvStrDefaultPara.amp_manual_flag_alc)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"AMP_MANUAL_FLAG_ALC",RecvSave->amp_manual_flag_alc);

	if(RecvSave->amp_auto_value_ref != recvStrDefaultPara.amp_auto_value_ref)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"AMP_AUTO_VALUE_REF",RecvSave->amp_auto_value_ref);

	if(RecvSave->amp_manual_value_ref != recvStrDefaultPara.amp_manual_value_ref)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"AMP_MANUAL_VALUE_REF",RecvSave->amp_manual_value_ref);

	if(RecvSave->amp_manual_flag_ref != recvStrDefaultPara.amp_manual_flag_ref)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"AMP_MANUAL_FLAG_REF",RecvSave->amp_manual_flag_ref);
//}

//if(RecvSave->Att_manual_byRef == true)
//{
	if((int)(RecvSave->Att_byRef * 100) != (int)(recvStrDefaultPara.Att_byRef * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"ATT_BYREF",RecvSave->Att_byRef);

	if((int)(RecvSave->Att_byRef_manual * 100) != (int)(recvStrDefaultPara.Att_byRef_manual * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"ATT_BYREF_MANUAL",RecvSave->Att_byRef_manual);
//}

	if(RecvSave->Att_manual_byRef != recvStrDefaultPara.Att_manual_byRef)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"ATT_MANUAL_BYREF",RecvSave->Att_manual_byRef);

//if(RecvSave->Att_manual_byAlc == true)
//{
	if((int)(RecvSave->Att_byAlc * 100) != (int)(recvStrDefaultPara.Att_byAlc * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"ATT_BYALC",RecvSave->Att_byAlc);

	if((int)(RecvSave->Att_byAlc_manual * 100) != (int)(recvStrDefaultPara.Att_byAlc_manual * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"ATT_BYALC_MANUAL",RecvSave->Att_byAlc_manual);
//}

	if(RecvSave->Att_manual_byAlc != recvStrDefaultPara.Att_manual_byAlc)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"ATT_MANUAL_BYALC",RecvSave->Att_manual_byAlc);

	if((int)(RecvSave->RefLev * 100) != (int)(recvStrDefaultPara.RefLev * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"REFLEV",RecvSave->RefLev);

	if((int)(RecvSave->RefLev_step * 100) != (int)(recvStrDefaultPara.RefLev_step * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"REFLEV_STEP",RecvSave->RefLev_step);

	if((int)(RecvSave->Ref_scale * 100) != (int)(recvStrDefaultPara.Ref_scale * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"REF_SCALE",RecvSave->Ref_scale);

	if((int)(RecvSave->Ref_scale_step * 100) != (int)(recvStrDefaultPara.Ref_scale_step * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"REF_SCALE_STEP",RecvSave->Ref_scale_step);



//if(RecvSave->RBW_manual == true)
//{
	if((int64_t)(RecvSave->rbw * 1e3) != (int64_t)(recvStrDefaultPara.rbw * 1e3))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"RBW",RecvSave->rbw);
//}

	if((int64_t)(RecvSave->rbw_step * 1e3) != (int64_t)(recvStrDefaultPara.rbw_step * 1e3))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"RBW_STEP",RecvSave->rbw_step);


	if((int64_t)(RecvSave->span * 1e6) != (int64_t)(recvStrDefaultPara.span * 1e6))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"SPAN",RecvSave->span);

	if((int64_t)(RecvSave->span_step * 1e6) != (int64_t)(recvStrDefaultPara.span_step * 1e6))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"SPAN_STEP",RecvSave->span_step);

	if(RecvSave->RBW_manual != recvStrDefaultPara.RBW_manual)
	{
		if(RecvSave->RBW_manual == true)
			fprintf(tp,"[%s%s]=1;\n",chanName,"RBW_MANUAL");
		else
			fprintf(tp,"[%s%s]=0;\n",chanName,"RBW_MANUAL");
	}

	if(RecvSave->demod_mode != recvStrDefaultPara.demod_mode)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"DEMOD_MODE",RecvSave->demod_mode);

	if(RecvSave->demod_mode_temp != recvStrDefaultPara.demod_mode_temp)
		fprintf(tp,"[%s%s]=%d;\n",chanName,"DEMOD_MODE_TEMP",RecvSave->demod_mode_temp);

	if(RecvSave->demod_mode_onoff != recvStrDefaultPara.demod_mode_onoff)
			fprintf(tp,"[%s%s]=%d;\n",chanName,"DEMOD_MODE_ONOFF",RecvSave->demod_mode_onoff);

	if(RecvSave->demod_mode_analog != recvStrDefaultPara.demod_mode_analog)
		fprintf(tp,"[%s%s]=%d;\n",chanName,"DEMOD_MODE_ANALOG",RecvSave->demod_mode_analog);


	if(RecvSave->det_mode != recvStrDefaultPara.det_mode)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"DET_MODE",RecvSave->det_mode);

	if(RecvSave->lev_det_mode != recvStrDefaultPara.lev_det_mode)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"LEV_DET_MODE",RecvSave->lev_det_mode);



	if((int64_t)(RecvSave->demodbw * 1e3) != (int64_t)(recvStrDefaultPara.demodbw * 1e3))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"DEMODBW",RecvSave->demodbw);

	if((int64_t)(RecvSave->demodbw_step * 1e3) != (int64_t)(recvStrDefaultPara.demodbw_step * 1e3))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"DEMODBW_STEP",RecvSave->demodbw_step);

	if((int64_t)(RecvSave->demodbw_old * 1e3) != (int64_t)(recvStrDefaultPara.demodbw_old * 1e3))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"DEMODBW_OLD",RecvSave->demodbw_old);

	if((int64_t)(RecvSave->demodbw_custom * 1e3) != (int64_t)(recvStrDefaultPara.demodbw_custom * 1e3))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"DEMODBW_CUSTOM",RecvSave->demodbw_custom);

	if(RecvSave->demod_status!= recvStrDefaultPara.demod_status)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"DEMOD_STATUS",RecvSave->demod_status);

	if(RecvSave->demodbw_mode != recvStrDefaultPara.demodbw_mode)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"DEMODBW_MODE",RecvSave->demodbw_mode);

	if(RecvSave->demodbw_dis_mode != recvStrDefaultPara.demodbw_dis_mode)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"DEMODBW_DIS_MODE",RecvSave->demodbw_dis_mode);


	if(RecvSave->agc_mode_flag != recvStrDefaultPara.agc_mode_flag)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"AGC_MODE_FLAG",RecvSave->agc_mode_flag);

	if(RecvSave->vad_mode_flag != recvStrDefaultPara.vad_mode_flag)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"VAD_MODE_FLAG",RecvSave->vad_mode_flag);

	if(RecvSave->AFHPF_mode_flag != recvStrDefaultPara.AFHPF_mode_flag)
		fprintf(tp,"[%s%s]=%1d;\n",chanName,"AFHPF_MODE_FLAG",RecvSave->AFHPF_mode_flag);

	if(RecvSave->AFbw_mode != recvStrDefaultPara.AFbw_mode)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"AFBW_MODE",RecvSave->AFbw_mode);

	if((int64_t)(RecvSave->AFbw * 1e3) != (int64_t)(recvStrDefaultPara.AFbw * 1e3))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"AFBW",RecvSave->AFbw);

	if((int64_t)(RecvSave->AFbw_step * 1e3) != (int64_t)(recvStrDefaultPara.AFbw_step * 1e3))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"AFBW_STEP",RecvSave->AFbw_step);

	if((int64_t)(RecvSave->AFbw_custom * 1e3) != (int64_t)(recvStrDefaultPara.AFbw_custom * 1e3))
	fprintf(tp,"[%s%s]=%lf;\n",chanName,"AFBW_CUSTOM",RecvSave->AFbw_custom);

	if((int)(RecvSave->levsql * 100) != (int)(recvStrDefaultPara.levsql * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"LEVSQL",RecvSave->levsql);

	if((int)(RecvSave->levsql_step * 100) != (int)(recvStrDefaultPara.levsql_step * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"LEVSQL_STEP",RecvSave->levsql_step);

	if(RecvSave->levsql_flag != recvStrDefaultPara.levsql_flag)
	{
		if(RecvSave->levsql_flag == true)
			fprintf(tp,"[%s%s]=1;\n",chanName,"LEVSQL_FLAG");
		else
			fprintf(tp,"[%s%s]=0;\n",chanName,"LEVSQL_FLAG");
	}

	if(RecvSave->soundsql != recvStrDefaultPara.soundsql)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"SOUNDSQL",RecvSave->soundsql);

	if(RecvSave->soundsql_step != recvStrDefaultPara.soundsql_step)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"SOUNDSQL_STEP",RecvSave->soundsql_step);

	if(RecvSave->soundsql_flag != recvStrDefaultPara.soundsql_flag)
	{
		if(RecvSave->soundsql_flag == true)
			fprintf(tp,"[%s%s]=1;\n",chanName,"SOUNDSQL_FLAG");
		else
			fprintf(tp,"[%s%s]=0;\n",chanName,"SOUNDSQL_FLAG");
	}

	if((int)(RecvSave->ctdtsql_ct * 100) != (int)(recvStrDefaultPara.ctdtsql_ct * 100))
	fprintf(tp,"[%s%s]=%.1f;\n",chanName,"CTDTSQL_CT",RecvSave->ctdtsql_ct);

	if((int)(RecvSave->ctdtsql_ct_step * 100) != (int)(recvStrDefaultPara.ctdtsql_ct_step * 100))
	fprintf(tp,"[%s%s]=%.1f;\n",chanName,"CTDTSQL_CT_STEP",RecvSave->ctdtsql_ct_step);


	if(RecvSave->ctsql_phase != recvStrDefaultPara.ctsql_phase)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"CTSQL_PHASE",RecvSave->ctsql_phase);

	if(RecvSave->ctdtsql_dt != recvStrDefaultPara.ctdtsql_dt)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"CTDTSQL_DT",RecvSave->ctdtsql_dt);

	if(RecvSave->ctdtsql_dt_step != recvStrDefaultPara.ctdtsql_dt_step)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"CTDTSQL_DT_STEP",RecvSave->ctdtsql_dt_step);

	if(RecvSave->dtsqlinv_flag != recvStrDefaultPara.dtsqlinv_flag)
	{
		fprintf(tp,"[%s%s]=%d;\n",chanName,"DTSQLINV_FLAG",RecvSave->dtsqlinv_flag);

	}

	if(RecvSave->ctdtsql_mode != recvStrDefaultPara.ctdtsql_mode)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"CTDTSQL_MODE",RecvSave->ctdtsql_mode);



	if((int)(RecvSave->tone * 100) != (int)(recvStrDefaultPara.tone * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"TONE",RecvSave->tone);

	if((int)(RecvSave->tone_step * 100) != (int)(recvStrDefaultPara.tone_step * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"TONE_STEP",RecvSave->tone_step);

	if(RecvSave->tone_flag != recvStrDefaultPara.tone_flag)
	{
		if(RecvSave->tone_flag == true)
			fprintf(tp,"[%s%s]=1;\n",chanName,"TONE_FLAG");
		else
			fprintf(tp,"[%s%s]=0;\n",chanName,"TONE_FLAG");
	}

	if(RecvSave->dpx_default_color != recvStrDefaultPara.dpx_default_color)
	fprintf(tp,"[%s%s]=%2d;\n",chanName,"DPX_DEFAULT_COLOR",RecvSave->dpx_default_color);

	if(RecvSave->default_color != recvStrDefaultPara.default_color)
	fprintf(tp,"[%s%s]=%2d;\n",chanName,"DEFAULT_COLOR",RecvSave->default_color);

	if((int)(RecvSave->wf_div * 100) != (int)(recvStrDefaultPara.wf_div * 100))
	fprintf(tp,"[%s%s]=%f;\n",chanName,"WF_DIV",RecvSave->wf_div);



//if(RecvSave->IFGain_manual_byRef == true)
//{
	if(RecvSave->IFGain_byRef != recvStrDefaultPara.IFGain_byRef)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"IFGAIN_BYREF",RecvSave->IFGain_byRef);

	if(RecvSave->IFGain_byRef_manual != recvStrDefaultPara.IFGain_byRef_manual)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"IFGAIN_BYREF_MANUAL",RecvSave->IFGain_byRef_manual);

//}

	if(RecvSave->IFGain_manual_byRef != recvStrDefaultPara.IFGain_manual_byRef)
	{
		if(RecvSave->IFGain_manual_byRef == true)
			fprintf(tp,"[%s%s]=1;\n",chanName,"IF_GAIN_MANUAL_BYREF");
		else
			fprintf(tp,"[%s%s]=0;\n",chanName,"IF_GAIN_MANUAL_BYREF");
	}
//if(RecvSave->IFGain_manual_byAlc == true)
//{
	if(RecvSave->IFGain_byAlc != recvStrDefaultPara.IFGain_byAlc)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"IFGAIN_BYALC",RecvSave->IFGain_byAlc);

	if(RecvSave->IFGain_byAlc_manual != recvStrDefaultPara.IFGain_byAlc_manual)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"IFGAIN_BYALC_MANUAL",RecvSave->IFGain_byAlc_manual);
//}

	if(RecvSave->IFGain_manual_byAlc != recvStrDefaultPara.IFGain_manual_byAlc)
	{
		if(RecvSave->IFGain_manual_byAlc == true)
			fprintf(tp,"[%s%s]=1;\n",chanName,"IFGAIN_MANUAL_BYALC");
		else
			fprintf(tp,"[%s%s]=0;\n",chanName,"IFGAIN_MANUAL_BYALC");
	}

	if(RecvSave->Hyteresis_Gain != recvStrDefaultPara.Hyteresis_Gain)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"HYTERESIS_GAIN",RecvSave->Hyteresis_Gain);//HYTERESIS_GAIN

//	if(RecvSave->use_ref_or_alc != recvStrDefaultPara.use_ref_or_alc)
//	fprintf(tp,"[%s%s]=%d;\n",chanName,"USE_REF_OR_ALC",RecvSave->use_ref_or_alc);//use_ref_or_alc

	if(RecvSave->gain_limit_onoff != recvStrDefaultPara.gain_limit_onoff)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"GAIN_LIMIT_ONOFF",RecvSave->gain_limit_onoff);

	if(RecvSave->gain_limit_att != recvStrDefaultPara.gain_limit_att)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"GAIN_LIMIT_ATT",RecvSave->gain_limit_att);

	if(RecvSave->gain_limit_amp != recvStrDefaultPara.gain_limit_amp)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"GAIN_LIMIT_AMP",RecvSave->gain_limit_amp);

	if(RecvSave->gain_limit_ifgain != recvStrDefaultPara.gain_limit_ifgain)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"GAIN_LIMIT_IFGAIN",RecvSave->gain_limit_ifgain);

	if(RecvSave->mrk_step_by_normal != recvStrDefaultPara.mrk_step_by_normal)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"MRK_STEP_BY_NORMAL",RecvSave->mrk_step_by_normal);

	if(RecvSave->mrk_step != recvStrDefaultPara.mrk_step)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"MRK_STEP",RecvSave->mrk_step);

	if(RecvSave->mrk_step_freq != recvStrDefaultPara.mrk_step_freq)
	fprintf(tp,"[%s%s]=%f;\n",chanName,"MRK_STEP_FREQ",RecvSave->mrk_step_freq);

	if(RecvSave->mrk_OnOff_flag[0] != recvStrDefaultPara.mrk_OnOff_flag[0])
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"M1_FLAG",RecvSave->mrk_OnOff_flag[0]);

	if(RecvSave->mrk_OnOff_flag[1] != recvStrDefaultPara.mrk_OnOff_flag[1])
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"M2_FLAG",RecvSave->mrk_OnOff_flag[1]);

	if(RecvSave->mrk_OnOff_flag[2] != recvStrDefaultPara.mrk_OnOff_flag[2])
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"M3_FLAG",RecvSave->mrk_OnOff_flag[2]);

	if(RecvSave->mrk_OnOff_flag[3] != recvStrDefaultPara.mrk_OnOff_flag[3])
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"M4_FLAG",RecvSave->mrk_OnOff_flag[3]);


	if(RecvSave->mrkAutoOnOff_SAVE[0] != recvStrDefaultPara.mrkAutoOnOff_SAVE[0])
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"M1_AUTO_FLAG",RecvSave->mrkAutoOnOff_SAVE[0]);

	if(RecvSave->mrkAutoOnOff_SAVE[1] != recvStrDefaultPara.mrkAutoOnOff_SAVE[1])
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"M2_AUTO_FLAG",RecvSave->mrkAutoOnOff_SAVE[1]);

	if(RecvSave->mrkAutoOnOff_SAVE[2] != recvStrDefaultPara.mrkAutoOnOff_SAVE[2])
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"M3_AUTO_FLAG",RecvSave->mrkAutoOnOff_SAVE[2]);

	if(RecvSave->mrkAutoOnOff_SAVE[3] != recvStrDefaultPara.mrkAutoOnOff_SAVE[3])
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"M4_AUTO_FLAG",RecvSave->mrkAutoOnOff_SAVE[3]);


	if(RecvSave->mrk_x[0] != recvStrDefaultPara.mrk_x[0])
	fprintf(tp,"[%s%s]=%d;\n",chanName,"M1_POS_X",RecvSave->mrk_x[0]);

	if(RecvSave->mrk_x[1] != recvStrDefaultPara.mrk_x[1])
	fprintf(tp,"[%s%s]=%d;\n",chanName,"M2_POS_X",RecvSave->mrk_x[1]);

	if(RecvSave->mrk_x[2] != recvStrDefaultPara.mrk_x[2])
	fprintf(tp,"[%s%s]=%d;\n",chanName,"M3_POS_X",RecvSave->mrk_x[2]);

	if(RecvSave->mrk_x[3] != recvStrDefaultPara.mrk_x[3])
	fprintf(tp,"[%s%s]=%d;\n",chanName,"M4_POS_X",RecvSave->mrk_x[3]);

	if(RecvSave->mrk_trace_type[0] != recvStrDefaultPara.mrk_trace_type[0])
	fprintf(tp,"[%s%s]=%d;\n",chanName,"M1_TRACE_TYPE",RecvSave->mrk_trace_type[0]);

	if(RecvSave->mrk_trace_type[1] != recvStrDefaultPara.mrk_trace_type[1])
	fprintf(tp,"[%s%s]=%d;\n",chanName,"M2_TRACE_TYPE",RecvSave->mrk_trace_type[1]);

	if(RecvSave->mrk_trace_type[2] != recvStrDefaultPara.mrk_trace_type[2])
	fprintf(tp,"[%s%s]=%d;\n",chanName,"M3_TRACE_TYPE",RecvSave->mrk_trace_type[2]);

	if(RecvSave->mrk_trace_type[3] != recvStrDefaultPara.mrk_trace_type[3])
	fprintf(tp,"[%s%s]=%d;\n",chanName,"M4_TRACE_TYPE",RecvSave->mrk_trace_type[3]);

	if(RecvSave->mrk_delta_ref != recvStrDefaultPara.mrk_delta_ref)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"MRK_DELTA_REF",RecvSave->mrk_delta_ref);


	if(RecvSave->mrk_demod_round_onoff != recvStrDefaultPara.mrk_demod_round_onoff)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"MRK_DEMOD_ROUND_ONOFF",RecvSave->mrk_demod_round_onoff);

	if(RecvSave->mrk_demod_round_start != recvStrDefaultPara.mrk_demod_round_start)
	fprintf(tp,"[%s%s]=%f;\n",chanName,"MRK_DEMOD_ROUND_START",RecvSave->mrk_demod_round_start);

	if(RecvSave->mrk_demod_round_space != recvStrDefaultPara.mrk_demod_round_space)
	fprintf(tp,"[%s%s]=%f;\n",chanName,"MRK_DEMOD_ROUND_SPACE",RecvSave->mrk_demod_round_space);


	if(RecvSave->trace_onoff[0] != recvStrDefaultPara.trace_onoff[0])
	fprintf(tp,"[%s%s]=%d;\n",chanName,"TRACE1_ONOFF",RecvSave->trace_onoff[0]);

	if(RecvSave->trace_onoff[1] != recvStrDefaultPara.trace_onoff[1])
	fprintf(tp,"[%s%s]=%d;\n",chanName,"TRACE2_ONOFF",RecvSave->trace_onoff[1]);

	if(RecvSave->trace_onoff[2] != recvStrDefaultPara.trace_onoff[2])
	fprintf(tp,"[%s%s]=%d;\n",chanName,"TRACE3_ONOFF",RecvSave->trace_onoff[2]);

	if(RecvSave->trace_type != recvStrDefaultPara.trace_type)
	fprintf(tp,"[%s%s]=%1d;\n",chanName,"TRACE_TYPE",RecvSave->trace_type);

	if(RecvSave->cwTone != recvStrDefaultPara.cwTone)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"CWTONE",RecvSave->cwTone);

	if(RecvSave->cwTone_step != recvStrDefaultPara.cwTone_step)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"CWTONE_STEP",RecvSave->cwTone_step);

	if(RecvSave->demod_freq != recvStrDefaultPara.demod_freq)
	fprintf(tp,"[%s%s]=%ld;\n",chanName,"DEMOD_FREQ",RecvSave->demod_freq);
//
	if(RecvSave->ctcss_display != recvStrDefaultPara.ctcss_display)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"CTCSS_DISPLAY",RecvSave->ctcss_display);

	if(RecvSave->cdcss_display != recvStrDefaultPara.cdcss_display)
	fprintf(tp,"[%s%s]=%d;\n",chanName,"CDCSS_DISPLAY",RecvSave->cdcss_display);

	if(strcmp(chanName,"VFOA_") == 0)
	{
#ifdef READINIDEBUG
	printf_str("Write VFOA Common %s \n",chanName);
#endif
	if(appRecv_WinStyle != 0)
	    fprintf(tp,"[%s%s]=%1d;\n",chanName,"STYLE",appRecv_WinStyle);
	if(dpx_onoff != 0)
		fprintf(tp,"[%s%s]=%1d;\n",chanName,"DPX_ONOFF",dpx_onoff);
	if(dpx_colorline_onoff != 0)
		fprintf(tp,"[%s%s]=%1d;\n",chanName,"DPXCL_ONOFF",dpx_colorline_onoff);
	if(dpx_peakline_onoff != 0)
		fprintf(tp,"[%s%s]=%1d;\n",chanName,"DPXPL_ONOFF",dpx_peakline_onoff);
	if(dpx_color_index != 51)
		fprintf(tp,"[%s%s]=%d;\n",chanName,"DPXC_IDX",dpx_color_index);
	if(dpx_color_width != 979)
		fprintf(tp,"[%s%s]=%d;\n",chanName,"DPXC_WID",dpx_color_width);
	if(dpx_diff != 1)
		fprintf(tp,"[%s%s]=%d;\n",chanName,"DPX_DIFF",dpx_diff);
	if(AFVol != 50)
		fprintf(tp,"[%s%s]=%d;\n",chanName,"VOL_NUM",AFVol);
	if(recvMute_Mode != false)
		fprintf(tp,"[%s%s]=1;\n",chanName,"MUTE_FLAG");
	}
	fprintf(tp,"\n");
}
void recvShutDownSave_rst(FILE *tp)
{
	char buf[100];
	snprintf(buf,200,"[apprecv_base_chan]=%%d;\n");
	fprintf(tp,buf,apprecv_base_chan);
	snprintf(buf,200,"[now_chan]=%%d;\n\n");
	fprintf(tp,buf,atoi(apprecvSaveValue[2].data_ID));
	snprintf(buf,200,"[now_peakListID]=%%d;\n\n");
	fprintf(tp,buf,atoi(apprecvSaveValue[3].data_ID));


	recvWriteParam("VFOC_",apprecvSaveValue[2].data_name,tp,&apprecvSaveValue[2]);
	recvSave_param(tp);
}

void recvShutDownSave(FILE *tp)
{

	fprintf(tp,"[apprecv_base_chan]=%d;\n",apprecv_base_chan);
	fprintf(tp,"[now_chan]=%d;\n",atoi(apprecvSaveValue[2].data_ID));
	fprintf(tp,"[now_peakListID]=%d;\n",atoi(apprecvSaveValue[3].data_ID));


	recvWriteParam("VFOA_","VFOA",tp,&apprecvSaveValue[0]);
	recvWriteParam("VFOB_","VFOB",tp,&apprecvSaveValue[1]);
	recvWriteParam("VFOC_",apprecvSaveValue[2].data_name,tp,&apprecvSaveValue[2]);
	recvWriteParam("VFOD_","VFOD",tp,&apprecvSaveValue[3]);

	char headL[20],head[20];
	for(int i = 0;i < DEMOD_CHANNUM;i++)
	{
		snprintf(headL,20,"VFOA%d_",i);
		snprintf(head,20,"VFOA%d",i);
		recvWriteParam(headL,head,tp,&apprecvSaveValueA[i]);
		snprintf(headL,20,"VFOB%d_",i);
		snprintf(head,20,"VFOB%d",i);
		recvWriteParam(headL,head,tp,&apprecvSaveValueB[i]);
		snprintf(headL,20,"VFOD%d_",i);
		snprintf(head,20,"VFOD%d",i);
		recvWriteParam(headL,head,tp,&apprecvSaveValueD[i]);
	}

	recvSave_param(tp);
}

static void appRecvPeakList_initStr(void);
void recvBootRead(void)
{
	appRecvPeakList_initStr();
	extern void recvReadFile(void);
	recvReadFile();


	AFVol = apprecvSaveValue[0].Vol_num;
	if(apprecvSaveValue[0].mute_flag == 0)
	{
	 recvMute_Mode = false;
	 recvMute_Mode_status_temp = false;
	}
	else
	{
	 recvMute_Mode = true;
	 recvMute_Mode_status_temp = true;
	}

	dpx_onoff = apprecvSaveValue[0].dpx_onoff;
	dpx_colorline_onoff = apprecvSaveValue[0].dpx_colorline_onoff;
	dpx_peakline_onoff = apprecvSaveValue[0].dpx_peakline_onoff;
	dpx_color_index = apprecvSaveValue[0].dpx_color_index;
	dpx_color_width = apprecvSaveValue[0].dpx_color_width;
	dpx_diff = apprecvSaveValue[0].dpx_diff;


	extern void recvReadFilePeakList(void);
	recvReadFilePeakList();

	extern void recvReadFileWinParam(void);
	recvReadFileWinParam();

	extern void recvReadFileApeak_mask_list(void);
	recvReadFileApeak_mask_list();

}

static void recvSave_param(FILE *tp)
{
	int i = 0;
	char head[20];
	for(i = 0;i < CHAN_NUM; i++)
	{
		if(recvChanPar_ptr[i] != NULL)
		{
			snprintf(head,20,"CH%d_",i);
			recvWriteParam(head,recvChanPar_ptr[i]->data_name,tp,recvChanPar_ptr[i]);
		}
	}
}

#include "app_recv_vfo.h"
static void appRecvPeakList_initStr(void)
{
	int i = 0;
	for(i = 0;i < PEAKLIST_NUM;i++)
	{
		apprecv_peaklist[i].center = 0.0;
		apprecv_peaklist[i].port = 1;
		apprecv_peaklist[i].lev = -300.00;
	}
}

void recvShutDownSave_peak_list(FILE *tp)
{
	int i = 0;
	for(i = 0;i < PEAKLIST_NUM;i++)
	{
		fprintf(tp,"[peak_list_port_%d]=%d;\n",i,apprecv_peaklist[i].port);
		fprintf(tp,"[peak_list_lev_%d]=%.2f;\n",i,apprecv_peaklist[i].lev);
		fprintf(tp,"[peak_list_center_%d]=%.6f;\n",i,apprecv_peaklist[i].center);
	}
}

void recvShutDownSaveWinParam(FILE *tp)
{
	fprintf(tp,"[win_status]=%d;\n",apprecv_leaveStr.win_status);
	fprintf(tp,"[cursor_marker]=%d;\n",apprecv_leaveStr.cursor_marker);
	fprintf(tp,"[is_demod_af]=%d;\n",apprecv_leaveStr.is_demod_af);
	fprintf(tp,"[vfo_status]=%d;\n\n",apprecv_leaveStr.vfo_status);
}

extern bool recv_apeak_mask_list_init_read(int ch,int index);
void recvShutDownSave_apeak_Mask_list(FILE *tp)
{
	int i = 0;
	for(i = 0;i < RECVDISLEN;i++)
	{
		fprintf(tp,"[MASK_VFO_A_%d]=%d;\n",i,recv_apeak_mask_list_init_read(VFO_A,i));
		fprintf(tp,"[MASK_VFO_B_%d]=%d;\n",i,recv_apeak_mask_list_init_read(VFO_B,i));
		fprintf(tp,"[MASK_CH_C_%d]=%d;\n",i,recv_apeak_mask_list_init_read(CH_C,i));
		fprintf(tp,"[MASK_PEAK_P_%d]=%d;\n",i,recv_apeak_mask_list_init_read(PEAK_P,i));
	}
}
