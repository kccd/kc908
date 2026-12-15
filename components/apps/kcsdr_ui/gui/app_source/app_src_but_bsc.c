#include "app_source_basic.h"
#include "app_src_common.h"
#include "../common/num_key.h"
#include "./src_iq_read/src_iq_rd_extern.h"


//printf_str()
static void srcModuFunMenu_butRefresh(uint8_t nowModuMode);

int16_t SrcAmpMaxArry[2][22]={
		{16,16,15,14,13,11,-7,-8,-4,-8,-8,-11,-18,-23,-30,-44,-39,-62,-47,-51,-48,-45},//P1
		{-2,-5,-6,-4,-6,-10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},//P2
};
static double srcMax_Amp = 0;
static double srcMin_Amp = 0;
static int8_t srcMax_Amp_Cal = 0;
static int8_t srcMax_AmpLiner_Cal = 0;
static void srcAmpUiNumRefresh(void);
static void srcModuButColorRefresh(uint8_t demodMode);
static int srcInitButtonMore(void *param);
int8_t srcGetMax_Amp_Cal(void)
{
	return srcMax_Amp_Cal;
}
static void SrcRefreshMaxAmp(void)
{
	uint8_t freq_index = (uint8_t)((srcSaveVal.freq_value - 1)/1e3);
//	printf_str("freq_index = %d",freq_index);
	if(freq_index > 21)freq_index = 21;

	if(itf_get_current_lev(srcSaveVal.OutPort,(uint64_t)(srcSaveVal.freq_value *1e6 + 0.5),&srcMax_Amp_Cal,&srcMax_AmpLiner_Cal) == true)
	{
//		printf_str("srcMax_Amp_Cal = %d\n",srcMax_Amp_Cal);
		srcMax_Amp = (double)srcMax_Amp_Cal;
//		printf_str("srcMax_Amp = %d\n",srcMax_Amp);
		if(srcSaveVal.amp_value <= srcMax_AmpLiner_Cal)
		{
			SrcNotCalObjRefresh(true,true);
		}
		else
		{
			SrcNotCalObjRefresh(false,true);
		}
	}
	else
	{
		SrcNotCalObjRefresh(false,false);
		if(srcSaveVal.OutPort == PORT1)
		{
			srcMax_Amp = (double)SrcAmpMaxArry[0][freq_index];
		}
		else
		{
			srcMax_Amp = (double)SrcAmpMaxArry[1][freq_index];
		}
	}
	srcMin_Amp = srcMax_Amp - Max_Amp;
//	printf_str("NOW max FreqAmp = %f\n",srcMax_Amp);
}
static void SrcChangeMaxMinAmp(void)
{
	if(srcSaveVal.amp_value > srcMax_Amp)
	{
		srcSaveVal.amp_value = srcMax_Amp;
	}
	else if(srcSaveVal.amp_value < srcMin_Amp)
	{
		srcSaveVal.amp_value = srcMin_Amp;
//		printf_str(secSave.amp_value)
	}
//	SrcOutMessage(src_lang_outAmpChanged[str_source.en_lan][APP_SOURCE_NAME],1);
}
static void itf_setSrcAmp(void)
{
	SrcRefreshMaxAmp();
	SrcChangeMaxMinAmp();
//	printf_str("srcSaveVal.amp_value = %f\n",srcSaveVal.amp_value);
	itf_set_src_amp((float)(20 + Max_Amp - (srcMax_Amp - srcSaveVal.amp_value)));
}


void srcInitItf(void)
{
	itf_set_src_freq(srcSaveVal.freq_value);
//	itf_set_src_amp(srcSaveVal.amp_value);
	itf_setSrcAmp();
	srcAmpUiNumRefresh();
}



void srcReturnButtonColor(void)
{
	srcMainMenu.button1->background_color_index = 0;
	srcMainMenu.button2->background_color_index = 0;
	srcMainMenu.button3->background_color_index = 0;
	srcMainMenu.button4->background_color_index = 0;
	srcMainMenu.button5->background_color_index = 0;
}

static void srcFreqNumSetNowRefreshMaxMinValue(void)
{
	if(pubNumKey->numUnitBck_obj == src_bsc->src_Freq.num_bck)
	{
		if(srcSaveVal.OutPort == PORT1)
		{
			pubNumKey->set_max_value = KC908FreqRange.TX_PORT1_MAXFREQ;
			pubNumKey->set_min_value = KC908FreqRange.TX_PORT1_MINFREQ;
		}
		else
		{
			pubNumKey->set_max_value = KC908FreqRange.TX_PORT2_MAXFREQ;
			pubNumKey->set_min_value = KC908FreqRange.TX_PORT2_MINFREQ;
		}
		pubNumKey->set_value =srcSaveVal.freq_value;
	}
}
static void srcFreqExitNumKey(void)
{
	srcInitButton();
	snprintf(src_bsc->common_buf,100,"%5.6f",srcSaveVal.freq_value);
	lv_label_set_text(src_bsc->src_Freq.num_txt,src_bsc->common_buf);
	lv_obj_align(src_bsc->src_Freq.num_txt,src_bsc->src_Freq.num_bck ,LV_ALIGN_IN_RIGHT_MID,-8,0);
}
static void srcFreqDgtKeyInit(uint8_t style);
static void srcFreqSet(uint8_t style)
{
	srcSaveVal.freq_value = pubNumKey->set_value;
	srcSaveVal.freq_step = pubNumKey->set_step;
	itf_set_src_freq(srcSaveVal.freq_value);
	if(style == 1)return;
	itf_setSrcAmp();
	srcAmpUiNumRefresh();
	srcFreqDgtKeyInit(1);
}
void src_freq_set(double freq)
{
	srcSaveVal.freq_value = freq;
	itf_set_src_freq(srcSaveVal.freq_value);
	itf_setSrcAmp();
	srcAmpUiNumRefresh();
	srcFreqExitNumKey();
}
static void srcFreqDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 5;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 12;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	if(srcSaveVal.OutPort == PORT1)
	{
		pubNumKey->set_max_value = KC908FreqRange.TX_PORT1_MAXFREQ;
		pubNumKey->set_min_value = KC908FreqRange.TX_PORT1_MINFREQ;
	}
	else
	{
		pubNumKey->set_max_value = KC908FreqRange.TX_PORT2_MAXFREQ;
		pubNumKey->set_min_value = KC908FreqRange.TX_PORT2_MINFREQ;
	}

	pubNumKey->set_step =srcSaveVal.freq_step;
	pubNumKey->set_value =srcSaveVal.freq_value;

	pubNumKey->exit_refresh_button = srcFreqExitNumKey;
	pubNumKey->set_value_fun = srcFreqSet;

	pubNumKey->topObjBck = src_bsc->src_Freq.obj_bck;
	pubNumKey->numObj = src_bsc->src_Freq.num_txt;
	pubNumKey->unitObj = src_bsc->src_Freq.obj_unit;

	pubNumKey->now_num_style = &src_bsc->src_grp_style.NumNotSelStyle;
	pubNumKey->Str_pubMainMenuVFO = &Str_srcMainMenuVFO;
	pubNumKey->pubdgtbtn = &srcDgtBtn;
	pubNumKey->pubMainMenu =&srcMainMenu;
	pubNumKey->align_style =20;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = src_bsc->src_Freq.num_bck;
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
extern void srcFreqEcdEnterInit(void);
int srcFreqSet_enter(void * param)
{
//	printf_str("enter freq\n");
	pubNumKey_enter_exit();
	srcReturnButtonColor();
	srcFreqEcdEnterInit();
	srcFreqDgtKeyInit(0);
	srcReturnMenuMore();
	return 0;
}

