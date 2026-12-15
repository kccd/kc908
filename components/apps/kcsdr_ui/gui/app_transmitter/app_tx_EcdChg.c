#include "app_tx_basic.h"
#include "app_tx_common.h"
#include "../common/num_key.h"
#include "app_tx_EcdChg.h"
#include "app_tx_numkey.h"
//ID 用于区分当前光标处于什么状态
//0  光标处于置空状态   //1   freq   //2   amp
static uint8_t txEncodeSelID = 1;
extern void txEcdModuSetInitChange(uint8_t ID,bool isOld);
static void txEncodeChangeStyle(uint8_t ID,bool isOld)
{
	switch(ID)
	{
		case(1):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_Freq.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle);
				lv_obj_set_style(tx_bsc->tx_Freq.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_Freq.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle);
				lv_obj_set_style(tx_bsc->tx_Freq.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle);
			}
			break;
		}
		case(2):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_Amp.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle);
				lv_obj_set_style(tx_bsc->tx_Amp.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_Amp.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle);
				lv_obj_set_style(tx_bsc->tx_Amp.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle);
			}
			break;
		}
		case(3):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_AmpTrig.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_AmpTrig.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_AmpTrig.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_AmpTrig.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(4):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(5):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle24);
				lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle24);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle24);
				lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle24);
			}
			break;
		}
		case(6):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle24);
				lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle24);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle24);
				lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle24);
			}
			break;
		}
		case(7):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_Port.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_Port.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_Port.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_Port.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(8):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_moduONOFF.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_moduONOFF.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_moduONOFF.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_moduONOFF.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(9):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_moduTrig.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_moduTrig.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_moduTrig.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_moduTrig.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(10):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}

		case(11):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle24);
				lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle24);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle24);
				lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle24);
			}
			break;
		}
		case(12):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle24);
				lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoWpm.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle24);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle24);
				lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoWpm.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle24);
			}
			break;
		}
		case(13):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_moduMode.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_moduMode.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_moduMode.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_moduMode.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(14):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_moduSignal.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_moduSignal.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_moduSignal.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_moduSignal.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(15):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_moduSignalType.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_moduSignalType.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_moduSignalType.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_moduSignalType.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(20):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_am.Am_Freq.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_am.Am_Freq.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_am.Am_Freq.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_am.Am_Freq.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(21):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_am.Am_Depth.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_am.Am_Depth.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_am.Am_Depth.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_am.Am_Depth.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(22):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_am.Am_Duty.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_am.Am_Duty.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_am.Am_Duty.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_am.Am_Duty.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(30):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_fm.Fm_Freq.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_fm.Fm_Freq.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_fm.Fm_Freq.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_fm.Fm_Freq.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(31):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_fm.Fm_Deviation.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_fm.Fm_Deviation.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_fm.Fm_Deviation.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_fm.Fm_Deviation.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(32):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_fm.Fm_Duty.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_fm.Fm_Duty.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_fm.Fm_Duty.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_fm.Fm_Duty.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(40):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_pm.Pm_Freq.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_pm.Pm_Freq.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_pm.Pm_Freq.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_pm.Pm_Freq.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(41):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_pm.Pm_Deviation.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_pm.Pm_Deviation.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_pm.Pm_Deviation.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_pm.Pm_Deviation.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		case(42):{
			if(isOld == true)
			{
				lv_obj_set_style(tx_bsc->tx_pm.Pm_Duty.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
				lv_obj_set_style(tx_bsc->tx_pm.Pm_Duty.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			}
			else
			{
				lv_obj_set_style(tx_bsc->tx_pm.Pm_Duty.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle30);
				lv_obj_set_style(tx_bsc->tx_pm.Pm_Duty.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle30);
			}
			break;
		}
		default:
		{
			lv_obj_set_style(tx_bsc->tx_Freq.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle);
			lv_obj_set_style(tx_bsc->tx_Freq.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle);

			lv_obj_set_style(tx_bsc->tx_Amp.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle);
			lv_obj_set_style(tx_bsc->tx_Amp.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle);

			lv_obj_set_style(tx_bsc->tx_AmpTrig.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_AmpTrig.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_AmpTrig.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_AmpTrig.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle24);
			lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle24);
			lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle24);
			lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle24);

			lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle24);
			lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle24);
//			lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoWpm.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle24);
//			lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoWpm.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle24);

			lv_obj_set_style(tx_bsc->tx_Port.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_Port.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_Port.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_Port.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_moduONOFF.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduONOFF.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduONOFF.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduONOFF.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_moduTrig.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduTrig.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduTrig.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduTrig.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle24);
			lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle24);
			lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle24);
			lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle24);

			lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle24);
			lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoWpm.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle24);
