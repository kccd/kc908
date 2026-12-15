#include "app_tx_basic.h"

static void tx_set_hidden_true(void)
{
	lv_obj_set_hidden(tx_bsc->tx_AmpTrigKeyMode.obj_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_AmpTrigKeyMode.num_bck,true);

	lv_obj_set_hidden(tx_bsc->tx_AmpTrigKeyAutoProg.obj_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_AmpTrigKeyAutoProg.num_bck,true);

	lv_obj_set_hidden(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_AmpTrigKeyAutoWpm.num_bck,true);

	lv_obj_set_hidden(tx_bsc->tx_moduTrig.obj_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_moduTrig.num_bck,true);

	lv_obj_set_hidden(tx_bsc->tx_moduTrigKeyMode.obj_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_moduTrigKeyMode.num_bck,true);

	lv_obj_set_hidden(tx_bsc->tx_moduTrigKeyAutoProg.obj_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_moduTrigKeyAutoProg.num_bck,true);

	lv_obj_set_hidden(tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_moduTrigKeyAutoWpm.num_bck,true);

//	lv_obj_set_hidden(tx_bsc->tx_moduMode.obj_bck,true);
//	lv_obj_set_hidden(tx_bsc->tx_moduMode.num_bck,true);
//
//	lv_obj_set_hidden(tx_bsc->tx_moduSignal.obj_bck,true);
//	lv_obj_set_hidden(tx_bsc->tx_moduSignal.num_bck,true);
//
//	lv_obj_set_hidden(tx_bsc->tx_moduSignal_type.obj_bck,true);
//	lv_obj_set_hidden(tx_bsc->tx_moduSignal_type.num_bck,true);

	lv_obj_set_hidden(tx_bsc->tx_am.Am_bck,true);

	lv_obj_set_hidden(tx_bsc->tx_am.Am_Duty.obj_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_am.Am_Duty.num_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_am.Am_Duty.obj_unit,true);

	lv_obj_set_hidden(tx_bsc->tx_fm.Fm_bck,true);

	lv_obj_set_hidden(tx_bsc->tx_fm.Fm_Duty.obj_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_fm.Fm_Duty.num_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_fm.Fm_Duty.obj_unit,true);

	lv_obj_set_hidden(tx_bsc->tx_pm.Pm_bck,true);

	lv_obj_set_hidden(tx_bsc->tx_pm.Pm_Duty.obj_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_pm.Pm_Duty.num_bck,true);
	lv_obj_set_hidden(tx_bsc->tx_pm.Pm_Duty.obj_unit,true);

	lv_obj_set_hidden(tx_bsc->moduBckObj[1],true);
	lv_obj_set_hidden(tx_bsc->moduBckObj[2],true);
//	lv_obj_set_hidden(,true);
//	lv_obj_set_hidden(,true);
	}