static void srcAmpNumSetNowRefreshMaxMinValue(void)
{
	if(pubNumKey->numUnitBck_obj == src_bsc->src_Amp.num_bck)
	{
		pubNumKey->set_max_value = srcMax_Amp;
		pubNumKey->set_min_value = srcMin_Amp;
		pubNumKey->set_value =srcSaveVal.amp_value;
	}
}
static void srcAmpUiNumRefresh(void)
{
	snprintf(src_bsc->common_buf,100,"%2.0f",srcSaveVal.amp_value);
	lv_label_set_text(src_bsc->src_Amp.num_txt,src_bsc->common_buf);
	lv_obj_align(src_bsc->src_Amp.num_txt,src_bsc->src_Amp.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
}
static void srcAmpExitNumKey(void)
{
	srcInitButton();
}
static void srcAmpDgtKeyInit(uint8_t style);
static void srcAmpSet(uint8_t style)
{
	srcSaveVal.amp_value = (float)pubNumKey->set_value;
	srcSaveVal.amp_step = (float)pubNumKey->set_step;

	itf_setSrcAmp();

	if(style == 1)return;
	srcAmpDgtKeyInit(1);
}
void src_amp_set(float amp)
{
	srcSaveVal.amp_value = amp;
	itf_setSrcAmp();
	srcAmpUiNumRefresh();
}
static void srcAmpDgtKeyInit(uint8_t style)
{
	SrcRefreshMaxAmp();
	pubNumKey->data_accuracy.interger_long = 2;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;

		pubNumKey->set_max_value = srcMax_Amp;
		pubNumKey->set_min_value = srcMin_Amp;

	pubNumKey->set_step =(double)srcSaveVal.amp_step;
	pubNumKey->set_value =(double)srcSaveVal.amp_value;

	pubNumKey->exit_refresh_button = srcAmpExitNumKey;
	pubNumKey->set_value_fun = srcAmpSet;

	pubNumKey->topObjBck = src_bsc->src_Amp.obj_bck;
	pubNumKey->numObj = src_bsc->src_Amp.num_txt;
	pubNumKey->unitObj = src_bsc->src_Amp.obj_unit;

	pubNumKey->now_num_style = &src_bsc->src_grp_style.NumNotSelStyle;
	pubNumKey->Str_pubMainMenuVFO = &Str_srcMainMenuVFO;
	pubNumKey->pubdgtbtn = &srcDgtBtn;
	pubNumKey->pubMainMenu =&srcMainMenu;
	pubNumKey->align_style =20;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = src_bsc->src_Amp.num_bck;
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
extern void srcAmpEcdEnterInit(void);
int srcAmpSet_enter(void * param)
{
//	printf_str("enter amp \n");
	pubNumKey_enter_exit();
	srcReturnButtonColor();
	srcAmpEcdEnterInit();
	srcAmpDgtKeyInit(0);
	srcReturnMenuMore();
	return 0;
}

//modulation
static int srcModuSeletAdd(void * param)
{
#ifdef USE_IQ_SRC
	if(srcSaveVal.demodMode < Src_Demod_Other - 1)
#else
	if(srcSaveVal.demodMode < Src_Demod_Other - 2)
#endif
	{
		srcSaveVal.demodMode++;
	}
	else
	{
		srcSaveVal.demodMode = 0;
	}
	if(srcSaveVal.demodMode == Src_Demod_IQ)
	{
		srcStopFun();
	}
	src_iq_rd_check_ready();
	srcModuButColorRefresh(srcSaveVal.demodMode);
	SrcDemodModeBscRefresh(srcSaveVal.demodMode);
	return 0;
}
static int srcModuSeletSub(void * param)
{
	if(srcSaveVal.demodMode > 0)
	{
		srcSaveVal.demodMode--;
	}
	else
	{
#ifdef USE_IQ_SRC
		srcSaveVal.demodMode = Src_Demod_Other - 1;
#else
		srcSaveVal.demodMode = Src_Demod_Other - 2;
#endif
	}
	if(srcSaveVal.demodMode == Src_Demod_IQ)
	{
		srcStopFun();
	}
	src_iq_rd_check_ready();
	srcModuButColorRefresh(srcSaveVal.demodMode);
	SrcDemodModeBscRefresh(srcSaveVal.demodMode);
	return 0;
}
uint8_t srcModuExitFlag = 0;
static int srcModuSelectExit(void * param)
{
	srcReturnButtonColor();
	lv_obj_set_style(src_bsc->src_DemodMode.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_DemodMode.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);
	srcBsc_DgtAddSubBut();
	if(srcModuExitFlag == 2)
		srcModuFunMenu_butRefresh(srcSaveVal.demodMode);
	else
		srcBsc_MainMenuButton();
	srcModuExitFlag = 0;
	extern int srcEcdModulationSel(void * param);
	src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdModulationSel);
	return 0;
}

static void srcModuSelectUi(void)
{
	lv_obj_set_style(src_bsc->src_DemodMode.num_bck, &src_bsc->src_grp_style.NumSelStyle30);
	lv_obj_set_style(src_bsc->src_DemodMode.num_txt,&src_bsc->src_grp_style.NumSelStyle30);
}
static int srcModuSelPm(void * param);
static int srcModuSelAm(void * param);
static void srcModuButColorRefresh(uint8_t demodMode)
{
	srcReturnButtonColor();
	if(Str_srcMainMenuVFO.key2.shortdownfun == srcModuSelAm)
	{
		switch(demodMode)
		{
			case Src_Demod_OFF:{
					srcMainMenu.button1->background_color_index = 4;
				}break;
			case Src_Demod_AM:{
					srcMainMenu.button2->background_color_index = 4;
				}break;
			case Src_Demod_FM:{
					srcMainMenu.button3->background_color_index = 4;
				}break;
#ifdef USE_IQ_SRC
#else
			case Src_Demod_PM:{
					srcMainMenu.button4->background_color_index = 4;
				}break;
#endif
//			case Src_Demod_IQ:{
//					srcMainMenu.button3->background_color_index = 1;
//				}break;
		}
	}
	else if(Str_srcMainMenuVFO.key2.shortdownfun == srcModuSelPm)
	{
		switch(demodMode)
		{
//			case Src_Demod_OFF:{
//					srcMainMenu.button1->background_color_index = 4;
//				}break;
//			case Src_Demod_AM:{
//					srcMainMenu.button2->background_color_index = 1;
//				}break;
//			case Src_Demod_FM:{
//					srcMainMenu.button3->background_color_index = 1;
//				}break;
			case Src_Demod_PM:{
					srcMainMenu.button1->background_color_index = 4;
				}break;
			case Src_Demod_IQ:{
					srcMainMenu.button2->background_color_index = 4;
				}break;
		}
	}

}
static int srcModuSelOFF(void * param)
{

	srcSaveVal.demodMode = Src_Demod_OFF;
	SrcDemodModeBscRefresh(srcSaveVal.demodMode);
	srcModuButColorRefresh(srcSaveVal.demodMode);
	src_iq_rd_check_ready();
	return 0;
}
static int srcModuSelAm(void * param)
{

	srcSaveVal.demodMode = Src_Demod_AM;
	SrcDemodModeBscRefresh(srcSaveVal.demodMode);
	srcModuButColorRefresh(srcSaveVal.demodMode);
	src_iq_rd_check_ready();
	return 0;
}
static int srcModuSelFm(void * param)
{
	srcSaveVal.demodMode = Src_Demod_FM;
	SrcDemodModeBscRefresh(srcSaveVal.demodMode);
	srcModuButColorRefresh(srcSaveVal.demodMode);
	src_iq_rd_check_ready();
	return 0;
}
static int srcModuSelPm(void * param)
{
	srcSaveVal.demodMode = Src_Demod_PM;
	SrcDemodModeBscRefresh(srcSaveVal.demodMode);
	srcModuButColorRefresh(srcSaveVal.demodMode);
	src_iq_rd_check_ready();
	return 0;
}
static int srcModuSelIQ(void * param)
{
	srcSaveVal.demodMode = Src_Demod_IQ;
	SrcDemodModeBscRefresh(srcSaveVal.demodMode);
	srcModuButColorRefresh(srcSaveVal.demodMode);
	src_iq_rd_check_ready();
	return 0;
}


static void srcModuSelectAddSubBut(void)
{
	src_BindMenuOnlyAddSub(&srcDgtBtn.Add,KEY_NOR_ADD_DOWN,srcModuSeletAdd);
	src_BindMenuOnlyAddSub(&srcDgtBtn.Sub,KEY_NOR_SUB_DOWN,srcModuSeletSub);
	src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcModuSelectExit);
	src_BindMenuOnly(&srcDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,srcModuSeletSub);
	src_BindMenuOnly(&srcDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,srcModuSeletAdd);
}


