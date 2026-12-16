#include "app_source_basic.h"
#include "app_src_common.h"
#include "../common/num_key.h"

src_basic_str * src_bsc = NULL;
srcSaveValue_str  srcSaveVal =
{
	1,//OutPort
	1000.0,//freq_value
	1.0,//freq_step
	0.0,//amp_value
	1.0,//amp_step

	0,//demodMode

	1.00,//float AmFreq;
	1.0,//float AmFreq_step;
	100,//uint8_t AmDepth;
	1,//uint8_t AmDepth_step;
	0,//uint8_t AmSrcFrom; //0-> 内部正弦信号 1-> 内部mic信号 2->外部MIC信号

	1.0,//float FmFreq; //kHz
	1.0,//float FmFreq_step;//kHz
	1.0,//float FmDeviation;//kHz
	1.0,//float FmDeviation_step;//kHz
	0,//uint8_t FmSrcFrom; //0-> 内部正弦信号 1-> 内部mic信号 2->外部MIC信号

	1.0,//float PmFreq; //kHz
	1.0,//float PmFreq_step;//kHz
	180,//uint32_t PmDeviation;
	1,//uint32_t PmDeviation_step;
	0,//uint8_t PmSrcFrom; //0-> 内部正弦信号 1-> 内部mic信号 2->外部MIC信号
	0,//IQ_Send_mode
};

static void src_basic_str_init(void)
{
	if(src_bsc == NULL)
	src_bsc = (src_basic_str *)malloc(sizeof(src_basic_str));
	memset(src_bsc, 0, sizeof(src_basic_str));

	if(pubNumKey == NULL)
	{
		pubNumKey = (PubNumkey_t*)realloc(pubNumKey,sizeof(PubNumkey_t));
		memset(pubNumKey,0,sizeof(PubNumkey_t));
	}
}

static void src_basic_str_exit(void)
{
	pubFreedgtKey();
	free(src_bsc);
	src_bsc = NULL;
}




