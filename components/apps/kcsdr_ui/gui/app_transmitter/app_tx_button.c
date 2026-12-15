#include "app_tx_numkey.h"
#include "app_tx_basic.h"
#include "app_tx_EcdChg.h"
/***
 *
 * ** AMP Trig
 *
 *****/

static void txIfTrigMenuButColorRefresh(void);
static int txAmpTrigSelectExit(void * param);
static void txIfTrigMenuButton(void);
static void txIfTrigKeyModeCheckRefresh(void)
{
	if(txSaveVal.ampTrig_mode == 2)
	{
		if(txSaveVal.moduTrig_mode == 2)
		{
			txSaveVal.moduTrig_mode = 0;
			txModuTrigObjRefresh(txSaveVal.moduTrig_mode);
		}
	}
}
static void txIfTrigMenuRefresh(void)
{
	txAmpTrigObjRefresh(txSaveVal.ampTrig_mode);
	txIfTrigKeyModeCheckRefresh();
	tx_dis_refresh();
	txIfTrigMenuButColorRefresh();
	txIfTrigMenuButton();
}
static int txIfTrigContinue(void * param)
{
	txSaveVal.ampTrig_mode = 0;
	txIfTrigMenuRefresh();

	return 0;
}

static int txIfTrigPtt(void * param)
{
	txSaveVal.ampTrig_mode = 1;
	txIfTrigMenuRefresh();
	return 0;
}

static int txIfTrigKey(void * param)
{
	txSaveVal.ampTrig_mode = 2;
	txIfTrigMenuRefresh();
	return 0;
}
//txIfTrig
static int txIfTrigSeletAdd(void * param)
{
	if(txSaveVal.ampTrig_mode < 2)
	{
		txSaveVal.ampTrig_mode++;
	}
	else
	{
		txSaveVal.ampTrig_mode = 0;
	}
	txIfTrigMenuRefresh();
	return 0;
}
static int txIfTrigSeletSub(void * param)
{
	if(txSaveVal.ampTrig_mode > 0)
	{
		txSaveVal.ampTrig_mode--;
	}
	else
	{
		txSaveVal.ampTrig_mode = 2;
	}
	txIfTrigMenuRefresh();
	return 0;
}
//刷新IFTrig的按键颜色
static void txIfTrigMenuButColorRefresh(void)
{
	if(Str_txMainMenuVFO.key1.shortdownfun == txIfTrigContinue)
	{
		txReturnButtonColor();
		if(txSaveVal.ampTrig_mode == 0)
		{
			txMainMenu.button1->background_color_index = 4;
		}
		else if(txSaveVal.ampTrig_mode == 1)
		{
			txMainMenu.button2->background_color_index = 4;
		}
		else if(txSaveVal.ampTrig_mode == 2)
		{
			txMainMenu.button3->background_color_index = 3;
		}
	}
}
static void txIfTrigMenuButton(void)
{
	txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_continue[str_tx.en_lan][APP_TX_NM],txIfTrigContinue);
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_ptt[str_tx.en_lan][APP_TX_NM],txIfTrigPtt);
	if(txSaveVal.ampTrig_mode != 2)
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_Pkey[str_tx.en_lan][APP_TX_NM],txIfTrigKey);
	else
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_Pkey[str_tx.en_lan][APP_TX_NM],txAmpTrigMode_enter);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txAmpTrigSelectExit);
}

static void tx_if_trigBut(void)
{
	txBsc_DgtButton();
	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,txIfTrigSeletAdd);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,txIfTrigSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txAmpTrigSelectExit);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,txIfTrigSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,txIfTrigSeletAdd);
	txIfTrigMenuButton();
	txIfTrigMenuButColorRefresh();
}

static int txAmpTrigSelectExit(void * param)
{
	txReturnButtonColor();
	lv_obj_set_style(tx_bsc->tx_AmpTrig.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_AmpTrig.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
	txBsc_DgtAddSubBut();
	txBsc_MainMenuButton();
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdAmpTrigSel);
	return 0;
}

static void txAmpTrigSelectUi(void)
{
	lv_obj_set_style(tx_bsc->tx_AmpTrig.num_bck, &tx_bsc->tx_grp_style.NumSelStyle30);
	lv_obj_set_style(tx_bsc->tx_AmpTrig.num_txt,&tx_bsc->tx_grp_style.NumSelStyle30);
}

int txAmpTrig_enter(void * param)
{
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txAmpTrigEcdEnterInit();
	txAmpTrigSelectUi();
	tx_if_trigBut();
	return 0;
}


/***
 *
 *AMP Trig KEY Mode
 *
 ****/
