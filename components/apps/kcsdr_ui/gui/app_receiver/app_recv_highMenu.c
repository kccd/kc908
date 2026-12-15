#include <math.h>
#include "app_recv_display.h"
#include "app_recv_waterfall.h"
#include "app_recv_af.h"
#include "app_recv_encode_down.h"
#include "app_recv_dpx.h"
#include "../app_config/app_cfg_sysset_basic.h"
extern uint8_t dpx_onoff;
extern bool recvMute_Mode;
extern bool recvMute_Mode_status_temp;
extern int recvWfMenu(void * param);
extern int recvMenuTrace(void * param);

extern int apprecv_setAntGain(void * param);
extern void recv_VFORefresh(void);
//extern void recv_refresh_autoSetRef(void);
extern void dpx_all_reset(void);
static void recvAutoSetChgParFun(apprecvSaveValue_t *str);

bool recv_refresh_ref_flag = false;
//int recvHighMenuMore2(void *param);
//int recvHighMenuMore3(void *param);
/********************recvInitButtonMore的界面**************************/
static int recvHighMenuButtonMore(void *param)
{
	recv_init_str->mainMenuMore++;
	if(recv_init_str->mainMenuMore == 2)
	{
		recv_init_str->mainMenuMore = 0;
	}
	switch(recv_init_str->mainMenuMore)
	{
		case 0:recvHighMenu(NULL);break;
		case 1:recvHighMenuMore2(NULL);break;
		case 2:recvHighMenuMore3(NULL);break;
		default:break;
	}
	return 0;
}
static bool recv_return_autoset = false;
int recvAutoSet_defaultParam(void *param)
{
	if(recv_return_autoset == true || recv_refresh_ref_flag == true) return 0;
	recv_return_autoset = true;
	//更新参数(默认参数)
	if(appRecv_WinStyle == 3 || appRecv_WinStyle == 7)
	{
		appRecv_WinStyle = 0;
	}

	recvMute_Mode = false;
	recvMute_Mode_status_temp = false;
	recvAutoSetChgParFun(&apprecvSaveValue[apprecv_base_chan]);
	recv_VFORefresh();//更新当前的vfo
//	recvHighMenu(NULL);//更新按键
	recv_refresh_ref_flag = true; //自动更新ref
	recv_return_autoset = false;
	return 0;
}
static int recvHighMenuExit(void * param)
{
	recvInitButton();
	return 0;
}
int recvHighMenu(void *param)
{
	recvReturnButtonColor();
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_autoSet[str_recv.en_lan][APP_RECEIVER_NAME],recvAutoSet_defaultParam);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_marker[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMenu3_spec);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_trace[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuTrace);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_waterfall[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMenu);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore12[str_recv.en_lan][APP_RECEIVER_NAME],recvHighMenuButtonMore);
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvHighMenuExit);
	return 0;
}
int recvHighMenuMore2(void *param)
{
	recvReturnButtonColor();
//	if(get_ct_ver_rf_status() == RB_V_4G)
//	{
		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_Port[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuSetPort);
//	}
//	else
//	{
//		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_marker[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMenu3_spec);
//	}

	if(dpx_onoff == 1)
	{
		recvMainMenu.button2->background_color_index = 4;
	}
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_dpx[str_recv.en_lan][APP_RECEIVER_NAME],recv_dpx);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_detector[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuDetSet);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore22[str_recv.en_lan][APP_RECEIVER_NAME],recvHighMenuButtonMore);
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvHighMenuExit);

	return 0;
}

int recvHighMenuMore3(void *param)
{
	recvReturnButtonColor();
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_Unit[str_recv.en_lan][APP_RECEIVER_NAME],recvLevSetUnit);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_AntGain[str_recv.en_lan][APP_RECEIVER_NAME],apprecv_setAntGain);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore33[str_recv.en_lan][APP_RECEIVER_NAME],recvHighMenuButtonMore);
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvHighMenuExit);
	return 0;
}



