#include "app_tx_basic.h"
#include "app_tx_numkey.h"
#include "app_tx_EcdChg.h"
#include "../app_interface/app_interface_source.h"
static float txMax_Amp = 20.0;
static float txMin_Amp = 20.0;

static int8_t txMax_Amp_Cal = 0.0;
static int8_t txMax_AmpLiner_Cal = 0.0;
static void itf_setTxAmp(void);
static void txAmpUiNumRefresh(void);
static void txFreqExitNumKey(void)
{
	txInitButton();
	txModuFreqRefresh(txSaveVal.freq_value);
}
static void txFreqDgtKeyInit(uint8_t style);
static void txFreqSet(uint8_t style)
{
	txSaveVal.freq_value = (int64_t)(pubNumKey->set_value * 1e6 + 0.5);
	txSaveVal.freq_step = (int64_t)(pubNumKey->set_step * 1e6 + 0.5);
	itf_tx_setFreq(txSaveVal.freq_value);
	if(style == 1)return;
	itf_setTxAmp();
	txAmpUiNumRefresh();
	txFreqDgtKeyInit(1);
}
static void txFreqDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 5;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 12;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	if(txSaveVal.OutPort == PORT1)
	{
		pubNumKey->set_max_value = KC908FreqRange.TX_PORT1_MAXFREQ;
		pubNumKey->set_min_value = KC908FreqRange.TX_PORT1_MINFREQ;
	}
	else
	{
		pubNumKey->set_max_value = KC908FreqRange.TX_PORT2_MAXFREQ;
		pubNumKey->set_min_value = KC908FreqRange.TX_PORT2_MINFREQ;
	}

	pubNumKey->set_step =(double)(txSaveVal.freq_step/1e6);
	pubNumKey->set_value =(double)(txSaveVal.freq_value/1e6);

	pubNumKey->exit_refresh_button = txFreqExitNumKey;
	pubNumKey->set_value_fun = txFreqSet;

	pubNumKey->topObjBck = tx_bsc->tx_Freq.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_Freq.num_txt;
	pubNumKey->unitObj = tx_bsc->tx_Freq.obj_unit;

	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style =8;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = false;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_Freq.num_bck;
	snprintf(pubNumKey->unit,20,"%s","MHz");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int txFreqSet_enter(void * param)
{
//	printf_str("enter freq\n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txFreqEcdEnterInit();
	txFreqDgtKeyInit(0);
	return 0;
}


static void txChangeMaxMinAmp(void)
{
	if(txSaveVal.amp_value > txMax_Amp)
	{
		txSaveVal.amp_value = txMax_Amp;
	}
	else if(txSaveVal.amp_value < txMin_Amp)
	{
		txSaveVal.amp_value = txMin_Amp;
//		printf_str(secSave.amp_value)
	}
//	txOutMessage(src_lang_outAmpChanged[str_source.en_lan][APP_SOURCE_NAME],1);
}
static void txAmpUiNumRefresh(void)
{
	txAmpRefresh(txSaveVal.amp_value);
}
static void txAmpExitNumKey(void)
{
	txInitButton();
}