//			lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoWpm.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle24);
//			lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoWpm.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle24);


			lv_obj_set_style(tx_bsc->tx_moduMode.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduMode.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduMode.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduMode.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_moduSignal.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduSignal.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduSignal.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduSignal.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_moduSignalType.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduSignalType.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduSignalType.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_moduSignalType.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_am.Am_Freq.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_am.Am_Freq.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_am.Am_Depth.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_am.Am_Depth.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_am.Am_Duty.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_am.Am_Duty.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_fm.Fm_Freq.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_fm.Fm_Freq.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_fm.Fm_Deviation.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_fm.Fm_Deviation.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_fm.Fm_Duty.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_fm.Fm_Duty.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_pm.Pm_Freq.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_pm.Pm_Freq.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_pm.Pm_Deviation.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_pm.Pm_Deviation.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);

			lv_obj_set_style(tx_bsc->tx_pm.Pm_Duty.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
			lv_obj_set_style(tx_bsc->tx_pm.Pm_Duty.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);


			break;
		}
	}
	txEcdModuSetInitChange(ID,isOld);
}


static void txEncodeChangeFun(uint8_t ID)
{
	switch(ID)
	{
		case(1):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdFreqSel);
			break;
		}
		case(2):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdAmpSel);
			break;
		}
		case(3):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdAmpTrigSel);
			break;
		}
		case(4):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdAmpTrigModeSel);
			break;
		}
		case(5):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdAmpTrigModeAutoProgSel);
			break;
		}
		case(6):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdAmpTrigModeAutoWpmSel);
			break;
		}
		case(7):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdPortSel);
			break;
		}
		case(8):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuONOFFSel);
			break;
		}
		case(9):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuTrigSel);
			break;
		}
		case(10):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuTrigModeSel);
			break;
		}
		case(11):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuTrigModeAutoProgSel);
			break;
		}
		case(12):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuTrigModeAutoWpmSel);
			break;
		}
		case(13):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuModeSel);
			break;
		}
		case(14):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuSignalSel);
			break;
		}
		case(15):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuSignalTypeSel);
			break;
		}
		case(20):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuAMFreqSel);
			break;
		}
		case(21):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuAMDepthSel);
			break;
		}
		case(22):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuAMDutySel);
			break;
		}
		case(30):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuFMFreqSel);
			break;
		}
		case(31):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuFMDevSel);
			break;
		}
		case(32):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuFMDutySel);
			break;
		}
		case(40):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuPMFreqSel);
			break;
		}
		case(41):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuPMDevSel);
			break;
		}
		case(42):{
			tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuPMDutySel);
			break;
		}
		default:
		{
			break;
		}
	}
}
void txFreqEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 1;
	txEncodeChangeStyle(txEncodeSelID,false);
}
void txAmpEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 2;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txAmpTrigEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 3;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txAmpTrigModeEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 4;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txAmpTrigModeAutoProgEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 5;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txAmpTrigModeAutoWpmEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 6;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txPortEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 7;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuONOFFEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 8;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuTrigEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 9;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuTrigModeEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 10;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuTrigModeAutoProgEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 11;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuTrigModeAutoWpmEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 12;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuModeEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 13;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuSignalEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 14;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuSignalTypeEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 15;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuAmFreqEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 20;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuAmDepthEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 21;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuAmDutyEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 22;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuFmFreqEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 30;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuFmDevEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 31;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuFmDutyEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 32;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuPmFreqEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 40;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuPmDevEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 41;
	txEncodeChangeStyle(txEncodeSelID,false);
}

void txModuPmDutyEcdEnterInit(void)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = 42;
	txEncodeChangeStyle(txEncodeSelID,false);
}