static int txIfTrigKeyModeManu(void * param);
//int txIfTrigModeAutoMenuButton(void * param);
static void txIfTrigModeMenuButton(void);
static void txAmpTrigModeSelectUi(void)
{
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.num_bck, &tx_bsc->tx_grp_style.NumSelStyle30);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.num_txt,&tx_bsc->tx_grp_style.NumSelStyle30);
}
//刷新IFTrig的按键颜色
static void txIfTrigModeMenuButColorRefresh(void)
{
	if(Str_txMainMenuVFO.key2.shortdownfun == txIfTrigKeyModeManu)
	{
		txReturnButtonColor();
		if(txSaveVal.ampTrig_KeyMode == 1)
		{
			txMainMenu.button1->background_color_index = 3;
		}
		else
		{
			txMainMenu.button2->background_color_index = 4;
		}
	}
}
static void txIfTrigKeyModeRefresh(void)
{
	txAmpTrigKeyModeObjRefresh(txSaveVal.ampTrig_KeyMode);
	tx_dis_refresh();
	txIfTrigModeMenuButColorRefresh();
	txIfTrigModeMenuButton();
}
static int txIfTrigKeyModeAuto(void * param)
{
	txSaveVal.ampTrig_KeyMode = 1;
	txIfTrigKeyModeRefresh();
	return 0;
}
static int txIfTrigKeyModeManu(void * param)
{
	txSaveVal.ampTrig_KeyMode = 0;
	txIfTrigKeyModeRefresh();
	return 0;
}
//txIfTrig
static int txIfTrigModeSeletAdd(void * param)
{
	if(txSaveVal.ampTrig_KeyMode < 1)
	{
		txSaveVal.ampTrig_KeyMode++;
	}
	else
	{
		txSaveVal.ampTrig_KeyMode = 0;
	}
	txIfTrigKeyModeRefresh();
	return 0;
}
static int txIfTrigModeSeletSub(void * param)
{
	if(txSaveVal.ampTrig_KeyMode > 0)
	{
		txSaveVal.ampTrig_KeyMode--;
	}
	else
	{
		txSaveVal.ampTrig_KeyMode = 1;
	}
	txIfTrigKeyModeRefresh();
	return 0;
}
static int txIfTrigModeMenuExit(void * param)
{
	txAmpTrig_enter(param);
	return 0;
}
static int txIfTrigModeEcdExit(void * param)
{
	txReturnButtonColor();
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
	txBsc_DgtAddSubBut();
	txBsc_MainMenuButton();
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdAmpTrigModeSel);
	return 0;
}
static void txIfTrigModeMenuButton(void)
{
	if(txSaveVal.ampTrig_KeyMode == 1)
	{
		txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_Auto[str_tx.en_lan][APP_TX_NM],txIfTrigModeAutoMenuButton);
	}
	else
	{
		txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_Auto[str_tx.en_lan][APP_TX_NM],txIfTrigKeyModeAuto);
	}
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_Manual[str_tx.en_lan][APP_TX_NM],txIfTrigKeyModeManu);
	txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txIfTrigModeMenuExit);
}
static void tx_if_trigModeBut(void)
{
	txBsc_DgtButton();
	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,txIfTrigModeSeletAdd);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,txIfTrigModeSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txIfTrigModeEcdExit);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,txIfTrigModeSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,txIfTrigModeSeletAdd);
	txIfTrigModeMenuButton();
	txIfTrigModeMenuButColorRefresh();
}

int txAmpTrigMode_enter(void * param)
{
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txAmpTrigModeEcdEnterInit();
	txAmpTrigModeSelectUi();
	tx_if_trigModeBut();
	return 0;
}

int txIfTrigModeAutoMenuButton(void * param)
{
	txReturnButtonColor();
	txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_keyProg[str_tx.en_lan][APP_TX_NM],txAmpTrigModeAutoProg_enter);
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_keywpm[str_tx.en_lan][APP_TX_NM],txEcdAmpTrigModeAutoWpmSel);
	txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txAmpTrigMode_enter);
	return 0;
}
/*****
 *
 ***AMP Trig Mode Auto Prog
 *
 ***********/
static int txIfTrigModeAutoProgLLRS(void * param);
static void txAmpTrigModeAutoProgSelectUi(void)
{
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.num_bck, &tx_bsc->tx_grp_style.NumSelStyle24);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.num_txt,&tx_bsc->tx_grp_style.NumSelStyle24);
}
//刷新IFTrig的按键颜色
static void txIfTrigModeAutoProgMenuButColorRefresh(void)
{
	if(Str_txMainMenuVFO.key1.shortdownfun == txIfTrigModeAutoProgLLRS)
	{
		txReturnButtonColor();
		if(txSaveVal.ampTrig_KeyAutoProgMode == 0)
		{
			txMainMenu.button1->background_color_index = 4;
		}
		else
		{
			txMainMenu.button2->background_color_index = 4;
		}
	}
}
static void txIfTrigModeAutoProgRefresh(void)
{
	txAmpTrigKeyAutoProgObjRefresh(txSaveVal.ampTrig_KeyAutoProgMode);
	tx_dis_refresh();
	txIfTrigModeAutoProgMenuButColorRefresh();
}
//txIfTrig
static int txIfTrigModeAutoProgSeletAdd(void * param)
{
	if(txSaveVal.ampTrig_KeyAutoProgMode == 0)
	{
		txSaveVal.ampTrig_KeyAutoProgMode = 1;
	}
	else
	{
		txSaveVal.ampTrig_KeyAutoProgMode = 0;
	}
	txIfTrigModeAutoProgRefresh();
	return 0;
}
static int txIfTrigModeAutoProgSeletSub(void * param)
{
	if(txSaveVal.ampTrig_KeyAutoProgMode == 0)
	{
		txSaveVal.ampTrig_KeyAutoProgMode = 1;
	}
	else
	{
		txSaveVal.ampTrig_KeyAutoProgMode = 0;
	}
	txIfTrigModeAutoProgRefresh();
	return 0;
}
static int txIfTrigModeAutoProgMenuExit(void * param)
{
	txIfTrigModeAutoMenuButton(param);
	return 0;
}
static int txIfTrigModeAutoProgEcdExit(void * param)
{
	txReturnButtonColor();
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle24);
	txBsc_DgtAddSubBut();
	txBsc_MainMenuButton();
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdAmpTrigModeAutoProgSel);
	return 0;
}
static int txIfTrigModeAutoProgLLRS(void * param)
{
	txSaveVal.ampTrig_KeyAutoProgMode = 0;
	txIfTrigModeAutoProgRefresh();
	return 0;
}
static int txIfTrigModeAutoProgLSRL(void * param)
{
	txSaveVal.ampTrig_KeyAutoProgMode = 1;
	txIfTrigModeAutoProgRefresh();
	return 0;
}
static void txIfTrigModeAutoProgMenuButton(void)
{
	txModifybutton(&Str_txMainMenuVFO.key1,"LLRS",txIfTrigModeAutoProgLLRS);
	txModifybutton(&Str_txMainMenuVFO.key2,"LSRL",txIfTrigModeAutoProgLSRL);
	txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txIfTrigModeAutoProgMenuExit);
}
static void tx_if_trigModeAutoProgBut(void)
{
	txBsc_DgtButton();
	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,txIfTrigModeAutoProgSeletAdd);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,txIfTrigModeAutoProgSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txIfTrigModeAutoProgEcdExit);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,txIfTrigModeAutoProgSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,txIfTrigModeAutoProgSeletAdd);
	txIfTrigModeAutoProgMenuButton();
	txIfTrigModeAutoProgMenuButColorRefresh();
}
int txAmpTrigModeAutoProg_enter(void * param)
{
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txAmpTrigModeAutoProgEcdEnterInit();
	txAmpTrigModeAutoProgSelectUi();
	tx_if_trigModeAutoProgBut();
	return 0;
}