static void txAmpDgtKeyInit(uint8_t style);
static void txAmpSet(uint8_t style)
{
	txSaveVal.amp_value = (float)pubNumKey->set_value;
	txSaveVal.amp_step = (float)pubNumKey->set_step;

	itf_setTxAmp();//

	if(style == 1)return;
	txAmpDgtKeyInit(1);
}
static void txRefreshMaxAmp(void)
{
	uint8_t freq_index = (uint8_t)((txSaveVal.freq_value - 1)/1e3);
//	printf_str("freq_index = %d",freq_index);
	if(freq_index > 21)freq_index = 21;

	if(itf_get_current_lev(txSaveVal.OutPort,(uint64_t)(txSaveVal.freq_value *1e6 + 0.5),&txMax_Amp_Cal,&txMax_AmpLiner_Cal) == true)
	{
//		printf_str("txMax_Amp_Cal = %d\n",txMax_Amp_Cal);
		txMax_Amp = (double)txMax_Amp_Cal;
//		printf_str("txMax_Amp = %d\n",txMax_Amp);
		if(txSaveVal.amp_value <= txMax_AmpLiner_Cal)
		{
//			txNotCalObjRefresh(true);
		}
		else
		{
//			txNotCalObjRefresh(false);
		}
	}
	else
	{
//		txNotCalObjRefresh(false);
		if(txSaveVal.OutPort == PORT1)
		{
			txMax_Amp = (double)SrcAmpMaxArry[0][freq_index];
		}
		else
		{
			txMax_Amp = (double)SrcAmpMaxArry[1][freq_index];
		}
	}
	txMin_Amp = txMax_Amp - 119;
//	printf_str("NOW max FreqAmp = %f\n",txMax_Amp);
}
static void itf_setTxAmp(void)
{
	txRefreshMaxAmp();
	txChangeMaxMinAmp();
//	printf_str("txSaveVal.amp_value = %f\n",txSaveVal.amp_value);
	itf_tx_setAmp((float)(119 - (txMax_Amp - txSaveVal.amp_value)));
//	itf_tx_setAmp(txSaveVal.amp_value);
}
static void txAmpDgtKeyInit(uint8_t style)
{
	txRefreshMaxAmp();
	pubNumKey->data_accuracy.interger_long = 2;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;

	pubNumKey->set_max_value = txMax_Amp;
	pubNumKey->set_min_value = txMin_Amp;

	pubNumKey->set_step =(double)txSaveVal.amp_step;
	pubNumKey->set_value =(double)txSaveVal.amp_value;

	pubNumKey->exit_refresh_button = txAmpExitNumKey;
	pubNumKey->set_value_fun = txAmpSet;

	pubNumKey->topObjBck = tx_bsc->tx_Amp.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_Amp.num_txt;
	pubNumKey->unitObj = tx_bsc->tx_Amp.obj_unit;

	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style =20;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_Amp.num_bck;
	snprintf(pubNumKey->unit,20,"%s","dBm");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
static int txAmpSet_enter(void * param)
{
//	printf_str("enter amp \n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txAmpEcdEnterInit();
	txAmpDgtKeyInit(0);
	return 0;
}

/*****
 *
 ***AMP Trig Mode Auto Wpm
 *
 ***********/

static void txAmpTrigModeAutoWpmExitNumKey(void)
{
	txInitButton();
	txIfTrigModeAutoMenuButton(NULL);
	txAmpTrigKeyAutoWpmObjRefresh(txSaveVal.ampTrig_AutoWpm);
}
static void txAmpTrigModeAutoWpmDgtKeyInit(uint8_t style);
static void txAmpTrigModeAutoWpmSet(uint8_t style)
{
	txSaveVal.ampTrig_AutoWpm = (uint8_t)(pubNumKey->set_value + 0.5);
	txSaveVal.ampTrig_AutoWpm_step = (uint8_t)(pubNumKey->set_step + 0.5);
	itf_tx_AmpTrigKeyModeAutoWpm(txSaveVal.ampTrig_AutoWpm);
	if(style == 1)return;
	txAmpTrigModeAutoWpmDgtKeyInit(1);
}

static void txAmpTrigModeAutoWpmDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 4;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 99;
	pubNumKey->set_min_value = 5;
	pubNumKey->set_step =(double)(txSaveVal.ampTrig_AutoWpm_step);
	pubNumKey->set_value =(double)(txSaveVal.ampTrig_AutoWpm);
	pubNumKey->exit_refresh_button = txAmpTrigModeAutoWpmExitNumKey;
	pubNumKey->set_value_fun = txAmpTrigModeAutoWpmSet;
	pubNumKey->topObjBck = tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_AmpTrigKeyAutoWpm.num_txt;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle24;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style = 40;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_AmpTrigKeyAutoWpm.num_bck;
	snprintf(pubNumKey->unit,20,"%s","");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int txAmpTrigModeAutoWpmSet_enter(void * param)
{
//	printf_str("txAmpTrigModeAutoWpm:\n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txAmpTrigModeAutoWpmEcdEnterInit();
	txAmpTrigModeAutoWpmDgtKeyInit(0);
	return 0;
}
/***
 *
 *  PORT
 *
 ****/
static int txPortSetP1(void * param);
static void txChgPortButColorRefresh(uint8_t Port)
{
	if(Str_txMainMenuVFO.key1.shortdownfun == txPortSetP1)
	{
		txReturnButtonColor();
		switch(Port)
		{
			case 1:{
					txMainMenu.button1->background_color_index = 4;
				}break;
			case 2:{
					txMainMenu.button2->background_color_index = 4;
				}break;
		}
	}
}
static void txSwitchPortCHGFreq(void)
{
	if(txSaveVal.freq_value > 6e9)
	{
		txStopFun();
		txSaveVal.freq_value = 6e9;
		txModuFreqRefresh(txSaveVal.freq_value);
		TxOutMessage(tx_lg_outFreqChanged[str_tx.en_lan][APP_TX_NM],1);
	}
	else if(txSaveVal.freq_value < 70e6)
	{
		txStopFun();
		txSaveVal.freq_value = 70e6;
		txModuFreqRefresh(txSaveVal.freq_value);
		TxOutMessage(tx_lg_outFreqChanged[str_tx.en_lan][APP_TX_NM],1);
	}

}
static void txAmpNumSetNowRefreshMaxMinValue(void)
{
	if(pubNumKey->numUnitBck_obj == tx_bsc->tx_Amp.num_bck)
	{
		pubNumKey->set_max_value = txMax_Amp;
		pubNumKey->set_min_value = txMin_Amp;
		pubNumKey->set_value =txSaveVal.amp_value;
	}
}
static void txFreqNumSetNowRefreshMaxMinValue(void)
{
	if(pubNumKey->numUnitBck_obj == tx_bsc->tx_Freq.num_bck)
	{
		if(txSaveVal.OutPort == PORT1)
		{
			pubNumKey->set_max_value = KC908FreqRange.TX_PORT1_MAXFREQ;
			pubNumKey->set_min_value = KC908FreqRange.TX_PORT1_MINFREQ;
		}
		else
		{
			pubNumKey->set_max_value = KC908FreqRange.TX_PORT2_MAXFREQ;
			pubNumKey->set_min_value = KC908FreqRange.TX_PORT2_MINFREQ;
		}
		pubNumKey->set_value =txSaveVal.freq_value;
	}
}
static void txSwitchPortRefresh(void)
{
	init_tx_port_status();
	txPortRefresh(txSaveVal.OutPort);
	txChgPortButColorRefresh(txSaveVal.OutPort);
}
int txSwitchPort(void * param)
{
	if(txSaveVal.OutPort == PORT2)
	{
		txSaveVal.OutPort = PORT1;
	}
	else
	{
		txSaveVal.OutPort = PORT2;
		txSwitchPortCHGFreq();
	}
	itf_setTxAmp();
	txAmpUiNumRefresh();
	txAmpNumSetNowRefreshMaxMinValue();//更新正在设置amp的时候 的最大最小值
	txFreqNumSetNowRefreshMaxMinValue();//更新正在设置freq的时候 的最大最小值
	txSwitchPortRefresh();
	return 0;
}
static int txPortSelectExit(void * param)
{
	txReturnButtonColor();
	lv_obj_set_style(tx_bsc->tx_Port.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_Port.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
	txBsc_DgtAddSubBut();
	txBsc_MainMenuButton();
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdPortSel);
	return 0;
}
static void txPortSelectUi(void)
{
	lv_obj_set_style(tx_bsc->tx_Port.num_bck, &tx_bsc->tx_grp_style.NumSelStyle30);
	lv_obj_set_style(tx_bsc->tx_Port.num_txt,&tx_bsc->tx_grp_style.NumSelStyle30);
}
static int txPortSetP1(void * param)
{
	txSaveVal.OutPort = PORT1;
	txSwitchPortRefresh();
	return 0;
}
static int txPortSetP2(void * param)
{
	txSaveVal.OutPort = PORT2;
	txSwitchPortRefresh();
	return 0;
}
static void txPortSelectBut(void)
{
	txBsc_DgtButton();
	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,txSwitchPort);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,txSwitchPort);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txPortSelectExit);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,txSwitchPort);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,txSwitchPort);

	txModifybutton(&Str_txMainMenuVFO.key1,"P1",txPortSetP1);
	txModifybutton(&Str_txMainMenuVFO.key2,"P2",txPortSetP2);
	txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_source.en_lan][APP_SOURCE_NAME],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_source.en_lan][APP_SOURCE_NAME],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_source.en_lan][APP_SOURCE_NAME],txPortSelectExit);
	txChgPortButColorRefresh(txSaveVal.OutPort);
}

