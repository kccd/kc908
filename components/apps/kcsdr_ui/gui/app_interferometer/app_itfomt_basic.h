#ifndef APP_ITFOMT_BASIC_H
#define APP_ITFOMT_BASIC_H
#include "app_interferometer.h"
extern itfomt_init_str_t *itfomt_init_str;




//
struct itfomt_list_t
{
	itfomtIDenum itfomtID;
	lv_obj_t * objTopBck;
	lv_obj_t * objTopLab;
	lv_obj_t * objNumBck;
	lv_obj_t * objNumLab;

	lv_style_t *NumBck_style;

	void (*funok)(void);
	void (*funInitNumKey)(uint8_t style);

	struct itfomt_list_t *next,*prev;
};
typedef struct itfomt_list_t itfomt_list;

typedef struct{


lv_style_t itfomtNowObjBckTopStyle;//显示frequency处的背景项目的风格
lv_style_t itfomtObjBckTopStyle;//显示frequency处的背景项目的风格
lv_style_t itfomtFreqObjBckStyle;//显示背景上白色文字的风格
lv_style_t itfomtFreqObjOutStyle;//输出端口的风格
lv_style_t itfomtScaleLineStyle;//输出端口的风格
//lv_style_t itfomtScaleLineStyle_font;//输出端口的风格

//lv_obj_t * itfomtPortObjBcklab;//显示mode项目
lv_obj_t *itfomtFreqObjBckTop;//显示frequency处的背景项目
lv_obj_t * itfomtFreqObjBckToplab;//显示frequency项目

lv_obj_t * itfomtFreqObjBckTopSym;//显示频率单位的项目

lv_obj_t * itfomtFreqObjBck;//显示频率数字背景
lv_obj_t * itfomtFreqObjNum;//显示频率数字

lv_style_t itfomtObjBckNumStyle;
lv_style_t itfomtObjBckNumStyleN;

lv_style_t itfomtObjBckNumStyle1;
lv_style_t itfomtObjBckNumStyleN1;
//
lv_obj_t * itfomtunitline1;
lv_obj_t * itfomtunitline2;

lv_obj_t * itfomtunitkhz;
lv_obj_t * itfomtunithz;

lv_obj_t *itfomtAmpCpstObjBck;//显示幅度补偿背景
lv_obj_t * itfomtAmpCpstObjBcklab;//显示幅度补偿文本
lv_obj_t * itfomtAmpCpstObjBcknum;//显示幅度补偿文本
lv_obj_t * itfomtAmpCpstObjnum;//显示幅度补偿文本
lv_obj_t * itfomtAmpCpstObjunit;//显示幅度补偿文本

lv_obj_t *itfomtPhaseCpstObjBck;//显示幅度补偿背景
lv_obj_t * itfomtPhaseCpstObjBcklab;//显示幅度补偿文本
lv_obj_t * itfomtPhaseCpstObjBcknum;//显示幅度补偿文本
lv_obj_t * itfomtPhaseCpstObjnum;//显示幅度补偿文本
lv_obj_t * itfomtPhaseCpstObjunit;//显示幅度补偿文本

lv_obj_t * itfomtPortObjBck;//显示BW背景
lv_obj_t * itfomtPortObjBcklab;//显示BW文本
lv_obj_t * itfomtPortObjBcknum;//显示BW数字背景
lv_obj_t * itfomtPortObjnum;//显示BW数字

lv_obj_t * itfomtBWObjBck;//显示BW背景
lv_obj_t * itfomtBWObjBcklab;//显示BW文本
lv_obj_t * itfomtBWObjBcknum;//显示BW数字背景
lv_obj_t * itfomtBWObjnum;//显示BW数字
lv_obj_t * itfomtBWObjunit;//显示BW单位

lv_obj_t * itfomtLevelDifftxt;//显示幅度差文本
lv_obj_t * itfomtPhaseDifftxt;//显示相位差文本

lv_obj_t * itfomtLevelDiffnum_bck;//显示幅度差
lv_obj_t * itfomtPhaseDiffnum_bck;//显示相位差
lv_obj_t * itfomtLevelDiffnum;//显示幅度差
lv_obj_t * itfomtPhaseDiffnum;//显示相位差
lv_obj_t * itfomtLevelDiffnum_unit;//显示幅度差
lv_obj_t * itfomtPhaseDiffnum_unit;//显示相位差

lv_obj_t * itfomtLevelAtop;//
lv_obj_t * itfomtLevelABck;
lv_obj_t * itfomtLevelA;//
lv_obj_t * itfomtLevelAUnit;//

lv_obj_t * itfomtLevelBtop;//
lv_obj_t * itfomtLevelBBck;
lv_obj_t * itfomtLevelB;//
lv_obj_t * itfomtLevelBUnit;//

lv_obj_t * itfomtCalSwitch;
//lv_obj_t * itfomtRefreshSpeed;

lv_obj_t * itfomtTriggerObjBck;//显示Trigger背景
lv_obj_t * itfomtTriggerObjBcklab;//显示Trigger文本
lv_obj_t * itfomtTriggerObjBcknum;//显示Trigger数字背景
lv_obj_t * itfomtTriggerObjnum;//显示Trigger数字
lv_obj_t * itfomtTriggerObjunit;//显示Trigger单位

lv_obj_t * itfomtAverTimesObjBck;//显示AverTimes背景
lv_obj_t * itfomtAverTimesObjBcklab;//显示AverTimes文本
lv_obj_t * itfomtAverTimesObjBcknum;//显示AverTimes数字背景
lv_obj_t * itfomtAverTimesObjnum;//显示AverTimes数字
lv_obj_t * itfomtAverTimesObjunit;//显示AverTimes单位

lv_obj_t * itfomtGain1ObjBck;//显示gain背景
lv_obj_t * itfomtGain1ObjBcklab;//显示gain文本
lv_obj_t * itfomtGain1ObjBcknum;//显示gain数字背景
lv_obj_t * itfomtGain1Objnum;//显示gain数字
lv_obj_t * itfomtGain1Objunit;//显示gain单位

lv_obj_t * itfomtGain2ObjBck;//显示gain背景
lv_obj_t * itfomtGain2ObjBcklab;//显示gain文本
lv_obj_t * itfomtGain2ObjBcknum;//显示gain数字背景
lv_obj_t * itfomtGain2Objnum;//显示gain数字
lv_obj_t * itfomtGain2Objunit;//显示gain单位

lv_obj_t * itfomtablenObjBck;//显示ablen背景
lv_obj_t * itfomtablenObjBcklab;//显示ablen文本
lv_obj_t * itfomtablenObjBcknum;//显示ablen数字背景
lv_obj_t * itfomtablenObjnum;//显示ablen数字
lv_obj_t * itfomtablenObjunit;//显示ablen单位

itfomt_list *itfomtlist_now_ptr;
char  basic_buf[100];

lv_task_t *itfomt_create_task;
itfmotRealTimeRefresh itfomt_realRefresh;

lv_obj_t * itfomtlevel1_bar;//
lv_obj_t * itfomtlevel2_bar;//

lv_obj_t * itfomtScaleBck[2][10];
lv_obj_t * itfomtScale[2][10];

lv_obj_t * itfomtscale_line;//

lv_img_dsc_t img_style;
lv_obj_t * img_sym;
lv_obj_t * itfomtphase_line;//

lv_obj_t * itfomtdir_line1;//
lv_obj_t * itfomtdir_line2;//

uint8_t list_num;
uint16_t last_y_pos;
uint8_t port_cnt;
float scaleMax[2];
float scaleMin[2];
bool enableManualEnterMenu;

bool EnterCent_flag;
bool EnterAF_flag;
bool EnterModu_flag;
bool EnterLev_flag;



}itfomt_basic_t;

