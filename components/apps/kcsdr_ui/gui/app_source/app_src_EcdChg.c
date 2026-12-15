#include "app_source_basic.h"
#include "app_src_common.h"
#include "../common/num_key.h"


typedef enum
{
	Src_ECD_FREQ = 1,
	Src_ECD_AMP = 2,
	Src_ECD_DEMOD_MODE = 3,
	Src_ECD_PORT = 4,
}SRC_ECD_BASIC_enum;

typedef enum
{
	Src_ECD_AM_FREQ = 11,
	Src_ECD_AM_DEPTH = 12,
	Src_ECD_AM_SIG_FROM = 13,
}SRC_ECD_AM_enum;

typedef enum
{
	Src_ECD_FM_FREQ = 21,
	Src_ECD_FM_DEVIATION = 22,
	Src_ECD_FM_SIG_FROM = 23,
}SRC_ECD_FM_enum;


typedef enum
{
	Src_ECD_PM_FREQ = 31,
	Src_ECD_PM_DEVIATION = 32,
	Src_ECD_PM_SIG_FROM = 33,
}SRC_ECD_PM_enum;

typedef enum
{
	Src_ECD_IQ_MODE = 41,
	Src_ECD_IQ_FILEPATH = 42,
	Src_ECD_IQ_LOAD = 43,
}SRC_ECD_IQ_enum;