static void src_basic_style_init(void)
{
	lv_style_copy(&src_bsc->src_grp_style.TopSelStyle,&lv_style_plain);
	src_bsc->src_grp_style.TopSelStyle.body.shadow.width = 0;
	src_bsc->src_grp_style.TopSelStyle.line.color = LV_COLOR_MAKE(0x36, 0x36, 0x36);//浅灰色
	src_bsc->src_grp_style.TopSelStyle.body.main_color = LV_COLOR_WHITE;
	src_bsc->src_grp_style.TopSelStyle.body.grad_color = LV_COLOR_WHITE;
	src_bsc->src_grp_style.TopSelStyle.body.border.color = LV_COLOR_SILVER;//银色
	src_bsc->src_grp_style.TopSelStyle.body.border.width = 1;
	src_bsc->src_grp_style.TopSelStyle.body.shadow.color = LV_COLOR_BLACK;
	src_bsc->src_grp_style.TopSelStyle.text.color = LV_COLOR_BLACK;
	src_bsc->src_grp_style.TopSelStyle.text.font = &kcfont30_genp;
	src_bsc->src_grp_style.TopSelStyle.text.line_space = 2 * LV_DOWNSCALE;
	src_bsc->src_grp_style.TopSelStyle.text.letter_space = 1 * LV_DOWNSCALE;
	src_bsc->src_grp_style.TopSelStyle.line.width = 1 ;
	src_bsc->src_grp_style.TopSelStyle.body.radius = 0;

	lv_style_copy(&src_bsc->src_grp_style.TopNotSelStyle,&src_bsc->src_grp_style.TopSelStyle);
	src_bsc->src_grp_style.TopNotSelStyle.body.main_color = LV_COLOR_TEAL;
	src_bsc->src_grp_style.TopNotSelStyle.body.grad_color = LV_COLOR_TEAL;
	src_bsc->src_grp_style.TopNotSelStyle.text.color = LV_COLOR_WHITE;

	lv_style_copy(&src_bsc->src_grp_style.NumSelStyle,&src_bsc->src_grp_style.TopSelStyle);
	src_bsc->src_grp_style.NumSelStyle.body.main_color = LV_COLOR_WHITE;
	src_bsc->src_grp_style.NumSelStyle.body.grad_color = LV_COLOR_WHITE;
	src_bsc->src_grp_style.NumSelStyle.text.color = LV_COLOR_BLACK;
	src_bsc->src_grp_style.NumSelStyle.text.font = &kcfont40_genp;

	lv_style_copy(&src_bsc->src_grp_style.NumSelStyle30,&src_bsc->src_grp_style.NumSelStyle);
	src_bsc->src_grp_style.NumSelStyle30.text.font = &kcfont30_genp;

	lv_style_copy(&src_bsc->src_grp_style.NumNotSelStyle,&src_bsc->src_grp_style.TopSelStyle);
	src_bsc->src_grp_style.NumNotSelStyle.body.main_color = LV_COLOR_BLACK;
	src_bsc->src_grp_style.NumNotSelStyle.body.grad_color = LV_COLOR_BLACK;
	src_bsc->src_grp_style.NumNotSelStyle.text.color = LV_COLOR_WHITE;
	src_bsc->src_grp_style.NumNotSelStyle.text.font = &kcfont40_genp;

	lv_style_copy(&src_bsc->src_grp_style.NumNotSelStyle30,&src_bsc->src_grp_style.NumNotSelStyle);
	src_bsc->src_grp_style.NumNotSelStyle30.text.font = &kcfont30_genp;

	lv_style_copy(&src_bsc->src_grp_style.UnitStyle,&src_bsc->src_grp_style.TopSelStyle);
	src_bsc->src_grp_style.UnitStyle.body.main_color = LV_COLOR_BLACK;
	src_bsc->src_grp_style.UnitStyle.body.grad_color = LV_COLOR_BLACK;
	src_bsc->src_grp_style.UnitStyle.text.color = LV_COLOR_WHITE;
	src_bsc->src_grp_style.UnitStyle.text.font = &kcfont40_genp;

	lv_style_copy(&src_bsc->src_grp_style.UnitStyle30,&src_bsc->src_grp_style.UnitStyle);
	src_bsc->src_grp_style.UnitStyle30.text.font = &kcfont30_genp;

//	lv_style_copy(&src_bsc->src_grp_style.ModuBckStyle,&src_bsc->src_grp_style.NumNotSelStyle);//lv_style_pretty
	lv_style_copy(&src_bsc->src_grp_style.ModuBckStyle,&lv_style_pretty);
	src_bsc->src_grp_style.ModuBckStyle.body.border.width = 1;
	src_bsc->src_grp_style.ModuBckStyle.body.main_color =  LV_COLOR_MAKE(0x2F,0x2F,0x2F);
	src_bsc->src_grp_style.ModuBckStyle.body.grad_color =  LV_COLOR_MAKE(0x2F,0x2F,0x2F);

	lv_style_copy(&src_bsc->NotCal_style,&lv_style_plain);
//	src_bsc->NotCal_style->body.border.width = 1;
//	src_bsc->NotCal_style.body.main_color =  LV_COLOR_MAKE(0xFF,0x00,0x00);
//	src_bsc->NotCal_style.body.grad_color =  LV_COLOR_MAKE(0xFF,0x00,0x00);
	src_bsc->NotCal_style.text.font = &kcfont30_genp;
	src_bsc->NotCal_style.text.color =  LV_COLOR_MAKE(0xFF,0xD7,0x00);


	lv_style_copy(&src_bsc->page_style, &app_cfg_pstr_bck_style);
	src_bsc->page_style.body.border.width = 0;
	src_bsc->page_style.body.padding.hor = 0;
	src_bsc->page_style.body.padding.ver = 0;
	src_bsc->page_style.body.radius = 0;

}
static void src_bsc_obj_creat(void)
{
	src_bsc->src_Freq.obj_bck = lv_obj_create(src_init_str->app_src_father_obj, NULL);//创建频率标题背景
	src_bsc->src_Freq.obj_txt = lv_label_create(src_bsc->src_Freq.obj_bck,NULL);//创建频率标题
	src_bsc->src_Freq.num_bck = lv_obj_create(src_init_str->app_src_father_obj, NULL);//创建频率数字端背景
	src_bsc->src_Freq.num_txt = lv_label_create(src_bsc->src_Freq.num_bck,NULL);//创建频率数字
	src_bsc->src_Freq.obj_unit = lv_label_create(src_init_str->app_src_father_obj,NULL);//创建频率的单位


	src_bsc->NotCal_obj = lv_label_create(src_init_str->app_src_father_obj,NULL);//创建频率的单位

	src_bsc->src_Amp.obj_bck=lv_obj_create(src_init_str->app_src_father_obj, NULL);//创建AMP标题背景
	src_bsc->src_Amp.obj_txt = lv_label_create(src_bsc->src_Amp.obj_bck,NULL);//创建AMP标题
	src_bsc->src_Amp.obj_unit = lv_label_create(src_init_str->app_src_father_obj,NULL);//创建AMP的单位
	src_bsc->src_Amp.num_bck=lv_obj_create(src_init_str->app_src_father_obj, NULL);//创建AMP数字背景
	src_bsc->src_Amp.num_txt = lv_label_create(src_bsc->src_Amp.num_bck,NULL);//创建AMP数字


	src_bsc->src_DemodMode.obj_bck=lv_obj_create(src_init_str->app_src_father_obj, NULL);//创建AMP标题背景
	src_bsc->src_DemodMode.obj_txt = lv_label_create(src_bsc->src_DemodMode.obj_bck,NULL);//创建AMP标题
	src_bsc->src_DemodMode.num_bck=lv_obj_create(src_init_str->app_src_father_obj, NULL);//创建AMP数字背景
	src_bsc->src_DemodMode.num_txt = lv_label_create(src_bsc->src_DemodMode.num_bck,NULL);//创建AMP数字

	src_bsc->src_Port.obj_bck=lv_obj_create(src_init_str->app_src_father_obj, NULL);//创建AMP标题背景
	src_bsc->src_Port.obj_txt = lv_label_create(src_bsc->src_Port.obj_bck,NULL);//创建AMP标题
	src_bsc->src_Port.num_bck=lv_obj_create(src_init_str->app_src_father_obj, NULL);//创建AMP数字背景
	src_bsc->src_Port.num_txt = lv_label_create(src_bsc->src_Port.num_bck,NULL);//创建AMP数字

	src_bsc->src_am.Am_bck = lv_obj_create(src_init_str->app_src_father_obj, NULL);//创建AM标题背景
	src_bsc->src_am.Am_Freq.obj_bck = lv_obj_create(src_bsc->src_am.Am_bck, NULL);//创建频率标题背景
	src_bsc->src_am.Am_Freq.obj_txt = lv_label_create(src_bsc->src_am.Am_Freq.obj_bck,NULL);//创建频率标题
	src_bsc->src_am.Am_Freq.num_bck = lv_obj_create(src_bsc->src_am.Am_bck, NULL);//创建频率数字端背景
	src_bsc->src_am.Am_Freq.num_txt = lv_label_create(src_bsc->src_am.Am_Freq.num_bck,NULL);//创建频率数字
	src_bsc->src_am.Am_Freq.obj_unit = lv_label_create(src_bsc->src_am.Am_bck,NULL);//创建频率的单位

	src_bsc->src_am.Am_Depth.obj_bck = lv_obj_create(src_bsc->src_am.Am_bck, NULL);//创建频率标题背景
	src_bsc->src_am.Am_Depth.obj_txt = lv_label_create(src_bsc->src_am.Am_Depth.obj_bck,NULL);//创建频率标题
	src_bsc->src_am.Am_Depth.num_bck = lv_obj_create(src_bsc->src_am.Am_bck, NULL);//创建频率数字端背景
	src_bsc->src_am.Am_Depth.num_txt = lv_label_create(src_bsc->src_am.Am_Depth.num_bck,NULL);//创建频率数字
	src_bsc->src_am.Am_Depth.obj_unit = lv_label_create(src_bsc->src_am.Am_bck,NULL);//创建频率的单位


	//AM mic mode
	src_bsc->src_am.Am_Sig_From.obj_bck = lv_obj_create(src_bsc->src_am.Am_bck, NULL);
	src_bsc->src_am.Am_Sig_From.obj_txt = lv_label_create(src_bsc->src_am.Am_Sig_From.obj_bck,NULL);
	src_bsc->src_am.Am_Sig_From.num_bck = lv_obj_create(src_bsc->src_am.Am_bck, NULL);
	src_bsc->src_am.Am_Sig_From.num_txt = lv_label_create(src_bsc->src_am.Am_Sig_From.num_bck,NULL);

	//FM
	src_bsc->src_fm.Fm_bck = lv_obj_create(src_init_str->app_src_father_obj, NULL);//创建Fm标题背景
	src_bsc->src_fm.Fm_Freq.obj_bck = lv_obj_create(src_bsc->src_fm.Fm_bck, NULL);//创建频率标题背景
	src_bsc->src_fm.Fm_Freq.obj_txt = lv_label_create(src_bsc->src_fm.Fm_Freq.obj_bck,NULL);//创建频率标题
	src_bsc->src_fm.Fm_Freq.num_bck = lv_obj_create(src_bsc->src_fm.Fm_bck, NULL);//创建频率数字端背景
	src_bsc->src_fm.Fm_Freq.num_txt = lv_label_create(src_bsc->src_fm.Fm_Freq.num_bck,NULL);//创建频率数字
	src_bsc->src_fm.Fm_Freq.obj_unit = lv_label_create(src_bsc->src_fm.Fm_bck,NULL);//创建频率的单位

	src_bsc->src_fm.Fm_Deviation.obj_bck = lv_obj_create(src_bsc->src_fm.Fm_bck, NULL);//创建频率标题背景
	src_bsc->src_fm.Fm_Deviation.obj_txt = lv_label_create(src_bsc->src_fm.Fm_Deviation.obj_bck,NULL);//创建频率标题
	src_bsc->src_fm.Fm_Deviation.num_bck = lv_obj_create(src_bsc->src_fm.Fm_bck, NULL);//创建频率数字端背景
	src_bsc->src_fm.Fm_Deviation.num_txt = lv_label_create(src_bsc->src_fm.Fm_Deviation.num_bck,NULL);//创建频率数字
	src_bsc->src_fm.Fm_Deviation.obj_unit = lv_label_create(src_bsc->src_fm.Fm_bck,NULL);//创建频率的单位

	src_bsc->src_fm.Fm_DevMsgBck = lv_obj_create(src_bsc->src_fm.Fm_bck,NULL);
	src_bsc->src_fm.Fm_DevMsg = lv_label_create(src_bsc->src_fm.Fm_DevMsgBck,NULL);

	//FM mic mode
	src_bsc->src_fm.Fm_Sig_From.obj_bck = lv_obj_create(src_bsc->src_fm.Fm_bck, NULL);
	src_bsc->src_fm.Fm_Sig_From.obj_txt = lv_label_create(src_bsc->src_fm.Fm_Sig_From.obj_bck,NULL);
	src_bsc->src_fm.Fm_Sig_From.num_bck = lv_obj_create(src_bsc->src_fm.Fm_bck, NULL);
	src_bsc->src_fm.Fm_Sig_From.num_txt = lv_label_create(src_bsc->src_fm.Fm_Sig_From.num_bck,NULL);


	//PM
	src_bsc->src_pm.Pm_bck = lv_obj_create(src_init_str->app_src_father_obj, NULL);//创建Pm标题背景
	src_bsc->src_pm.Pm_Freq.obj_bck = lv_obj_create(src_bsc->src_pm.Pm_bck, NULL);//创建频率标题背景
	src_bsc->src_pm.Pm_Freq.obj_txt = lv_label_create(src_bsc->src_pm.Pm_Freq.obj_bck,NULL);//创建频率标题
	src_bsc->src_pm.Pm_Freq.num_bck = lv_obj_create(src_bsc->src_pm.Pm_bck, NULL);//创建频率数字端背景
	src_bsc->src_pm.Pm_Freq.num_txt = lv_label_create(src_bsc->src_pm.Pm_Freq.num_bck,NULL);//创建频率数字
	src_bsc->src_pm.Pm_Freq.obj_unit = lv_label_create(src_bsc->src_pm.Pm_bck,NULL);//创建频率的单位

	src_bsc->src_pm.Pm_Deviation.obj_bck = lv_obj_create(src_bsc->src_pm.Pm_bck, NULL);//创建频率标题背景
	src_bsc->src_pm.Pm_Deviation.obj_txt = lv_label_create(src_bsc->src_pm.Pm_Deviation.obj_bck,NULL);//创建频率标题
	src_bsc->src_pm.Pm_Deviation.num_bck = lv_obj_create(src_bsc->src_pm.Pm_bck, NULL);//创建频率数字端背景
	src_bsc->src_pm.Pm_Deviation.num_txt = lv_label_create(src_bsc->src_pm.Pm_Deviation.num_bck,NULL);//创建频率数字
	src_bsc->src_pm.Pm_Deviation.obj_unit = lv_label_create(src_bsc->src_pm.Pm_bck,NULL);//创建频率的单位

	src_bsc->src_pm.Pm_DevMsgBck = lv_obj_create(src_bsc->src_pm.Pm_bck,NULL);
	src_bsc->src_pm.Pm_DevMsg = lv_label_create(src_bsc->src_pm.Pm_DevMsgBck,NULL);

	//PM mic mode
	src_bsc->src_pm.Pm_Sig_From.obj_bck = lv_obj_create(src_bsc->src_pm.Pm_bck, NULL);
	src_bsc->src_pm.Pm_Sig_From.obj_txt = lv_label_create(src_bsc->src_pm.Pm_Sig_From.obj_bck,NULL);
	src_bsc->src_pm.Pm_Sig_From.num_bck = lv_obj_create(src_bsc->src_pm.Pm_bck, NULL);
	src_bsc->src_pm.Pm_Sig_From.num_txt = lv_label_create(src_bsc->src_pm.Pm_Sig_From.num_bck,NULL);

	//IQ mode
	src_bsc->src_iq.IQ_bck = lv_obj_create(src_init_str->app_src_father_obj, NULL);//创建IQ标题背景
	src_bsc->src_iq.IQ_mode.obj_bck = lv_obj_create(src_bsc->src_iq.IQ_bck, NULL);//创建频率标题背景
	src_bsc->src_iq.IQ_mode.obj_txt = lv_label_create(src_bsc->src_iq.IQ_mode.obj_bck,NULL);//创建频率标题
	src_bsc->src_iq.IQ_mode.num_bck = lv_obj_create(src_bsc->src_iq.IQ_bck, NULL);//创建频率数字端背景
	src_bsc->src_iq.IQ_mode.num_txt = lv_label_create(src_bsc->src_iq.IQ_mode.num_bck,NULL);//创建频率数字

	src_bsc->src_iq.IQ_filePath.obj_bck = lv_obj_create(src_bsc->src_iq.IQ_bck, NULL);//创建频率标题背景
	src_bsc->src_iq.IQ_filePath.obj_txt = lv_label_create(src_bsc->src_iq.IQ_filePath.obj_bck,NULL);//创建频率标题
	src_bsc->src_iq.IQ_filePath.num_bck = lv_obj_create(src_bsc->src_iq.IQ_bck, NULL);
//	src_bsc->src_iq.file_path_page_obj = lv_page_create(src_bsc->src_iq.IQ_filePath.num_bck, NULL);
	src_bsc->src_iq.IQ_filePath.num_txt = lv_label_create(src_bsc->src_iq.IQ_filePath.num_bck,NULL);

	src_bsc->src_iq.IQ_FileLoadMsgBck = lv_obj_create(src_bsc->src_iq.IQ_bck,NULL);
	src_bsc->src_iq.IQ_FileLoadMsg = lv_label_create(src_bsc->src_iq.IQ_FileLoadMsgBck,NULL);

	src_bsc->src_iq.progress_Bck_obj = lv_obj_create(src_bsc->src_iq.IQ_bck,NULL);
	src_bsc->src_iq.progress_obj = lv_obj_create(src_bsc->src_iq.progress_Bck_obj,NULL);
	src_bsc->src_iq.progress_numBck_obj = lv_obj_create(src_bsc->src_iq.IQ_bck,NULL);
	src_bsc->src_iq.progress_num_obj = lv_label_create(src_bsc->src_iq.progress_numBck_obj,NULL);

	src_bsc->src_iq.IQ_load_bck_obj = lv_obj_create(src_bsc->src_iq.IQ_bck,NULL);
	src_bsc->src_iq.IQ_load_num_obj = lv_label_create(src_bsc->src_iq.IQ_load_bck_obj,NULL);
}
static void src_bsc_obj_setStyle(void)
{//freq
	lv_obj_set_style(src_bsc->src_Freq.obj_bck, &src_bsc->src_grp_style.TopSelStyle);
	lv_obj_set_style(src_bsc->src_Freq.obj_txt,&src_bsc->src_grp_style.TopSelStyle);
	lv_obj_set_style(src_bsc->src_Freq.num_bck, &src_bsc->src_grp_style.NumNotSelStyle);
	lv_obj_set_style(src_bsc->src_Freq.num_txt,&src_bsc->src_grp_style.NumNotSelStyle);
	lv_obj_set_style(src_bsc->src_Freq.obj_unit,&src_bsc->src_grp_style.UnitStyle);

	lv_obj_set_style(src_bsc->NotCal_obj,&src_bsc->NotCal_style);
//port
//	lv_obj_set_style(src_bsc->OutPort_obj,&src_bsc->src_grp_style.OutPortStyle);
//amp
	lv_obj_set_style(src_bsc->src_Amp.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_Amp.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_Amp.obj_unit,&src_bsc->src_grp_style.UnitStyle);
	lv_obj_set_style(src_bsc->src_Amp.num_bck, &src_bsc->src_grp_style.NumNotSelStyle);
	lv_obj_set_style(src_bsc->src_Amp.num_txt,&src_bsc->src_grp_style.NumNotSelStyle);
//demod
	lv_obj_set_style(src_bsc->src_DemodMode.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_DemodMode.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_DemodMode.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_DemodMode.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);

//Port
	lv_obj_set_style(src_bsc->src_Port.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_Port.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_Port.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_Port.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);
//AM bck
	lv_obj_set_style(src_bsc->src_am.Am_bck,&src_bsc->src_grp_style.ModuBckStyle);
//AM freq
	lv_obj_set_style(src_bsc->src_am.Am_Freq.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_am.Am_Freq.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_am.Am_Freq.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_am.Am_Freq.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_am.Am_Freq.obj_unit,&src_bsc->src_grp_style.UnitStyle30);
//AM depth
	lv_obj_set_style(src_bsc->src_am.Am_Depth.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_am.Am_Depth.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_am.Am_Depth.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_am.Am_Depth.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_am.Am_Depth.obj_unit,&src_bsc->src_grp_style.UnitStyle30);

//AM MIC Mode
	lv_obj_set_style(src_bsc->src_am.Am_Sig_From.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_am.Am_Sig_From.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_am.Am_Sig_From.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_am.Am_Sig_From.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);
//FM bck
	lv_obj_set_style(src_bsc->src_fm.Fm_bck,&src_bsc->src_grp_style.ModuBckStyle);
//FM freq
	lv_obj_set_style(src_bsc->src_fm.Fm_Freq.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_fm.Fm_Freq.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_fm.Fm_Freq.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_fm.Fm_Freq.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_fm.Fm_Freq.obj_unit,&src_bsc->src_grp_style.UnitStyle30);
//FM Deviation
	lv_obj_set_style(src_bsc->src_fm.Fm_Deviation.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_fm.Fm_Deviation.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_fm.Fm_Deviation.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_fm.Fm_Deviation.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_fm.Fm_Deviation.obj_unit,&src_bsc->src_grp_style.UnitStyle30);

	lv_obj_set_style(src_bsc->src_fm.Fm_DevMsgBck,&src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_fm.Fm_DevMsg,&src_bsc->src_grp_style.NumNotSelStyle30);

//FM MIC Mode
	lv_obj_set_style(src_bsc->src_fm.Fm_Sig_From.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_fm.Fm_Sig_From.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_fm.Fm_Sig_From.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_fm.Fm_Sig_From.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);

//PM bck
	lv_obj_set_style(src_bsc->src_pm.Pm_bck,&src_bsc->src_grp_style.ModuBckStyle);
//PM freq
	lv_obj_set_style(src_bsc->src_pm.Pm_Freq.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_pm.Pm_Freq.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_pm.Pm_Freq.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_pm.Pm_Freq.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_pm.Pm_Freq.obj_unit,&src_bsc->src_grp_style.UnitStyle30);
//PM Deviation
	lv_obj_set_style(src_bsc->src_pm.Pm_Deviation.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_pm.Pm_Deviation.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_pm.Pm_Deviation.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_pm.Pm_Deviation.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_pm.Pm_Deviation.obj_unit,&src_bsc->src_grp_style.UnitStyle30);

	lv_obj_set_style(src_bsc->src_pm.Pm_DevMsgBck,&src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_pm.Pm_DevMsg,&src_bsc->src_grp_style.NumNotSelStyle30);

//PM MIC Mode
	lv_obj_set_style(src_bsc->src_pm.Pm_Sig_From.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_pm.Pm_Sig_From.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_pm.Pm_Sig_From.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_pm.Pm_Sig_From.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);

//IQ bck
	lv_obj_set_style(src_bsc->src_iq.IQ_bck,&src_bsc->src_grp_style.ModuBckStyle);
//IQ Mode
	lv_obj_set_style(src_bsc->src_iq.IQ_mode.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_iq.IQ_mode.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_iq.IQ_mode.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_iq.IQ_mode.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);

	lv_obj_set_style(src_bsc->src_iq.IQ_filePath.obj_bck, &src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_iq.IQ_filePath.obj_txt,&src_bsc->src_grp_style.TopNotSelStyle);

	lv_obj_set_style(src_bsc->src_iq.IQ_filePath.num_bck, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_iq.IQ_filePath.num_txt,&src_bsc->src_grp_style.NumNotSelStyle30);

	lv_obj_set_style(src_bsc->src_iq.IQ_FileLoadMsgBck,&src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_iq.IQ_FileLoadMsg,&src_bsc->src_grp_style.NumNotSelStyle30);


	lv_obj_set_style(src_bsc->src_iq.progress_Bck_obj, &src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_iq.progress_obj,&src_bsc->src_grp_style.NumSelStyle30);

	lv_obj_set_style(src_bsc->src_iq.progress_numBck_obj,&src_bsc->src_grp_style.NumNotSelStyle30);
	lv_obj_set_style(src_bsc->src_iq.progress_num_obj,&src_bsc->src_grp_style.NumNotSelStyle30);

	lv_obj_set_style(src_bsc->src_iq.IQ_load_bck_obj,&src_bsc->src_grp_style.TopNotSelStyle);
	lv_obj_set_style(src_bsc->src_iq.IQ_load_num_obj,&src_bsc->src_grp_style.TopNotSelStyle);



}
static void src_bsc_obj_setSize(void)
{
	lv_obj_set_size(src_bsc->src_Freq.obj_bck, 150, 35);
	lv_obj_set_size(src_bsc->src_Freq.num_bck, 300, 40);
	lv_obj_set_size(src_bsc->src_Amp.obj_bck, 100, 35);
	lv_obj_set_size(src_bsc->src_Amp.num_bck, 150, 40);

	lv_obj_set_size(src_bsc->src_DemodMode.obj_bck, 150, 35);
	lv_obj_set_size(src_bsc->src_DemodMode.num_bck, 140, 35);

	lv_obj_set_size(src_bsc->src_Port.obj_bck, 150, 35);
	lv_obj_set_size(src_bsc->src_Port.num_bck, 58, 35);

	lv_obj_set_size(src_bsc->src_am.Am_bck, 740, 200);

	lv_obj_set_size(src_bsc->src_am.Am_Freq.obj_bck, 156, 35);
	lv_obj_set_size(src_bsc->src_am.Am_Freq.num_bck, 140, 35);

	lv_obj_set_size(src_bsc->src_am.Am_Depth.obj_bck, 156, 35);
	lv_obj_set_size(src_bsc->src_am.Am_Depth.num_bck, 140, 35);

	lv_obj_set_size(src_bsc->src_am.Am_Sig_From.obj_bck, 120, 35);
	lv_obj_set_size(src_bsc->src_am.Am_Sig_From.num_bck, 140, 35);
	lv_obj_set_size(src_bsc->src_fm.Fm_Sig_From.obj_bck, 120, 35);
	lv_obj_set_size(src_bsc->src_fm.Fm_Sig_From.num_bck, 140, 35);
	lv_obj_set_size(src_bsc->src_pm.Pm_Sig_From.obj_bck, 120, 35);
	lv_obj_set_size(src_bsc->src_pm.Pm_Sig_From.num_bck, 140, 35);


	lv_obj_set_size(src_bsc->src_fm.Fm_bck, 740, 200);

	lv_obj_set_size(src_bsc->src_fm.Fm_Freq.obj_bck, 156, 35);
	lv_obj_set_size(src_bsc->src_fm.Fm_Freq.num_bck, 140, 35);

	lv_obj_set_size(src_bsc->src_fm.Fm_Deviation.obj_bck, 156, 35);
	lv_obj_set_size(src_bsc->src_fm.Fm_Deviation.num_bck, 140, 35);

	lv_obj_set_size(src_bsc->src_fm.Fm_DevMsgBck, 400, 35);

	lv_obj_set_size(src_bsc->src_pm.Pm_bck, 740, 200);

	lv_obj_set_size(src_bsc->src_pm.Pm_Freq.obj_bck, 156, 35);
	lv_obj_set_size(src_bsc->src_pm.Pm_Freq.num_bck, 140, 35);

	lv_obj_set_size(src_bsc->src_pm.Pm_Deviation.obj_bck, 156, 35);
	lv_obj_set_size(src_bsc->src_pm.Pm_Deviation.num_bck, 140, 35);

	lv_obj_set_size(src_bsc->src_pm.Pm_DevMsgBck, 400, 35);

	lv_obj_set_size(src_bsc->src_iq.IQ_bck, 770, 230);
	lv_obj_set_size(src_bsc->src_iq.IQ_mode.obj_bck, 110, 35);
	lv_obj_set_size(src_bsc->src_iq.IQ_mode.num_bck, 120, 35);

	lv_obj_set_size(src_bsc->src_iq.IQ_filePath.obj_bck, 120, 35);
//	lv_obj_set_size(src_bsc->src_iq.IQ_filePath.num_bck, 625, 35);
//	lv_obj_set_size(src_bsc->src_iq.file_path_page_obj, 625, 35);

	lv_obj_set_size(src_bsc->src_iq.IQ_filePath.num_bck, 740, 35);
//	lv_obj_set_size(src_bsc->src_iq.file_path_page_obj, 740, 35);

	lv_obj_set_size(src_bsc->src_iq.IQ_FileLoadMsgBck, 625, 35);

	lv_obj_set_size(src_bsc->src_iq.progress_Bck_obj, 600, 20);
	lv_obj_set_size(src_bsc->src_iq.progress_obj, 0, 20);
	lv_obj_set_size(src_bsc->src_iq.progress_numBck_obj, 100, 35);

	lv_obj_set_size(src_bsc->src_iq.IQ_load_bck_obj, 120, 35);

}
static void src_bsc_obj_setTxt(void)
{//freq
	lv_label_set_text(src_bsc->src_Freq.obj_txt,src_lang_frequency[str_source.en_lan][APP_SOURCE_NAME]);
	snprintf(src_bsc->common_buf,100,"%5.6f",srcSaveVal.freq_value);
	lv_label_set_text(src_bsc->src_Freq.num_txt,src_bsc->common_buf);
	lv_label_set_text(src_bsc->src_Freq.obj_unit,"MHz");

	lv_label_set_text(src_bsc->NotCal_obj,src_lang_outNotCal[str_source.en_lan][APP_SOURCE_NAME]);

//amp
	lv_label_set_text(src_bsc->src_Amp.obj_txt,src_lang_amp[str_source.en_lan][APP_SOURCE_NAME]);
	lv_label_set_text(src_bsc->src_Amp.obj_unit,"dBm");
	snprintf(src_bsc->common_buf,100,"%2.0f",srcSaveVal.amp_value);
	lv_label_set_text(src_bsc->src_Amp.num_txt,src_bsc->common_buf);
//demodMode
	lv_label_set_text(src_bsc->src_DemodMode.obj_txt,src_lang_outModulation[str_source.en_lan][APP_SOURCE_NAME]);
//demodMode
	lv_label_set_text(src_bsc->src_Port.obj_txt,src_lang_outPort[str_source.en_lan][APP_SOURCE_NAME]);
	SrcPortRefresh(srcSaveVal.OutPort);
//AM freq
	lv_label_set_text(src_bsc->src_am.Am_Freq.obj_txt,src_lang_outAMFreq[str_source.en_lan][APP_SOURCE_NAME]);


//AM depth
	lv_label_set_text(src_bsc->src_am.Am_Depth.obj_txt,src_lang_outAMDepth[str_source.en_lan][APP_SOURCE_NAME]);
	lv_label_set_text(src_bsc->src_am.Am_Depth.obj_unit,"%");

//AM FM PM MIC
	lv_label_set_text(src_bsc->src_am.Am_Sig_From.obj_txt,src_lang_sig_src[str_source.en_lan][APP_SOURCE_NAME]);
	lv_label_set_text(src_bsc->src_fm.Fm_Sig_From.obj_txt,src_lang_sig_src[str_source.en_lan][APP_SOURCE_NAME]);
	lv_label_set_text(src_bsc->src_pm.Pm_Sig_From.obj_txt,src_lang_sig_src[str_source.en_lan][APP_SOURCE_NAME]);

//FM freq
	lv_label_set_text(src_bsc->src_fm.Fm_Freq.obj_txt,src_lang_outFMFreq[str_source.en_lan][APP_SOURCE_NAME]);
//FM deviation
	lv_label_set_text(src_bsc->src_fm.Fm_Deviation.obj_txt,src_lang_outFMDeviation[str_source.en_lan][APP_SOURCE_NAME]);

//PM freq
	lv_label_set_text(src_bsc->src_pm.Pm_Freq.obj_txt,src_lang_outPMFreq[str_source.en_lan][APP_SOURCE_NAME]);

//PM deviation
	lv_label_set_text(src_bsc->src_pm.Pm_Deviation.obj_txt,src_lang_outPMDeviation[str_source.en_lan][APP_SOURCE_NAME]);
	lv_label_set_text(src_bsc->src_pm.Pm_Deviation.obj_unit,"°");


//IQ mode
	lv_label_set_text(src_bsc->src_iq.IQ_mode.obj_txt,src_lang_mode[str_source.en_lan][APP_SOURCE_NAME]);
//IQ filePath
	lv_label_set_text(src_bsc->src_iq.IQ_filePath.obj_txt,src_lang_filePath[str_source.en_lan][APP_SOURCE_NAME]);

	lv_label_set_text(src_bsc->src_iq.IQ_load_num_obj,src_lang_load[str_source.en_lan][APP_SOURCE_NAME]);


	lv_label_set_text(src_bsc->src_iq.progress_num_obj,"0%");
	SrcDemodModeBscRefresh(srcSaveVal.demodMode);
}
static void src_bsc_obj_setPos(void)
{//freq
	lv_obj_set_pos(src_bsc->src_Freq.obj_bck,30,30);

	lv_obj_set_pos(src_bsc->NotCal_obj,650,30);//old 250
//	lv_obj_set_pos(src_bsc->src_Freq.obj_txt,5,0);
	lv_obj_align(src_bsc->src_Freq.obj_txt,src_bsc->src_Freq.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_set_pos(src_bsc->src_Freq.num_bck,30,80);
	lv_obj_align(src_bsc->src_Freq.num_txt,src_bsc->src_Freq.num_bck ,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_set_pos(src_bsc->src_Freq.obj_unit,340,80);
//port
//	lv_obj_set_pos(src_bsc->OutPort_obj,300,30);
//amp
	lv_obj_set_pos(src_bsc->src_Amp.obj_bck,530,30);
//	lv_obj_set_pos(src_bsc->src_Amp.obj_txt,5,0);
	lv_obj_align(src_bsc->src_Amp.obj_txt,src_bsc->src_Amp.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_set_pos(src_bsc->src_Amp.obj_unit,685,80);
	lv_obj_set_pos(src_bsc->src_Amp.num_bck,530,80);
	lv_obj_align(src_bsc->src_Amp.num_txt,src_bsc->src_Amp.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);

//demodMode ..
	lv_obj_set_pos(src_bsc->src_DemodMode.obj_bck,30,140);
	lv_obj_set_pos(src_bsc->src_DemodMode.num_bck,190,140);
	lv_obj_align(src_bsc->src_DemodMode.obj_txt,src_bsc->src_DemodMode.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);

//Port ..
	lv_obj_set_pos(src_bsc->src_Port.obj_bck,530,140);
	lv_obj_set_pos(src_bsc->src_Port.num_bck,690,140);
	lv_obj_align(src_bsc->src_Port.obj_txt,src_bsc->src_Port.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
//AM bck
	lv_obj_set_pos(src_bsc->src_am.Am_bck,30,200);
	lv_obj_set_pos(src_bsc->src_am.Am_Freq.obj_bck,30,30);
	lv_obj_align(src_bsc->src_am.Am_Freq.obj_txt,src_bsc->src_am.Am_Freq.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_set_pos(src_bsc->src_am.Am_Freq.num_bck,190,30);
	lv_obj_set_pos(src_bsc->src_am.Am_Freq.obj_unit,340,30);

	lv_obj_set_pos(src_bsc->src_am.Am_Depth.obj_bck,30,80);
	lv_obj_align(src_bsc->src_am.Am_Depth.obj_txt,src_bsc->src_am.Am_Depth.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_set_pos(src_bsc->src_am.Am_Depth.num_bck,190,80);
	lv_obj_set_pos(src_bsc->src_am.Am_Depth.obj_unit,340,80);

//AM FM PM MIC
	lv_obj_set_pos(src_bsc->src_am.Am_Sig_From.obj_bck,415,30);
	lv_obj_align(src_bsc->src_am.Am_Sig_From.obj_txt,src_bsc->src_am.Am_Sig_From.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_set_pos(src_bsc->src_am.Am_Sig_From.num_bck,545,30);

	lv_obj_set_pos(src_bsc->src_fm.Fm_Sig_From.obj_bck,415,30);
	lv_obj_align(src_bsc->src_fm.Fm_Sig_From.obj_txt,src_bsc->src_fm.Fm_Sig_From.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_set_pos(src_bsc->src_fm.Fm_Sig_From.num_bck,545,30);

	lv_obj_set_pos(src_bsc->src_pm.Pm_Sig_From.obj_bck,415,30);
	lv_obj_align(src_bsc->src_pm.Pm_Sig_From.obj_txt,src_bsc->src_pm.Pm_Sig_From.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_set_pos(src_bsc->src_pm.Pm_Sig_From.num_bck,545,30);


#ifdef USE_MIC_SRC
#else
	lv_obj_set_hidden(src_bsc->src_am.Am_Sig_From.obj_bck,true);
	lv_obj_set_hidden(src_bsc->src_am.Am_Sig_From.num_bck,true);

	lv_obj_set_hidden(src_bsc->src_fm.Fm_Sig_From.obj_bck,true);
	lv_obj_set_hidden(src_bsc->src_fm.Fm_Sig_From.num_bck,true);

	lv_obj_set_hidden(src_bsc->src_pm.Pm_Sig_From.obj_bck,true);
	lv_obj_set_hidden(src_bsc->src_pm.Pm_Sig_From.num_bck,true);
#endif



//FM bck
	lv_obj_set_pos(src_bsc->src_fm.Fm_bck,30,200);
	lv_obj_set_pos(src_bsc->src_fm.Fm_Freq.obj_bck,30,30);
	lv_obj_align(src_bsc->src_fm.Fm_Freq.obj_txt,src_bsc->src_fm.Fm_Freq.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_set_pos(src_bsc->src_fm.Fm_Freq.num_bck,190,30);
	lv_obj_set_pos(src_bsc->src_fm.Fm_Freq.obj_unit,340,30);

	lv_obj_set_pos(src_bsc->src_fm.Fm_Deviation.obj_bck,30,80);
	lv_obj_align(src_bsc->src_fm.Fm_Deviation.obj_txt,src_bsc->src_fm.Fm_Deviation.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_set_pos(src_bsc->src_fm.Fm_Deviation.num_bck,190,80);
	lv_obj_set_pos(src_bsc->src_fm.Fm_Deviation.obj_unit,340,80);

	lv_obj_set_pos(src_bsc->src_fm.Fm_DevMsgBck,30,130);

//PM bck
	lv_obj_set_pos(src_bsc->src_pm.Pm_bck,30,200);
	lv_obj_set_pos(src_bsc->src_pm.Pm_Freq.obj_bck,30,30);
	lv_obj_align(src_bsc->src_pm.Pm_Freq.obj_txt,src_bsc->src_pm.Pm_Freq.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_set_pos(src_bsc->src_pm.Pm_Freq.num_bck,190,30);
	lv_obj_set_pos(src_bsc->src_pm.Pm_Freq.obj_unit,340,30);

	lv_obj_set_pos(src_bsc->src_pm.Pm_Deviation.obj_bck,30,80);
	lv_obj_align(src_bsc->src_pm.Pm_Deviation.obj_txt,src_bsc->src_pm.Pm_Deviation.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_set_pos(src_bsc->src_pm.Pm_Deviation.num_bck,190,80);
	lv_obj_set_pos(src_bsc->src_pm.Pm_Deviation.obj_unit,340,80);

	lv_obj_set_pos(src_bsc->src_pm.Pm_DevMsgBck,30,130);


//IQ bck
	lv_obj_set_pos(src_bsc->src_iq.IQ_bck,15,180);

	lv_obj_set_pos(src_bsc->src_iq.IQ_mode.obj_bck,515,20);
	lv_obj_align(src_bsc->src_iq.IQ_mode.obj_txt,src_bsc->src_iq.IQ_mode.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_set_pos(src_bsc->src_iq.IQ_mode.num_bck,635,20);

	lv_obj_set_pos(src_bsc->src_iq.IQ_filePath.obj_bck,15,20);
//	lv_obj_set_pos(src_bsc->src_iq.IQ_filePath.obj_bck,15,20);
	lv_obj_align(src_bsc->src_iq.IQ_filePath.obj_txt,src_bsc->src_iq.IQ_filePath.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);

//	lv_obj_set_pos(src_bsc->src_iq.IQ_filePath.num_bck,140,75);
	lv_obj_set_pos(src_bsc->src_iq.IQ_filePath.num_bck,15,75);

//	lv_obj_set_pos(src_bsc->src_iq.file_path_page_obj,0,0);
	lv_obj_set_pos(src_bsc->src_iq.IQ_FileLoadMsgBck,140,130);

	lv_obj_set_pos(src_bsc->src_iq.IQ_load_bck_obj,15, 130);//45 + 45);
	lv_obj_align(src_bsc->src_iq.IQ_load_num_obj,src_bsc->src_iq.IQ_load_bck_obj,LV_ALIGN_IN_LEFT_MID,4,0);

	lv_obj_set_pos(src_bsc->src_iq.progress_Bck_obj,30,188);
	lv_obj_set_pos(src_bsc->src_iq.progress_obj,0,0);
	lv_obj_set_pos(src_bsc->src_iq.progress_numBck_obj,645,180);
	lv_obj_align(src_bsc->src_iq.progress_num_obj,src_bsc->src_iq.progress_numBck_obj,LV_ALIGN_CENTER,0,0);
}
static void sec_bsc_obj_other_set(void)
{
	//IQ file path
	lv_label_set_recolor(src_bsc->src_iq.IQ_filePath.num_txt, true);
	//IQ status
	lv_label_set_recolor(src_bsc->src_iq.IQ_FileLoadMsg, true);

//	lv_page_set_sb_mode(src_bsc->src_iq.file_path_page_obj, LV_SB_MODE_AUTO);
//	lv_page_set_style(src_bsc->src_iq.file_path_page_obj, LV_PAGE_STYLE_BG, &src_bsc->page_style);
//	lv_page_set_style(src_bsc->src_iq.file_path_page_obj, LV_PAGE_STYLE_SCRL, &src_bsc->page_style);
//	lv_page_set_style(src_bsc->src_iq.file_path_page_obj, LV_PAGE_STYLE_SB, &src_bsc->page_style);

//	lv_label_set_long_mode(src_bsc->src_iq.IQ_filePath.num_txt, LV_LABEL_LONG_BREAK);
//	lv_obj_set_width(src_bsc->src_iq.IQ_filePath.num_txt, lv_page_get_scrl_width(src_bsc->src_iq.file_path_page_obj));
//	lv_obj_align(src_bsc->src_iq.IQ_filePath.num_txt,src_bsc->src_iq.IQ_filePath.num_bck,LV_ALIGN_IN_LEFT_MID,8,0);
	lv_obj_set_pos(src_bsc->src_iq.IQ_filePath.num_txt,10,2);
#ifdef USE_IQ_SRC_SEND_MODE
#else
	lv_obj_set_hidden(src_bsc->src_iq.IQ_mode.obj_bck,true);
	lv_obj_set_hidden(src_bsc->src_iq.IQ_mode.num_bck,true);
#endif

	src_iq_load_but_disp_refresh();
}
static void src_bsc_obj_init(void)
{
	src_bsc_obj_creat();
	src_bsc_obj_setStyle();
	src_bsc_obj_setSize();
	src_bsc_obj_setTxt();
	src_bsc_obj_setPos();
	sec_bsc_obj_other_set();
}

void src_bsc_init(void)
{
	src_basic_str_init();
	src_basic_style_init();
	src_bsc_obj_init();
	extern void srcEncodeUpCommonInit(void);
	srcEncodeUpCommonInit();
}
void src_bsc_exit(void)
{
	src_basic_str_exit();
}