int txPort_enter(void * param)
{
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txPortEcdEnterInit();
	txPortSelectUi();
	txPortSelectBut();
	return 0;
}



/*****
 *
 *** Modu Mode Auto Wpm
 *
 ***********/

static void txModuModeAutoWpmExitNumKey(void)
{
	txInitButton();
	txModuTrigModeAutoMenuButton(NULL);
	txModuTrigKeyAutoWpmObjRefresh(txSaveVal.moduTrig_AutoWpm);
}
static void txModuModeAutoWpmDgtKeyInit(uint8_t style);
static void txModuModeAutoWpmSet(uint8_t style)
{
	txSaveVal.moduTrig_AutoWpm = (uint8_t)(pubNumKey->set_value + 0.5);
	txSaveVal.moduTrig_AutoWpm_step = (uint8_t)(pubNumKey->set_step + 0.5);
	itf_tx_ModuTrigKeyModeAutoWpm(txSaveVal.moduTrig_AutoWpm);
	if(style == 1)return;

	txModuModeAutoWpmDgtKeyInit(1);
}

static void txModuModeAutoWpmDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 4;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 99;
	pubNumKey->set_min_value = 5;
	pubNumKey->set_step =(double)(txSaveVal.moduTrig_AutoWpm_step);
	pubNumKey->set_value =(double)(txSaveVal.moduTrig_AutoWpm);
	pubNumKey->exit_refresh_button = txModuModeAutoWpmExitNumKey;
	pubNumKey->set_value_fun = txModuModeAutoWpmSet;
	pubNumKey->topObjBck = tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_moduTrigKeyAutoWpm.num_txt;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle24;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style = 40;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_moduTrigKeyAutoWpm.num_bck;
	snprintf(pubNumKey->unit,20,"%s","");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int txModuModeAutoWpmSet_enter(void * param)
{
//	printf_str("txModuModeAutoWpm:\n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuTrigModeAutoWpmEcdEnterInit();
	txModuModeAutoWpmDgtKeyInit(0);
	return 0;
}


