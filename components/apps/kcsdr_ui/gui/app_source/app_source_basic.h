#ifndef APP_SOURCE_BASIC_H
#define APP_SOURCE_BASIC_H
#include "app_source.h"

//#define USE_MIC_SRC

#define USE_IQ_SRC

#define USE_IQ_SRC_SEND_MODE


#define Max_Amp 100
/*
 * 新版本代码
 */
extern lv_font_t kcfont16_genp;
extern lv_font_t kcfont24_genp;
extern lv_font_t kcfont30_genp;
extern lv_font_t kcfont40_genp;

typedef enum
{
	Src_Demod_OFF = 0,
	Src_Demod_AM = 1,
	Src_Demod_FM = 2,
	Src_Demod_PM = 3,
	Src_Demod_IQ = 4,
	Src_Demod_Other = 5,
}SRC_MODU_MODE;

typedef enum
{
	Src_COS_INTERNAL = 0,
	Src_MIC_INTERNAL = 1,
	Src_MIC_EXTERNAL = 2,
	Src_MIC_Other = 3,
}SRC_SRC_FROM_;

//需要存储的数据
typedef struct{

	uint8_t OutPort; //1 -> P1  2->P2
	double freq_value;
	double freq_step;

	float amp_value;
	float amp_step;



	uint8_t demodMode;//0->OFF 1->AM 2->FM 3->PM 4->IQ

	float AmFreq; //kHz
	float AmFreq_step;//kHz

	uint8_t AmDepth;
	uint8_t AmDepth_step;

	uint8_t AmSrcFrom; //0-> 内部正弦信号 1-> 内部mic信号 2->外部MIC信号

	float FmFreq; //kHz
	float FmFreq_step;//kHz

	float FmDeviation;//kHz
	float FmDeviation_step;//kHz

	uint8_t FmSrcFrom; //0-> 内部正弦信号 1-> 内部mic信号 2->外部MIC信号

	float PmFreq; //kHz
	float PmFreq_step;//kHz

	uint32_t PmDeviation; //°
	uint32_t PmDeviation_step;

	uint8_t PmSrcFrom; //0-> 内部正弦信号 1-> 内部mic信号 2->外部MIC信号

	uint8_t IQ_Send_mode;//0->repeats 1->single
}srcSaveValue_str;

//一组设置可能用得到的结构
typedef struct{
	lv_obj_t * obj_bck;//设置项标题背景
	lv_obj_t * obj_txt;//设置项标题文字
	lv_obj_t * num_bck;//设置项内容背景 //不一定使用
	lv_obj_t * num_txt;//设置项内容文字
	lv_obj_t * obj_unit;//单位
}src_grp_t;

//申请全局可能用到得到的风格组
typedef struct{
	lv_style_t TopSelStyle;//设置项标题的风格 选择的情况（默认30号字体）
	lv_style_t TopNotSelStyle;//设置项标题的风格 非选择的情况（默认30号字体）
	lv_style_t NumSelStyle;//设置项内容的风格 非选择的情况（默认40号字体）
	lv_style_t NumNotSelStyle;//设置项内容的风格 非选择的情况（默认40号字体）

	lv_style_t NumSelStyle30;//设置项内容的风格 非选择的情况（默认30号字体）
	lv_style_t NumNotSelStyle30;//设置项内容的风格 非选择的情况（默认30号字体）

	lv_style_t UnitStyle;//单位的风格（默认40号字体）
	lv_style_t UnitStyle30;//单位的风格（默认30号字体）
	lv_style_t ModuBckStyle;//设置调制背景的风格（默认30号字体）
}src_grp_style_t;

//AM设置可能用得到的结构
typedef struct{
	lv_obj_t * Am_bck;
	src_grp_t Am_Freq;
	src_grp_t Am_Depth;

	src_grp_t Am_Sig_From;
}src_am_t;

//FM设置可能用得到的结构
typedef struct{
	lv_obj_t * Fm_bck;
	src_grp_t Fm_Freq;
	src_grp_t Fm_Deviation;//deviation
	lv_obj_t * Fm_DevMsgBck;
	lv_obj_t * Fm_DevMsg;

	src_grp_t Fm_Sig_From;
}src_fm_t;

//PM设置可能用得到的结构
typedef struct{
	lv_obj_t * Pm_bck;
	src_grp_t Pm_Freq;
	src_grp_t Pm_Deviation;//deviation
	lv_obj_t * Pm_DevMsgBck;
	lv_obj_t * Pm_DevMsg;

	src_grp_t Pm_Sig_From;
}src_pm_t;

//IQ设置可能用得到的结构
typedef struct{
	lv_obj_t * IQ_bck;
	src_grp_t IQ_mode;
	src_grp_t IQ_filePath;
	lv_obj_t * IQ_FileLoadMsgBck;
	lv_obj_t * IQ_FileLoadMsg;
	lv_obj_t * file_path_page_obj;
	lv_obj_t * progress_Bck_obj;
	lv_obj_t * progress_obj;
	lv_obj_t * progress_numBck_obj;
	lv_obj_t * progress_num_obj;
	lv_obj_t * IQ_load_bck_obj;
	lv_obj_t * IQ_load_num_obj;
}src_iq_t;

//进入界面需要申请的数据结构
typedef struct{
	char common_buf[300];
	src_grp_style_t src_grp_style;
	src_grp_t src_Freq;
	src_grp_t src_Amp;
	src_grp_t src_DemodMode;
	src_grp_t src_Port;
	lv_obj_t * NotCal_obj;
	lv_style_t  NotCal_style;
	lv_style_t page_style;

	src_am_t src_am;
	src_fm_t src_fm;
	src_pm_t src_pm;
	src_iq_t src_iq;
}src_basic_str;

extern src_basic_str * src_bsc;
extern srcSaveValue_str  srcSaveVal;


typedef struct{
	uint8_t cursor_marker;
}appSrc_leaveStatus_t;
extern appSrc_leaveStatus_t appSrc_leaveStatus;
extern void SrcDemodModeBscRefresh(uint8_t demodMode);
extern void SrcPortRefresh(uint8_t Port);
extern void SrcAMBscRefresh(bool isDis);
extern void SrcFmDevMsgRefresh(void);
extern void SrcFMBscRefresh(bool isDis);
extern void SrcPmDevMsgRefresh(void);
extern void SrcPMBscRefresh(bool isDis);
extern void SrcIQBscRefresh(bool isDis);
extern void SrcNotCalObjRefresh(bool isHid,bool is_cal);
extern void src_iq_rd_check_ready(void);
extern void src_iq_rd_send_disp_refresh(void);
extern void srcStopFun(void);
extern void src_iq_load_but_disp_refresh(void);
extern bool src_iq_load_get_loadpathFlag(void);

extern void src_PlaseWaitMsg_exit(void);
extern void src_PlaseWaitMsg_init(void);
#endif