/*****
 *
 ***AMP Trig ModuONOFF
 *
 ***********/
//static int txModuONOFFManu(void * param);
//int txModuONOFFAutoMenuButton(void * param);
static void txModuONOFFMenuButton(void);
static void txModuONOFFSelectUi(void)
{
	lv_obj_set_style(tx_bsc->tx_moduONOFF.num_bck, &tx_bsc->tx_grp_style.NumSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduONOFF.num_txt,&tx_bsc->tx_grp_style.NumSelStyle30);
}
//刷新ModuONOFF的按键颜色
static void txModuONOFFMenuButColorRefresh(void)
{
//	if(Str_txMainMenuVFO.key2.shortdownfun == NULL)
//	{
		txReturnButtonColor();
		if(txSaveVal.moduONOFF_value == 1)
		{
			txMainMenu.button1->background_color_index = 4;
		}
		else
		{
			txMainMenu.button2->background_color_index = 4;
		}
//	}
}
static void txModuONOFFRefresh(void)
{
	txModuOnOFFRefresh(txSaveVal.moduONOFF_value);
	tx_dis_refresh();
	txModuONOFFMenuButton();
	txModuONOFFMenuButColorRefresh();
}
static int txModuONOFF_ON(void * param)
{
	txSaveVal.moduONOFF_value = 1;
	txModuONOFFRefresh();
	return 0;
}
static int txModuONOFF_OFF(void * param)
{
	txSaveVal.moduONOFF_value = 0;
	txModuONOFFRefresh();
	return 0;
}
////ModuONOFF
static int txModuONOFFSeletAdd(void * param)
{
	if(txSaveVal.moduONOFF_value < 1)
	{
		txSaveVal.moduONOFF_value++;
	}
	else
	{
		txSaveVal.moduONOFF_value = 0;
	}
	txModuONOFFRefresh();
	return 0;
}
static int txModuONOFFSeletSub(void * param)
{
	if(txSaveVal.moduONOFF_value > 0)
	{
		txSaveVal.moduONOFF_value--;
	}
	else
	{
		txSaveVal.moduONOFF_value = 1;
	}
	txModuONOFFRefresh();
	return 0;
}
static int tx_ModuMenuBut(void * param);
static int tx_ModuMenuBut2(void * param);
static int txModuONOFFMenuExit(void * param)
{
	tx_ModuMenuBut(param);
	lv_obj_set_style(tx_bsc->tx_moduONOFF.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduONOFF.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuONOFFSel);
	return 0;
}
//static int txModuONOFFEcdExit(void * param)
//{
//	txReturnButtonColor();
//	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
//	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
//	txBsc_DgtAddSubBut();
//	txBsc_MainMenuButton();
//	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuONOFFSel);
//	return 0;
//}
static void txModuONOFFMenuButton(void)
{
	txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_On[str_tx.en_lan][APP_TX_NM],txModuONOFF_ON);
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_Off[str_tx.en_lan][APP_TX_NM],txModuONOFF_OFF);
	txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txModuONOFFMenuExit);
}
static void tx_ModuONOFFAddSubBut(void)
{
	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,txModuONOFFSeletAdd);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,txModuONOFFSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txModuONOFFMenuExit);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,txModuONOFFSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,txModuONOFFSeletAdd);
}
static void tx_ModuONOFFBut(void)
{
	txBsc_DgtButton();
	tx_ModuONOFFAddSubBut();
	txModuONOFFMenuButton();
	txModuONOFFMenuButColorRefresh();
}

int txModuONOFF_enter(void * param)
{
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuONOFFEcdEnterInit();
	txModuONOFFSelectUi();
	tx_ModuONOFFBut();
	return 0;
}
/***
 *
 * MODU TRIGGER
 *
 ****/
static void txIfModuTrigMenuButColorRefresh(void);
static int txModuTrigSelectExit(void * param);
static void txIfModuTrigMenuButton(void);
static void txModuTrigKeyModeCheckRefresh(void)
{
	if(txSaveVal.moduTrig_mode == 2)
	{
		if(txSaveVal.ampTrig_mode == 2)
		{
			txSaveVal.ampTrig_mode = 0;
			txAmpTrigObjRefresh(txSaveVal.ampTrig_mode);
		}
	}
}
static void txIfModuTrigRefresh(void)
{
	txModuTrigObjRefresh(txSaveVal.moduTrig_mode);
	txModuTrigKeyModeCheckRefresh();
	tx_dis_refresh();
	txIfModuTrigMenuButColorRefresh();
	txIfModuTrigMenuButton();
}
static int txIfModuTrigContinue(void * param)
{
	txSaveVal.moduTrig_mode = 0;
	txIfModuTrigRefresh();
	return 0;
}

static int txIfModuTrigPtt(void * param)
{
	txSaveVal.moduTrig_mode = 1;
	txIfModuTrigRefresh();
	return 0;
}

static int txIfModuTrigKey(void * param)
{
	txSaveVal.moduTrig_mode = 2;
	txIfModuTrigRefresh();

	return 0;
}
//txIfModuTrig
static int txIfModuTrigSeletAdd(void * param)
{
	if(txSaveVal.moduTrig_mode < 2)
	{
		txSaveVal.moduTrig_mode++;
	}
	else
	{
		txSaveVal.moduTrig_mode = 0;
	}
	txIfModuTrigRefresh();
	return 0;
}
static int txIfModuTrigSeletSub(void * param)
{
	if(txSaveVal.moduTrig_mode > 0)
	{
		txSaveVal.moduTrig_mode--;
	}
	else
	{
		txSaveVal.moduTrig_mode = 2;
	}
	txIfModuTrigRefresh();
	return 0;
}
//刷新IFModuTrig的按键颜色
static void txIfModuTrigMenuButColorRefresh(void)
{
	if(Str_txMainMenuVFO.key1.shortdownfun == txIfModuTrigContinue)
	{
		txReturnButtonColor();
		if(txSaveVal.moduTrig_mode == 0)
		{
			txMainMenu.button1->background_color_index = 4;
		}
		else if(txSaveVal.moduTrig_mode == 1)
		{
			txMainMenu.button2->background_color_index = 4;
		}
		else if(txSaveVal.moduTrig_mode == 2)
		{
			txMainMenu.button3->background_color_index = 3;
		}
	}
}
static void txIfModuTrigMenuButton(void)
{
	txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_continue[str_tx.en_lan][APP_TX_NM],txIfModuTrigContinue);
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_ptt[str_tx.en_lan][APP_TX_NM],txIfModuTrigPtt);
	if(txSaveVal.moduTrig_mode != 2)
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_Pkey[str_tx.en_lan][APP_TX_NM],txIfModuTrigKey);
	else
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_Pkey[str_tx.en_lan][APP_TX_NM],txModuTrigMode_enter);
//		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_Pkey[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txModuTrigSelectExit);
}
//
static void tx_if_ModuTrigBut(void)
{
	txBsc_DgtButton();
	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,txIfModuTrigSeletAdd);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,txIfModuTrigSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txModuTrigSelectExit);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,txIfModuTrigSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,txIfModuTrigSeletAdd);
	txIfModuTrigMenuButton();
	txIfModuTrigMenuButColorRefresh();
}