/*****
 *
 *** Modu AM Freq
 *
 ***********/

static void txModuAmFreqExitNumKey(void)
{
	txInitButton();
	txModuAmMenuExit(NULL);
	txModuAmFreqRefresh(txSaveVal.AmFreq);
}
static void txModuAmFreqDgtKeyInit(uint8_t style);
static void txModuAmFreqSet(uint8_t style)
{
	txSaveVal.AmFreq = (int64_t)(pubNumKey->set_value * 1e6 + 0.5);
	txSaveVal.AmFreqStep = (int64_t)(pubNumKey->set_step * 1e6 + 0.5);
	itf_tx_setAmFreq(txSaveVal.AmFreq);
	if(style == 1)return;
	txModuAmFreqDgtKeyInit(1);
}

static void txModuAmFreqDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 8;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 1e3;//1G
	pubNumKey->set_min_value = 0.0001;//100HZ
	pubNumKey->set_step =(double)(txSaveVal.AmFreqStep / 1e6);
	pubNumKey->set_value =(double)(txSaveVal.AmFreq / 1e6);
	pubNumKey->exit_refresh_button = txModuAmFreqExitNumKey;
	pubNumKey->set_value_fun = txModuAmFreqSet;
	pubNumKey->topObjBck = tx_bsc->tx_am.Am_Freq.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_am.Am_Freq.num_txt;
	pubNumKey->unitObj = tx_bsc->tx_am.Am_Freq.obj_unit;
	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle30_w;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style = 21;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_am.Am_Freq.num_bck;
	snprintf(pubNumKey->unit,20,"%s","kHz");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int txModuAmFreqSet_enter(void * param)
{
//	printf_str("txModuAMFreqSet_enter:\n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuAmFreqEcdEnterInit();
	txModuAmFreqDgtKeyInit(0);
	return 0;
}

/*****
 *
 *** Modu AM Depth
 *
 ***********/

static void txModuAmDepthExitNumKey(void)
{
	txInitButton();
	txModuAmMenuExit(NULL);
	txModuAmDepthRefresh(txSaveVal.AmDepth);
}
static void txModuAmDepthDgtKeyInit(uint8_t style);
static void txModuAmDepthSet(uint8_t style)
{
	txSaveVal.AmDepth = (uint8_t)(pubNumKey->set_value + 0.5);
	txSaveVal.AmDepthStep = (uint8_t)(pubNumKey->set_step + 0.5);
	itf_tx_setAmDepth(txSaveVal.AmDepth);
	if(style == 1)return;
	txModuAmDepthDgtKeyInit(1);
}

