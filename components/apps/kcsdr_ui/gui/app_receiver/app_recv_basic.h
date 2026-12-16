#ifndef APP_RECV_BASIC_H
#define APP_RECV_BASIC_H

#define RECVDISLEN  800

#include "app_recv.h"
#include "app_recv_common.h"
//#include "../common/app_num_key.h"
#include "../common/num_key.h"
#include "math.h"

#define RECVMAXREF 30.0
#define RECVMINREF -140.0

#define RECVDISLENmini  600
#define RECVFFTBUF_LEN 4096

#define WF_X  800
#define WF_Y  251

#define CHAN_NUM 1000//存储的频道数量

//#define DEMOD_CHANNUM  13+1//解条分段存储的数量 +1的原因是0是默认段
#define DEMOD_CHANNUM  (19+1)*2+1//解条分段存储的数量 +1的原因是0是默认段 +1 是最后一段，所以其实不存在0段。为兼容程序。故多申请一段

//#define USE_SET_SOUNDSQL

extern uint16_t RECV_GET_LEN;

#define USE_NEW_MODU

typedef struct{
	lv_obj_t * obj_bck;
	lv_obj_t * obj_txt;
	lv_obj_t * num_txt;
	lv_obj_t * obj_unit;
}recv_menu_grp_t;

//run ->true   stop ->false
typedef struct{
	bool bsc_run;
	bool getwf_run;
	bool savewf_run;
	bool refreshwf_run;
}recvThread_runStopFlag_t;
extern recvThread_runStopFlag_t recvThread_RS_flag;

typedef enum
{
	VFO_A = 0,
	VFO_B,
	CH_C,
	PEAK_P,
	CH_OTHER
}RECV_CHAN_NAME;

typedef enum
{
	Recv_dBm = 1,
	Recv_dBuV,
	Recv_dBuA,
	Recv_VOLT,
	Recv_WATT
}RECV_UNIT;


typedef enum
{
	DEMOD_OFF = 0,
	DEMOD_FM = 1,
	DEMOD_AM = 2,
	DEMOD_USB = 3,
	DEMOD_LSB = 4,
	DEMOD_CW = 5,
	DEMOD_IQ = 6,
}RECV_MODE;

#define MAX_ANALOG_MODE 6