static int txModuTrigSelectExit(void * param)
{
	txReturnButtonColor();
	lv_obj_set_style(tx_bsc->tx_moduTrig.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduTrig.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
	txBsc_DgtAddSubBut();
//	txBsc_MainMenuButton();
	tx_ModuMenuBut(param);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuTrigSel);
	return 0;
}

static void txModuTrigSelectUi(void)
{
	lv_obj_set_style(tx_bsc->tx_moduTrig.num_bck, &tx_bsc->tx_grp_style.NumSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduTrig.num_txt,&tx_bsc->tx_grp_style.NumSelStyle30);
}

int txModuTrig_enter(void * param)
{
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuTrigEcdEnterInit();
	txModuTrigSelectUi();
	tx_if_ModuTrigBut();
	return 0;
}
/***
 *
 *Modu KEY Mode
 *
 ****/
static int txModuTrigKeyModeManu(void * param);

static void txModuTrigModeMenuButton(void);
static void txModuTrigModeSelectUi(void)
{
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.num_bck, &tx_bsc->tx_grp_style.NumSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.num_txt,&tx_bsc->tx_grp_style.NumSelStyle30);
}
//刷新ModuTrig的按键颜色
static void txModuTrigModeMenuButColorRefresh(void)
{
	if(Str_txMainMenuVFO.key2.shortdownfun == txModuTrigKeyModeManu)
	{
		txReturnButtonColor();
		if(txSaveVal.moduTrig_KeyMode == 1)
		{
			txMainMenu.button1->background_color_index = 3;
		}
		else
		{
			txMainMenu.button2->background_color_index = 4;
		}
	}
}
static void txModuTrigKeyModeRefresh(void)
{
	txModuTrigKeyModeObjRefresh(txSaveVal.moduTrig_KeyMode);
	tx_dis_refresh();
	txModuTrigModeMenuButColorRefresh();
	txModuTrigModeMenuButton();
}
static int txModuTrigKeyModeAuto(void * param)
{
	txSaveVal.moduTrig_KeyMode = 1;
	txModuTrigKeyModeRefresh();
	return 0;
}
static int txModuTrigKeyModeManu(void * param)
{
	txSaveVal.moduTrig_KeyMode = 0;
	txModuTrigKeyModeRefresh();
	return 0;
}
//txModuTrig
static int txModuTrigModeSeletAdd(void * param)
{
	if(txSaveVal.moduTrig_KeyMode < 1)
	{
		txSaveVal.moduTrig_KeyMode++;
	}
	else
	{
		txSaveVal.moduTrig_KeyMode = 0;
	}
	txModuTrigKeyModeRefresh();
	return 0;
}
static int txModuTrigModeSeletSub(void * param)
{
	if(txSaveVal.moduTrig_KeyMode > 0)
	{
		txSaveVal.moduTrig_KeyMode--;
	}
	else
	{
		txSaveVal.moduTrig_KeyMode = 1;
	}
	txModuTrigKeyModeRefresh();
	return 0;
}
static int txModuTrigModeMenuExit(void * param)
{
	txModuTrig_enter(param);
	return 0;
}
static int txModuTrigModeEcdExit(void * param)
{
	txReturnButtonColor();
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
	txBsc_DgtAddSubBut();
	txBsc_MainMenuButton();
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuTrigModeSel);
	return 0;
}
static void txModuTrigModeMenuButton(void)
{
	if(txSaveVal.moduTrig_KeyMode == 1)
	{
		txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_Auto[str_tx.en_lan][APP_TX_NM],txModuTrigModeAutoMenuButton);
	}
	else
	{
		txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_Auto[str_tx.en_lan][APP_TX_NM],txModuTrigKeyModeAuto);
	}
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_Manual[str_tx.en_lan][APP_TX_NM],txModuTrigKeyModeManu);
	txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txModuTrigModeMenuExit);
}
static void tx_ModuTrigModeBut(void)
{
	txBsc_DgtButton();
	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,txModuTrigModeSeletAdd);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,txModuTrigModeSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txModuTrigModeEcdExit);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,txModuTrigModeSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,txModuTrigModeSeletAdd);
	txModuTrigModeMenuButton();
	txModuTrigModeMenuButColorRefresh();
}

int txModuTrigMode_enter(void * param)
{
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuTrigModeEcdEnterInit();
	txModuTrigModeSelectUi();
	tx_ModuTrigModeBut();
	return 0;
}

int txModuTrigModeAutoMenuButton(void * param)
{
	txReturnButtonColor();
	txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_keyProg[str_tx.en_lan][APP_TX_NM],txModuTrigModeAutoProg_enter);
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_keywpm[str_tx.en_lan][APP_TX_NM],txEcdModuTrigModeAutoWpmSel);
	txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txModuTrigMode_enter);
	return 0;
}
/*****
 *
 ***AMP Trig Mode Auto Prog
 *
 ***********/