static void txModuAmDepthDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 100;
	pubNumKey->set_min_value = 0;
	pubNumKey->set_step =(double)(txSaveVal.AmDepthStep);
	pubNumKey->set_value =(double)(txSaveVal.AmDepth);
	pubNumKey->exit_refresh_button = txModuAmDepthExitNumKey;
	pubNumKey->set_value_fun = txModuAmDepthSet;
	pubNumKey->topObjBck = tx_bsc->tx_am.Am_Depth.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_am.Am_Depth.num_txt;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle30_w;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style = 20;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_am.Am_Depth.num_bck;
	snprintf(pubNumKey->unit,20,"%s","%");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int txModuAmDepthSet_enter(void * param)
{
//	printf_str("txModuAMDepthSet_enter:\n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuAmDepthEcdEnterInit();
	txModuAmDepthDgtKeyInit(0);
	return 0;
}

/*****
 *
 *** Modu AM Duty
 *
 ***********/

static void txModuAmDutyExitNumKey(void)
{
	txInitButton();
	txModuAmMenuExit(NULL);
	txModuAmDutyRefresh(txSaveVal.AmDuty);
}
static void txModuAmDutyDgtKeyInit(uint8_t style);
static void txModuAmDutySet(uint8_t style)
{
	txSaveVal.AmDuty = (uint8_t)(pubNumKey->set_value + 0.5);
	txSaveVal.AmDutyStep = (uint8_t)(pubNumKey->set_step + 0.5);
	itf_tx_setAmDuty(txSaveVal.AmDuty);
	if(style == 1)return;
	txModuAmDutyDgtKeyInit(1);
}

static void txModuAmDutyDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 100;
	pubNumKey->set_min_value = 0;
	pubNumKey->set_step =(double)(txSaveVal.AmDutyStep);
	pubNumKey->set_value =(double)(txSaveVal.AmDuty);
	pubNumKey->exit_refresh_button = txModuAmDutyExitNumKey;
	pubNumKey->set_value_fun = txModuAmDutySet;
	pubNumKey->topObjBck = tx_bsc->tx_am.Am_Duty.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_am.Am_Duty.num_txt;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle30_w;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style = 20;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_am.Am_Duty.num_bck;
	snprintf(pubNumKey->unit,20,"%s","%");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int txModuAmDutySet_enter(void * param)
{
//	printf_str("txModuAMDutySet_enter:\n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuAmDutyEcdEnterInit();
	txModuAmDutyDgtKeyInit(0);
	return 0;
}


/*****
 *
 *** Modu FM Freq
 *
 ***********/

static void txModuFmFreqExitNumKey(void)
{
	txInitButton();
	txModuFmMenuExit(NULL);
	txModuFmFreqRefresh(txSaveVal.FmFreq);
}
static void txModuFmFreqDgtKeyInit(uint8_t style);
static void txModuFmFreqSet(uint8_t style)
{
	txSaveVal.FmFreq = (int64_t)(pubNumKey->set_value * 1e6 + 0.5);
	txSaveVal.FmFreqStep = (int64_t)(pubNumKey->set_step * 1e6 + 0.5);
	itf_tx_setFmFreq(txSaveVal.FmFreq);
	if(style == 1)return;
	txModuFmFreqDgtKeyInit(1);
}

static void txModuFmFreqDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 8;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 1e3;//1G
	pubNumKey->set_min_value = 0.0001;//100HZ
	pubNumKey->set_step =(double)(txSaveVal.FmFreqStep / 1e6);
	pubNumKey->set_value =(double)(txSaveVal.FmFreq / 1e6);
	pubNumKey->exit_refresh_button = txModuFmFreqExitNumKey;
	pubNumKey->set_value_fun = txModuFmFreqSet;
	pubNumKey->topObjBck = tx_bsc->tx_fm.Fm_Freq.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_fm.Fm_Freq.num_txt;
	pubNumKey->unitObj = tx_bsc->tx_fm.Fm_Freq.obj_unit;
	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle30_w;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style = 21;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_fm.Fm_Freq.num_bck;
	snprintf(pubNumKey->unit,20,"%s","kHz");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int txModuFmFreqSet_enter(void * param)
{
//	printf_str("txModuFmFreqSet_enter:\n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuFmFreqEcdEnterInit();
	txModuFmFreqDgtKeyInit(0);
	return 0;
}


/*****
 *
 *** Modu FM Dev
 *
 ***********/