typedef struct{
	lv_style_t chart_style;
	lv_style_t line_style;
	lv_style_t line_style_1;
	lv_style_t topic_style;
	lv_style_t demod_bck_style;
	lv_style_t menu_bck_style;
	lv_style_t menu_bck_style_ecdsel;
	lv_style_t menu_bck_style_notsel;
	lv_style_t menu_bck_style_cannotseld;
	lv_style_t menu_bck_style_cannotseld_forAmp;
	lv_style_t menu_bck_style_18;
	lv_style_t bar_bck_style;
	lv_style_t menu_num_style;
	lv_style_t menu_num_style_18;
	lv_style_t demod_bw_style;
	lv_style_t menu_num_style_18_forDemodFreq;
	lv_style_t menu_num_style_18_forDemodFreq_M;
	lv_style_t menu_style_ob;
	lv_style_t menu_style_ob_txt;
	lv_style_t menu_style_ob_txt_ecdsel;
	lv_style_t peak_lev_unit_style;
	lv_style_t bckempty_style;
	lv_style_t vfo_segMsg_style;

	lv_style_t mrk_chg_style;

	lv_obj_t * bsc_chart_obj;
	lv_obj_t * bsc_massage_bck[6];
	lv_obj_t * bsc_massage_3bck[2];
	lv_style_t bsc_massage_3bck_style;
	lv_obj_t * bsc_span_bck[3];
	lv_obj_t * bsc_span_bck_line;
	lv_obj_t * bac_span_bck_M;
	lv_obj_t * bsc_massage_bck_next;
	lv_obj_t * bsc_chart_obj_line[32];
	lv_obj_t *bsc_windowdis_lab[5];
	lv_obj_t *bsc_FollowGainIcon;
	lv_obj_t *bsc_scale_lab[7];
	lv_obj_t *bsc_wf_scale_lab[6];
	lv_obj_t * bsc_wf_obj_line;
	recv_menu_grp_t st_obj[4];
	lv_obj_t * demodTopic_obj;
	lv_obj_t * demodmode_obj;
	recv_menu_grp_t ms_obj[8];
	recv_menu_grp_t lev_obj;

	lv_obj_t * AFTopic_obj;
	recv_menu_grp_t AFms_obj[10];

	lv_style_t CTDT_bck_style;
	lv_obj_t * CT_DT_top_obj;
	lv_obj_t * CT_DT_obj;
	lv_obj_t * CTDT_numtop_obj;
	lv_obj_t * CTDT_num_obj;
	lv_obj_t * CTDT_num_unit_obj;
	lv_obj_t * CTDT_othtop_obj;
	lv_obj_t * CTDT_oth_obj;
	lv_obj_t * CTDT_oth_unit_obj;

	lv_obj_t * AntGain_numtop_obj;
	lv_obj_t * AntGain_num_obj;
	lv_obj_t * AntGain_num_unit_obj;

	lv_obj_t * LevOffset_numtop_obj;
	lv_obj_t * LevOffset_num_obj;
	lv_obj_t * LevOffset_num_unit_obj;

	lv_obj_t * dBDiv_numtop_obj;
	lv_obj_t * dBDiv_num_obj;
	lv_obj_t * dBDiv_num_unit_obj;

	lv_obj_t * lev_det_top_obj;
	lv_obj_t * lev_det_obj;
	lv_obj_t * chan_obj;
	lv_obj_t * vfo_seg_obj;
	lv_obj_t * vfo_ctdtcss_icon_obj;
	recv_menu_grp_t freq_obj;
	recv_menu_grp_t span_obj;
	recv_menu_grp_t rbw_obj;
	lv_obj_t * det_top_obj;
	lv_obj_t * det_obj;
	float peak_lev;
	lv_chart_series_t * serObj;
	lv_chart_series_t * maxhold_ser;	//color:LV_COLOR_CYAN
	lv_chart_series_t * minhold_ser;	//color:LV_COLOR_CYAN
	lv_chart_series_t * hold_ser;	//color:LV_COLOR_CYAN
	float fft_Absdata[RECVFFTBUF_LEN];
	float fft_AbsdataTemp[RECVFFTBUF_LEN];
	int fft_AbsPtr[RECVFFTBUF_LEN];
	float fft_MaxHoldPtr[RECVFFTBUF_LEN];
	float fft_MinHoldPtr[RECVFFTBUF_LEN];
	float fft_HoldPtr[RECVFFTBUF_LEN];
	char lev_unit[20];
	char modulev_unit[20];
	uint8_t old_style;

	lv_style_t newMsgWinstyle;
	lv_style_t selMsgWinstyle;
	lv_style_t notselMsgWinstyle;
	lv_style_t canNotselMsgWinstyle;


	lv_style_t chartBwDisstyle;
	lv_obj_t * chartBwDisLeftObj;
	lv_obj_t * chartBwDisRightObj;
	lv_obj_t * chartBwDisMrkObj;
	lv_obj_t * chartBwDisMrkLineObj;

	lv_obj_t * WfDisMrkObj;

	lv_obj_t * newMsgWinObj;
	lv_obj_t * butMsgWinObj[18];
	lv_obj_t * labMsgWinObj[18];

	lv_chart_series_t * levSql_ser;	//color:LV_COLOR_CYAN
	float levSql_ptr[RECVFFTBUF_LEN];
	bool levsql_wake_up;

	lv_obj_t * demodBwDisObj[2];

	bool EnterCent_flag;
	bool EnterAF_flag;
	bool EnterModu_flag;
	bool EnterLev_flag;
	bool EnterMarkerSpan_flag;
	uint8_t recvMarkerMenu_step;

	bool DisModu_flag;
	bool DisAF_flag;

	pthread_t getBscValue_ps;
	bool runstop;
	bool thread_bsc_value_flag;

	lv_style_t CP_LEN_bck_style;

	//demod_param
	lv_style_t demod_dis_top_style;
	lv_style_t demod_dis_bat_style;
	lv_obj_t *ded_dis_top_obj;
	lv_obj_t *ded_dis_top_txt_obj;
	lv_obj_t *ded_dis_bat_obj;
	lv_obj_t *ded_dis_bat_txtFreq_obj;
	lv_obj_t *ded_dis_bat_cntFreq_obj;
	lv_obj_t *ded_dis_bat_txtdepth_obj;
	lv_obj_t *ded_dis_bat_cntdepth_obj;

}apprecv_basic_t;
extern apprecv_basic_t * apprecv_bsc;
typedef struct{
	char data_name[20];//
	char data_ID[5];//频道id号,非频道，该数值为0
	uint8_t input_port;//端口代号：1或者2,1为0-14.5G,2为0-6G//排除
	uint8_t levUnit_mode;//0->dBm 1->dBuV  2-dBvA  3->dbvV/m  4->dbW/m2
	uint8_t modulevUnit_mode;//0->dBm 1->dBuV  2-dBvA  3->dbvV/m  4->dbW/m2
	float LevOffset;//幅度偏移//排除
	float LevOffset_step;//幅度偏移的步进//排除

	double center;//单位（MHZ）
	double center_step;//单位（MHZ）
	double center_custom;//单位（MHZ）
	uint8_t center_step_mode;

	float antGain;//排除
	float antGain_step;//排除

//	uint8_t style;//窗口比例 //排除

	bool Amp_manual_byRef;//是否手动amp//
	uint8_t Amp_byRef;//0 20 40 db//amp值 auto
	uint8_t Amp_byRef_manual;//0 20 40 db//amp值 manual
	bool Amp_manual_byAlc;//是否手动amp//
	uint8_t Amp_byAlc;//0 20 40 db//amp值 auto
	uint8_t Amp_byAlc_manual;//0 20 40 db//amp值 manual

	uint8_t Amp_chg_status_alc;//用于标识Alc是否使用shift+lev的状态,如果为0,则没有使用过shift+lev 如果为1,则使用过shift+lev
	uint8_t Amp_chg_status_ref;//用于标识Ref是否使用shift+lev的状态,如果为0,则没有使用过shift+lev 如果为1,则使用过shift+lev

	uint8_t amp_auto_value_alc;//快捷切换的暂存值 缓存Amp_byAlc
	uint8_t amp_manual_value_alc;//快捷切换的暂存值 缓存Amp_byAlc_manual
	bool amp_manual_flag_alc;//快捷切换的暂存值 缓存Amp_manual_byAlc

	uint8_t amp_auto_value_ref;//快捷切换的暂存值 缓存 Amp_byRef
	uint8_t amp_manual_value_ref;//快捷切换的暂存值 缓存Amp_byRef_manual
	bool amp_manual_flag_ref;//快捷切换的暂存值 缓存 Amp_manual_byRef


	float Att_byRef;//db//Att_byRef值
	float Att_byRef_manual;//db//Att_byRef值//暂时未用
	bool Att_manual_byRef;//false(auto)是否手动Att_manual_byRef

	float Att_byAlc;//db//Att_byAlc值
	float Att_byAlc_manual;//db//Att_byAlc值//暂时未用
	bool Att_manual_byAlc;//false(auto)是否手动Att_manual_byAlc

	float RefLev;//dbm  参考电平
	float RefLev_step;//参考电平的步进
	float Ref_scale;//dbdiv//排除
	float Ref_scale_step;//dbdiv的步进//排除



	double rbw;//单位（kHZ）
	double rbw_step;//单位（kHZ）


	double span;//单位（MHz）
	double span_step;//单位（MHz）
	bool RBW_manual;
	uint8_t demod_mode;
	uint8_t demod_mode_temp;//暂时未用(用于保存解调开关的(开启状态时的解调方式))(数据未保存)
	uint8_t demod_mode_onoff;//
	uint8_t demod_mode_analog;
	uint8_t reserved_mode;
	uint8_t det_mode;//0->peak 1->npeak  2-aver  3->rms 4->apeak 5->sample
	uint8_t lev_det_mode;//0->peak 1->npeak  2-aver  3->rms


	double demodbw;//单位（kHZ）
	double demodbw_step;//单位（kHZ）
	double demodbw_old;//单位（kHZ）
	double demodbw_custom;
	uint8_t demod_status;//0->default 1->marker1 2->marker2,3->marker3,4->marker4 other defalut

	uint8_t demodbw_mode;
	uint8_t demodbw_dis_mode;//是否显示bw的白色框框 （0->关掉所有，1代表显示所有，2->只显示左边，3->只显示右边
	uint8_t reserved_settings[16]; /* Keep saved channel offsets stable. */

	uint8_t agc_mode_flag;//0->off  1 ->slow 2->mid 3->fast

	uint8_t vad_mode_flag;//0->off  1 ->on

	uint8_t AFHPF_mode_flag;//0->off  1 ->on

	uint8_t AFbw_mode;
	double AFbw;//单位（kHZ）
	double AFbw_step;//单位（kHZ）
	double AFbw_custom;//单位（kHZ）


	float levsql;
	float levsql_step;
	bool levsql_flag;

	uint8_t soundsql;
	uint8_t soundsql_step;
	bool soundsql_flag;
//	uint8_t soundsql_flag;

	float ctdtsql_ct;
	float ctdtsql_ct_step;//add
	int16_t ctsql_phase;
	uint16_t ctdtsql_dt;
	uint16_t ctdtsql_dt_step;
	uint8_t dtsqlinv_flag;
	uint8_t ctdtsql_mode;//0->off  1->ct  2 ->dt

	float tone;
	float tone_step;
	bool tone_flag;
	uint8_t dpx_default_color;//荧光颜色模板的选择寄存器//排除
	uint8_t default_color;//瀑布图颜色模板的选择寄存器//排除
	float wf_div;//排除

	uint8_t IFGain_byRef; //auto
	uint8_t IFGain_byRef_manual; //manual//暂时未用
	bool IFGain_manual_byRef;//false(auto)

	uint8_t IFGain_byAlc; //auto
	uint8_t IFGain_byAlc_manual;//manual//暂时未用
	bool IFGain_manual_byAlc;//false(auto)

	uint8_t Hyteresis_Gain;

	uint8_t use_ref_or_alc;//判断使用ref作为参考还是alc作为参考;0->ref 1->alc//排除

	uint8_t gain_limit_onoff;//限制增益的开关 ，0->关 1->开（注，在频段切换的时候是保存了该设置的）
	uint8_t gain_limit_att;//最小衰减
	uint8_t gain_limit_amp;//最大增益
	uint8_t gain_limit_ifgain;//最大中频增益

	uint8_t mrk_step_by_normal;//0 - 1 0->by set step 1-> normal(未使用)
	uint16_t mrk_step; //0-200
	float mrk_step_freq;//(kHz)
	uint8_t mrk_OnOff_flag[4];//排除
	ONOFF_fg mrkAutoOnOff_SAVE[4];
	int16_t mrk_x[4];//排除
	uint8_t mrk_trace_type[4];// 0 原本曲线  1最大值 2最小值 3 Hold//排除

	uint8_t mrk_delta_ref;//1->M1  2->M2 3->M3 4->M4  0->关

	uint8_t mrk_demod_round_onoff; //0-1 0->off
	double mrk_demod_round_start; //MHz
	double mrk_demod_round_space;//MHz

	uint8_t trace_onoff[3];//[0]最大值开关，[1]最小值开关  [2]Hold开关-- {0为关  ，1为开}//排除
	uint8_t trace_type;//排除
	uint8_t dpx_onoff;//排除
	uint8_t dpx_colorline_onoff;//排除
	uint8_t dpx_peakline_onoff;//排除
	uint16_t dpx_color_index;//排除
	uint16_t dpx_color_width;//排除
	uint16_t dpx_diff;//排除


	uint8_t Vol_num;//排除
	uint16_t cwTone;//排除
	uint16_t cwTone_step;//排除
	uint8_t mute_flag;//排除
	int64_t demod_freq;
	uint8_t ctcss_display;
	uint8_t cdcss_display;
}apprecvSaveValue_t;

