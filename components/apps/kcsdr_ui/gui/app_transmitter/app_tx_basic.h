
#ifndef APP_TX_BASIC_H
#define APP_TX_BASIC_H
#include "app_transmitter.h"
#include "../app_interface/app_interface_tx.h"
#include "../common/num_key.h"
#include "app_tx.h"

//extern tx_init_str_t *tx_init_str;
/*
 * 新版本代码
 */
extern lv_font_t kcfont16_genp;
extern lv_font_t kcfont24_genp;
extern lv_font_t kcfont30_genp;
extern lv_font_t kcfont40_genp;
//需要存储的数据
//需要存储的数据
typedef struct{
	uint8_t OutPort; //1 -> P1  2->P2

	int64_t freq_value;//单位Hz
	int64_t freq_step;//单位Hz

	float amp_value;
	float amp_step;

	uint8_t ampTrig_mode;//0->连续  1->PTT 2 ->KEY
	uint8_t ampTrig_KeyMode;//0->手动  1->自动
	uint8_t ampTrig_KeyAutoProgMode;//0->llrs  左边长音 右边短音 1->lsrl 左边短音，右边长音
	uint8_t ampTrig_AutoWpm;//5-99
	uint8_t ampTrig_AutoWpm_step;//5-99

	uint8_t moduONOFF_value;//0->OFF  1->ON
	uint8_t moduTrig_mode;//0->连续  1->PTT 2 ->KEY
	uint8_t moduTrig_KeyMode;//0->手动  1->自动
	uint8_t moduTrig_KeyAutoProgMode;//0->llrs  左边长音 右边短音 1->lsrl 左边短音，右边长音
	uint8_t moduTrig_AutoWpm;//5-99
	uint8_t moduTrig_AutoWpm_step;//5-99

	uint8_t moduMode;//0->AM 1->FM 2->PM 3->DSB 4->USB 5->LSB 6->IQ
	uint8_t moduSigSrcMode;//0->local 1->mic 2->存储文件
	uint8_t moduSigSrcType;//0->本机Mic 1->手咪Mic  2->local_单音 3->local_方波 4->local_三角波

	int64_t AmFreq;////Hz

	uint8_t AmDepth;//0-100
	uint8_t AmDuty;//0-100
	int64_t FmFreq;//Hz
	int64_t FmDeviation;//Hz
	uint8_t FmDuty;//0-100
	int64_t PmFreq;//Hz
	int16_t PmDeviation;//0-36000
	uint8_t PmDuty;//0-100

	int64_t AmFreqStep;//Hz
	uint8_t AmDepthStep;//0-100
	uint8_t AmDutyStep;//0-100
	int64_t FmFreqStep;//Hz
	int64_t FmDeviationStep;//Hz
	uint8_t FmDutyStep;//0-100
	int64_t PmFreqStep;//Hz
	int16_t PmDeviationStep;//0-36000
	uint8_t PmDutyStep;//0-100
}txSaveValue_str;

//一组设置可能用得到的结构
typedef struct{
	lv_obj_t * obj_bck;//设置项标题背景
	lv_obj_t * obj_txt;//设置项标题文字
	lv_obj_t * num_bck;//设置项内容背景 //不一定使用
	lv_obj_t * num_txt;//设置项内容文字
	lv_obj_t * obj_unit;//单位
}tx_grp_t;

//申请全局可能用到得到的风格组
typedef struct{
	lv_style_t moduleBckStyle;
	lv_style_t moduleBckStyle_black;

	lv_style_t TopSelStyle;//设置项标题的风格 选择的情况（默认40号字体）
	lv_style_t TopNotSelStyle;//设置项标题的风格 非选择的情况（默认40号字体）

	lv_style_t NumSelStyle;//设置项内容的风格 非选择的情况（默认40号字体）
	lv_style_t NumNotSelStyle;//设置项内容的风格 非选择的情况（默认40号字体）
	lv_style_t UnitStyle;//单位的风格（默认40号字体）

	lv_style_t TopSelStyle30;//设置项标题的风格 选择的情况（默认40号字体）
	lv_style_t TopNotSelStyle30;//设置项标题的风格 非选择的情况（默认40号字体）

	lv_style_t NumSelStyle30;//设置项内容的风格 非选择的情况（默认30号字体）
	lv_style_t NumNotSelStyle30;//设置项内容的风格 非选择的情况（默认30号字体）
	lv_style_t NumNotSelStyle30_w;//设置项内容的风格 非选择的情况（默认30号字体）
	lv_style_t UnitStyle30;//单位的风格（默认30号字体）


	lv_style_t TopSelStyle24;//设置项标题的风格 选择的情况（默认40号字体）
	lv_style_t TopNotSelStyle24;//设置项标题的风格 非选择的情况（默认40号字体）

	lv_style_t NumSelStyle24;//设置项内容的风格 非选择的情况（默认30号字体）
	lv_style_t NumNotSelStyle24;//设置项内容的风格 非选择的情况（默认30号字体）
	lv_style_t UnitStyle24;//单位的风格（默认30号字体）

//	lv_style_t ModuBckStyle;//设置调制背景的风格（默认30号字体）
}tx_grp_style_t;
//
//AM设置可能用得到的结构
typedef struct{
	lv_obj_t * Am_bck;
	tx_grp_t Am_Freq;
	tx_grp_t Am_Depth;
	tx_grp_t Am_Duty;
}tx_am_t;