typedef struct{
	uint8_t itfomt_mode;
	double freq_value;
	double freq_step;

	float level_shift;
	float level_shift_step;

	float phase_shift;
	float phase_shift_step;

	float ps_bw;//单位（kHZ）
    float ps_bw_step;

    float ps_gain1;
    float ps_gain1_step;
    uint8_t dbDivA;

	float ps_gain2;
    float ps_gain2_step;
    uint8_t dbDivB;

    float triggerLev;
    float triggerLev_step;

    float AverTimes;
	float AverTimes_step;

	float level;
	float phase;

	float levelA;
	float levelB;

	uint8_t graph_mode;
	uint8_t base_port;//1-2 A-B

	bool triSwi_flag;
	bool SwitchLevelShift_flag;// = true;
	bool SwitchPhaseShift_flag;// = true;

	bool phase_dir_enable;//true phase  //flase->dir

	float ablen;
	float ablen_step;

	double center_spec;
	double center_step_spec;

	double span_spec;
	double span_step_spec;

	float RefLevA_spec;
	float RefLevA_step_spec;
	float RefA_scale_spec;

	float RefLevB_spec;
	float RefLevB_step_spec;
	float RefB_scale_spec;

	float rbw_spec;//单位khz
	float rbw_step_spec;//单位kHZ

	float TrigA_spec;
	float TrigA_step_spec;
	bool TrigA_flag;

	float TrigB_spec;
	float TrigB_step_spec;
	bool TrigB_flag;

	float ABlen_spec;
	float ABlen_step_spec;
	uint8_t mrk_delta_ref;//1->M1  2->M2 3->M3 4->M4  0->关

	uint8_t mrk_OnOff_flag[4];
	int16_t mrk_x[4];
}itfomtSaveValue_t;
extern void itfomtFreqDgtKeyInit(uint8_t style);
extern void itfomtLevelShiftDgtKeyInit(uint8_t style);
extern void itfomtPhaseShiftDgtKeyInit(uint8_t style);
extern void itfomtBWDgtKeyInit(uint8_t style);
extern void itfomtGain1DgtKeyInit(uint8_t style);
extern void itfomtGain2DgtKeyInit(uint8_t style);
extern void itfomtLevTrigDgtKeyInit(uint8_t style);
extern void itfomtAverTimesDgtKeyInit(uint8_t style);
extern int itfomtRefPort(void * param);
extern void itfomtexitBasic(void);
extern int itfomtChangeSpeed(void * param);
extern void run_stop_deal(uint8_t menu);
extern void run_stop_sig(void);
//extern int itfomtAutoCal(void * param);
extern int itfomtswitchShift(void * param);
extern void itfomtExitSaveValueAll(void);
extern void itfomtFind(itfomtIDenum itfomtID,void * param);
extern bool itfomtFindID(itfomtIDenum itfomtID);
extern int itfomtTriggerinit();
extern int itfomtswitchPhaseShift_init();
extern int  menuPhase_init(void * param);
extern int  menudir_init(void * param);
extern void itfomt_delete_list(itfomtIDenum itfomtID,void *param);
extern void itfomt_add_list(itfomtIDenum itfomtID_perv,
							lv_obj_t * itfomtObjBck,lv_obj_t * itfomtObjBcklab,
							lv_obj_t * itfomtObjBcknum,lv_obj_t * itfomtObjnum,
							lv_style_t * style,
							itfomtIDenum itfomtID_now,
							void (*funok)(void),
							void (*funInitNumKey)(uint8_t style),
							void *param);
extern void itfomtablenDgtKeyInit(uint8_t style);
extern void refreshScaleLine(float refA,float refB,uint8_t dbdivA,uint8_t dbdivB);
#endif