extern ONOFF_fg mrkAutoOnOff[4];
typedef struct{
	uint8_t win_status;
	uint8_t cursor_marker;
	uint8_t is_demod_af;
	uint8_t vfo_status;
}apprecv_leaveStatus_t;
extern double appRecv_demod_freq;
extern apprecv_leaveStatus_t apprecv_leaveStr;
extern uint8_t appRecv_win_mode_now_dis;

extern int64_t  recv_demod_freq_offset;
extern bool recv_demod_is_sound_flag;

extern configmenugroupnode recvMainMenuVFO;
extern apprecvSaveValue_t apprecvSaveValue[CH_OTHER];

extern apprecvSaveValue_t apprecvSaveValueA[DEMOD_CHANNUM];
extern apprecvSaveValue_t apprecvSaveValueB[DEMOD_CHANNUM];
extern apprecvSaveValue_t apprecvSaveValueD[DEMOD_CHANNUM];

extern uint8_t apprecv_base_chan;
extern bool recvEnterEcdDet_flag;
extern bool recvEnterEcdLevDet_flag;
extern uint8_t appRecv_WinStyle;
extern uint8_t apprecvSetCenterChanCHG(int64_t center,uint8_t style,uint8_t is_enter);
extern void recv_warning(char * str);
//#define UNIT_ADD_DBUV_M (apprecvSaveValue[apprecv_base_chan].antGain - 77.23 - 20*log10f(apprecvSaveValue[apprecv_base_chan].center))
extern float UNIT_ADD_DBUV_M1(void);
extern float UNIT_ADD_DBW_M2(void);
extern void app_recv_basic_init(void);
extern void app_recv_basic_exit(void);
extern  void recvCalNowFreqSet(int now_point);
extern void apprecv_run_stop_spec(void);
extern int recvMarkerMenu3_spec(void * param);
extern int recvCentMenu_spec(void *param);
extern void recvCenterMenu_fun(uint8_t style);
extern int recvLevMenu_spec(void *param);
extern int recvModuMenu(void *param);
extern int recvAFmenu(void * param);
extern int return_AFMenu(void * param);
extern int return_moduMenu(void * param);
extern int recvRBWMenu(void * param);
extern void recvMenuMore2(void);
extern void recvMenuMore3(void);
extern int recvMenuTrace(void * param);
extern int recvMarkerAdd_spec(void * param);
extern int recvMarkerAddEncode_spec(void * param);
extern int recvMarkerAdd_spec_ctu(void * param);
extern int recvMarkerAdd_spec_lang(void * param);
extern int recvMarkerSub_spec(void * param);
extern int recvMarkerSubEncode_spec(void * param);
extern int recvMarkerSub_spec_ctu(void * param);
extern int recvMarkerSub_spec_lang(void * param);
extern void recv_wf_init_scale(bool if_init,float per_div_s,lv_color_t color);
extern int recvChange_dis(void * param);
extern void return_modeMenuStyle(void);
extern void recvEnter_flagFalse(void);
extern void apprecv_change_dis_grap(uint8_t style);
extern void mode_hid_dis_style1(uint8_t style);