//FM设置可能用得到的结构
typedef struct{
	lv_obj_t * Fm_bck;
	tx_grp_t Fm_Freq;
	tx_grp_t Fm_Deviation;//deviation
	tx_grp_t Fm_Duty;
	lv_obj_t * Fm_DevMsgBck;
	lv_obj_t * Fm_DevMsg;
}tx_fm_t;

//PM设置可能用得到的结构
typedef struct{
	lv_obj_t * Pm_bck;
	tx_grp_t Pm_Freq;
	tx_grp_t Pm_Deviation;//deviation
	tx_grp_t Pm_Duty;
	lv_obj_t * Pm_DevMsgBck;
	lv_obj_t * Pm_DevMsg;
}tx_pm_t;

//进入界面需要申请的数据结构
typedef struct{
	char common_buf[300];
	char common_buf1[300];
	tx_grp_style_t tx_grp_style;
	lv_obj_t *bckObj[3];
	tx_grp_t tx_Freq;
	tx_grp_t tx_Port;
	tx_grp_t tx_Amp;
	tx_grp_t tx_AmpTrig;
	tx_grp_t tx_AmpTrigKeyMode;
	tx_grp_t tx_AmpTrigKeyAutoProg;
	tx_grp_t tx_AmpTrigKeyAutoWpm;
	lv_obj_t *moduBckObj[3];
	lv_obj_t *moduModeBckObj[3];
	tx_grp_t tx_moduONOFF;
	tx_grp_t tx_moduTrig;
	tx_grp_t tx_moduTrigKeyMode;
	tx_grp_t tx_moduTrigKeyAutoProg;
	tx_grp_t tx_moduTrigKeyAutoWpm;

	tx_grp_t tx_moduMode;
	tx_grp_t tx_moduSignal;

	tx_grp_t tx_moduSignalType;

//	tx_grp_t tx_DemodMode;

//	lv_obj_t * NotCal_obj;
//	lv_style_t  NotCal_style;
	tx_am_t tx_am;
	tx_fm_t tx_fm;
	tx_pm_t tx_pm;
}tx_basic_str;

typedef struct{
	uint8_t cursor_marker;
}appTx_leaveStatus_t;
extern appTx_leaveStatus_t appTx_leaveStatus;
extern int16_t SrcAmpMaxArry[2][22];

extern tx_basic_str * tx_bsc;
extern txSaveValue_str txSaveVal;
extern str_status_port * status_port;
extern void TxOutMessage(char * txt,int beep_type);
extern void tx_dis_refresh(void);
extern void tx_bsc_init(void);
extern void tx_bsc_exit(void);
extern void init_tx_port_status(void);
extern void txStopFun(void);
extern void txModuFreqRefresh(int64_t freq);
extern void tx_display_init(void);
extern void tx_display_exit(void);
extern void txPortRefresh(uint8_t Port);
extern void txAmpRefresh(float amp);
extern void txAmpTrigObjRefresh(uint8_t mode);
extern void txAmpTrigKeyModeObjRefresh(uint8_t mode);
extern void txAmpTrigKeyAutoProgObjRefresh(uint8_t mode);
extern void txAmpTrigKeyAutoWpmObjRefresh(uint8_t wpm);
extern void txModuOnOFFRefresh(uint8_t OnOff);
extern void txModuTrigObjRefresh(uint8_t mode);
extern void txModuTrigKeyModeObjRefresh(uint8_t mode);
extern void txModuTrigKeyAutoProgObjRefresh(uint8_t mode);
extern void txModuTrigKeyAutoWpmObjRefresh(uint8_t wpm);
extern void txModuModeRefresh(uint8_t mode);
extern void txModuSignalSrouceModeRefresh(uint8_t mode);
extern void txModuSignalSrouceTypeRefresh(uint8_t mode);
extern void txModuAmFreqRefresh(int64_t freq);
extern void txModuAmDepthRefresh(uint8_t depth);
extern void txModuAmDutyRefresh(uint8_t duty);
extern void txModuFmFreqRefresh(int64_t freq);
extern void txModuFmDeviationRefresh(int64_t dev);
extern void txModuFmDutyRefresh(uint8_t duty);
extern void txModuFmMsgRefresh(char * buf);
extern void txModuPmFreqRefresh(int64_t freq);
extern void txModuPmDeviationRefresh(int16_t dev);
extern void txModuPmDutyRefresh(uint8_t duty);
extern void txModuPmMsgRefresh(char * buf);
#endif