static void txEncodeUpAddSubIDChange(bool is_add)
{
	switch(txEncodeSelID)
	{
		case(1):{//freq
			if(is_add == true)txEncodeSelID = 2;//amp
			else
			{
				if(txSaveVal.moduONOFF_value == 0)
				{
					txEncodeSelID = 8;
				}
				else
				{
					if(txSaveVal.moduSigSrcMode == 0)
					{
						if(txSaveVal.moduMode == 0)
						{
							if(txSaveVal.moduSigSrcType == 3)
							{
								txEncodeSelID = 22;//Am Duty
							}
							else
							{
								txEncodeSelID = 21;//Am Depth
							}

						}
						else if(txSaveVal.moduMode == 1)
						{
							if(txSaveVal.moduSigSrcType == 3)
							{
								txEncodeSelID = 32;//Fm Duty
							}
							else
							{
								txEncodeSelID = 31;//Fm Dev
							}
						}
						else if(txSaveVal.moduMode == 2)
						{
							if(txSaveVal.moduSigSrcType == 3)
							{
								txEncodeSelID = 42;//Pm Duty
							}
							else
							{
								txEncodeSelID = 41;//Pm Dev
							}
						}
					}
					else
					{
						txEncodeSelID = 15;//Modu Signal Type
					}
				}

			}
		}break;
		case(2):{//amp
			if(is_add == true)txEncodeSelID = 3;//ampTrig
			            else  txEncodeSelID = 1;//freq
		}break;
		case(3):{//amp trig
			if(is_add == true){
				if(txSaveVal.ampTrig_mode != 2)
				{
					txEncodeSelID = 7;//amp Prot
				}
				else
				{
					txEncodeSelID = 4;//ampTrigMode
				}
			}
			else  txEncodeSelID = 2;//amp
		}break;
		case(4):{//amp  trig Mode
			if(is_add == true)
			{
				if(txSaveVal.ampTrig_KeyMode == 0)
				{
					txEncodeSelID = 7;//ampPort
				}
				else
				{
					txEncodeSelID = 5;//amp  trig Mode auto prog
				}
			}
			else  txEncodeSelID = 3;//ampTrig
		}break;
		case(5):{//amp  trig Mode auto prog
			if(is_add == true)txEncodeSelID = 6;//amp  trig Mode auto wpm
						else  txEncodeSelID = 4;//amp  trig Mode
		}break;
		case(6):{//amp  trig Mode auto wpm
			if(is_add == true)txEncodeSelID = 7;//amp  PORT
						else  txEncodeSelID = 5;//amp  trig Mode auto prog
		}break;
		case(7):{//amp  PORT
			if(is_add == true)txEncodeSelID = 8;//modu ONOFF
			else{
				if(txSaveVal.ampTrig_mode != 2)
				{
					txEncodeSelID = 3;//amp trig
				}
				else
				{
					if(txSaveVal.ampTrig_KeyMode == 0)
					{
						txEncodeSelID = 4;//amp  trig Mode
					}
					else
					{
						txEncodeSelID = 6;//amp  trig Mode auto wpm
					}
				}
			}
		}break;
		case(8):{//modu ONOFF
			if(is_add == true)
			{
				if(txSaveVal.moduONOFF_value == 0)
				{
					txEncodeSelID = 1;//freq
				}
				else
				{
					txEncodeSelID = 9;//Modu trig
				}
			}
			else
			{
					txEncodeSelID = 7;//amp  PORT
			}
		}break;
		case(9):{//Modu trig
			if(is_add == true){
				if(txSaveVal.moduTrig_mode == 2)
				{
					txEncodeSelID = 10;//amp Modu trig Mode
				}
				else
				{
					txEncodeSelID = 13;//Modu Mode
				}
			}
			else{
					txEncodeSelID = 8;//modu ONOFF
			}
		}break;
		case(10):{//Modu trig Mode
			if(is_add == true){
				if(txSaveVal.moduTrig_KeyMode == 1)
				{
					txEncodeSelID = 11;//Modu trig Mode prog
				}
				else
				{
					txEncodeSelID = 13;//Modu Mode
				}
			}
			else{
					txEncodeSelID = 9;//Modu trig
			}
		}break;
		case(11):{//Modu trig Mode prog
			if(is_add == true){
					txEncodeSelID = 12;//Modu trig Mode prog
			}
			else{
					txEncodeSelID = 10;//Modu trig Mode
			}
		}break;
		case(12):{//Modu trig Mode prog
			if(is_add == true){
					txEncodeSelID = 13;//Modu Mode
			}
			else{
					txEncodeSelID = 11;//Modu trig Mode prog
			}
		}break;
		case(13):{//Modu Mode
			if(is_add == true){
					txEncodeSelID = 14;//Modu Signal
			}
			else{
				if(txSaveVal.moduONOFF_value == 0)
				{
					txEncodeSelID = 8;//modu ONOFF
				}
				else
				{
					if(txSaveVal.moduTrig_mode == 2)
					{
						if(txSaveVal.ampTrig_KeyMode == 1)
						{
							txEncodeSelID = 10;//Modu trig Mode
						}
						else
						{
							txEncodeSelID = 12;//Modu trig Mode prog
						}
					}
					else
					txEncodeSelID = 9;//Modu trig
				}
			}
		}break;
		case(14):{//Modu Signal
			if(is_add == true){
					txEncodeSelID = 15;//Modu Signal Type
			}
			else{
					txEncodeSelID = 13;//Modu Mode
			}
		}break;
		case(15):{//Modu Signal Type
			if(is_add == true){
				if(txSaveVal.moduSigSrcMode == 1)
				{
					txEncodeSelID = 1;//freq
				}
				else
				{
					if(txSaveVal.moduMode == 0)
					{
						txEncodeSelID = 20;//Am freq
					}
					else if(txSaveVal.moduMode == 1)
					{
						txEncodeSelID = 30;//FM freq
					}
					else if(txSaveVal.moduMode == 2)
					{
						txEncodeSelID = 40;//PM freq
					}
				}

			}
			else{
					txEncodeSelID = 14;//Modu Signal
			}
		}break;
		case(20):{//AM FREQ
			if(is_add == true){
					txEncodeSelID = 21;//AM Depth
			}
			else{
					txEncodeSelID = 15;//Modu Signal Type
			}
		}break;
		case(21):{//AM Depth
			if(is_add == true){
				if(txSaveVal.moduSigSrcType == 3)
				{
					txEncodeSelID = 22;//AM Duty
				}
				else
					txEncodeSelID = 1;//freq
			}
			else{
					txEncodeSelID = 20;//AM FREQ
			}
		}break;
		case(22):{//AM Duty
			if(is_add == true){
					txEncodeSelID = 1;//freq
			}
			else{
					txEncodeSelID = 21;//AM Depth
			}
		}break;
		case(30):{//FM Freq
			if(is_add == true){
					txEncodeSelID = 31;//FM Dev
			}
			else{
					txEncodeSelID = 15;//Modu Signal Type
			}
		}break;
		case(31):{//FM Dev
			if(is_add == true){
				if(txSaveVal.moduSigSrcType == 3)
				{
					txEncodeSelID = 32;//FM Duty
				}
				else
				{
					txEncodeSelID = 1;//freq
				}
			}
			else{
					txEncodeSelID = 30;//FM Freq
			}
		}break;
		case(32):{//FM Duty
			if(is_add == true){
					txEncodeSelID = 1;//freq
			}
			else{
					txEncodeSelID = 31;//FM Dev
			}
		}break;
		case(40):{//PM Freq
			if(is_add == true){
					txEncodeSelID = 41;//PM Dev
			}
			else{
					txEncodeSelID = 15;//Modu Signal Type
			}
		}break;
		case(41):{//PM Dev
			if(is_add == true){
				if(txSaveVal.moduSigSrcType == 3)
				{
					txEncodeSelID = 42;//PM Duty
				}
				else
				{
					txEncodeSelID = 1;//freq
				}
			}
			else{
					txEncodeSelID = 40;//PM Freq
			}
		}break;
		case(42):{//PM Duty
			if(is_add == true){
					txEncodeSelID = 1;//freq
			}
			else{
					txEncodeSelID = 41;//PM Dev
			}
		}break;
	}
}
int txEncodeUpAddCommon(void * param)
{
	txBsc_DgtButton();
	txEncodeChangeStyle(txEncodeSelID,true);
//	printf_str("txEncodeSelID = %d\n",txEncodeSelID);

	txEncodeUpAddSubIDChange(true);

	txEncodeChangeStyle(txEncodeSelID,false);
	txEncodeChangeFun(txEncodeSelID);
//	printf_str("txEncodeSelID = %d\n",txEncodeSelID);
	return 0;
}

int txEncodeUpSubCommon(void * param)
{
	txBsc_DgtButton();
	txEncodeChangeStyle(txEncodeSelID,true);
	txEncodeUpAddSubIDChange(false);

	txEncodeChangeStyle(txEncodeSelID,false);
	txEncodeChangeFun(txEncodeSelID);
//	printf_str("txEncodeSelID = %d\n",txEncodeSelID);
	return 0;
}
void txEncodeUpCommonInit(void)
{
//	txEcdUpCommonClearStyle();
	txEncodeChangeStyle(txEncodeSelID,false);
	txEncodeChangeFun(txEncodeSelID);
}
void txEcdUpCommonClearStyle(void)
{
	txEncodeChangeStyle(0,true);
}

uint8_t txEcdGetSelID(void)
{
	return txEncodeSelID;
}

void txLeaveReturnSetSelID(uint8_t setID)
{
	txEcdUpCommonClearStyle();
	txEncodeSelID = setID;
	txEncodeUpCommonInit();
}