extern void appRecvAfRefresh_itf(void);
extern void appRecvReSend_itf(void);
extern int AppRecvCHAdd(void * param);
extern int AppRecvCHSub(void * param);
extern int AppRecvPeakListAdd(void * param);
extern int AppRecvPeakListSub(void * param);
extern int recv_mrkFastChange(void * param);
extern void recv_marker_dis_init(void);
extern int recvMenuSetPort(void * param);
extern void recv_clearDgtButton(void);
extern void RecvEcdNotDgtMenu_Exit(void);
extern void RecvEcdNotDgtMenu_Exit_onlyClearNum(void);
extern int recvEncodeUpAddCommon(void * param);
extern int recvEncodeUpSubCommon(void * param);
extern void recvReturnOldLeaveMode(void);
extern void FFTDisextration_ys(int* trdata,float* srdata,int len,int extp,uint8_t det_type);
extern void recvGainRefATTAMPIFGainRefresh(uint8_t is_onlyUI);
extern void appRecv_markerDemodRefresh(uint8_t demod_status);
extern void recv_refresh_apeak_mask_display(uint8_t style);
extern int recvMrkStep_button_Enter(void * param);
extern void recvMrkDemodFreqRound_init(uint8_t mrk_index);

extern void shift_fun_exit_all(void);
extern void recvExitMsgWin(void);
extern void recvExitMsgWin_only(void);

