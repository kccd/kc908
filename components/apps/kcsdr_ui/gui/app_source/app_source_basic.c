#include "app_source_basic.h"
#include "app_src_common.h"

#include "../common/statusBar.h"
#include "./src_iq_read/src_iq_rd_extern.h"


static warnStr warn_Src =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};
void SrcOutMessage(char * txt,int beep_type)
{
	strfunc_statusBar.warn_on(&warn_Src, txt);
	itf_beep_sound(beep_type);
}

static void SrcModuChangeRefresh(void)
{
	SrcAMBscRefresh(false);
	SrcFMBscRefresh(false);
	SrcPMBscRefresh(false);
	SrcIQBscRefresh(false);

	if(srcSaveVal.demodMode == Src_Demod_AM)
	{
		SrcAMBscRefresh(true);
	}
	else if(srcSaveVal.demodMode == Src_Demod_FM)
	{
		SrcFMBscRefresh(true);
	}
	else if(srcSaveVal.demodMode == Src_Demod_PM)
	{
		SrcPMBscRefresh(true);
	}
	else if(srcSaveVal.demodMode == Src_Demod_IQ)
	{
		SrcIQBscRefresh(true);
	}
}

void SrcDemodModeBscRefresh(uint8_t demodMode)
{
	switch(demodMode)
	{
		case Src_Demod_OFF:
		{

			lv_label_set_text(src_bsc->src_DemodMode.num_txt,src_lang_outOFF[str_source.en_lan][APP_SOURCE_NAME]);
			break;
		}
		case Src_Demod_AM://AM
		{
			lv_label_set_text(src_bsc->src_DemodMode.num_txt,src_lang_outAM[str_source.en_lan][APP_SOURCE_NAME]);
			break;
		}
		case Src_Demod_FM://FM
		{
			lv_label_set_text(src_bsc->src_DemodMode.num_txt,src_lang_outFM[str_source.en_lan][APP_SOURCE_NAME]);
			break;
		}
		case Src_Demod_PM://PM
		{
			lv_label_set_text(src_bsc->src_DemodMode.num_txt,src_lang_outPM[str_source.en_lan][APP_SOURCE_NAME]);
			break;
		}
		case Src_Demod_IQ://IQ
		{
			lv_label_set_text(src_bsc->src_DemodMode.num_txt,"IQ");
			break;
		}

		default://OFF
		{
			lv_label_set_text(src_bsc->src_DemodMode.num_txt,src_lang_outOFF[str_source.en_lan][APP_SOURCE_NAME]);
			break;
		}
	}
	lv_obj_align(src_bsc->src_DemodMode.num_txt,src_bsc->src_DemodMode.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	itf_src_SetModulation(demodMode);
	SrcModuChangeRefresh();
}

void SrcPortRefresh(uint8_t Port)
{
	if(Port ==PORT1)
	{
		lv_label_set_text(src_bsc->src_Port.num_txt,"P1");
	}
	else
	{
		lv_label_set_text(src_bsc->src_Port.num_txt,"P2");
	}
	lv_obj_align(src_bsc->src_Port.num_txt,src_bsc->src_Port.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
}


void SrcAMBscRefresh(bool isDis)
{
	if(isDis == false)
	{
		lv_obj_set_hidden(src_bsc->src_am.Am_bck,true);
	}
	else
	{
		lv_obj_set_hidden(src_bsc->src_am.Am_bck,false);
		char buf_num[30],buf_unit[30];

		calculate_str(srcSaveVal.AmFreq/1000.0,6,buf_num,buf_unit,false);


		lv_label_set_text(src_bsc->src_am.Am_Freq.num_txt,buf_num);
		lv_obj_align(src_bsc->src_am.Am_Freq.num_txt,src_bsc->src_am.Am_Freq.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
		lv_label_set_text(src_bsc->src_am.Am_Freq.obj_unit,buf_unit);
		itf_src_SetAmFreq(srcSaveVal.AmFreq);

		snprintf(src_bsc->common_buf,100,"%d",srcSaveVal.AmDepth);
		lv_label_set_text(src_bsc->src_am.Am_Depth.num_txt,src_bsc->common_buf);
		lv_obj_align(src_bsc->src_am.Am_Depth.num_txt,src_bsc->src_am.Am_Depth.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
		itf_src_SetAmDepth(srcSaveVal.AmDepth);

		if(srcSaveVal.AmSrcFrom == Src_COS_INTERNAL)
		{
			lv_label_set_text(src_bsc->src_am.Am_Sig_From.num_txt,src_lang_sig_cos[str_source.en_lan][APP_SOURCE_NAME]);
		}
		else if(srcSaveVal.AmSrcFrom == Src_MIC_INTERNAL)
		{
			lv_label_set_text(src_bsc->src_am.Am_Sig_From.num_txt,src_lang_sig_built_in_MIC[str_source.en_lan][APP_SOURCE_NAME]);
		}
		else if(srcSaveVal.AmSrcFrom == Src_MIC_EXTERNAL)
		{
			lv_label_set_text(src_bsc->src_am.Am_Sig_From.num_txt,src_lang_sig_extern_MIC[str_source.en_lan][APP_SOURCE_NAME]);
		}
		lv_obj_align(src_bsc->src_am.Am_Sig_From.num_txt,src_bsc->src_am.Am_Sig_From.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	}
}
extern float srcMaxFmDeviation;
void SrcFmDevMsgRefresh(void)
{
	char buf_num[30],buf_unit[30];
	calculate_str(srcMaxFmDeviation/1000.0,6,buf_num,buf_unit,false);
	snprintf(src_bsc->common_buf,300,"%s0-%s%s",src_lang_outFMDevRange[str_source.en_lan][APP_SOURCE_NAME],
			buf_num,buf_unit);
	lv_label_set_text(src_bsc->src_fm.Fm_DevMsg,src_bsc->common_buf);
	lv_obj_align(src_bsc->src_fm.Fm_DevMsg,src_bsc->src_fm.Fm_DevMsgBck,LV_ALIGN_IN_LEFT_MID,4,0);
}

void SrcFMBscRefresh(bool isDis)
{
	if(isDis == false)
	{
		lv_obj_set_hidden(src_bsc->src_fm.Fm_bck,true);
	}
	else
	{
		lv_obj_set_hidden(src_bsc->src_fm.Fm_bck,false);
		char buf_num[30],buf_unit[30];

		calculate_str(srcSaveVal.FmFreq/1000.0,6,buf_num,buf_unit,false);


		lv_label_set_text(src_bsc->src_fm.Fm_Freq.num_txt,buf_num);
		lv_obj_align(src_bsc->src_fm.Fm_Freq.num_txt,src_bsc->src_fm.Fm_Freq.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
		lv_label_set_text(src_bsc->src_fm.Fm_Freq.obj_unit,buf_unit);

		srcMaxFmDeviation = itf_src_SetFmFreq(srcSaveVal.FmFreq);
		extern void srcMaxFmDeviationRefresh(void);
		srcMaxFmDeviationRefresh();

		calculate_str(srcSaveVal.FmDeviation/1000.0,6,buf_num,buf_unit,false);
		lv_label_set_text(src_bsc->src_fm.Fm_Deviation.num_txt,buf_num);
//		snprintf(src_bsc->common_buf,100,"%f",srcSaveVal.FmDeviation);
//		lv_label_set_text(src_bsc->src_fm.Fm_Deviation.num_txt,src_bsc->common_buf);
		lv_obj_align(src_bsc->src_fm.Fm_Deviation.num_txt,src_bsc->src_fm.Fm_Deviation.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
		lv_label_set_text(src_bsc->src_fm.Fm_Deviation.obj_unit,buf_unit);
		itf_src_SetFmDeviation(srcSaveVal.FmDeviation);

		SrcFmDevMsgRefresh();

		if(srcSaveVal.FmSrcFrom == Src_COS_INTERNAL)
		{
			lv_label_set_text(src_bsc->src_fm.Fm_Sig_From.num_txt,src_lang_sig_cos[str_source.en_lan][APP_SOURCE_NAME]);
		}
		else if(srcSaveVal.FmSrcFrom == Src_MIC_INTERNAL)
		{
			lv_label_set_text(src_bsc->src_fm.Fm_Sig_From.num_txt,src_lang_sig_built_in_MIC[str_source.en_lan][APP_SOURCE_NAME]);
		}
		else if(srcSaveVal.FmSrcFrom == Src_MIC_EXTERNAL)
		{
			lv_label_set_text(src_bsc->src_fm.Fm_Sig_From.num_txt,src_lang_sig_extern_MIC[str_source.en_lan][APP_SOURCE_NAME]);
		}
		lv_obj_align(src_bsc->src_fm.Fm_Sig_From.num_txt,src_bsc->src_fm.Fm_Sig_From.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);

	}
}


extern uint32_t srcMaxPmDeviation;
void SrcPmDevMsgRefresh(void)
{
	snprintf(src_bsc->common_buf,300,"%s0-%d°",src_lang_outPMDevRange[str_source.en_lan][APP_SOURCE_NAME],
			srcMaxPmDeviation);
	lv_label_set_text(src_bsc->src_pm.Pm_DevMsg,src_bsc->common_buf);
	lv_obj_align(src_bsc->src_pm.Pm_DevMsg,src_bsc->src_pm.Pm_DevMsgBck,LV_ALIGN_IN_LEFT_MID,4,0);
}

void SrcPMBscRefresh(bool isDis)
{
	if(isDis == false)
	{
		lv_obj_set_hidden(src_bsc->src_pm.Pm_bck,true);
	}
	else
	{
		lv_obj_set_hidden(src_bsc->src_pm.Pm_bck,false);
		char buf_num[30],buf_unit[30];

		calculate_str(srcSaveVal.PmFreq/1000.0,6,buf_num,buf_unit,false);


		lv_label_set_text(src_bsc->src_pm.Pm_Freq.num_txt,buf_num);
		lv_obj_align(src_bsc->src_pm.Pm_Freq.num_txt,src_bsc->src_pm.Pm_Freq.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
		lv_label_set_text(src_bsc->src_pm.Pm_Freq.obj_unit,buf_unit);

		srcMaxPmDeviation = itf_src_SetPmFreq(srcSaveVal.PmFreq);
		extern void srcMaxPmDeviationRefresh(void);
		srcMaxPmDeviationRefresh();

		snprintf(src_bsc->common_buf,100,"%d",srcSaveVal.PmDeviation);
		lv_label_set_text(src_bsc->src_pm.Pm_Deviation.num_txt,src_bsc->common_buf);
		lv_obj_align(src_bsc->src_pm.Pm_Deviation.num_txt,src_bsc->src_pm.Pm_Deviation.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
		itf_src_SetPmDeviation(srcSaveVal.PmDeviation);
		SrcPmDevMsgRefresh();

		if(srcSaveVal.PmSrcFrom == Src_COS_INTERNAL)
		{
			lv_label_set_text(src_bsc->src_pm.Pm_Sig_From.num_txt,src_lang_sig_cos[str_source.en_lan][APP_SOURCE_NAME]);
		}
		else if(srcSaveVal.PmSrcFrom == Src_MIC_INTERNAL)
		{
			lv_label_set_text(src_bsc->src_pm.Pm_Sig_From.num_txt,src_lang_sig_built_in_MIC[str_source.en_lan][APP_SOURCE_NAME]);
		}
		else if(srcSaveVal.PmSrcFrom == Src_MIC_EXTERNAL)
		{
			lv_label_set_text(src_bsc->src_pm.Pm_Sig_From.num_txt,src_lang_sig_extern_MIC[str_source.en_lan][APP_SOURCE_NAME]);
		}
		lv_obj_align(src_bsc->src_pm.Pm_Sig_From.num_txt,src_bsc->src_pm.Pm_Sig_From.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	}
}

static void src_iq_rd_filepath_status_refresh(void)
{
	char buf[sizeof(src_iqrd_filePath.relative_file_path) + 4];
	lv_obj_t *label = src_bsc->src_iq.IQ_filePath.num_txt;
	lv_label_set_recolor(label, !src_iqrd_filePath.file_path_flag);
	if (!src_iqrd_filePath.file_path_flag)
	{
		snprintf(buf, sizeof(buf), "#FF0000 %s!#", src_lang_needAdd[str_source.en_lan][APP_SOURCE_NAME]);
	}
	else
	{
		/* Shorten the display only. Preserve the filename and extension, even
		 * for UTF-8 paths and filenames containing a literal '#'. */
		const char *path = src_iqrd_filePath.relative_file_path;
		const lv_style_t *style = lv_obj_get_style(label);
		lv_coord_t available = lv_obj_get_width(lv_obj_get_parent(label)) - 20;
		size_t len = strnlen(path, sizeof(src_iqrd_filePath.relative_file_path));
		size_t first = 0;
		do
		{
			snprintf(buf, sizeof(buf), "%s%.*s", first ? "..." : "", (int)(len-first), path+first);
			if (lv_txt_get_width(buf, strlen(buf), style->text.font,
					style->text.letter_space, LV_TXT_FLAG_NONE) <= available)
				break;
			++first;
			while (first < len && ((unsigned char)path[first] & 0xc0) == 0x80)
				++first;
		} while (first < len);
	}
	lv_label_set_text(label, buf);

	if(src_iqrd_filePath.file_path_flag == false)
	{
		snprintf(src_iq_rd_status_buf,100,"%s:#FF0000 %s#",src_lang_status[str_source.en_lan][APP_SOURCE_NAME],src_lang_needAdd[str_source.en_lan][APP_SOURCE_NAME]);
	}
	else if(src_load_IQ_status_flag == false)
	{
		snprintf(src_iq_rd_status_buf,100,"%s:#FF0000 %s#(%.2fs-%.2fs)",
				src_lang_status[str_source.en_lan][APP_SOURCE_NAME],
				src_lang_needload[str_source.en_lan][APP_SOURCE_NAME],src_iqrd_filePath.start_time,src_iqrd_filePath.stop_time);
	}
	else if(itf_get_load_flag() == true && src_load_IQ_status_flag == true)
	{

		snprintf(src_iq_rd_status_buf,100,"%s:#00FF00 OK!#(%.2fs-%.2fs)\n",src_lang_status[str_source.en_lan][APP_SOURCE_NAME]
							,src_iqrd_filePath.start_time,src_iqrd_filePath.stop_time);
	}
	else
	{
		snprintf(src_iq_rd_status_buf,100,"%s:#FF0000 %s#(%.2fs-%.2fs)",src_lang_status[str_source.en_lan][APP_SOURCE_NAME],
				src_lang_needload[str_source.en_lan][APP_SOURCE_NAME]
													 ,src_iqrd_filePath.start_time,src_iqrd_filePath.stop_time);
	}

	lv_label_set_text(src_bsc->src_iq.IQ_FileLoadMsg,src_iq_rd_status_buf);
	lv_obj_set_pos(src_bsc->src_iq.IQ_FileLoadMsg,4,2);
//	lv_obj_align(src_bsc->src_iq.IQ_FileLoadMsg,src_bsc->src_iq.IQ_FileLoadMsgBck,LV_ALIGN_IN_LEFT_MID,4,0);
	src_iq_rd_check_ready();

}

void SrcIQBscRefresh(bool isDis)
{
	if(isDis == false)
	{
		lv_obj_set_hidden(src_bsc->src_iq.IQ_bck,true);
	}
	else
	{
		lv_obj_set_hidden(src_bsc->src_iq.IQ_bck,false);
		if(srcSaveVal.IQ_Send_mode == 0)//repeat
		{
			lv_label_set_text(src_bsc->src_iq.IQ_mode.num_txt,src_lang_repeat[str_source.en_lan][APP_SOURCE_NAME]);
		}
		else
		{
			lv_label_set_text(src_bsc->src_iq.IQ_mode.num_txt,src_lang_single[str_source.en_lan][APP_SOURCE_NAME]);
		}

		lv_obj_align(src_bsc->src_iq.IQ_mode.num_txt,src_bsc->src_iq.IQ_mode.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);

		itf_iq_rd_mode_iqOrInverted(srcSaveVal.IQ_Send_mode);

		src_iq_rd_filepath_status_refresh();

	}
}
extern int8_t srcGetMax_Amp_Cal(void);
#define USE_NEW_MSG_FOR_SOURCE
void SrcNotCalObjRefresh(bool isHid,bool is_cal)
{
#ifdef USE_NEW_MSG_FOR_SOURCE
	char buf[100];
	if(is_cal == true)
	{
		snprintf(buf,100,"%s:%ddBm",src_lang_outmax[str_source.en_lan][APP_SOURCE_NAME],srcGetMax_Amp_Cal());
		lv_label_set_text(src_bsc->NotCal_obj,buf);
		lv_obj_set_pos(src_bsc->NotCal_obj,650,30);
		lv_obj_set_hidden(src_bsc->NotCal_obj,false);
	}
	else
	{
		lv_label_set_text(src_bsc->NotCal_obj,src_lang_outNotCal[str_source.en_lan][APP_SOURCE_NAME]);
		lv_obj_set_pos(src_bsc->NotCal_obj,650,30);//old 250
		lv_obj_set_hidden(src_bsc->NotCal_obj,isHid);
	}


#else
//	printf_str("isHid = %d\n",isHid);
	if(is_cal == true)
	{
		lv_label_set_text(src_bsc->NotCal_obj,src_lang_outCal_cantis[str_source.en_lan][APP_SOURCE_NAME]);
		lv_obj_set_pos(src_bsc->NotCal_obj,650,30);
	}
	else
	{
		lv_label_set_text(src_bsc->NotCal_obj,src_lang_outNotCal[str_source.en_lan][APP_SOURCE_NAME]);
		lv_obj_set_pos(src_bsc->NotCal_obj,650,30);//old 250
	}

	lv_obj_set_hidden(src_bsc->NotCal_obj,isHid);
#endif
}