static void txModuFmDeviationExitNumKey(void)
{
	txInitButton();
	txModuFmMenuExit(NULL);
	txModuFmDeviationRefresh(txSaveVal.FmDeviation);
}
static void txModuFmDeviationDgtKeyInit(uint8_t style);
static void txModuFmDeviationSet(uint8_t style)
{
	txSaveVal.FmDeviation = (int64_t)(pubNumKey->set_value * 1e6 + 0.5);
	txSaveVal.FmDeviationStep = (int64_t)(pubNumKey->set_step * 1e6 + 0.5);
	itf_tx_setFmDev(txSaveVal.FmDeviation);
	if(style == 1)return;
	txModuFmDeviationDgtKeyInit(1);
}

static void txModuFmDeviationDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 8;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 1e3;//1G
	pubNumKey->set_min_value = 0.0001;//100HZ
	pubNumKey->set_step =(double)(txSaveVal.FmDeviationStep / 1e6);
	pubNumKey->set_value =(double)(txSaveVal.FmDeviation / 1e6);
	pubNumKey->exit_refresh_button = txModuFmDeviationExitNumKey;
	pubNumKey->set_value_fun = txModuFmDeviationSet;
	pubNumKey->topObjBck = tx_bsc->tx_fm.Fm_Deviation.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_fm.Fm_Deviation.num_txt;
	pubNumKey->unitObj = tx_bsc->tx_fm.Fm_Deviation.obj_unit;
	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle30_w;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style = 21;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_fm.Fm_Deviation.num_bck;
	snprintf(pubNumKey->unit,20,"%s","kHz");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int txModuFmDeviationSet_enter(void * param)
{
//	printf_str("txModuFmDeviationSet_enter:\n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuFmDevEcdEnterInit();
	txModuFmDeviationDgtKeyInit(0);
	return 0;
}

/*****
 *
 *** Modu Fm Duty
 *
 ***********/

static void txModuFmDutyExitNumKey(void)
{
	txInitButton();
	txModuFmMenuExit(NULL);
	txModuFmDutyRefresh(txSaveVal.FmDuty);
}
static void txModuFmDutyDgtKeyInit(uint8_t style);
static void txModuFmDutySet(uint8_t style)
{
	txSaveVal.FmDuty = (uint8_t)(pubNumKey->set_value + 0.5);
	txSaveVal.FmDutyStep = (uint8_t)(pubNumKey->set_step + 0.5);
	itf_tx_setFmDuty(txSaveVal.FmDuty);
	if(style == 1)return;
	txModuFmDutyDgtKeyInit(1);
}

static void txModuFmDutyDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 100;
	pubNumKey->set_min_value = 0;
	pubNumKey->set_step =(double)(txSaveVal.FmDutyStep);
	pubNumKey->set_value =(double)(txSaveVal.FmDuty);
	pubNumKey->exit_refresh_button = txModuFmDutyExitNumKey;
	pubNumKey->set_value_fun = txModuFmDutySet;
	pubNumKey->topObjBck = tx_bsc->tx_fm.Fm_Duty.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_fm.Fm_Duty.num_txt;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle30_w;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style = 20;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_fm.Fm_Duty.num_bck;
	snprintf(pubNumKey->unit,20,"%s","%");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int txModuFmDutySet_enter(void * param)
{
//	printf_str("txModuFmDutySet_enter:\n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuFmDutyEcdEnterInit();
	txModuFmDutyDgtKeyInit(0);
	return 0;
}
/*****
 *
 *** Modu PM Freq
 *
 ***********/

static void txModuPmFreqExitNumKey(void)
{
	txInitButton();
	txModuPmMenuExit(NULL);
	txModuPmFreqRefresh(txSaveVal.PmFreq);
}
static void txModuPmFreqDgtKeyInit(uint8_t style);
static void txModuPmFreqSet(uint8_t style)
{
	txSaveVal.PmFreq = (int64_t)(pubNumKey->set_value * 1e6 + 0.5);
	txSaveVal.PmFreqStep = (int64_t)(pubNumKey->set_step * 1e6 + 0.5);
	itf_tx_setPmFreq(txSaveVal.PmFreq);
	if(style == 1)return;
	txModuPmFreqDgtKeyInit(1);
}