//ID 用于区分当前光标处于什么状态
//0  光标处于置空状态   //1   freq   //2   amp
static uint8_t srcEncodeSelID = Src_ECD_FREQ;
//void srcEncodeUpCommonInit(void);
void srcEcdUpCommonClearStyle(void);
extern void srcEcdModuSetInitChange(uint8_t ID,bool isOld);
static void srcEncodeChangeStyle(uint8_t ID,bool isOld)
{
	switch(ID)
	{
		case(Src_ECD_FREQ):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_Freq.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_Freq.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_Freq.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_Freq.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_AMP):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_Amp.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_Amp.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_Amp.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_Amp.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_DEMOD_MODE):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_DemodMode.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_DemodMode.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_DemodMode.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_DemodMode.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_PORT):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_Port.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_Port.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_Port.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_Port.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_AM_FREQ):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_am.Am_Freq.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_am.Am_Freq.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_am.Am_Freq.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_am.Am_Freq.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_AM_DEPTH):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_am.Am_Depth.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_am.Am_Depth.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_am.Am_Depth.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_am.Am_Depth.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_AM_SIG_FROM):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_am.Am_Sig_From.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_am.Am_Sig_From.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_am.Am_Sig_From.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_am.Am_Sig_From.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_FM_FREQ):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_fm.Fm_Freq.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_fm.Fm_Freq.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_fm.Fm_Freq.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_fm.Fm_Freq.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_FM_DEVIATION):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_fm.Fm_Deviation.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_fm.Fm_Deviation.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_fm.Fm_Deviation.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_fm.Fm_Deviation.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_FM_SIG_FROM):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_fm.Fm_Sig_From.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_fm.Fm_Sig_From.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_fm.Fm_Sig_From.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_fm.Fm_Sig_From.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_PM_FREQ):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_pm.Pm_Freq.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_pm.Pm_Freq.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_pm.Pm_Freq.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_pm.Pm_Freq.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_PM_DEVIATION):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_pm.Pm_Deviation.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_pm.Pm_Deviation.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_pm.Pm_Deviation.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_pm.Pm_Deviation.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_PM_SIG_FROM):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_pm.Pm_Sig_From.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_pm.Pm_Sig_From.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_pm.Pm_Sig_From.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_pm.Pm_Sig_From.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_IQ_MODE):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_iq.IQ_mode.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_iq.IQ_mode.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_iq.IQ_mode.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_iq.IQ_mode.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		case(Src_ECD_IQ_FILEPATH):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_iq.IQ_filePath.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_iq.IQ_filePath.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_iq.IQ_filePath.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_iq.IQ_filePath.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}

		case(Src_ECD_IQ_LOAD):{
			if(isOld == true)
			{
				lv_obj_set_style(src_bsc->src_iq.IQ_load_bck_obj, &src_bsc->src_grp_style.TopNotSelStyle);
				lv_obj_set_style(src_bsc->src_iq.IQ_load_num_obj,&src_bsc->src_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(src_bsc->src_iq.IQ_load_bck_obj, &src_bsc->src_grp_style.TopSelStyle);
				lv_obj_set_style(src_bsc->src_iq.IQ_load_num_obj,&src_bsc->src_grp_style.TopSelStyle);
			}
			break;
		}
		default:
		{
			lv_obj_set_style(src_bsc->src_Freq.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_Freq.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_Amp.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_Amp.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

			lv_obj_set_style(src_bsc->src_DemodMode.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_DemodMode.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_DemodMode.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
			lv_obj_set_style(src_bsc->src_DemodMode.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);

			lv_obj_set_style(src_bsc->src_Port.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_Port.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_Port.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
			lv_obj_set_style(src_bsc->src_Port.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);

			lv_obj_set_style(src_bsc->src_am.Am_Freq.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_am.Am_Freq.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

			lv_obj_set_style(src_bsc->src_am.Am_Depth.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_am.Am_Depth.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

			lv_obj_set_style(src_bsc->src_am.Am_Sig_From.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_am.Am_Sig_From.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

			lv_obj_set_style(src_bsc->src_fm.Fm_Freq.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_fm.Fm_Freq.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

			lv_obj_set_style(src_bsc->src_fm.Fm_Deviation.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_fm.Fm_Deviation.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

			lv_obj_set_style(src_bsc->src_fm.Fm_Sig_From.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_fm.Fm_Sig_From.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

			lv_obj_set_style(src_bsc->src_pm.Pm_Freq.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_pm.Pm_Freq.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

			lv_obj_set_style(src_bsc->src_pm.Pm_Deviation.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_pm.Pm_Deviation.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

			lv_obj_set_style(src_bsc->src_pm.Pm_Sig_From.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_pm.Pm_Sig_From.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

			lv_obj_set_style(src_bsc->src_iq.IQ_mode.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_iq.IQ_mode.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

			lv_obj_set_style(src_bsc->src_iq.IQ_filePath.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_iq.IQ_filePath.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

			lv_obj_set_style(src_bsc->src_iq.IQ_load_bck_obj, &src_bsc->src_grp_style.TopNotSelStyle);
			lv_obj_set_style(src_bsc->src_iq.IQ_load_num_obj,&src_bsc->src_grp_style.TopNotSelStyle);
			break;
		}
	}
	srcEcdModuSetInitChange(ID,isOld);
}
extern int srcEcdFreqSel(void * param);
extern int srcEcdAmpSel(void * param);
extern int srcEcdModulationSel(void * param);
extern int srcEcdPortSel(void * param);
extern int srcEcdAMFreqSel(void * param);
extern int srcEcdAMDepthSel(void * param);
extern int srcEcdAMModSigSel(void * param);
extern int srcEcdFMFreqSel(void * param);
extern int srcEcdFMDeviationSel(void * param);
extern int srcEcdFMModSigSel(void * param);
extern int srcEcdPMFreqSel(void * param);
extern int srcEcdPMDeviationSel(void * param);
extern int srcEcdPMModSigSel(void * param);
extern int srcEcdIQ_modeSel(void * param);
extern int srcEcdIQ_filePathSel(void * param);
extern int srcEcdIQ_loadSel(void * param);
static void srcEncodeChangeFun(uint8_t ID)
{
	switch(ID)
	{
		case(Src_ECD_FREQ):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdFreqSel);
			break;
		}
		case(Src_ECD_AMP):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdAmpSel);
			break;
		}
		case(Src_ECD_DEMOD_MODE):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdModulationSel);
			break;
		}
		case(Src_ECD_PORT):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdPortSel);
			break;
		}
		case(Src_ECD_AM_FREQ):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdAMFreqSel);
			break;
		}
		case(Src_ECD_AM_DEPTH):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdAMDepthSel);
			break;
		}
		case(Src_ECD_AM_SIG_FROM):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdAMModSigSel);
			break;
		}
		case(Src_ECD_FM_FREQ):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdFMFreqSel);
			break;
		}
		case(Src_ECD_FM_DEVIATION):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdFMDeviationSel);
			break;
		}
		case(Src_ECD_FM_SIG_FROM):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdFMModSigSel);
			break;
		}
		case(Src_ECD_PM_FREQ):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdPMFreqSel);
			break;
		}
		case(Src_ECD_PM_DEVIATION):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdPMDeviationSel);
			break;
		}
		case(Src_ECD_PM_SIG_FROM):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdPMModSigSel);
			break;
		}
		case(Src_ECD_IQ_MODE):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdIQ_modeSel);
			break;
		}
		case(Src_ECD_IQ_FILEPATH):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdIQ_filePathSel);
			break;
		}
		case(Src_ECD_IQ_LOAD):{
			src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdIQ_loadSel);
			break;
		}
		default:
		{
			break;
		}
	}
}
void srcFreqEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_FREQ;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}
void srcAmpEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_AMP;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcModulationEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_DEMOD_MODE;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcPortEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_PORT;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcAMFreqEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_AM_FREQ;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcAMDepthEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_AM_DEPTH;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcAMModSigEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_AM_SIG_FROM;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcFMFreqEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_FM_FREQ;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcFMDeviationEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_FM_DEVIATION;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcFMModSigEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_FM_SIG_FROM;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcPMFreqEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_PM_FREQ;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcPMDeviationEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_PM_DEVIATION;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcPMModSigEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_PM_SIG_FROM;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcIQ_modeEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_IQ_MODE;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