extern void recvDEMODEcdEnterInit(void);
extern void recvLEVDETEcdEnterInit(void);
extern void recvModuDemodEctEnter(void);
extern void recvModuDemodChangeRefresh(void);
extern int recvEcdDemodSel(void * param);
extern void recvHighlightDemodMode(void);
extern void recvInitButton_AddSub(void);
extern int recvHighMenu(void *param);
extern int recvHighMenuMore2(void *param);
extern int recvHighMenuMore3(void *param);
//extern void recv_clear_Amp_chg_status(void);

extern int recvLevMenuButtonMore(void *param);
extern int recvLevMenuAdvance(void * param);
extern int apprecv_setLevOffset(void * param);
extern int recvLevDetectorMenu(void * param);
extern int  recvMenuLevDetSet(void * param);
extern int  recvMenuDetSet(void * param);
extern int recvLevUnitMenu(void * param);
extern int recvLevSetUnit(void * param);
extern int recvModuLevSetUnit(void * param);
extern void recvModuMenuButton(void);
extern void recvModuDispClear(void);
extern void recvLevMenuButtonReturn(void);
extern void CTDT_display_OnOff(bool onoff);


extern void recvFastChgMrkButColorRefreshForDemod(void);
extern void recvFastChgMrkButColorRefreshForDemodOnOff(void);
extern void recvFastChgMrkButColorRefreshForDemodFreqRound(void);
extern void recvFastChgMrkButColorRefreshForAutoPeak(void);
extern void recvFastChgMrkButColorRefreshForAutoPeakMenu(void);

extern void recv_PlaseWaitMsg_exit(void);
extern void recv_PlaseWaitMsg_init(void);
#endif