static void txModuPmFreqDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 8;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 1e3;//1G
	pubNumKey->set_min_value = 0.0001;//100HZ
	pubNumKey->set_step =(double)(txSaveVal.PmFreqStep / 1e6);
	pubNumKey->set_value =(double)(txSaveVal.PmFreq / 1e6);
	pubNumKey->exit_refresh_button = txModuPmFreqExitNumKey;
	pubNumKey->set_value_fun = txModuPmFreqSet;
	pubNumKey->topObjBck = tx_bsc->tx_pm.Pm_Freq.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_pm.Pm_Freq.num_txt;
	pubNumKey->unitObj = tx_bsc->tx_pm.Pm_Freq.obj_unit;
	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle30_w;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style = 21;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_pm.Pm_Freq.num_bck;
	snprintf(pubNumKey->unit,20,"%s","kHz");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int txModuPmFreqSet_enter(void * param)
{
//	printf_str("txModuPmFreqSet_enter:\n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuPmFreqEcdEnterInit();
	txModuPmFreqDgtKeyInit(0);
	return 0;
}

/*****
 *
 *** Modu Pm Dev
 *
 ***********/

static void txModuPmDeviationExitNumKey(void)
{
	txInitButton();
	txModuPmMenuExit(NULL);
	txModuPmDeviationRefresh(txSaveVal.PmDeviation);
}
static void txModuPmDeviationDgtKeyInit(uint8_t style);
static void txModuPmDeviationSet(uint8_t style)
{
	txSaveVal.PmDeviation = (uint8_t)(pubNumKey->set_value + 0.5);
	txSaveVal.PmDeviationStep = (uint8_t)(pubNumKey->set_step + 0.5);
	itf_tx_setPmDev(txSaveVal.PmDeviation);
	if(style == 1)return;
	txModuPmDeviationDgtKeyInit(1);
}

static void txModuPmDeviationDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 5;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 36000;
	pubNumKey->set_min_value = 0;
	pubNumKey->set_step =(double)(txSaveVal.PmDeviationStep);
	pubNumKey->set_value =(double)(txSaveVal.PmDeviation);
	pubNumKey->exit_refresh_button = txModuPmDeviationExitNumKey;
	pubNumKey->set_value_fun = txModuPmDeviationSet;
	pubNumKey->topObjBck = tx_bsc->tx_fm.Fm_Duty.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_fm.Fm_Duty.num_txt;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle30_w;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style = 20;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_fm.Fm_Duty.num_bck;
	snprintf(pubNumKey->unit,20,"%s","°");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int txModuPmDeviationSet_enter(void * param)
{
//	printf_str("txModuPmDeviationSet_enter:\n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuPmDevEcdEnterInit();
	txModuPmDeviationDgtKeyInit(0);
	return 0;
}

/*****
 *
 *** Modu Pm Duty
 *
 ***********/

static void txModuPmDutyExitNumKey(void)
{
	txInitButton();
	txModuPmMenuExit(NULL);
	txModuPmDutyRefresh(txSaveVal.PmDuty);
}
static void txModuPmDutyDgtKeyInit(uint8_t style);
static void txModuPmDutySet(uint8_t style)
{
	txSaveVal.PmDuty = (uint8_t)(pubNumKey->set_value + 0.5);
	txSaveVal.PmDutyStep = (uint8_t)(pubNumKey->set_step + 0.5);
	itf_tx_setPmDuty(txSaveVal.PmDuty);
	if(style == 1)return;
	txModuPmDutyDgtKeyInit(1);
}

static void txModuPmDutyDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 100;
	pubNumKey->set_min_value = 0;
	pubNumKey->set_step =(double)(txSaveVal.PmDutyStep);
	pubNumKey->set_value =(double)(txSaveVal.PmDuty);
	pubNumKey->exit_refresh_button = txModuPmDutyExitNumKey;
	pubNumKey->set_value_fun = txModuPmDutySet;
	pubNumKey->topObjBck = tx_bsc->tx_pm.Pm_Duty.obj_bck;
	pubNumKey->numObj = tx_bsc->tx_pm.Pm_Duty.num_txt;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &tx_bsc->tx_grp_style.NumNotSelStyle30_w;
	pubNumKey->Str_pubMainMenuVFO = &Str_txMainMenuVFO;
	pubNumKey->pubdgtbtn = &txDgtBtn;
	pubNumKey->pubMainMenu =&txMainMenu;
	pubNumKey->align_style = 20;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = tx_bsc->tx_pm.Pm_Duty.num_bck;
	snprintf(pubNumKey->unit,20,"%s","%");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static int txModuPmDutySet_enter(void * param)
{
//	printf_str("txModuPmDutySet_enter:\n");
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuPmDutyEcdEnterInit();
	txModuPmDutyDgtKeyInit(0);
	return 0;
}
/************
 *
 *
 * ECD CHG
 *
 *
 *********/