static void recvAutoSetChgParFun(apprecvSaveValue_t *str)
{
//	char data_name[20];//
//	char data_ID[5];//频道id号,非频道，该数值为0
//	uint8_t input_port;//端口代号：1或者2,1为0-14.5G,2为0-6G//排除
	str->levUnit_mode = 0;//	uint8_t levUnit_mode;//0->dBm 1->dBuV  2-dBvA  3->dbvV/m  4->dbW/m2
	str->modulevUnit_mode = 0;//	uint8_t modulevUnit_mode;//0->dBm 1->dBuV  2-dBvA  3->dbvV/m  4->dbW/m2
	str->LevOffset = 0;//	float LevOffset;//幅度偏移//排除
	str->LevOffset_step = 1.0;//	float LevOffset_step;//幅度偏移的步进//排除
//
//	double center;//单位（MHZ）
//	double center_step;//单位（MHZ）
//	double center_custom;//单位（MHZ）
//	uint8_t center_step_mode;
//
	str->antGain = 0;//	float antGain;//排除
	str->antGain_step = 1.0;//	float antGain_step;//排除
//

//
//	bool Amp_manual_byRef;//是否手动amp//
//	uint8_t Amp_byRef;//0 20 40 db//amp值 auto
//	uint8_t Amp_byRef_manual;//0 20 40 db//amp值 manual
	str->Amp_manual_byAlc = false;//	bool Amp_manual_byAlc;//是否手动amp//
	str->Amp_byAlc = 20;//	uint8_t Amp_byAlc;//0 20 40 db//amp值 auto
//	uint8_t Amp_byAlc_manual;//0 20 40 db//amp值 manual
//
	str->Amp_chg_status_alc = 0;//	uint8_t Amp_chg_status_alc;//用于标识Alc是否使用shift+lev的状态,如果为0,则没有使用过shift+lev 如果为1,则使用过shift+lev
	str->Amp_chg_status_ref = 0;//	uint8_t Amp_chg_status_ref;//用于标识Ref是否使用shift+lev的状态,如果为0,则没有使用过shift+lev 如果为1,则使用过shift+lev
//
//	uint8_t amp_auto_value_alc;//快捷切换的暂存值 缓存Amp_byAlc
//	uint8_t amp_manual_value_alc;//快捷切换的暂存值 缓存Amp_byAlc_manual
//	bool amp_manual_flag_alc;//快捷切换的暂存值 缓存Amp_manual_byAlc
//
//	uint8_t amp_auto_value_ref;//快捷切换的暂存值 缓存 Amp_byRef
//	uint8_t amp_manual_value_ref;//快捷切换的暂存值 缓存Amp_byRef_manual
//	bool amp_manual_flag_ref;//快捷切换的暂存值 缓存 Amp_manual_byRef
//
//
//	float Att_byRef;//db//Att_byRef值
//	bool Att_manual_byRef;//false(auto)是否手动Att_manual_byRef
//
	str->Att_byAlc = 20;//	float Att_byAlc;//db//Att_byAlc值
	str->Att_manual_byAlc = false;//	bool Att_manual_byAlc;//false(auto)是否手动Att_manual_byAlc
//
//	float RefLev;//dbm  参考电平
	str->RefLev_step = 10;//	float RefLev_step;//参考电平的步进
	str->Ref_scale = 10;//	float Ref_scale;//dbdiv//排除
	str->Ref_scale_step = 1;//	float Ref_scale_step;//dbdiv的步进//排除
//
//
//
//	double rbw;//单位（kHZ）
//	double rbw_step;//单位（kHZ）
//
//
//	double span;//单位（MHz）
//	double span_step;//单位（MHz）
//	bool RBW_manual;
//	uint8_t demod_mode_analog;
	str->det_mode = 2;//	uint8_t det_mode;//0->peak 1->npeak  2-aver  3->rms 4->apeak 5->sample
	str->lev_det_mode = 2;//	uint8_t lev_det_mode;//0->peak 1->npeak  2-aver  3->rms
//
//
//	double demodbw;//单位（kHZ）
//	double demodbw_step;//单位（kHZ）
//	double demodbw_old;//单位（kHZ）
//	double demodbw_custom;
//	uint8_t demod_status;//0->default 1->marker1 2->marker2,3->marker3,4->marker4 other defalut
//
//	uint8_t demodbw_mode;
//	uint8_t demodbw_dis_mode;//是否显示bw的白色框框 （0->关掉所有，1代表显示所有，2->只显示左边，3->只显示右边

//
	str->agc_mode_flag = 1;//	uint8_t agc_mode_flag;//0->off  1 ->on
//
	str->vad_mode_flag = 1;//	uint8_t vad_mode_flag;//0->off  1 ->on

	str->AFHPF_mode_flag = 1;//	uint8_t AFHPF_mode_flag;//0->off  1 ->on
//
	str->AFbw_mode = 6;//	uint8_t AFbw_mode;
	str->AFbw = 12;//	double AFbw;//单位（kHZ）
	str->AFbw_step = 1;//	double AFbw_step;//单位（kHZ）
	str->AFbw_custom = 12;//	double AFbw_custom;//单位（kHZ）
//
//
	str->levsql = -140;//	float levsql;
	str->levsql_step = 1;//	float levsql_step;
	str->levsql_flag = true;//	bool levsql_flag;
//
	str->soundsql = 0;//	uint8_t soundsql;
	str->soundsql_step = 1;//	uint8_t soundsql_step;
	str->soundsql_flag = false;//	bool soundsql_flag;

//
	str->ctdtsql_ct = 67;//	float ctdtsql_ct;
	str->ctdtsql_ct_step = 0.1;//	float ctdtsql_ct_step;//add
	str->ctsql_phase = 1;//	int16_t ctsql_phase;
	str->ctdtsql_dt = 0;//	uint16_t ctdtsql_dt;
	str->ctdtsql_dt_step = 1;//	uint16_t ctdtsql_dt_step;
	str->dtsqlinv_flag = 2;//	bool dtsqlinv_flag;
	str->ctdtsql_mode = 0;//	uint8_t ctdtsql_mode;//0->off  1->ct  2 ->dt

//	str->tone = -100;//	float tone;
//	str->tone_step = 1;//	float tone_step;
//	str->tone_flag = false;//	bool tone_flag;

	str->default_color = 1;//	uint8_t default_color;//瀑布图颜色模板的选择寄存器//排除
	str->wf_div = 1.0;//	float wf_div;//排除
//
//	uint8_t IFGain_byRef; //auto
//	bool IFGain_manual_byRef;//false(auto)
//
	str->IFGain_byAlc = 20;//	uint8_t IFGain_byAlc; //auto
	str->IFGain_manual_byAlc = false;//	bool IFGain_manual_byAlc;//false(auto)
//
	str->Hyteresis_Gain = 20;//	uint8_t Hyteresis_Gain;
//
	str->use_ref_or_alc = 1;//	uint8_t use_ref_or_alc;//判断使用ref作为参考还是alc作为参考;0->ref 1->alc//排除
//
	str->gain_limit_onoff = 0;//	uint8_t gain_limit_onoff;//限制增益的开关 ，0->关 1->开（注，在频段切换的时候是保存了该设置的）
//	uint8_t gain_limit_att;//最小衰减
//	uint8_t gain_limit_amp;//最大增益
//	uint8_t gain_limit_ifgain;//最大中频增益

//	uint8_t mrk_OnOff_flag[4];//排除
//	int16_t mrk_x[4];//排除

	str->mrk_trace_type[0] = 0;//	uint8_t mrk_trace_type[4];// 0 原本曲线  1最大值 2最小值 3 Hold//排除
	str->mrk_trace_type[1] = 0;
	str->mrk_trace_type[2] = 0;
	str->mrk_trace_type[3] = 0;
	str->mrk_delta_ref = 0;//	uint8_t mrk_delta_ref;//1->M1  2->M2 3->M3 4->M4  0->关
//
//	uint8_t mrk_demod_round_onoff; //0-1 0->off
//	double mrk_demod_round_start; //MHz
//	double mrk_demod_round_space;//MHz
//
	str->trace_onoff[0] = 0;//	uint8_t trace_onoff[3];//[0]最大值开关，[1]最小值开关  [2]Hold开关-- {0为关  ，1为开}//排除
	str->trace_onoff[1] = 0;
	str->trace_onoff[2] = 0;
	str->trace_type = 0;//	uint8_t trace_type;//排除

	str->dpx_default_color = 1;//	uint8_t dpx_default_color;//荧光颜色模板的选择寄存器//排除
	str->dpx_onoff = 0;//	uint8_t dpx_onoff;//排除
	str->dpx_colorline_onoff = 0;//	uint8_t dpx_colorline_onoff;//排除
	str->dpx_peakline_onoff = 0;//	uint8_t dpx_peakline_onoff;//排除
	str->dpx_color_index = 51;//	uint16_t dpx_color_index;//排除
	str->dpx_color_width = 1700;//	uint16_t dpx_color_width;//排除
	str->dpx_diff = 1;//	uint16_t dpx_diff;//排除
	dpx_all_reset();
//
//
	str->Vol_num = 50; //	uint8_t Vol_num;//排除
	str->cwTone = 1000;//	uint16_t cwTone;//排除
	str->cwTone_step = 10;//	uint16_t cwTone_step;//排除
	str->mute_flag = 1;//	uint8_t mute_flag;//排除
//	int64_t demod_freq;
	str->ctcss_display = 0;//	uint8_t ctcss_display;
	str->cdcss_display = 0;//	uint8_t cdcss_display;


}