static void tx_bsc_dis_refresh(void)
{////0->连续  1->PTT 2 ->KEY
	if(txSaveVal.ampTrig_mode == 2)//key
	{
		lv_obj_set_hidden(tx_bsc->tx_AmpTrigKeyMode.obj_bck,false);
		lv_obj_set_hidden(tx_bsc->tx_AmpTrigKeyMode.num_bck,false);

		if(txSaveVal.ampTrig_KeyMode == 1)////0->手动  1->自动
		{
			lv_obj_set_hidden(tx_bsc->tx_AmpTrigKeyAutoProg.obj_bck,false);
			lv_obj_set_hidden(tx_bsc->tx_AmpTrigKeyAutoProg.num_bck,false);

			lv_obj_set_hidden(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck,false);
			lv_obj_set_hidden(tx_bsc->tx_AmpTrigKeyAutoWpm.num_bck,false);
		}
	}
}
static void tx_modu_dis_refresh(void)
{
	if(txSaveVal.moduONOFF_value == 1)//0->OFF  1->ON
	{
		lv_obj_set_hidden(tx_bsc->tx_moduTrig.obj_bck,false);
		lv_obj_set_hidden(tx_bsc->tx_moduTrig.num_bck,false);
		if(txSaveVal.moduTrig_mode == 2)//key
		{
			lv_obj_set_hidden(tx_bsc->tx_moduTrigKeyMode.obj_bck,false);
			lv_obj_set_hidden(tx_bsc->tx_moduTrigKeyMode.num_bck,false);
			if(txSaveVal.moduTrig_KeyMode == 1)////0->手动  1->自动
			{
				lv_obj_set_hidden(tx_bsc->tx_moduTrigKeyAutoProg.obj_bck,false);
				lv_obj_set_hidden(tx_bsc->tx_moduTrigKeyAutoProg.num_bck,false);

				lv_obj_set_hidden(tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck,false);
				lv_obj_set_hidden(tx_bsc->tx_moduTrigKeyAutoWpm.num_bck,false);
			}
		}
		lv_obj_set_hidden(tx_bsc->moduBckObj[1],false);
		lv_obj_set_hidden(tx_bsc->moduBckObj[2],false);
		if(txSaveVal.moduSigSrcMode == 0)////0->local 1->mic 2->存储文件
		{
			if(txSaveVal.moduMode == 0)//;//0->AM 1->FM 2->PM 3->DSB 4->USB 5->LSB 6->IQ
			{
				lv_obj_set_hidden(tx_bsc->tx_am.Am_bck,false);
				if(txSaveVal.moduSigSrcType == 3)////0->本机Mic 1->手咪Mic  2->local_单音 3->local_方波 4->local_三角波
				{
					lv_obj_set_hidden(tx_bsc->tx_am.Am_Duty.obj_bck,false);
					lv_obj_set_hidden(tx_bsc->tx_am.Am_Duty.num_bck,false);
					lv_obj_set_hidden(tx_bsc->tx_am.Am_Duty.obj_unit,false);
				}
			}
			else if(txSaveVal.moduMode == 1)
			{
				lv_obj_set_hidden(tx_bsc->tx_fm.Fm_bck,false);
				if(txSaveVal.moduSigSrcType == 3)////0->本机Mic 1->手咪Mic  2->local_单音 3->local_方波 4->local_三角波
				{
					lv_obj_set_hidden(tx_bsc->tx_fm.Fm_Duty.obj_bck,false);
					lv_obj_set_hidden(tx_bsc->tx_fm.Fm_Duty.num_bck,false);
					lv_obj_set_hidden(tx_bsc->tx_fm.Fm_Duty.obj_unit,false);
				}
			}
			else if(txSaveVal.moduMode == 2)
			{
				lv_obj_set_hidden(tx_bsc->tx_pm.Pm_bck,false);
				if(txSaveVal.moduSigSrcType == 3)////0->本机Mic 1->手咪Mic  2->local_单音 3->local_方波 4->local_三角波
				{
					lv_obj_set_hidden(tx_bsc->tx_pm.Pm_Duty.obj_bck,false);
					lv_obj_set_hidden(tx_bsc->tx_pm.Pm_Duty.num_bck,false);
					lv_obj_set_hidden(tx_bsc->tx_pm.Pm_Duty.obj_unit,false);
				}
			}
		}
	}
}
void tx_sigSrcTypeRefresh(void)
{
	if(txSaveVal.moduSigSrcMode == 1)
	{
		if(txSaveVal.moduSigSrcType > 1)
		{
			txSaveVal.moduSigSrcType = 0;
		}
	}
	else if(txSaveVal.moduSigSrcMode == 0)
	{
		if(txSaveVal.moduSigSrcType < 2)
		{
			txSaveVal.moduSigSrcType = 2;
		}
	}
	txModuSignalSrouceTypeRefresh(txSaveVal.moduSigSrcType);
}
void tx_dis_refresh(void)
{
	tx_set_hidden_true();
	tx_bsc_dis_refresh();
	tx_modu_dis_refresh();

	tx_sigSrcTypeRefresh();
}