static void srcModuSelectBut(void)
{

	srcBsc_DgtButton();
	srcModuSelectAddSubBut();

	srcModifybutton(&Str_srcMainMenuVFO.key1,src_lang_outOFF[str_source.en_lan][APP_SOURCE_NAME],srcModuSelOFF);
	srcModifybutton(&Str_srcMainMenuVFO.key2,src_lang_outAM[str_source.en_lan][APP_SOURCE_NAME],srcModuSelAm);
	srcModifybutton(&Str_srcMainMenuVFO.key3,src_lang_outFM[str_source.en_lan][APP_SOURCE_NAME],srcModuSelFm);
#ifdef USE_IQ_SRC
	srcModifybutton(&Str_srcMainMenuVFO.key4,src_lang_more12[str_source.en_lan][APP_SOURCE_NAME],srcInitButtonMore);
#else
	srcModifybutton(&Str_srcMainMenuVFO.key4,src_lang_outPM[str_source.en_lan][APP_SOURCE_NAME],srcModuSelPm);
#endif
	srcModifybutton(&Str_srcMainMenuVFO.key5,src_lang_back[str_source.en_lan][APP_SOURCE_NAME],srcModuSelectExit);

	srcModuButColorRefresh(srcSaveVal.demodMode);
}

static void srcModuSelectBut_more(void)
{
	srcModuButColorRefresh(srcSaveVal.demodMode);
	srcBsc_DgtButton();
	srcModuSelectAddSubBut();

//	srcModifybutton(&Str_srcMainMenuVFO.key1,src_lang_outOFF[str_source.en_lan][APP_SOURCE_NAME],srcModuSelOFF);
	srcModifybutton(&Str_srcMainMenuVFO.key1,src_lang_outPM[str_source.en_lan][APP_SOURCE_NAME],srcModuSelPm);
	srcModifybutton(&Str_srcMainMenuVFO.key2,"IQ",srcModuSelIQ);
	srcModifybutton(&Str_srcMainMenuVFO.key3,src_lang_NULL[str_source.en_lan][APP_SOURCE_NAME],NULL);
	srcModifybutton(&Str_srcMainMenuVFO.key4,src_lang_more22[str_source.en_lan][APP_SOURCE_NAME],srcInitButtonMore);
	srcModifybutton(&Str_srcMainMenuVFO.key5,src_lang_back[str_source.en_lan][APP_SOURCE_NAME],srcModuSelectExit);
}
static int srcInitButtonMore(void *param)
{

	src_init_str->ModuMore++;
	if(src_init_str->ModuMore == 2)
	{
		src_init_str->ModuMore = 0;
	}
	switch(src_init_str->ModuMore)
	{
		case 0:srcModuSelectBut();break;
		case 1:srcModuSelectBut_more();break;
		default:break;
	}
	srcModuButColorRefresh(srcSaveVal.demodMode);
//	printf_str("src_init_str->mainMenuMore = %d\n",src_init_str->mainMenuMore);
	return 0;
}
extern void srcModulationEcdEnterInit(void);
int srcModulation_enter(void * param)
{
	pubNumKey_enter_exit();
	srcReturnButtonColor();
	srcModulationEcdEnterInit();
	srcModuSelectUi();
	srcModuSelectBut();
	return 0;
}

static int srcPortSetP1(void * param);

static void srcSwitchPortCHGFreq(void)
{
	if(srcSaveVal.freq_value > 6000.0)
	{
		srcStopFun();
		srcSaveVal.freq_value = 6000.0;
		itf_set_src_freq(srcSaveVal.freq_value);
		snprintf(src_bsc->common_buf,100,"%5.6f",srcSaveVal.freq_value);
		lv_label_set_text(src_bsc->src_Freq.num_txt,src_bsc->common_buf);
		lv_obj_align(src_bsc->src_Freq.num_txt,src_bsc->src_Freq.num_bck ,LV_ALIGN_IN_RIGHT_MID,-8,0);
		SrcOutMessage(src_lang_outFreqChanged[str_source.en_lan][APP_SOURCE_NAME],1);

	}
	else if(srcSaveVal.freq_value < 70.0)
	{
		srcStopFun();
		srcSaveVal.freq_value = 70.0;
		itf_set_src_freq(srcSaveVal.freq_value);
		snprintf(src_bsc->common_buf,100,"%5.6f",srcSaveVal.freq_value);
		lv_label_set_text(src_bsc->src_Freq.num_txt,src_bsc->common_buf);
		lv_obj_align(src_bsc->src_Freq.num_txt,src_bsc->src_Freq.num_bck ,LV_ALIGN_IN_RIGHT_MID,-8,0);
		SrcOutMessage(src_lang_outFreqChanged[str_source.en_lan][APP_SOURCE_NAME],1);
	}
}
int srcSwitchPort(void * param)
{
	if(get_ct_ver_rf_status() == RB_V_4G  || get_ct_ver_rf_status() == RB_V_43G)
	{
		SrcOutMessage(src_lang_not_support[str_source.en_lan][APP_SOURCE_NAME],1);
		return 0;
	}
	if(srcSaveVal.OutPort == PORT2)
	{
		srcSaveVal.OutPort = PORT1;
	}
	else
	{
		srcSaveVal.OutPort = PORT2;
	}
	init_src_port_status();
	SrcPortRefresh(srcSaveVal.OutPort);

	if(srcSaveVal.OutPort == PORT2)
	{
		srcSwitchPortCHGFreq();
	}

	itf_setSrcAmp();
	srcAmpUiNumRefresh();
	srcAmpNumSetNowRefreshMaxMinValue();//更新正在设置amp的时候 的最大最小值
	srcFreqNumSetNowRefreshMaxMinValue();//更新正在设置freq的时候 的最大最小值
	return 0;
}

static int srcPortSetP1(void * param)
{
	srcSaveVal.OutPort = PORT1;
	init_src_port_status();
	SrcPortRefresh(srcSaveVal.OutPort);
	return 0;
}
static int srcPortSetP2(void * param)
{
	srcSaveVal.OutPort = PORT2;
	init_src_port_status();
	SrcPortRefresh(srcSaveVal.OutPort);
	return 0;
}
void src_port_set(uint8_t port)
{
	if(port == 1)
	{
		srcPortSetP1(NULL);
	}
	else
	{
		srcPortSetP2(NULL);
	}
}