static int txModuTrigModeAutoProgLLRS(void * param);
static void txModuTrigModeAutoProgSelectUi(void)
{
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.num_bck, &tx_bsc->tx_grp_style.NumSelStyle24);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.num_txt,&tx_bsc->tx_grp_style.NumSelStyle24);
}
//刷新ModuTrig的按键颜色
static void txModuTrigModeAutoProgMenuButColorRefresh(void)
{
	if(Str_txMainMenuVFO.key1.shortdownfun == txModuTrigModeAutoProgLLRS)
	{
		txReturnButtonColor();
		if(txSaveVal.moduTrig_KeyAutoProgMode == 0)
		{
			txMainMenu.button1->background_color_index = 4;
		}
		else
		{
			txMainMenu.button2->background_color_index = 4;
		}
	}
}
static void txModuTrigModeAutoProgRefresh(void)
{
	txModuTrigKeyAutoProgObjRefresh(txSaveVal.moduTrig_KeyAutoProgMode);
	tx_dis_refresh();
	txModuTrigModeAutoProgMenuButColorRefresh();
}
//txModuTrig
static int txModuTrigModeAutoProgSeletAdd(void * param)
{
	if(txSaveVal.moduTrig_KeyAutoProgMode == 0)
	{
		txSaveVal.moduTrig_KeyAutoProgMode = 1;
	}
	else
	{
		txSaveVal.moduTrig_KeyAutoProgMode = 0;
	}
	txModuTrigModeAutoProgRefresh();
	return 0;
}
static int txModuTrigModeAutoProgSeletSub(void * param)
{
	if(txSaveVal.moduTrig_KeyAutoProgMode == 0)
	{
		txSaveVal.moduTrig_KeyAutoProgMode = 1;
	}
	else
	{
		txSaveVal.moduTrig_KeyAutoProgMode = 0;
	}
	txModuTrigModeAutoProgRefresh();
	return 0;
}
static int txModuTrigModeAutoProgMenuExit(void * param)
{
	txModuTrigModeAutoMenuButton(param);
	return 0;
}
static int txModuTrigModeAutoProgEcdExit(void * param)
{
	txReturnButtonColor();
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle24);
	txBsc_DgtAddSubBut();
	txBsc_MainMenuButton();
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuTrigModeAutoProgSel);
	return 0;
}
static int txModuTrigModeAutoProgLLRS(void * param)
{
	txSaveVal.moduTrig_KeyAutoProgMode = 0;
	txModuTrigModeAutoProgRefresh();
	return 0;
}
static int txModuTrigModeAutoProgLSRL(void * param)
{
	txSaveVal.moduTrig_KeyAutoProgMode = 1;
	txModuTrigModeAutoProgRefresh();
	return 0;
}
static void txModuTrigModeAutoProgMenuButton(void)
{
	txModifybutton(&Str_txMainMenuVFO.key1,"LLRS",txModuTrigModeAutoProgLLRS);
	txModifybutton(&Str_txMainMenuVFO.key2,"LSRL",txModuTrigModeAutoProgLSRL);
	txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txModuTrigModeAutoProgMenuExit);
}
static void tx_ModuTrigModeAutoProgBut(void)
{
	txBsc_DgtButton();
	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,txModuTrigModeAutoProgSeletAdd);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,txModuTrigModeAutoProgSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txModuTrigModeAutoProgEcdExit);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,txModuTrigModeAutoProgSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,txModuTrigModeAutoProgSeletAdd);
	txModuTrigModeAutoProgMenuButton();
	txModuTrigModeAutoProgMenuButColorRefresh();
}
int txModuTrigModeAutoProg_enter(void * param)
{
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuTrigModeAutoProgEcdEnterInit();
	txModuTrigModeAutoProgSelectUi();
	tx_ModuTrigModeAutoProgBut();
	return 0;
}

/***
 *
 * MODU MODE
 *
 ****/
static void txModuModeMenuButColorRefresh(void);
static int txModuModeSelectExit(void * param);
static void txModuModeMenuButton(void);
static void txModuModeBscRefresh(void)
{
//	printf_str("--->>>txSaveVal.moduMode = %d\n",txSaveVal.moduMode);
	txModuModeRefresh(txSaveVal.moduMode);
	tx_dis_refresh();
	txModuModeMenuButColorRefresh();
	txModuModeMenuButton();
}
static int txModuModeAM(void * param)
{
	txSaveVal.moduMode = 0;
	txModuModeBscRefresh();
	return 0;
}

static int txModuModeFM(void * param)
{
	txSaveVal.moduMode = 1;
	txModuModeBscRefresh();
	return 0;
}

static int txModuModePM(void * param)
{
	txSaveVal.moduMode = 2;
	txModuModeBscRefresh();

	return 0;
}
static int txModuModeIQ(void * param)
{
	txSaveVal.moduMode = 3;
	txModuModeBscRefresh();
	return 0;
}
////txModuMode
static int txModuModeSeletAdd(void * param)
{
	if(txSaveVal.moduMode < 3)
	{
		txSaveVal.moduMode++;
	}
	else
	{
		txSaveVal.moduMode = 0;
	}
	txModuModeBscRefresh();
	return 0;
}
static int txModuModeSeletSub(void * param)
{
	if(txSaveVal.moduMode > 0)
	{
		txSaveVal.moduMode--;
	}
	else
	{
		txSaveVal.moduMode = 3;
	}
	txModuModeBscRefresh();
	return 0;
}
//刷新ModuMode的按键颜色
static void txModuModeMenuButColorRefresh(void)
{
//	printf_str("MENU____txSaveVal.moduSigSrcMode = %d\n",txSaveVal.moduSigSrcMode);
//	printf_str("MENU_____txSaveVal.moduMode = %d\n,",txSaveVal.moduMode);

//	if(Str_txMainMenuVFO.key1.shortdownfun == txModuModeAM)
	{
//		printf_str("txSaveVal.moduSigSrcMode = %d\n",txSaveVal.moduSigSrcMode);
//		printf_str("txSaveVal.moduMode = %d\n,",txSaveVal.moduMode);
		txReturnButtonColor();
		if(txSaveVal.moduMode == 0)
		{
			if(txSaveVal.moduSigSrcMode == 0)
			{
				txMainMenu.button1->background_color_index = 3;
			}
			else
			{
				txMainMenu.button1->background_color_index = 4;
			}
		}
		else if(txSaveVal.moduMode == 1)
		{
			if(txSaveVal.moduSigSrcMode == 0)
			{
				txMainMenu.button2->background_color_index = 3;
			}
			else
			{
				txMainMenu.button2->background_color_index = 4;
			}
		}
		else if(txSaveVal.moduMode == 2)
		{
			if(txSaveVal.moduSigSrcMode == 0)
			{
				txMainMenu.button3->background_color_index = 3;
			}
			else
			{
				txMainMenu.button3->background_color_index = 4;
			}
		}
		else if(txSaveVal.moduMode == 3)
		{
			if(txSaveVal.moduSigSrcMode == 0)
			{
				txMainMenu.button4->background_color_index = 3;
			}
			else
			{
				txMainMenu.button4->background_color_index = 4;
			}
		}
	}
}
static int txModuModeMenuAmButton(void * param)
{
	txReturnButtonColor();
	txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_AMFreq[str_tx.en_lan][APP_TX_NM],txEcdModuAMFreqSel);
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_AMDepth[str_tx.en_lan][APP_TX_NM],txEcdModuAMDepthSel);
	if(txSaveVal.moduSigSrcType == 3)
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_duty[str_tx.en_lan][APP_TX_NM],txEcdModuAMDutySel);
	else
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txModuMode_enter);
	return 0;
}
int txModuAmMenuExit(void * param)
{
	txModuModeMenuAmButton(param);
	return 0;
}
static int txModuModeMenuFmButton(void * param)
{
	txReturnButtonColor();
	txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_FMFreq[str_tx.en_lan][APP_TX_NM],txEcdModuFMFreqSel);
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_FMdeviation[str_tx.en_lan][APP_TX_NM],txEcdModuFMDevSel);
	if(txSaveVal.moduSigSrcType == 3)
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_duty[str_tx.en_lan][APP_TX_NM],txEcdModuFMDutySel);
	else
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txModuMode_enter);
	return 0;
}