int txEcdFreqSel(void * param)
{
	txFreqSet_enter(param);
	return 0;
}

int txEcdAmpSel(void * param)
{
	txAmpSet_enter(param);
	return 0;
}

int txEcdAmpTrigSel(void * param)
{
	txAmpTrig_enter(param);
	return 0;
}

int txEcdAmpTrigModeSel(void * param)
{
	txAmpTrigMode_enter(param);
	return 0;
}

int txEcdAmpTrigModeAutoProgSel(void * param)
{
	txAmpTrigModeAutoProg_enter(param);
	return 0;
}

int txEcdAmpTrigModeAutoWpmSel(void * param)
{
	txAmpTrigModeAutoWpmSet_enter(param);
	return 0;
}

int txEcdPortSel(void * param)
{
	txPort_enter(param);
	return 0;
}
int txEcdModuONOFFSel(void * param)
{
	txModuONOFF_enter(param);
	return 0;
}
int txEcdModuTrigSel(void * param)
{
	txModuTrig_enter(param);
	return 0;
}
int txEcdModuTrigModeSel(void * param)
{
	txModuTrigMode_enter(param);
	return 0;
}
int txEcdModuTrigModeAutoProgSel(void * param)
{
	txModuTrigModeAutoProg_enter(param);
	return 0;
}
int txEcdModuTrigModeAutoWpmSel(void * param)
{
	txModuModeAutoWpmSet_enter(param);
	return 0;
}
int txEcdModuModeSel(void * param)
{
	txModuMode_enter(param);
	return 0;
}
int txEcdModuSignalSel(void * param)
{
	txModuSignal_enter(param);
	return 0;
}
int txEcdModuSignalTypeSel(void * param)
{
	txModuSignalType_enter(param);
	return 0;
}
int txEcdModuAMFreqSel(void * param)
{
	txModuAmFreqSet_enter(param);
	return 0;
}
int txEcdModuAMDepthSel(void * param)
{
	txModuAmDepthSet_enter(param);
	return 0;
}
int txEcdModuAMDutySel(void * param)
{
	txModuAmDutySet_enter(param);
	return 0;
}
int txEcdModuFMFreqSel(void * param)
{
	txModuFmFreqSet_enter(param);
	return 0;
}
int txEcdModuFMDevSel(void * param)
{
	txModuFmDeviationSet_enter(param);
	return 0;
}
int txEcdModuFMDutySel(void * param)
{
	txModuFmDutySet_enter(param);
	return 0;
}
int txEcdModuPMFreqSel(void * param)
{
	txModuPmFreqSet_enter(param);
	return 0;
}
int txEcdModuPMDevSel(void * param)
{
	txModuPmDeviationSet_enter(param);
	return 0;
}
int txEcdModuPMDutySel(void * param)
{
	txModuPmDutySet_enter(param);
	return 0;
}
void txEcdModuSetInitChange(uint8_t ID,bool isOld)
{
	if(isOld == false)
	{
		switch(ID)
		{
			case(1):{

					txFreqDgtKeyInit(1);
					break;
			}
			case(2):{

					txAmpDgtKeyInit(1);
					break;
			}
			case(7):{
					txAmpTrigModeAutoWpmDgtKeyInit(1);
					break;
			}
			case(20):{
					txModuAmFreqDgtKeyInit(1);
					break;
			}
			case(21):{
					txModuAmDepthDgtKeyInit(1);
					break;
			}
			case(22):{
					txModuAmDutyDgtKeyInit(1);
					break;
			}
			case(30):{
					txModuFmFreqDgtKeyInit(1);
					break;
			}
			case(31):{
					txModuFmDeviationDgtKeyInit(1);
					break;
			}
			case(32):{
					txModuFmDutyDgtKeyInit(1);
					break;
			}
			case(40):{
					txModuPmFreqDgtKeyInit(1);
					break;
			}
			case(41):{
					txModuPmDeviationDgtKeyInit(1);
					break;
			}
			case(42):{
					txModuPmDutyDgtKeyInit(1);
					break;
			}
			default:
			{
				break;
			}
		}
	}
	else
	{
		pubNumKey_enter_exit();
	}
}