int srcPort_enter(void * param)
{
	srcSwitchPort(NULL);
	return 0;
}





static void srcAMFreqExitNumKey(void)
{
	srcInitButton();
	if(srcModuExitFlag == 2)
		srcModuFunMenu_butRefresh(srcSaveVal.demodMode);
	srcModuExitFlag = 0;
}
static void srcAMFreqDgtKeyInit(uint8_t style);
static void srcAMFreqSet(uint8_t style)
{
	srcSaveVal.AmFreq = (float)pubNumKey->set_value * 1000.0;
	srcSaveVal.AmFreq_step = (float)pubNumKey->set_step * 1000.0;
	if(style == 1)return;
	itf_src_SetAmFreq(srcSaveVal.AmFreq);
	srcAMFreqDgtKeyInit(1);
}
static void srcAMFreqDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 9;
	pubNumKey->data_accuracy.bufsize_long = 11;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;

	pubNumKey->set_max_value = 1.0;
	pubNumKey->set_min_value = MIN_DEMOD_FREQ;

	pubNumKey->set_step = (double)srcSaveVal.AmFreq_step/1000.0;
	pubNumKey->set_value = (double)srcSaveVal.AmFreq/1000.0;

	pubNumKey->exit_refresh_button = srcAMFreqExitNumKey;
	pubNumKey->set_value_fun = srcAMFreqSet;

	pubNumKey->topObjBck = src_bsc->src_am.Am_Freq.obj_bck;
	pubNumKey->numObj = src_bsc->src_am.Am_Freq.num_txt;
	pubNumKey->unitObj = src_bsc->src_am.Am_Freq.obj_unit;

	pubNumKey->now_num_style = &src_bsc->src_grp_style.NumNotSelStyle30;
	pubNumKey->Str_pubMainMenuVFO = &Str_srcMainMenuVFO;
	pubNumKey->pubdgtbtn = &srcDgtBtn;
	pubNumKey->pubMainMenu =&srcMainMenu;
	pubNumKey->align_style =23;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = src_bsc->src_am.Am_Freq.num_bck;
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
extern void srcAMFreqEcdEnterInit(void);
int srcAMFreqSet_enter(void * param)
{
//	printf_str("enter Am freq\n");
	pubNumKey_enter_exit();
	srcAMFreqEcdEnterInit();
	srcAMFreqDgtKeyInit(0);
	return 0;
}


static void srcAMDepthExitNumKey(void)
{
	srcInitButton();
	if(srcModuExitFlag == 2)
		srcModuFunMenu_butRefresh(srcSaveVal.demodMode);
	srcModuExitFlag = 0;
}
static void srcAMDepthDgtKeyInit(uint8_t style);
static void srcAMDepthSet(uint8_t style)
{
	srcSaveVal.AmDepth = (uint8_t)(pubNumKey->set_value + 0.5);
	srcSaveVal.AmDepth_step = (uint8_t)(pubNumKey->set_step + 0.5);
	itf_src_SetAmDepth(srcSaveVal.AmDepth);
	if(style == 1)return;
	srcAMDepthDgtKeyInit(1);
}
static void srcAMDepthDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 3;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;

	pubNumKey->set_max_value = 100;
	pubNumKey->set_min_value = 1;

	pubNumKey->set_step = (double)srcSaveVal.AmDepth_step;
	pubNumKey->set_value = (double)srcSaveVal.AmDepth;

	pubNumKey->exit_refresh_button = srcAMDepthExitNumKey;
	pubNumKey->set_value_fun = srcAMDepthSet;

	pubNumKey->topObjBck = src_bsc->src_am.Am_Depth.obj_bck;
	pubNumKey->numObj = src_bsc->src_am.Am_Depth.num_txt;
	pubNumKey->unitObj = src_bsc->src_am.Am_Depth.obj_unit;

	pubNumKey->now_num_style = &src_bsc->src_grp_style.NumNotSelStyle30;
	pubNumKey->Str_pubMainMenuVFO = &Str_srcMainMenuVFO;
	pubNumKey->pubdgtbtn = &srcDgtBtn;
	pubNumKey->pubMainMenu =&srcMainMenu;
	pubNumKey->align_style = 20;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = src_bsc->src_am.Am_Depth.num_bck;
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
extern void srcAMDepthEcdEnterInit(void);
int srcAMDepthSet_enter(void * param)
{
//	printf_str("enter Am Depth\n");
	pubNumKey_enter_exit();
	srcAMDepthEcdEnterInit();
	srcAMDepthDgtKeyInit(0);
	return 0;
}