int txModuFmMenuExit(void * param)
{
	txModuModeMenuFmButton(param);
	return 0;
}
static int txModuModeMenuPmButton(void * param)
{
	txReturnButtonColor();
	txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_PMFreq[str_tx.en_lan][APP_TX_NM],txEcdModuPMFreqSel);
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_PMdeviation[str_tx.en_lan][APP_TX_NM],txEcdModuPMDevSel);
	if(txSaveVal.moduSigSrcType == 3)
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_duty[str_tx.en_lan][APP_TX_NM],txEcdModuPMDutySel);
	else
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txModuMode_enter);
	return 0;
}

int txModuPmMenuExit(void * param)
{
	txModuModeMenuPmButton(param);
	return 0;
}

static void txModuModeMenuButton(void)
{
	if(txSaveVal.moduSigSrcMode == 0)
	{
		if(txSaveVal.moduMode == 0)
		{
			txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_AM[str_tx.en_lan][APP_TX_NM],txModuModeMenuAmButton);
			txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_FM[str_tx.en_lan][APP_TX_NM],txModuModeFM);
			txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_PM[str_tx.en_lan][APP_TX_NM],txModuModePM);
			txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_IQ[str_tx.en_lan][APP_TX_NM],txModuModeIQ);
		}
		else if(txSaveVal.moduMode == 1)
		{
			txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_AM[str_tx.en_lan][APP_TX_NM],txModuModeAM);
			txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_FM[str_tx.en_lan][APP_TX_NM],txModuModeMenuFmButton);
			txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_PM[str_tx.en_lan][APP_TX_NM],txModuModePM);
			txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_IQ[str_tx.en_lan][APP_TX_NM],txModuModeIQ);
		}
		else if(txSaveVal.moduMode == 2)
		{
			txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_AM[str_tx.en_lan][APP_TX_NM],txModuModeAM);
			txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_FM[str_tx.en_lan][APP_TX_NM],txModuModeFM);
			txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_PM[str_tx.en_lan][APP_TX_NM],txModuModeMenuPmButton);
			txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_IQ[str_tx.en_lan][APP_TX_NM],txModuModeIQ);
		}
		else if(txSaveVal.moduMode == 3)
		{
			txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_AM[str_tx.en_lan][APP_TX_NM],txModuModeAM);
			txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_FM[str_tx.en_lan][APP_TX_NM],txModuModeFM);
			txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_PM[str_tx.en_lan][APP_TX_NM],txModuModePM);
			txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_IQ[str_tx.en_lan][APP_TX_NM],NULL);
		}
	}
	else
	{
		txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_AM[str_tx.en_lan][APP_TX_NM],txModuModeAM);
		txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_FM[str_tx.en_lan][APP_TX_NM],txModuModeFM);
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_PM[str_tx.en_lan][APP_TX_NM],txModuModePM);
		txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_IQ[str_tx.en_lan][APP_TX_NM],txModuModeIQ);
	}
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txModuModeSelectExit);
}
////
static void tx_ModuModeBut(void)
{
	txBsc_DgtButton();
	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,txModuModeSeletAdd);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,txModuModeSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txModuModeSelectExit);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,txModuModeSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,txModuModeSeletAdd);
	txModuModeMenuButton();
	txModuModeMenuButColorRefresh();
}

static int txModuModeSelectExit(void * param)
{
	txReturnButtonColor();
	lv_obj_set_style(tx_bsc->tx_moduMode.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduMode.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
	txBsc_DgtAddSubBut();
//	txBsc_MainMenuButton();
	tx_ModuMenuBut(param);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuModeSel);
	return 0;
}

static void txModuModeSelectUi(void)
{
	lv_obj_set_style(tx_bsc->tx_moduMode.num_bck, &tx_bsc->tx_grp_style.NumSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduMode.num_txt,&tx_bsc->tx_grp_style.NumSelStyle30);
}

int txModuMode_enter(void * param)
{
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuModeEcdEnterInit();
	txModuModeSelectUi();
	tx_ModuModeBut();
	return 0;
}

/***
 *
 * MODU SIGNAL
 *
 ****/
#define NOT_USE_EXT_SIG //使用本地录音

#define USE_EXT_READFILE //使用外部IQ文件

static void txModuSignalMenuButColorRefresh(void);
static int txModuSignalSelectExit(void * param);
static void txModuSignalMenuButton(void);
static void txModuSignalRefresh(void)
{
	txModuSignalSrouceModeRefresh(txSaveVal.moduSigSrcMode);
	tx_dis_refresh();
	txModuSignalMenuButColorRefresh();
	txModuSignalMenuButton();
}
static int txModuSignalLocal(void * param)
{
	txSaveVal.moduSigSrcMode = 0;
	txModuSignalRefresh();
	return 0;
}
#ifdef NOT_USE_EXT_SIG