void srcIQ_filePathEcdEnterInit(void)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = Src_ECD_IQ_FILEPATH;
	srcEncodeChangeStyle(srcEncodeSelID,false);
}

//#ifdef USE_MIC_SRC
static void srcEncodeUpAddSubIDChange(bool is_add)
{
	switch(srcEncodeSelID)
	{
		case(Src_ECD_FREQ):{//freq
			if(is_add == true)srcEncodeSelID = Src_ECD_AMP;
			else
			{
#ifdef USE_MIC_SRC
				if(srcSaveVal.demodMode == Src_Demod_OFF)
					srcEncodeSelID = Src_ECD_PORT;
				else if(srcSaveVal.demodMode == Src_Demod_AM)
					srcEncodeSelID = Src_ECD_AM_SIG_FROM;
				else if(srcSaveVal.demodMode == Src_Demod_FM)
					srcEncodeSelID = Src_ECD_FM_SIG_FROM;
				else if(srcSaveVal.demodMode == Src_Demod_PM)
					srcEncodeSelID = Src_ECD_PM_SIG_FROM;
				else if(srcSaveVal.demodMode == Src_Demod_IQ)
					{
						if(src_iqrd_filePath.file_path_flag == true)
						{
							srcEncodeSelID = Src_ECD_IQ_LOAD;
						}
						else
						{
							srcEncodeSelID = Src_ECD_IQ_FILEPATH;
						}
					}
//				else if(srcSaveVal.demodMode == Src_Demod_MIC)
//					srcEncodeSelID = 52;
				else
					srcEncodeSelID = Src_ECD_PORT;
#else
				if(srcSaveVal.demodMode == Src_Demod_OFF)
					srcEncodeSelID = Src_ECD_PORT;
				else if(srcSaveVal.demodMode == Src_Demod_AM)
					srcEncodeSelID = Src_ECD_AM_DEPTH;
				else if(srcSaveVal.demodMode == Src_Demod_FM)
					srcEncodeSelID = Src_ECD_FM_DEVIATION;
				else if(srcSaveVal.demodMode == Src_Demod_PM)
					srcEncodeSelID = Src_ECD_PM_DEVIATION;
				else if(srcSaveVal.demodMode == Src_Demod_IQ)
					{
						if(src_iq_load_get_loadpathFlag() == true)
						{
							srcEncodeSelID = Src_ECD_IQ_LOAD;
						}
						else
						{
							srcEncodeSelID = Src_ECD_IQ_MODE;
						}
					}
//				else if(srcSaveVal.demodMode == Src_Demod_MIC)
//					srcEncodeSelID = 52;
				else
					srcEncodeSelID = Src_ECD_PORT;
#endif
			}
		}break;
		case(Src_ECD_AMP):{//amp
			if(is_add == true)srcEncodeSelID = Src_ECD_DEMOD_MODE;
			            else  srcEncodeSelID = Src_ECD_FREQ;
		}break;
		case(Src_ECD_DEMOD_MODE):{//modulation
			if(is_add == true)srcEncodeSelID = Src_ECD_PORT;
						else  srcEncodeSelID = Src_ECD_AMP;
		}break;
		case(Src_ECD_PORT):{//Port
			if(is_add == true)
			{
				if(srcSaveVal.demodMode == Src_Demod_OFF)
					srcEncodeSelID = Src_ECD_FREQ;
				else if(srcSaveVal.demodMode == Src_Demod_AM)
					srcEncodeSelID = Src_ECD_AM_FREQ;
				else if(srcSaveVal.demodMode == Src_Demod_FM)
					srcEncodeSelID = Src_ECD_FM_FREQ;
				else if(srcSaveVal.demodMode == Src_Demod_PM)
					srcEncodeSelID = Src_ECD_PM_FREQ;
				else if(srcSaveVal.demodMode == Src_Demod_IQ)
					srcEncodeSelID = Src_ECD_IQ_FILEPATH;
				else
					srcEncodeSelID = Src_ECD_FREQ;
			}
			else  srcEncodeSelID = Src_ECD_DEMOD_MODE;

		}break;
		case(Src_ECD_AM_FREQ):{//Am Freq
			if(is_add == true)srcEncodeSelID = Src_ECD_AM_DEPTH;
						else  srcEncodeSelID = Src_ECD_PORT;
		}break;
#ifdef USE_MIC_SRC
		case(Src_ECD_AM_DEPTH):{//Am Depth
			if(is_add == true)srcEncodeSelID = Src_ECD_AM_SIG_FROM;
						else  srcEncodeSelID = Src_ECD_AM_FREQ;
		}break;
		case(Src_ECD_AM_SIG_FROM):{//Am MIC
			if(is_add == true)srcEncodeSelID = Src_ECD_FREQ;
						else  srcEncodeSelID = Src_ECD_AM_DEPTH;
		}break;
#else
		case(Src_ECD_AM_DEPTH):{//Am Depth
			if(is_add == true)srcEncodeSelID = Src_ECD_FREQ;
						else  srcEncodeSelID = Src_ECD_AM_FREQ;
		}break;
#endif
		case(Src_ECD_FM_FREQ):{//Fm Freq
			if(is_add == true)srcEncodeSelID = Src_ECD_FM_DEVIATION;
						else  srcEncodeSelID = Src_ECD_PORT;
		}break;
#ifdef USE_MIC_SRC
		case(Src_ECD_FM_DEVIATION):{//Fm Deviation
			if(is_add == true)srcEncodeSelID = Src_ECD_FM_SIG_FROM;
						else  srcEncodeSelID = Src_ECD_FM_FREQ;
		}break;
		case(Src_ECD_FM_SIG_FROM):{//Fm MIC
			if(is_add == true)srcEncodeSelID = Src_ECD_FREQ;
						else  srcEncodeSelID = Src_ECD_FM_DEVIATION;
		}break;
#else
		case(Src_ECD_FM_DEVIATION):{//Fm Deviation
			if(is_add == true)srcEncodeSelID = Src_ECD_FREQ;
						else  srcEncodeSelID = Src_ECD_FM_FREQ;
		}break;
#endif
		case(Src_ECD_PM_FREQ):{//Pm Freq
			if(is_add == true)srcEncodeSelID = Src_ECD_PM_DEVIATION;
						else  srcEncodeSelID = Src_ECD_PORT;
		}break;
#ifdef USE_MIC_SRC
		case(Src_ECD_PM_DEVIATION):{//Pm Deviation
			if(is_add == true)srcEncodeSelID = Src_ECD_PM_SIG_FROM;
						else  srcEncodeSelID = Src_ECD_PM_FREQ;
		}break;
		case(Src_ECD_PM_SIG_FROM):{//Pm MIC
			if(is_add == true)srcEncodeSelID = Src_ECD_FREQ;
						else  srcEncodeSelID = Src_ECD_PM_DEVIATION;
		}break;
#else
		case(Src_ECD_PM_DEVIATION):{//Pm Deviation
			if(is_add == true)srcEncodeSelID = Src_ECD_FREQ;
						else  srcEncodeSelID = Src_ECD_PM_FREQ;
		}break;
#endif
		case(Src_ECD_IQ_MODE):{//IQ mode
			if(is_add == true){
				if(src_iq_load_get_loadpathFlag() == true)
				{
					srcEncodeSelID = Src_ECD_IQ_LOAD;
				}
				else
				{
					srcEncodeSelID = Src_ECD_FREQ;
				}
			}
			else  srcEncodeSelID = Src_ECD_IQ_FILEPATH;
		}break;
		case(Src_ECD_IQ_FILEPATH):{//IQ file path
			if(is_add == true){
#ifdef USE_IQ_SRC_SEND_MODE
					srcEncodeSelID = Src_ECD_IQ_MODE;
#else
					if(src_iq_load_get_loadpathFlag() == true)
					{
						srcEncodeSelID = Src_ECD_IQ_LOAD;
					}
					else
					{
						srcEncodeSelID = Src_ECD_FREQ;
					}
#endif
			}
						else  {
				    srcEncodeSelID = Src_ECD_PORT;
						}
		}break;
		case(Src_ECD_IQ_LOAD):{//IQ load
			if(is_add == true)srcEncodeSelID = Src_ECD_FREQ;
						else  {
#ifdef USE_IQ_SRC_SEND_MODE
							srcEncodeSelID = Src_ECD_IQ_MODE;
#else
							srcEncodeSelID = Src_ECD_IQ_FILEPATH;
#endif
						}
		}break;
	}
}