float srcMaxFmDeviation = 10.0;//kHz
void srcMaxFmDeviationRefresh(void)
{
	if(srcSaveVal.FmDeviation > srcMaxFmDeviation)
	{
		srcSaveVal.FmDeviation = srcMaxFmDeviation;
		SrcOutMessage(src_lang_outFMDevChanged[str_source.en_lan][APP_SOURCE_NAME],1);
	}

	char buf_num[30],buf_unit[30];
	calculate_str(srcSaveVal.FmDeviation/1000.0,6,buf_num,buf_unit,false);
	lv_label_set_text(src_bsc->src_fm.Fm_Deviation.num_txt,buf_num);

	lv_obj_align(src_bsc->src_fm.Fm_Deviation.num_txt,src_bsc->src_fm.Fm_Deviation.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_label_set_text(src_bsc->src_fm.Fm_Deviation.obj_unit,buf_unit);
	SrcFmDevMsgRefresh();
}

static void srcFMFreqExitNumKey(void)
{
	srcInitButton();
	if(srcModuExitFlag == 2)
		srcModuFunMenu_butRefresh(srcSaveVal.demodMode);
	srcModuExitFlag = 0;
}
static void srcFMFreqDgtKeyInit(uint8_t style);
static void srcFMFreqSet(uint8_t style)
{
	srcSaveVal.FmFreq = (float)pubNumKey->set_value * 1000.0;
	srcSaveVal.FmFreq_step = (float)pubNumKey->set_step * 1000.0;

	if(style == 1)return;
	srcMaxFmDeviation = itf_src_SetFmFreq(srcSaveVal.FmFreq);
	srcMaxFmDeviationRefresh();
	srcFMFreqDgtKeyInit(1);
}
static void srcFMFreqDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 9;
	pubNumKey->data_accuracy.bufsize_long = 11;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;

	pubNumKey->set_max_value = 1.0;
	pubNumKey->set_min_value = MIN_DEMOD_FREQ;

	pubNumKey->set_step = (double)srcSaveVal.FmFreq_step/1000.0;
	pubNumKey->set_value = (double)srcSaveVal.FmFreq/1000.0;

	pubNumKey->exit_refresh_button = srcFMFreqExitNumKey;
	pubNumKey->set_value_fun = srcFMFreqSet;

	pubNumKey->topObjBck = src_bsc->src_fm.Fm_Freq.obj_bck;
	pubNumKey->numObj = src_bsc->src_fm.Fm_Freq.num_txt;
	pubNumKey->unitObj = src_bsc->src_fm.Fm_Freq.obj_unit;

	pubNumKey->now_num_style = &src_bsc->src_grp_style.NumNotSelStyle30;
	pubNumKey->Str_pubMainMenuVFO = &Str_srcMainMenuVFO;
	pubNumKey->pubdgtbtn = &srcDgtBtn;
	pubNumKey->pubMainMenu =&srcMainMenu;
	pubNumKey->align_style =23;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = src_bsc->src_fm.Fm_Freq.num_bck;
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
extern void srcFMFreqEcdEnterInit(void);
int srcFMFreqSet_enter(void * param)
{
//	printf_str("enter Fm freq\n");
	pubNumKey_enter_exit();
	srcFMFreqEcdEnterInit();
	srcFMFreqDgtKeyInit(0);
	return 0;
}


static void srcFMDeviationExitNumKey(void)
{
	srcInitButton();
	if(srcModuExitFlag == 2)
		srcModuFunMenu_butRefresh(srcSaveVal.demodMode);
	srcModuExitFlag = 0;
}
static void srcFMDeviationDgtKeyInit(uint8_t style);
static void srcFMDeviationSet(uint8_t style)
{
	srcSaveVal.FmDeviation = (float)pubNumKey->set_value *1000.0;
	srcSaveVal.FmDeviation_step = (float)pubNumKey->set_step*1000.0;
	itf_src_SetFmDeviation(srcSaveVal.FmDeviation);
	if(style == 1)return;
	srcFMDeviationDgtKeyInit(1);
}
static void srcFMDeviationDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 8;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;

	pubNumKey->set_max_value = (double)srcMaxFmDeviation/1000;
	pubNumKey->set_min_value = 0.0;

	pubNumKey->set_step = (double)srcSaveVal.FmDeviation_step/1000.0;
	pubNumKey->set_value = (double)srcSaveVal.FmDeviation/1000.0;

	pubNumKey->exit_refresh_button = srcFMDeviationExitNumKey;
	pubNumKey->set_value_fun = srcFMDeviationSet;

	pubNumKey->topObjBck = src_bsc->src_fm.Fm_Deviation.obj_bck;
	pubNumKey->numObj = src_bsc->src_fm.Fm_Deviation.num_txt;
	pubNumKey->unitObj = src_bsc->src_fm.Fm_Deviation.obj_unit;

	pubNumKey->now_num_style = &src_bsc->src_grp_style.NumNotSelStyle30;
	pubNumKey->Str_pubMainMenuVFO = &Str_srcMainMenuVFO;
	pubNumKey->pubdgtbtn = &srcDgtBtn;
	pubNumKey->pubMainMenu =&srcMainMenu;
	pubNumKey->align_style = 21;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = src_bsc->src_fm.Fm_Deviation.num_bck;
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
extern void srcFMDeviationEcdEnterInit(void);
int srcFMDeviationSet_enter(void * param)
{
//	printf_str("enter Fm Deviation\n");
	srcReturnButtonColor();
	pubNumKey_enter_exit();
	srcFMDeviationEcdEnterInit();
	srcFMDeviationDgtKeyInit(0);
	return 0;
}



uint32_t srcMaxPmDeviation = 36000;//
void srcMaxPmDeviationRefresh(void)
{
	if(srcSaveVal.PmDeviation > srcMaxPmDeviation)
	{
		srcSaveVal.PmDeviation = srcMaxPmDeviation;
		SrcOutMessage(src_lang_outPMDevChanged[str_source.en_lan][APP_SOURCE_NAME],1);
	}
	snprintf(src_bsc->common_buf,100,"%d",srcSaveVal.PmDeviation);
	lv_label_set_text(src_bsc->src_pm.Pm_Deviation.num_txt,src_bsc->common_buf);
	lv_obj_align(src_bsc->src_pm.Pm_Deviation.num_txt,src_bsc->src_pm.Pm_Deviation.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	SrcPmDevMsgRefresh();
}
static void srcPMFreqExitNumKey(void)
{
	srcInitButton();
	if(srcModuExitFlag == 2)
		srcModuFunMenu_butRefresh(srcSaveVal.demodMode);
	srcModuExitFlag = 0;
}
static void srcPMFreqDgtKeyInit(uint8_t style);
static void srcPMFreqSet(uint8_t style)
{
	srcSaveVal.PmFreq = (float)pubNumKey->set_value * 1000.0;
	srcSaveVal.PmFreq_step = (float)pubNumKey->set_step * 1000.0;

	if(style == 1)return;
	srcMaxPmDeviation = itf_src_SetPmFreq(srcSaveVal.PmFreq);
	srcMaxPmDeviationRefresh();
	srcPMFreqDgtKeyInit(1);
}
static void srcPMFreqDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 9;
	pubNumKey->data_accuracy.bufsize_long = 11;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;

	pubNumKey->set_max_value = 1.0;
	pubNumKey->set_min_value = MIN_DEMOD_FREQ;

	pubNumKey->set_step = (double)srcSaveVal.PmFreq_step/1000.0;
	pubNumKey->set_value = (double)srcSaveVal.PmFreq/1000.0;

	pubNumKey->exit_refresh_button = srcPMFreqExitNumKey;
	pubNumKey->set_value_fun = srcPMFreqSet;

	pubNumKey->topObjBck = src_bsc->src_pm.Pm_Freq.obj_bck;
	pubNumKey->numObj = src_bsc->src_pm.Pm_Freq.num_txt;
	pubNumKey->unitObj = src_bsc->src_pm.Pm_Freq.obj_unit;

	pubNumKey->now_num_style = &src_bsc->src_grp_style.NumNotSelStyle30;
	pubNumKey->Str_pubMainMenuVFO = &Str_srcMainMenuVFO;
	pubNumKey->pubdgtbtn = &srcDgtBtn;
	pubNumKey->pubMainMenu =&srcMainMenu;
	pubNumKey->align_style =23;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = src_bsc->src_pm.Pm_Freq.num_bck;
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
extern void srcPMFreqEcdEnterInit(void);
int srcPMFreqSet_enter(void * param)
{
//	printf_str("enter Pm freq\n");
	pubNumKey_enter_exit();
	srcReturnButtonColor();
	srcPMFreqEcdEnterInit();
	srcPMFreqDgtKeyInit(0);
	return 0;
}


static void srcPMDeviationExitNumKey(void)
{
	srcInitButton();
	if(srcModuExitFlag == 2)
		srcModuFunMenu_butRefresh(srcSaveVal.demodMode);
	srcModuExitFlag = 0;
}
static void srcPMDeviationDgtKeyInit(uint8_t style);
static void srcPMDeviationSet(uint8_t style)
{
	srcSaveVal.PmDeviation = (uint32_t)(pubNumKey->set_value + 0.5);
	srcSaveVal.PmDeviation_step = (uint32_t)(pubNumKey->set_step + 0.5);
	printf_str("step = %lf\n",pubNumKey->set_step);
	itf_src_SetPmDeviation(srcSaveVal.PmDeviation);
	if(style == 1)return;
	srcPMDeviationDgtKeyInit(1);
}
static void srcPMDeviationDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 5;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;

	pubNumKey->set_max_value = (double)srcMaxPmDeviation;
	pubNumKey->set_min_value = 0;

	pubNumKey->set_step = (double)srcSaveVal.PmDeviation_step;
	pubNumKey->set_value = (double)srcSaveVal.PmDeviation;

	pubNumKey->exit_refresh_button = srcPMDeviationExitNumKey;
	pubNumKey->set_value_fun = srcPMDeviationSet;

	pubNumKey->topObjBck = src_bsc->src_pm.Pm_Deviation.obj_bck;
	pubNumKey->numObj = src_bsc->src_pm.Pm_Deviation.num_txt;
	pubNumKey->unitObj = src_bsc->src_pm.Pm_Deviation.obj_unit;

	pubNumKey->now_num_style = &src_bsc->src_grp_style.NumNotSelStyle30;
	pubNumKey->Str_pubMainMenuVFO = &Str_srcMainMenuVFO;
	pubNumKey->pubdgtbtn = &srcDgtBtn;
	pubNumKey->pubMainMenu =&srcMainMenu;
	pubNumKey->align_style = 20;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = src_bsc->src_pm.Pm_Deviation.num_bck;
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
extern void srcPMDeviationEcdEnterInit(void);
int srcPMDeviationSet_enter(void * param)
{
//	printf_str("enter Pm Deviation\n");
	pubNumKey_enter_exit();
	srcPMDeviationEcdEnterInit();
	srcPMDeviationDgtKeyInit(0);
	return 0;
}

static int srcModu_Enter(void * param)
{
	srcModuExitFlag = 2;
	srcModulation_enter(param);
	return 0;
}

static int srcAMFreq_Enter(void * param)
{
	srcModuExitFlag = 2;
	srcAMFreqSet_enter(param);
	return 0;
}

static int srcAMDepth_Enter(void * param)
{
	srcModuExitFlag = 2;
	srcAMDepthSet_enter(param);
	return 0;
}

static int srcFMFreq_Enter(void * param)
{
	srcModuExitFlag = 2;
	srcFMFreqSet_enter(param);
	return 0;
}

static int srcFMDeviation_Enter(void * param)
{
	srcModuExitFlag = 2;
	srcFMDeviationSet_enter(param);
	return 0;
}


static int srcPMFreq_Enter(void * param)
{
	srcModuExitFlag = 2;
	srcPMFreqSet_enter(param);
	return 0;
}

static int srcPMDeviation_Enter(void * param)
{
	srcModuExitFlag = 2;
	srcPMDeviationSet_enter(param);
	return 0;
}

static int src_iq_rd_add_path(void * param)
{
	src_load_IQ_flag = true;
	cfg_src_iq_load_enter_fun();
	clear_mode_func_baseFunction();
	snprintf(src_iqrd_filePath.old_relative_file_path,200,"%s",src_iqrd_filePath.relative_file_path);
	src_iqrd_filePath.start_time_old = src_iqrd_filePath.start_time;
	src_iqrd_filePath.stop_time_old = src_iqrd_filePath.stop_time;
	return 0;
}

void cfg_src_iq_load_exit_fun(void)
{
	extern void source_extern_use(void);
	source_extern_use();
//	src_iq_rd_enter();
	src_load_IQ_flag = false;
	return_mode_func_baseFunction();


	if(strcmp(src_iqrd_filePath.old_relative_file_path,src_iqrd_filePath.relative_file_path) != 0)
	{
		src_load_IQ_status_flag = false;
	}
	if(src_iqrd_filePath.start_time_old != src_iqrd_filePath.start_time)
	{
		src_load_IQ_status_flag = false;
	}
	if(src_iqrd_filePath.stop_time_old != src_iqrd_filePath.stop_time)
	{
		src_load_IQ_status_flag = false;
	}

	SrcDemodModeBscRefresh(srcSaveVal.demodMode);
	srcModuFunMenu_butRefresh(srcSaveVal.demodMode);

//	printf_str("src_load_IQ_status_flag = %d\n",src_load_IQ_status_flag);
}
static int src_iq_rd_mode_set(void * param)
{
	if(srcSaveVal.IQ_Send_mode == 0)
	{
		srcSaveVal.IQ_Send_mode = 1;
	}
	else
	{
		srcSaveVal.IQ_Send_mode = 0;
	}
	SrcDemodModeBscRefresh(srcSaveVal.demodMode);
	return 0;
}
void src_iq_rd_check_ready(void)
{
//	printf_str("src_load_IQ_status_flag = %d\n",src_load_IQ_status_flag);
	if((itf_get_load_flag() == false || src_load_IQ_status_flag == false) && srcSaveVal.demodMode == Src_Demod_IQ)
	{
		srcStopFun();
		clear_runstop_func_baseFunction();
	}
	else if(itf_get_load_flag() == true && src_load_IQ_status_flag == true && srcSaveVal.demodMode == Src_Demod_IQ)
	{
		return_runstop_func_baseFunction();
	}
	else
	{
		return_runstop_func_baseFunction();
		src_load_IQ_status_flag = false;
	}
//	printf_str("src_load_IQ_status_flag = %d\n",src_load_IQ_status_flag);
}
void src_iq_rd_send_disp_refresh(void)
{
	int8_t progress = itf_iq_rd_send_progress();
	char buf[20];
	snprintf(buf,20,"%d%%",progress);
	lv_label_set_text(src_bsc->src_iq.progress_num_obj,buf);
	lv_obj_align(src_bsc->src_iq.progress_num_obj,src_bsc->src_iq.progress_numBck_obj,LV_ALIGN_CENTER,0,0);

	lv_obj_set_size(src_bsc->src_iq.progress_obj, progress*6, 20);
	lv_obj_set_pos(src_bsc->src_iq.progress_obj,0,0);

//	if((srcSaveVal.IQ_Send_mode == 1) && (progress == 100 || progress == -1))
//	{
//		srcStopFun();
//	}
}
extern void SrcMenuBasicSet(void);
static void src_iq_rd_load_msg_back(void)
{
	srcModuFunMenu_butRefresh(srcSaveVal.demodMode);
	srcBsc_DgtAddSubBut();
//	extern int srcEcdModulationSel(void * param);
//	src_BindMenuOnly(&srcDgtBtn.Enter,KEY_NOR_ENTER_DOWN,srcEcdModulationSel);
	srcEncodeUpCommonRefresh();
	SrcDemodModeBscRefresh(srcSaveVal.demodMode);
	SrcMenuBasicSet();
}

static void src_iq_rd_load_failed_msg(uint8_t status)
{
	memset(&WinMsg, 0, sizeof(WinMsg_t));
	WinMsg.y_pos = 290;
	WinMsg.now_father_obj = src_init_str->app_src_father_obj;
	WinMsg.Str_pubMainMenuVFO = &Str_srcMainMenuVFO;
	WinMsg.pubdgtbtn = &srcDgtBtn;
	WinMsg.pubMainMenu =&srcMainMenu;
	WinMsg.not_disp_but = false;
	WinMsg.back_fun = src_iq_rd_load_msg_back;
	WinMsg.enter_fun = src_iq_rd_load_msg_back;

	char buf[200];
	if(status == 1)
	{
		snprintf(buf,200,"%s:%s",src_lang_loadfailed[str_source.en_lan][APP_SOURCE_NAME],
				src_lang_file_large[str_source.en_lan][APP_SOURCE_NAME]);
		WinMsg_init(src_lang_warning[str_source.en_lan][APP_SOURCE_NAME],buf);
	}
	else if(status == 2)
	{
		snprintf(buf,200,"%s:%s",src_lang_loadfailed[str_source.en_lan][APP_SOURCE_NAME],
				src_lang_rate_mismatch[str_source.en_lan][APP_SOURCE_NAME]);
		WinMsg_init(src_lang_warning[str_source.en_lan][APP_SOURCE_NAME],buf);
	}
	else if(status == 3)
	{
		snprintf(buf,200,"%s:%s",src_lang_loadfailed[str_source.en_lan][APP_SOURCE_NAME],
				src_lang_not_wav_file[str_source.en_lan][APP_SOURCE_NAME]);
		WinMsg_init(src_lang_warning[str_source.en_lan][APP_SOURCE_NAME],buf);
	}
	else if(status == 4)
	{
		snprintf(buf,200,"%s:%s",src_lang_loadfailed[str_source.en_lan][APP_SOURCE_NAME],
				src_lang_not_only_single[str_source.en_lan][APP_SOURCE_NAME]);
		WinMsg_init(src_lang_warning[str_source.en_lan][APP_SOURCE_NAME],buf);
	}
	else
	{
		snprintf(buf,200,"%s",src_lang_loadfailed[str_source.en_lan][APP_SOURCE_NAME]);
		WinMsg_init(src_lang_warning[str_source.en_lan][APP_SOURCE_NAME],buf);
	}
}
static void src_iq_rd_load_thread(void * param)
{
	static uint8_t cnt = 3;
	if(cnt < 3)cnt++;
	else cnt = 0;

	char buf[200];
	int8_t progess = itf_Get_iq_rd_load_progress();
	if(progess >=0 && progess <= 100)
	{
		if(cnt == 0)
		{
			snprintf(buf,200,"%s.\n%s:%d%%",src_lang_load_now[str_source.en_lan][APP_SOURCE_NAME],
					src_lang_load_rate[str_source.en_lan][APP_SOURCE_NAME],progess);
		}
		else if(cnt == 1)
		{
			snprintf(buf,200,"%s..\n%s:%d%%",src_lang_load_now[str_source.en_lan][APP_SOURCE_NAME],
					src_lang_load_rate[str_source.en_lan][APP_SOURCE_NAME],progess);
		}
		else
		{
			snprintf(buf,200,"%s...\n%s:%d%%",src_lang_load_now[str_source.en_lan][APP_SOURCE_NAME],
					src_lang_load_rate[str_source.en_lan][APP_SOURCE_NAME],progess);
		}

		if(progess == 100)
		{
			lv_task_del(src_iq_rd_load_task);
			src_iq_rd_load_task = NULL;
			WinMsg.not_disp_but = false;
			WinMsg_str_button();
			src_load_IQ_status_flag = true;
			return_mode_func_baseFunction();
		}

	}
	else{
//		if(progess <= -1)
//		{
			snprintf(buf,200,"#FF0000 %s#",src_lang_loadfailed[str_source.en_lan][APP_SOURCE_NAME]);
			lv_task_del(src_iq_rd_load_task);
			src_iq_rd_load_task = NULL;
			WinMsg.not_disp_but = false;
			WinMsg_str_button();
			src_load_IQ_flag = false;
			return_mode_func_baseFunction();
//		}
	}

	WinMsg_refresh(buf);
}
static void src_iq_rd_load_start(void)
{
	memset(&WinMsg, 0, sizeof(WinMsg_t));
	WinMsg.y_pos = 290;
	WinMsg.now_father_obj = src_init_str->app_src_father_obj;
	WinMsg.Str_pubMainMenuVFO = &Str_srcMainMenuVFO;
	WinMsg.pubdgtbtn = &srcDgtBtn;
	WinMsg.pubMainMenu =&srcMainMenu;
	WinMsg.not_disp_but = true;
	WinMsg.back_fun = src_iq_rd_load_msg_back;
	WinMsg.enter_fun = src_iq_rd_load_msg_back;
	char buf[200];
	int8_t progess = itf_Get_iq_rd_load_progress();
	if(progess >=0 && progess <= 100)
	snprintf(buf,200,"%s.\n%s:%d%%",src_lang_load_now[str_source.en_lan][APP_SOURCE_NAME],
			src_lang_load_rate[str_source.en_lan][APP_SOURCE_NAME],progess);
	else{
		if(progess == -1)
		{
			snprintf(buf,200,"#FF0000 %s#",src_lang_loadfailed[str_source.en_lan][APP_SOURCE_NAME]);
		}
	}
	WinMsg_init(src_lang_warning[str_source.en_lan][APP_SOURCE_NAME],buf);
	src_iq_rd_load_task = lv_task_create(src_iq_rd_load_thread, 4, LV_TASK_PRIO_MID, NULL);
}

static void src_iq_rd_load_fun(void)
{
	float str = (float)((uint32_t)(src_iqrd_filePath.start_time * 100 + 0.5)) / 100;
	float stop = (float)((uint32_t)(src_iqrd_filePath.stop_time * 100)) / 100;
	uint8_t status = itf_iq_rd_load_strat(src_iqrd_filePath.real_file_path,
			str,stop);

	if(status == 0)
	{
		src_iq_rd_load_start();
		clear_mode_func_baseFunction();
	}
	else
	{
		src_iq_rd_load_failed_msg(status);
	}
	src_PlaseWaitMsg_exit();
}

static int src_iq_rd_load(void * param)
{
//	src_iq_rd_load_fun();
	src_PlaseWaitMsg_init();
	strfunc_common.delay_do_fun = src_iq_rd_load_fun;
	return 0;
}

void src_iq_load_but_disp_refresh(void)
{
	if(src_iqrd_filePath.file_path_flag == true)
	{
		lv_obj_set_hidden(src_bsc->src_iq.IQ_load_bck_obj,false);
		lv_obj_set_size(src_bsc->src_iq.IQ_FileLoadMsgBck, 615, 35);
		lv_obj_set_pos(src_bsc->src_iq.IQ_FileLoadMsgBck,140,130);

	}
	else
	{
		lv_obj_set_hidden(src_bsc->src_iq.IQ_load_bck_obj,true);
		lv_obj_set_size(src_bsc->src_iq.IQ_FileLoadMsgBck, 740, 35);
		lv_obj_set_pos(src_bsc->src_iq.IQ_FileLoadMsgBck,15,130);
	}
}
bool src_iq_load_get_loadpathFlag(void)
{
	return src_iqrd_filePath.file_path_flag;
}

static void srcModuFunMenu_butRefresh(uint8_t nowModuMode)
{
	srcModifybutton(&Str_srcMainMenuVFO.key1,src_lang_outModulation[str_source.en_lan][APP_SOURCE_NAME],srcModu_Enter);
	if(nowModuMode == 0)
	{
		srcModifybutton(&Str_srcMainMenuVFO.key2,src_lang_NULL[str_source.en_lan][APP_SOURCE_NAME],NULL);
		srcModifybutton(&Str_srcMainMenuVFO.key3,src_lang_NULL[str_source.en_lan][APP_SOURCE_NAME],NULL);
		srcModifybutton(&Str_srcMainMenuVFO.key4,src_lang_NULL[str_source.en_lan][APP_SOURCE_NAME],NULL);
	}
	else if(nowModuMode == 1)
	{
		srcModifybutton(&Str_srcMainMenuVFO.key2,src_lang_outAMFreq[str_source.en_lan][APP_SOURCE_NAME],srcAMFreq_Enter);
		srcModifybutton(&Str_srcMainMenuVFO.key3,src_lang_outAMDepth[str_source.en_lan][APP_SOURCE_NAME],srcAMDepth_Enter);
		srcModifybutton(&Str_srcMainMenuVFO.key4,src_lang_NULL[str_source.en_lan][APP_SOURCE_NAME],NULL);
	}
	else if(nowModuMode == 2)
	{
		srcModifybutton(&Str_srcMainMenuVFO.key2,src_lang_outFMFreq[str_source.en_lan][APP_SOURCE_NAME],srcFMFreq_Enter);
		srcModifybutton(&Str_srcMainMenuVFO.key3,src_lang_outFMDeviation[str_source.en_lan][APP_SOURCE_NAME],srcFMDeviation_Enter);
		srcModifybutton(&Str_srcMainMenuVFO.key4,src_lang_NULL[str_source.en_lan][APP_SOURCE_NAME],NULL);
	}
	else if(nowModuMode == 3)
	{
		srcModifybutton(&Str_srcMainMenuVFO.key2,src_lang_outPMFreq[str_source.en_lan][APP_SOURCE_NAME],srcPMFreq_Enter);
		srcModifybutton(&Str_srcMainMenuVFO.key3,src_lang_outPMDeviation[str_source.en_lan][APP_SOURCE_NAME],srcPMDeviation_Enter);
		srcModifybutton(&Str_srcMainMenuVFO.key4,src_lang_NULL[str_source.en_lan][APP_SOURCE_NAME],NULL);
	}
	else if(nowModuMode == 4)
	{
#ifdef USE_IQ_SRC_SEND_MODE
		srcModifybutton(&Str_srcMainMenuVFO.key3,src_lang_mode[str_source.en_lan][APP_SOURCE_NAME],src_iq_rd_mode_set);
		srcModifybutton(&Str_srcMainMenuVFO.key2,src_lang_addPath[str_source.en_lan][APP_SOURCE_NAME],src_iq_rd_add_path);
#else
//		srcModifybutton(&Str_srcMainMenuVFO.key2,src_lang_mode[str_source.en_lan][APP_SOURCE_NAME],src_iq_rd_mode_set);
		srcModifybutton(&Str_srcMainMenuVFO.key2,src_lang_addPath[str_source.en_lan][APP_SOURCE_NAME],src_iq_rd_add_path);
		srcModifybutton(&Str_srcMainMenuVFO.key3,src_lang_NULL[str_source.en_lan][APP_SOURCE_NAME],NULL);
#endif

		if(src_iqrd_filePath.file_path_flag == true)
		{
			srcModifybutton(&Str_srcMainMenuVFO.key4,src_lang_load[str_source.en_lan][APP_SOURCE_NAME],src_iq_rd_load);
		}
		else
		{
			srcModifybutton(&Str_srcMainMenuVFO.key4,src_lang_NULL[str_source.en_lan][APP_SOURCE_NAME],NULL);
		}
		src_iq_load_but_disp_refresh();
	}
	srcModifybutton(&Str_srcMainMenuVFO.key5,src_lang_back[str_source.en_lan][APP_SOURCE_NAME],srcModuSelectExit);
}
static void srcModuFun_but(void)
{
	pubNumKey_enter_exit();
	srcReturnButtonColor();
	srcBsc_DgtButton();
	srcBsc_DgtAddSubBut();
	srcModuFunMenu_butRefresh(srcSaveVal.demodMode);
}
//extern void srcEncodeUpCommonRefresh(void);
int srcModuFun_Enter(void * param)
{
	srcModuFun_but();
	srcReturnMenuMore();
	srcEncodeUpCommonRefresh();
	return 0;
}

int srcEcdFreqSel(void * param)
{
	srcFreqSet_enter(param);
	return 0;
}

int srcEcdAmpSel(void * param)
{
	srcAmpSet_enter(param);
	return 0;
}

int srcEcdModulationSel(void * param)
{
	srcModulation_enter(param);
	return 0;
}

int srcEcdPortSel(void * param)
{
	srcPort_enter(param);
	return 0;
}

int srcEcdAMFreqSel(void * param)
{
	srcAMFreqSet_enter(param);
	return 0;
}

int srcEcdAMDepthSel(void * param)
{
	srcAMDepthSet_enter(param);
	return 0;
}

int srcEcdAMModSigSel(void * param)
{
//	srcAMDepthSet_enter(param);
	return 0;
}

int srcEcdFMFreqSel(void * param)
{
	srcFMFreqSet_enter(param);
	return 0;
}

int srcEcdFMDeviationSel(void * param)
{
	srcFMDeviationSet_enter(param);
	return 0;
}
int srcEcdFMModSigSel(void * param)
{
//	srcAMDepthSet_enter(param);
	return 0;
}
int srcEcdPMFreqSel(void * param)
{
	srcPMFreqSet_enter(param);
	return 0;
}

int srcEcdPMDeviationSel(void * param)
{
	srcPMDeviationSet_enter(param);
	return 0;
}
int srcEcdPMModSigSel(void * param)
{
//	srcAMDepthSet_enter(param);
	return 0;
}
int srcEcdIQ_modeSel(void * param)
{
	src_iq_rd_mode_set(param);
	return 0;
}

int srcEcdIQ_filePathSel(void * param)
{
	src_iq_rd_add_path(param);
	return 0;
}

int srcEcdIQ_loadSel(void * param)
{
	src_iq_rd_load(param);
	return 0;
}


void srcEcdModuSetInitChange(uint8_t ID,bool isOld)
{
	if(isOld == false)
	{
		switch(ID)
		{
			case(1):{

					srcFreqDgtKeyInit(1);
					break;
			}
			case(2):{

					srcAmpDgtKeyInit(1);
					break;
			}
			case(3):{

					break;
			}
			case(4):{

					break;
			}
			case(11):{
					srcAMFreqDgtKeyInit(1);
					break;
			}//
			case(12):{
					srcAMDepthDgtKeyInit(1);
					break;
			}//
			case(21):{
					srcFMFreqDgtKeyInit(1);
					break;
			}//
			case(22):{
					srcFMDeviationDgtKeyInit(1);
					break;
			}//
			case(31):{
					srcPMFreqDgtKeyInit(1);
					break;
			}//
			case(32):{
					srcPMDeviationDgtKeyInit(1);
					break;
			}//
			case(41):{

					break;
			}//
			case(42):{

					break;
			}//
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

/*
 * ys add start
 * 自动设置的弹窗;
 */

static const char *cp_wait[LANGUAGE_COUNT][APP_SOURCE_LAN_COUNT] =
{
	{"Please wait ..."},
	{"请稍等..."},
	{""},
};

static lv_obj_t * newMsgWinObj;
static lv_obj_t * MsgWinCnt;

void src_PlaseWaitMsg_init(void)
{
	if(newMsgWinObj != NULL)
	{
		src_PlaseWaitMsg_exit();
	}
	newMsgWinObj = lv_obj_create(lv_scr_act(), NULL);//创建背景
	static lv_style_t newMsgWinStyle;

	lv_style_copy(&newMsgWinStyle, &lv_style_btn_ina);
	newMsgWinStyle.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	newMsgWinStyle.body.grad_color = LV_COLOR_MAKE(0x2F, 0x4F, 0x4F);
	newMsgWinStyle.body.main_color = LV_COLOR_MAKE(0x2F, 0x4F, 0x4F);

	newMsgWinStyle.text.letter_space = 2;
	newMsgWinStyle.text.line_space = 1;
	newMsgWinStyle.line.width = 1;
	newMsgWinStyle.line.color = LV_COLOR_WHITE;
	newMsgWinStyle.body.empty = false;
	newMsgWinStyle.body.border.opa = LV_OPA_70;
	newMsgWinStyle.body.opa = LV_OPA_90;
	newMsgWinStyle.body.border.width = 1;
	newMsgWinStyle.body.padding.hor = 3;
	newMsgWinStyle.body.padding.ver = 2;
	newMsgWinStyle.body.radius = 1;


	lv_obj_set_style(newMsgWinObj, &newMsgWinStyle);
	lv_obj_set_size(newMsgWinObj ,200, 40);
	lv_obj_set_pos(newMsgWinObj,300,220);

	MsgWinCnt = lv_label_create(newMsgWinObj,NULL);
	lv_label_set_text(MsgWinCnt,cp_wait[str_source.en_lan][APP_SOURCE_NAME]);
	lv_obj_align(MsgWinCnt,newMsgWinObj,LV_ALIGN_CENTER,4,0);
}

void src_PlaseWaitMsg_exit(void)
{
	if(newMsgWinObj != NULL)
	{
		lv_obj_del(newMsgWinObj);
		newMsgWinObj = NULL;
	}
}
//ys add end