#else
static int txModuSignalMic(void * param)
{
	txSaveVal.moduSigSrcMode = 1;
	txModuSignalRefresh();
	return 0;
}
#endif


//txModuSignal
static int txModuSignalSeletAdd(void * param)
{
#ifdef NOT_USE_EXT_SIG
	return 0;
#endif
	if(txSaveVal.moduSigSrcMode < 1)
	{
		txSaveVal.moduSigSrcMode++;
	}
	else
	{
		txSaveVal.moduSigSrcMode = 0;
	}
	txModuSignalRefresh();
	return 0;
}
static int txModuSignalSeletSub(void * param)
{
#ifdef NOT_USE_EXT_SIG
	return 0;
#endif
	if(txSaveVal.moduSigSrcMode > 0)
	{
		txSaveVal.moduSigSrcMode--;
	}
	else
	{
		txSaveVal.moduSigSrcMode = 1;
	}
	txModuSignalRefresh();
	return 0;
}
////刷新ModuSignal的按键颜色
static void txModuSignalMenuButColorRefresh(void)
{
//	if(Str_txMainMenuVFO.key1.shortdownfun == txModuSignalLocal)
	{
		txReturnButtonColor();
		if(txSaveVal.moduSigSrcMode == 0)
		{
			txMainMenu.button1->background_color_index = 3;
		}
		else if(txSaveVal.moduSigSrcMode == 1)
		{
			txMainMenu.button2->background_color_index = 3;
		}
//		else if(txSaveVal.moduSigSrcMode == 1)
//		{
//			txMainMenu.button3->background_color_index = 2;
//		}
	}
}
static void txModuSignalMenuButton(void)
{
	if(txSaveVal.moduSigSrcMode == 0)
	{
		txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_local[str_tx.en_lan][APP_TX_NM],txModuSignalType_enter);
#ifdef NOT_USE_EXT_SIG
		txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
#else
		txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_mic[str_tx.en_lan][APP_TX_NM],txModuSignalMic);
#endif
	}
	else if(txSaveVal.moduSigSrcMode == 1)
	{
		txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_local[str_tx.en_lan][APP_TX_NM],txModuSignalLocal);
#ifdef NOT_USE_EXT_SIG
		txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
#else
		txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_mic[str_tx.en_lan][APP_TX_NM],txModuSignalType_enter);
#endif
	}
	txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txModuSignalSelectExit);
}
////

static void tx_ModuSignalBut(void)
{
	txBsc_DgtButton();
	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,txModuSignalSeletAdd);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,txModuSignalSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txModuSignalSelectExit);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,txModuSignalSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,txModuSignalSeletAdd);
	txModuSignalMenuButton();
	txModuSignalMenuButColorRefresh();
}

static int txModuSignalSelectExit(void * param)
{
	txReturnButtonColor();
	lv_obj_set_style(tx_bsc->tx_moduSignal.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduSignal.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
	txBsc_DgtAddSubBut();
//	txBsc_MainMenuButton();
	tx_ModuMenuBut2(param);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuSignalSel);
	return 0;
}


static void txModuSignalSelectUi(void)
{
	lv_obj_set_style(tx_bsc->tx_moduSignal.num_bck, &tx_bsc->tx_grp_style.NumSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduSignal.num_txt,&tx_bsc->tx_grp_style.NumSelStyle30);
}

int txModuSignal_enter(void * param)
{
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuSignalEcdEnterInit();
	txModuSignalSelectUi();
	tx_ModuSignalBut();
	return 0;
}



///***
// *
// * MODU SIGNAL TYPE
// *
// ****/
static void txModuSignalTypeMenuButColorRefresh(void);
static int txModuSignalTypeSelectExit(void * param);
static void txModuSignalTypeMenuButton(void);
static void txModuSignalTypeRefresh(void)
{
	txModuSignalSrouceTypeRefresh(txSaveVal.moduSigSrcType);
	tx_dis_refresh();
	txModuSignalTypeMenuButColorRefresh();
	txModuSignalTypeMenuButton();
}
static int txModuSignalTypeLocalMic(void * param)
{
	txSaveVal.moduSigSrcType = 0;
	txModuSignalTypeRefresh();
	return 0;
}

static int txModuSignalTypeExtMic(void * param)
{
	txSaveVal.moduSigSrcType = 1;
	txModuSignalTypeRefresh();
	return 0;
}

static int txModuSignalTypeLocalSine(void * param)
{
	txSaveVal.moduSigSrcType = 2;
	txModuSignalTypeRefresh();
	return 0;
}

static int txModuSignalTypeLocalSquare(void * param)
{
	txSaveVal.moduSigSrcType = 3;
	txModuSignalTypeRefresh();
	return 0;
}

static int txModuSignalTypeLocalTriangle(void * param)
{
	txSaveVal.moduSigSrcType = 4;
	txModuSignalTypeRefresh();
	return 0;
}