int srcEncodeUpAddCommon(void * param)
{
	srcBsc_DgtButton();
	srcEncodeChangeStyle(srcEncodeSelID,true);
//	printf_str("srcEncodeSelID = %d\n",srcEncodeSelID);

	srcEncodeUpAddSubIDChange(true);

	srcEncodeChangeStyle(srcEncodeSelID,false);
	srcEncodeChangeFun(srcEncodeSelID);
//	printf_str("srcEncodeSelID = %d\n",srcEncodeSelID);
	return 0;
}

int srcEncodeUpSubCommon(void * param)
{
	srcBsc_DgtButton();
	srcEncodeChangeStyle(srcEncodeSelID,true);
	srcEncodeUpAddSubIDChange(false);


	srcEncodeChangeStyle(srcEncodeSelID,false);
	srcEncodeChangeFun(srcEncodeSelID);
//	printf_str("srcEncodeSelID = %d\n",srcEncodeSelID);\

	return 0;
}
void srcEncodeUpCommonRefresh(void)
{
	srcEncodeChangeFun(srcEncodeSelID);
}
void srcEncodeUpCommonInit(void)
{
//	srcEcdUpCommonClearStyle();
	srcEncodeChangeStyle(srcEncodeSelID,false);
	srcEncodeChangeFun(srcEncodeSelID);
}
void srcEcdUpCommonClearStyle(void)
{
	srcEncodeChangeStyle(0,true);
}

uint8_t srcEcdGetSelID(void)
{
	return srcEncodeSelID;
}

void srcLeaveReturnSetSelID(uint8_t setID)
{
	srcEcdUpCommonClearStyle();
	srcEncodeSelID = setID;
	srcEncodeUpCommonInit();
}