//txModuSignalType
static int txModuSignalTypeSeletAdd(void * param)
{
	if(txSaveVal.moduSigSrcMode == 1)
	{
		if(txSaveVal.moduSigSrcType < 1)
		{
			txSaveVal.moduSigSrcType++;
		}
		else
		{
			txSaveVal.moduSigSrcType = 0;
		}
	}
	else if(txSaveVal.moduSigSrcMode == 0)
	{
		if(txSaveVal.moduSigSrcType < 4)
		{
			txSaveVal.moduSigSrcType++;
		}
		else
		{
			txSaveVal.moduSigSrcType = 2;
		}
	}

	txModuSignalTypeRefresh();
	return 0;
}
static int txModuSignalTypeSeletSub(void * param)
{
	if(txSaveVal.moduSigSrcMode ==1)
	{
		if(txSaveVal.moduSigSrcType > 0)
		{
			txSaveVal.moduSigSrcType--;
		}
		else
		{
			txSaveVal.moduSigSrcType = 1;
		}
	}
	else if(txSaveVal.moduSigSrcMode == 0)
	{
		if(txSaveVal.moduSigSrcType > 2)
		{
			txSaveVal.moduSigSrcType--;
		}
		else
		{
			txSaveVal.moduSigSrcType = 4;
		}
	}
	txModuSignalTypeRefresh();
	return 0;
}
////刷新ModuSignalType的按键颜色
static void txModuSignalTypeMenuButColorRefresh(void)
{
//	if(Str_txMainMenuVFO.key1.shortdownfun == txModuSignalTypeLocal)
	{
		txReturnButtonColor();
		if(txSaveVal.moduSigSrcMode == 1)
		{
			if(txSaveVal.moduSigSrcType == 0)
			{
				txMainMenu.button1->background_color_index = 4;
			}
			else if(txSaveVal.moduSigSrcType == 1)
			{
				txMainMenu.button2->background_color_index = 4;
			}
		}
		else if(txSaveVal.moduSigSrcMode == 0)
		{
			if(txSaveVal.moduSigSrcType == 2)
			{
				txMainMenu.button1->background_color_index = 4;
			}
			else if(txSaveVal.moduSigSrcType == 3)
			{
				txMainMenu.button2->background_color_index = 4;
			}
			else if(txSaveVal.moduSigSrcType == 4)
			{
				txMainMenu.button3->background_color_index = 4;
			}

		}
	}
}
static void txModuSignalTypeMenuButton(void)
{
	if(txSaveVal.moduSigSrcMode == 1)
	{
		txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_micLocal[str_tx.en_lan][APP_TX_NM],txModuSignalTypeLocalMic);
		txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_micExt[str_tx.en_lan][APP_TX_NM],txModuSignalTypeExtMic);
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	}
	else if(txSaveVal.moduSigSrcMode == 0)
	{
		txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_sine[str_tx.en_lan][APP_TX_NM],txModuSignalTypeLocalSine);
		txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_square[str_tx.en_lan][APP_TX_NM],txModuSignalTypeLocalSquare);
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_triangle[str_tx.en_lan][APP_TX_NM],txModuSignalTypeLocalTriangle);
	}

	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],txModuSignal_enter);
}
//
static void tx_ModuSignalTypeBut(void)
{
	txBsc_DgtButton();
	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,txModuSignalTypeSeletAdd);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,txModuSignalTypeSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txModuSignalTypeSelectExit);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,txModuSignalTypeSeletSub);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,txModuSignalTypeSeletAdd);
	txModuSignalTypeMenuButton();
	txModuSignalTypeMenuButColorRefresh();
}

static int txModuSignalTypeSelectExit(void * param)
{
	txReturnButtonColor();
	lv_obj_set_style(tx_bsc->tx_moduSignalType.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduSignalType.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
	txBsc_DgtAddSubBut();
	txBsc_MainMenuButton();
//	tx_ModuMenuBut2(param);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuSignalTypeSel);
	return 0;
}

static void txModuSignalTypeSelectUi(void)
{
	lv_obj_set_style(tx_bsc->tx_moduSignalType.num_bck, &tx_bsc->tx_grp_style.NumSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduSignalType.num_txt,&tx_bsc->tx_grp_style.NumSelStyle30);
}

int txModuSignalType_enter(void * param)
{
	pubNumKey_enter_exit();
	txReturnButtonColor();
	txModuSignalTypeEcdEnterInit();
	txModuSignalTypeSelectUi();
	tx_ModuSignalTypeBut();
	return 0;
}

/**
 *
 * Modu 按键的入口函数。，
 *
 ***/
static int tx_ModuMore(void *param);
static int tx_ModuMenuBut1(void * param)
{
//	tx_ModuONOFFBut();
//	lv_obj_set_style(tx_bsc->tx_moduONOFF.num_bck, &tx_bsc->tx_grp_style.NumSelStyle30);
//	lv_obj_set_style(tx_bsc->tx_moduONOFF.num_txt,&tx_bsc->tx_grp_style.NumSelStyle30);
	return 0;
}
static int tx_ModuMenuExitBut(void* param)
{
	txBsc_DgtAddSubBut();
	txBsc_MainMenuButton();
	return 0;
}
static int tx_ModuMenuBut2(void * param)
{
	txReturnButtonColor();
	txBsc_DgtButton();
	txBsc_DgtAddSubBut();
	txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_signalSourceBut[str_tx.en_lan][APP_TX_NM],txModuSignal_enter);
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_More22[str_tx.en_lan][APP_TX_NM],tx_ModuMore);
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],tx_ModuMenuExitBut);
	return 0;
}


static int tx_ModuMenuBut(void * param)
{
	txReturnButtonColor();
	txBsc_DgtButton();
	txBsc_DgtAddSubBut();
	if(txSaveVal.moduONOFF_value == 0)
	{
		txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_ModuOnOff[str_tx.en_lan][APP_TX_NM],txModuONOFF_enter);
		txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
		txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
		txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],tx_ModuMenuExitBut);
	}
	else
	{
		txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_ModuOnOff[str_tx.en_lan][APP_TX_NM],txModuONOFF_enter);
		txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_ModuTrig[str_tx.en_lan][APP_TX_NM],txModuTrig_enter);
		txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_ModuMode[str_tx.en_lan][APP_TX_NM],txModuMode_enter);
		txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_More12[str_tx.en_lan][APP_TX_NM],tx_ModuMore);
		txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],tx_ModuMenuExitBut);
	}

	return 0;
}
static int tx_ModuMore(void *param)
{
	tx_init_str->ModuMore++;
	if(tx_init_str->ModuMore == 2)
	{
		tx_init_str->ModuMore = 0;
	}
	switch(tx_init_str->ModuMore)
	{
		case 0:tx_ModuMenuBut(param);break;
		case 1:tx_ModuMenuBut2(param);break;
		default:break;
	}
	txReturnButtonColor();
	return 0;
}

int tx_ModuMenu(void * param)
{
	tx_ModuMenuBut(param);
	txModuONOFFEcdEnterInit();
	tx_ModuONOFFAddSubBut();
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,txEcdModuONOFFSel);
	lv_obj_set_style(tx_bsc->tx_moduONOFF.num_bck, &tx_bsc->tx_grp_style.NumSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduONOFF.num_txt,&tx_bsc->tx_grp_style.NumSelStyle30);
	return 0;
}
