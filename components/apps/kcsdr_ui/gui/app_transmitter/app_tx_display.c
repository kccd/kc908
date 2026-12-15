#include "app_tx_basic.h"

static void tx_basic_str_init(void)
{
	if(tx_bsc == NULL)
	tx_bsc = (tx_basic_str *)malloc(sizeof(tx_basic_str));
	memset(tx_bsc, 0, sizeof(tx_basic_str));

	if(pubNumKey == NULL)
	{
		pubNumKey = (PubNumkey_t*)realloc(pubNumKey,sizeof(PubNumkey_t));
		memset(pubNumKey,0,sizeof(PubNumkey_t));
	}
}
static void tx_basic_str_exit(void)
{
	pubFreedgtKey();
	free(tx_bsc);
	tx_bsc = NULL;
}
static void tx_basic_style_init(void)
{
	lv_style_copy(&tx_bsc->tx_grp_style.moduleBckStyle,&lv_style_plain);
	tx_bsc->tx_grp_style.moduleBckStyle.body.shadow.width = 0;
	tx_bsc->tx_grp_style.moduleBckStyle.line.color = LV_COLOR_MAKE(0x36, 0x36, 0x36);//浅灰色
	tx_bsc->tx_grp_style.moduleBckStyle.body.main_color = LV_COLOR_MAKE(0x36, 0x36, 0x36);//浅灰色
	tx_bsc->tx_grp_style.moduleBckStyle.body.grad_color = LV_COLOR_MAKE(0x36, 0x36, 0x36);//浅灰色
	tx_bsc->tx_grp_style.moduleBckStyle.body.border.color = LV_COLOR_SILVER;//银色
	tx_bsc->tx_grp_style.moduleBckStyle.body.border.width = 1;
	tx_bsc->tx_grp_style.moduleBckStyle.body.shadow.color = LV_COLOR_BLACK;
	tx_bsc->tx_grp_style.moduleBckStyle.text.color = LV_COLOR_BLACK;
	tx_bsc->tx_grp_style.moduleBckStyle.text.font = &kcfont40_genp;
	tx_bsc->tx_grp_style.moduleBckStyle.text.line_space = 2 * LV_DOWNSCALE;
	tx_bsc->tx_grp_style.moduleBckStyle.text.letter_space = 1 * LV_DOWNSCALE;
	tx_bsc->tx_grp_style.moduleBckStyle.line.width = 1 ;
	tx_bsc->tx_grp_style.moduleBckStyle.body.radius = 0;
	tx_bsc->tx_grp_style.moduleBckStyle.body.padding.hor = 2;
	tx_bsc->tx_grp_style.moduleBckStyle.body.padding.ver = 2;
//	tx_bsc->tx_grp_style.


	lv_style_copy(&tx_bsc->tx_grp_style.moduleBckStyle_black,&tx_bsc->tx_grp_style.moduleBckStyle);
	tx_bsc->tx_grp_style.moduleBckStyle_black.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);//浅灰色
	tx_bsc->tx_grp_style.moduleBckStyle_black.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);//浅灰色
//	tx_bsc->tx_grp_style.moduleBckStyle_black.body.border.width = 0;
	tx_bsc->tx_grp_style.moduleBckStyle_black.body.border.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);//浅灰色

	lv_style_copy(&tx_bsc->tx_grp_style.TopSelStyle,&tx_bsc->tx_grp_style.moduleBckStyle);
	tx_bsc->tx_grp_style.TopSelStyle.body.main_color = LV_COLOR_WHITE;
	tx_bsc->tx_grp_style.TopSelStyle.body.grad_color = LV_COLOR_WHITE;
	tx_bsc->tx_grp_style.TopSelStyle.text.color = LV_COLOR_BLACK;
	tx_bsc->tx_grp_style.TopSelStyle.body.border.width = 0;
	tx_bsc->tx_grp_style.TopSelStyle.body.radius = 2;


	lv_style_copy(&tx_bsc->tx_grp_style.TopNotSelStyle,&tx_bsc->tx_grp_style.TopSelStyle);
	tx_bsc->tx_grp_style.TopNotSelStyle.body.main_color = LV_COLOR_TEAL;
	tx_bsc->tx_grp_style.TopNotSelStyle.body.grad_color = LV_COLOR_TEAL;
	tx_bsc->tx_grp_style.TopNotSelStyle.text.color = LV_COLOR_WHITE;
//
	lv_style_copy(&tx_bsc->tx_grp_style.NumSelStyle,&tx_bsc->tx_grp_style.TopSelStyle);
	tx_bsc->tx_grp_style.NumSelStyle.body.main_color = LV_COLOR_WHITE;
	tx_bsc->tx_grp_style.NumSelStyle.body.grad_color = LV_COLOR_WHITE;
	tx_bsc->tx_grp_style.NumSelStyle.text.color = LV_COLOR_BLACK;

	lv_style_copy(&tx_bsc->tx_grp_style.NumNotSelStyle,&tx_bsc->tx_grp_style.TopSelStyle);
	tx_bsc->tx_grp_style.NumNotSelStyle.body.main_color = LV_COLOR_BLACK;
	tx_bsc->tx_grp_style.NumNotSelStyle.body.grad_color = LV_COLOR_BLACK;
	tx_bsc->tx_grp_style.NumNotSelStyle.text.color = LV_COLOR_WHITE;

	lv_style_copy(&tx_bsc->tx_grp_style.UnitStyle,&tx_bsc->tx_grp_style.TopSelStyle);
	tx_bsc->tx_grp_style.UnitStyle.body.main_color = LV_COLOR_BLACK;
	tx_bsc->tx_grp_style.UnitStyle.body.grad_color = LV_COLOR_BLACK;
	tx_bsc->tx_grp_style.UnitStyle.text.color = LV_COLOR_WHITE;


	lv_style_copy(&tx_bsc->tx_grp_style.TopSelStyle30,&tx_bsc->tx_grp_style.TopSelStyle);
	tx_bsc->tx_grp_style.TopSelStyle30.text.font = &kcfont30_genp;

	lv_style_copy(&tx_bsc->tx_grp_style.TopNotSelStyle30,&tx_bsc->tx_grp_style.TopNotSelStyle);
	tx_bsc->tx_grp_style.TopNotSelStyle30.text.font = &kcfont30_genp;

	lv_style_copy(&tx_bsc->tx_grp_style.NumNotSelStyle30,&tx_bsc->tx_grp_style.NumNotSelStyle);
	tx_bsc->tx_grp_style.NumNotSelStyle30.text.font = &kcfont30_genp;

	lv_style_copy(&tx_bsc->tx_grp_style.NumNotSelStyle30_w,&tx_bsc->tx_grp_style.NumNotSelStyle30);
	tx_bsc->tx_grp_style.NumNotSelStyle30_w.body.main_color = LV_COLOR_MAKE(0x26, 0x26, 0x26);//浅灰色;
	tx_bsc->tx_grp_style.NumNotSelStyle30_w.body.grad_color = LV_COLOR_MAKE(0x26, 0x26, 0x26);//浅灰色;

	lv_style_copy(&tx_bsc->tx_grp_style.NumSelStyle30,&tx_bsc->tx_grp_style.NumSelStyle);
	tx_bsc->tx_grp_style.NumSelStyle30.text.font = &kcfont30_genp;

	lv_style_copy(&tx_bsc->tx_grp_style.UnitStyle30,&tx_bsc->tx_grp_style.UnitStyle);
	tx_bsc->tx_grp_style.UnitStyle30.text.font = &kcfont30_genp;

	lv_style_copy(&tx_bsc->tx_grp_style.TopSelStyle24,&tx_bsc->tx_grp_style.TopSelStyle);
	tx_bsc->tx_grp_style.TopSelStyle24.text.font = &kcfont24_genp;

	lv_style_copy(&tx_bsc->tx_grp_style.TopNotSelStyle24,&tx_bsc->tx_grp_style.TopNotSelStyle);
	tx_bsc->tx_grp_style.TopNotSelStyle24.text.font = &kcfont24_genp;

	lv_style_copy(&tx_bsc->tx_grp_style.NumNotSelStyle24,&tx_bsc->tx_grp_style.NumNotSelStyle);
	tx_bsc->tx_grp_style.NumNotSelStyle24.text.font = &kcfont24_genp;

	lv_style_copy(&tx_bsc->tx_grp_style.NumSelStyle24,&tx_bsc->tx_grp_style.NumSelStyle);
	tx_bsc->tx_grp_style.NumSelStyle24.text.font = &kcfont24_genp;

	lv_style_copy(&tx_bsc->tx_grp_style.UnitStyle24,&tx_bsc->tx_grp_style.UnitStyle);
	tx_bsc->tx_grp_style.UnitStyle24.text.font = &kcfont24_genp;
}

static void tx_bsc_obj_creat(void)
{
	tx_bsc->bckObj[0] = lv_obj_create(tx_init_str->father_obj,NULL);
	tx_bsc->bckObj[1] = lv_obj_create(tx_init_str->father_obj,NULL);
	tx_bsc->bckObj[2] = lv_obj_create(tx_init_str->father_obj,NULL);

	tx_bsc->tx_Freq.obj_bck = lv_obj_create(tx_bsc->bckObj[0], NULL);//创建频率标题背景
	tx_bsc->tx_Freq.obj_txt = lv_label_create(tx_bsc->tx_Freq.obj_bck,NULL);//创建频率标题
	tx_bsc->tx_Freq.num_bck = lv_obj_create(tx_bsc->bckObj[0], NULL);//创建频率数字端背景
	tx_bsc->tx_Freq.num_txt = lv_label_create(tx_bsc->tx_Freq.num_bck,NULL);//创建频率数字
	tx_bsc->tx_Freq.obj_unit = lv_label_create(tx_bsc->bckObj[0],NULL);//创建频率的单位

	tx_bsc->tx_Port.obj_bck=lv_obj_create(tx_bsc->bckObj[1], NULL);//创建端口标题背景
	tx_bsc->tx_Port.obj_txt = lv_label_create(tx_bsc->tx_Port.obj_bck,NULL);//创建端口标题
	tx_bsc->tx_Port.num_bck=lv_obj_create(tx_bsc->bckObj[1], NULL);//创建端口数字背景
	tx_bsc->tx_Port.num_txt = lv_label_create(tx_bsc->tx_Port.num_bck,NULL);//创建端口数字
//
	tx_bsc->tx_Amp.obj_bck=lv_obj_create(tx_bsc->bckObj[0], NULL);//创建AMP标题背景
	tx_bsc->tx_Amp.obj_txt = lv_label_create(tx_bsc->tx_Amp.obj_bck,NULL);//创建AMP标题
	tx_bsc->tx_Amp.obj_unit = lv_label_create(tx_bsc->bckObj[0],NULL);//创建AMP的单位
	tx_bsc->tx_Amp.num_bck=lv_obj_create(tx_bsc->bckObj[0], NULL);//创建AMP数字背景
	tx_bsc->tx_Amp.num_txt = lv_label_create(tx_bsc->tx_Amp.num_bck,NULL);//创建AMP数字

	tx_bsc->tx_AmpTrig.obj_bck=lv_obj_create(tx_bsc->bckObj[1], NULL);//创建AMP标题背景
	tx_bsc->tx_AmpTrig.obj_txt = lv_label_create(tx_bsc->tx_AmpTrig.obj_bck,NULL);//创建AMP标题
	tx_bsc->tx_AmpTrig.num_bck=lv_obj_create(tx_bsc->bckObj[1], NULL);//创建AMP数字背景
	tx_bsc->tx_AmpTrig.num_txt = lv_label_create(tx_bsc->tx_AmpTrig.num_bck,NULL);//创建AMP数字

	tx_bsc->tx_AmpTrigKeyMode.obj_bck=lv_obj_create(tx_bsc->bckObj[1], NULL);//创建AMP标题背景
	tx_bsc->tx_AmpTrigKeyMode.obj_txt = lv_label_create(tx_bsc->tx_AmpTrigKeyMode.obj_bck,NULL);//创建AMP标题
	tx_bsc->tx_AmpTrigKeyMode.num_bck=lv_obj_create(tx_bsc->bckObj[1], NULL);//创建AMP数字背景
	tx_bsc->tx_AmpTrigKeyMode.num_txt = lv_label_create(tx_bsc->tx_AmpTrigKeyMode.num_bck,NULL);//创建AMP数字


	tx_bsc->tx_AmpTrigKeyAutoProg.obj_bck=lv_obj_create(tx_bsc->bckObj[1], NULL);//创建AMP标题背景
	tx_bsc->tx_AmpTrigKeyAutoProg.obj_txt = lv_label_create(tx_bsc->tx_AmpTrigKeyAutoProg.obj_bck,NULL);//创建AMP标题
	tx_bsc->tx_AmpTrigKeyAutoProg.num_bck=lv_obj_create(tx_bsc->bckObj[1], NULL);//创建AMP数字背景
	tx_bsc->tx_AmpTrigKeyAutoProg.num_txt = lv_label_create(tx_bsc->tx_AmpTrigKeyAutoProg.num_bck,NULL);//创建AMP数字

	tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck=lv_obj_create(tx_bsc->bckObj[1], NULL);//创建AMP标题背景
	tx_bsc->tx_AmpTrigKeyAutoWpm.obj_txt = lv_label_create(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck,NULL);//创建AMP标题
	tx_bsc->tx_AmpTrigKeyAutoWpm.num_bck=lv_obj_create(tx_bsc->bckObj[1], NULL);//创建AMP数字背景
	tx_bsc->tx_AmpTrigKeyAutoWpm.num_txt = lv_label_create(tx_bsc->tx_AmpTrigKeyAutoWpm.num_bck,NULL);//创建AMP数字


	tx_bsc->moduBckObj[0] = lv_obj_create(tx_bsc->bckObj[2],NULL);
	tx_bsc->moduBckObj[1] = lv_obj_create(tx_bsc->bckObj[2],NULL);
	tx_bsc->moduBckObj[2] = lv_obj_create(tx_bsc->bckObj[2],NULL);


	tx_bsc->tx_moduONOFF.obj_bck=lv_obj_create(tx_bsc->moduBckObj[0], NULL);//创建moduONOFF标题背景
	tx_bsc->tx_moduONOFF.obj_txt = lv_label_create(tx_bsc->tx_moduONOFF.obj_bck,NULL);//创建moduONOFF标题
	tx_bsc->tx_moduONOFF.num_bck=lv_obj_create(tx_bsc->moduBckObj[0], NULL);//创建moduONOFF数字背景
	tx_bsc->tx_moduONOFF.num_txt = lv_label_create(tx_bsc->tx_moduONOFF.num_bck,NULL);//创建moduONOFF数字

	tx_bsc->tx_moduTrig.obj_bck=lv_obj_create(tx_bsc->moduBckObj[0], NULL);//创建modu标题背景
	tx_bsc->tx_moduTrig.obj_txt = lv_label_create(tx_bsc->tx_moduTrig.obj_bck,NULL);//创建modu标题
	tx_bsc->tx_moduTrig.num_bck=lv_obj_create(tx_bsc->moduBckObj[0], NULL);//创建modu数字背景
	tx_bsc->tx_moduTrig.num_txt = lv_label_create(tx_bsc->tx_moduTrig.num_bck,NULL);//创建modu数字

	tx_bsc->tx_moduTrigKeyMode.obj_bck=lv_obj_create(tx_bsc->moduBckObj[0], NULL);//创建modu标题背景
	tx_bsc->tx_moduTrigKeyMode.obj_txt = lv_label_create(tx_bsc->tx_moduTrigKeyMode.obj_bck,NULL);//创建modu标题
	tx_bsc->tx_moduTrigKeyMode.num_bck=lv_obj_create(tx_bsc->moduBckObj[0], NULL);//创建modu数字背景
	tx_bsc->tx_moduTrigKeyMode.num_txt = lv_label_create(tx_bsc->tx_moduTrigKeyMode.num_bck,NULL);//创建modu数字


	tx_bsc->tx_moduTrigKeyAutoProg.obj_bck=lv_obj_create(tx_bsc->moduBckObj[0], NULL);//创建modu标题背景
	tx_bsc->tx_moduTrigKeyAutoProg.obj_txt = lv_label_create(tx_bsc->tx_moduTrigKeyAutoProg.obj_bck,NULL);//创建modu标题
	tx_bsc->tx_moduTrigKeyAutoProg.num_bck=lv_obj_create(tx_bsc->moduBckObj[0], NULL);//创建modu数字背景
	tx_bsc->tx_moduTrigKeyAutoProg.num_txt = lv_label_create(tx_bsc->tx_moduTrigKeyAutoProg.num_bck,NULL);//创建modu数字

	tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck=lv_obj_create(tx_bsc->moduBckObj[0], NULL);//创建modu标题背景
	tx_bsc->tx_moduTrigKeyAutoWpm.obj_txt = lv_label_create(tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck,NULL);//创建modu标题
	tx_bsc->tx_moduTrigKeyAutoWpm.num_bck=lv_obj_create(tx_bsc->moduBckObj[0], NULL);//创建modu数字背景
	tx_bsc->tx_moduTrigKeyAutoWpm.num_txt = lv_label_create(tx_bsc->tx_moduTrigKeyAutoWpm.num_bck,NULL);//创建modu数字

	tx_bsc->tx_moduMode.obj_bck=lv_obj_create(tx_bsc->moduBckObj[1], NULL);//创建moduONOFF标题背景
	tx_bsc->tx_moduMode.obj_txt = lv_label_create(tx_bsc->tx_moduMode.obj_bck,NULL);//创建moduONOFF标题
	tx_bsc->tx_moduMode.num_bck=lv_obj_create(tx_bsc->moduBckObj[1], NULL);//创建moduONOFF数字背景
	tx_bsc->tx_moduMode.num_txt = lv_label_create(tx_bsc->tx_moduMode.num_bck,NULL);//创建moduONOFF数字

	tx_bsc->tx_moduSignal.obj_bck=lv_obj_create(tx_bsc->moduBckObj[1], NULL);//创建moduONOFF标题背景
	tx_bsc->tx_moduSignal.obj_txt = lv_label_create(tx_bsc->tx_moduSignal.obj_bck,NULL);//创建moduONOFF标题
	tx_bsc->tx_moduSignal.num_bck=lv_obj_create(tx_bsc->moduBckObj[1], NULL);//创建moduONOFF数字背景
	tx_bsc->tx_moduSignal.num_txt = lv_label_create(tx_bsc->tx_moduSignal.num_bck,NULL);//创建moduONOFF数字

	tx_bsc->tx_moduSignalType.obj_bck=lv_obj_create(tx_bsc->moduBckObj[2], NULL);//创建tx_moduSignalType标题背景
	tx_bsc->tx_moduSignalType.obj_txt = lv_label_create(tx_bsc->tx_moduSignalType.obj_bck,NULL);//创建tx_moduSignalType标题
	tx_bsc->tx_moduSignalType.num_bck=lv_obj_create(tx_bsc->moduBckObj[2], NULL);//创建tx_moduSignalType数字背景
	tx_bsc->tx_moduSignalType.num_txt = lv_label_create(tx_bsc->tx_moduSignalType.num_bck,NULL);//创建tx_moduSignalType数字

//

//	tx_bsc->moduModeBckObj[0] = lv_obj_create(tx_bsc->moduBckObj[2],NULL);
	tx_bsc->tx_am.Am_bck = lv_obj_create(tx_bsc->moduBckObj[2], NULL);//创建AM标题背景
	tx_bsc->tx_am.Am_Freq.obj_bck = lv_obj_create(tx_bsc->tx_am.Am_bck, NULL);//创建频率标题背景
	tx_bsc->tx_am.Am_Freq.obj_txt = lv_label_create(tx_bsc->tx_am.Am_Freq.obj_bck,NULL);//创建频率标题
	tx_bsc->tx_am.Am_Freq.num_bck = lv_obj_create(tx_bsc->tx_am.Am_bck, NULL);//创建频率数字端背景
	tx_bsc->tx_am.Am_Freq.num_txt = lv_label_create(tx_bsc->tx_am.Am_Freq.num_bck,NULL);//创建频率数字
	tx_bsc->tx_am.Am_Freq.obj_unit = lv_label_create(tx_bsc->tx_am.Am_bck,NULL);//创建频率的单位

	tx_bsc->tx_am.Am_Depth.obj_bck = lv_obj_create(tx_bsc->tx_am.Am_bck, NULL);//创建频率标题背景
	tx_bsc->tx_am.Am_Depth.obj_txt = lv_label_create(tx_bsc->tx_am.Am_Depth.obj_bck,NULL);//创建频率标题
	tx_bsc->tx_am.Am_Depth.num_bck = lv_obj_create(tx_bsc->tx_am.Am_bck, NULL);//创建频率数字端背景
	tx_bsc->tx_am.Am_Depth.num_txt = lv_label_create(tx_bsc->tx_am.Am_Depth.num_bck,NULL);//创建频率数字
	tx_bsc->tx_am.Am_Depth.obj_unit = lv_label_create(tx_bsc->tx_am.Am_bck,NULL);//创建频率的单位

	tx_bsc->tx_am.Am_Duty.obj_bck = lv_obj_create(tx_bsc->tx_am.Am_bck, NULL);//创建频率标题背景
	tx_bsc->tx_am.Am_Duty.obj_txt = lv_label_create(tx_bsc->tx_am.Am_Duty.obj_bck,NULL);//创建频率标题
	tx_bsc->tx_am.Am_Duty.num_bck = lv_obj_create(tx_bsc->tx_am.Am_bck, NULL);//创建频率数字端背景
	tx_bsc->tx_am.Am_Duty.num_txt = lv_label_create(tx_bsc->tx_am.Am_Duty.num_bck,NULL);//创建频率数字
	tx_bsc->tx_am.Am_Duty.obj_unit = lv_label_create(tx_bsc->tx_am.Am_bck,NULL);//创建频率的单位

	//FM
	tx_bsc->tx_fm.Fm_bck = lv_obj_create(tx_bsc->moduBckObj[2], NULL);//创建Fm标题背景
	tx_bsc->tx_fm.Fm_Freq.obj_bck = lv_obj_create(tx_bsc->tx_fm.Fm_bck, NULL);//创建频率标题背景
	tx_bsc->tx_fm.Fm_Freq.obj_txt = lv_label_create(tx_bsc->tx_fm.Fm_Freq.obj_bck,NULL);//创建频率标题
	tx_bsc->tx_fm.Fm_Freq.num_bck = lv_obj_create(tx_bsc->tx_fm.Fm_bck, NULL);//创建频率数字端背景
	tx_bsc->tx_fm.Fm_Freq.num_txt = lv_label_create(tx_bsc->tx_fm.Fm_Freq.num_bck,NULL);//创建频率数字
	tx_bsc->tx_fm.Fm_Freq.obj_unit = lv_label_create(tx_bsc->tx_fm.Fm_bck,NULL);//创建频率的单位

	tx_bsc->tx_fm.Fm_Deviation.obj_bck = lv_obj_create(tx_bsc->tx_fm.Fm_bck, NULL);//创建频率标题背景
	tx_bsc->tx_fm.Fm_Deviation.obj_txt = lv_label_create(tx_bsc->tx_fm.Fm_Deviation.obj_bck,NULL);//创建频率标题
	tx_bsc->tx_fm.Fm_Deviation.num_bck = lv_obj_create(tx_bsc->tx_fm.Fm_bck, NULL);//创建频率数字端背景
	tx_bsc->tx_fm.Fm_Deviation.num_txt = lv_label_create(tx_bsc->tx_fm.Fm_Deviation.num_bck,NULL);//创建频率数字
	tx_bsc->tx_fm.Fm_Deviation.obj_unit = lv_label_create(tx_bsc->tx_fm.Fm_bck,NULL);//创建频率的单位

	tx_bsc->tx_fm.Fm_Duty.obj_bck = lv_obj_create(tx_bsc->tx_fm.Fm_bck, NULL);//创建频率标题背景
	tx_bsc->tx_fm.Fm_Duty.obj_txt = lv_label_create(tx_bsc->tx_fm.Fm_Duty.obj_bck,NULL);//创建频率标题
	tx_bsc->tx_fm.Fm_Duty.num_bck = lv_obj_create(tx_bsc->tx_fm.Fm_bck, NULL);//创建频率数字端背景
	tx_bsc->tx_fm.Fm_Duty.num_txt = lv_label_create(tx_bsc->tx_fm.Fm_Duty.num_bck,NULL);//创建频率数字
	tx_bsc->tx_fm.Fm_Duty.obj_unit = lv_label_create(tx_bsc->tx_fm.Fm_bck,NULL);//创建频率的单位

	tx_bsc->tx_fm.Fm_DevMsgBck = lv_obj_create(tx_bsc->tx_fm.Fm_bck,NULL);
	tx_bsc->tx_fm.Fm_DevMsg = lv_label_create(tx_bsc->tx_fm.Fm_DevMsgBck,NULL);

	//PM
	tx_bsc->tx_pm.Pm_bck = lv_obj_create(tx_bsc->moduBckObj[2], NULL);//创建Pm标题背景
	tx_bsc->tx_pm.Pm_Freq.obj_bck = lv_obj_create(tx_bsc->tx_pm.Pm_bck, NULL);//创建频率标题背景
	tx_bsc->tx_pm.Pm_Freq.obj_txt = lv_label_create(tx_bsc->tx_pm.Pm_Freq.obj_bck,NULL);//创建频率标题
	tx_bsc->tx_pm.Pm_Freq.num_bck = lv_obj_create(tx_bsc->tx_pm.Pm_bck, NULL);//创建频率数字端背景
	tx_bsc->tx_pm.Pm_Freq.num_txt = lv_label_create(tx_bsc->tx_pm.Pm_Freq.num_bck,NULL);//创建频率数字
	tx_bsc->tx_pm.Pm_Freq.obj_unit = lv_label_create(tx_bsc->tx_pm.Pm_bck,NULL);//创建频率的单位

	tx_bsc->tx_pm.Pm_Deviation.obj_bck = lv_obj_create(tx_bsc->tx_pm.Pm_bck, NULL);//创建频率标题背景
	tx_bsc->tx_pm.Pm_Deviation.obj_txt = lv_label_create(tx_bsc->tx_pm.Pm_Deviation.obj_bck,NULL);//创建频率标题
	tx_bsc->tx_pm.Pm_Deviation.num_bck = lv_obj_create(tx_bsc->tx_pm.Pm_bck, NULL);//创建频率数字端背景
	tx_bsc->tx_pm.Pm_Deviation.num_txt = lv_label_create(tx_bsc->tx_pm.Pm_Deviation.num_bck,NULL);//创建频率数字
	tx_bsc->tx_pm.Pm_Deviation.obj_unit = lv_label_create(tx_bsc->tx_pm.Pm_bck,NULL);//创建频率的单位

	tx_bsc->tx_pm.Pm_Duty.obj_bck = lv_obj_create(tx_bsc->tx_pm.Pm_bck, NULL);//创建频率标题背景
	tx_bsc->tx_pm.Pm_Duty.obj_txt = lv_label_create(tx_bsc->tx_pm.Pm_Duty.obj_bck,NULL);//创建频率标题
	tx_bsc->tx_pm.Pm_Duty.num_bck = lv_obj_create(tx_bsc->tx_pm.Pm_bck, NULL);//创建频率数字端背景
	tx_bsc->tx_pm.Pm_Duty.num_txt = lv_label_create(tx_bsc->tx_pm.Pm_Duty.num_bck,NULL);//创建频率数字
	tx_bsc->tx_pm.Pm_Duty.obj_unit = lv_label_create(tx_bsc->tx_pm.Pm_bck,NULL);//创建频率的单位

	tx_bsc->tx_pm.Pm_DevMsgBck = lv_obj_create(tx_bsc->tx_pm.Pm_bck,NULL);
	tx_bsc->tx_pm.Pm_DevMsg = lv_label_create(tx_bsc->tx_pm.Pm_DevMsgBck,NULL);
}
static void tx_bsc_obj_setStyle(void)
{
	lv_obj_set_style(tx_bsc->bckObj[0],&tx_bsc->tx_grp_style.moduleBckStyle);
	lv_obj_set_style(tx_bsc->bckObj[1],&tx_bsc->tx_grp_style.moduleBckStyle);
	lv_obj_set_style(tx_bsc->bckObj[2],&tx_bsc->tx_grp_style.moduleBckStyle);
	//freq
	lv_obj_set_style(tx_bsc->tx_Freq.obj_bck, &tx_bsc->tx_grp_style.TopSelStyle);
	lv_obj_set_style(tx_bsc->tx_Freq.obj_txt,&tx_bsc->tx_grp_style.TopSelStyle);
	lv_obj_set_style(tx_bsc->tx_Freq.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle);
	lv_obj_set_style(tx_bsc->tx_Freq.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle);
	lv_obj_set_style(tx_bsc->tx_Freq.obj_unit,&tx_bsc->tx_grp_style.UnitStyle);
//
//	lv_obj_set_style(tx_bsc->NotCal_obj,&tx_bsc->NotCal_style);
//Port
	lv_obj_set_style(tx_bsc->tx_Port.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_Port.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_Port.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_Port.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
//amp
	lv_obj_set_style(tx_bsc->tx_Amp.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle);
	lv_obj_set_style(tx_bsc->tx_Amp.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle);
	lv_obj_set_style(tx_bsc->tx_Amp.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle);
	lv_obj_set_style(tx_bsc->tx_Amp.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle);
	lv_obj_set_style(tx_bsc->tx_Amp.obj_unit,&tx_bsc->tx_grp_style.UnitStyle);
//amp trig
	lv_obj_set_style(tx_bsc->tx_AmpTrig.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_AmpTrig.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_AmpTrig.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_AmpTrig.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
//amp trig KeyMode
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyMode.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

//amp trig KeyModeAutoProg
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoProg.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle24);

//amp trig KeyModeAutoWpm
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoWpm.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_AmpTrigKeyAutoWpm.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle24);


	lv_obj_set_style(tx_bsc->moduBckObj[0],&tx_bsc->tx_grp_style.moduleBckStyle);
	lv_obj_set_style(tx_bsc->moduBckObj[1],&tx_bsc->tx_grp_style.moduleBckStyle);
	lv_obj_set_style(tx_bsc->moduBckObj[2],&tx_bsc->tx_grp_style.moduleBckStyle);


//moduONOFF
	lv_obj_set_style(tx_bsc->tx_moduONOFF.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduONOFF.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduONOFF.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduONOFF.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
//modu trig
	lv_obj_set_style(tx_bsc->tx_moduTrig.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduTrig.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduTrig.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduTrig.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);
//modu trig KeyMode
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyMode.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

//modu trig KeyModeAutoProg
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoProg.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle24);

//modu trig KeyModeAutoWpm
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoWpm.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoWpm.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle24);
	lv_obj_set_style(tx_bsc->tx_moduTrigKeyAutoWpm.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle24);

//tx_moduMode
	lv_obj_set_style(tx_bsc->tx_moduMode.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduMode.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduMode.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduMode.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

//tx_moduSignal
	lv_obj_set_style(tx_bsc->tx_moduSignal.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduSignal.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduSignal.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduSignal.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

//tx_moduSignalType
	lv_obj_set_style(tx_bsc->tx_moduSignalType.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduSignalType.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduSignalType.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_moduSignalType.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30);

//AM bck
	lv_obj_set_style(tx_bsc->tx_am.Am_bck,&tx_bsc->tx_grp_style.moduleBckStyle_black);
//AM freq
	lv_obj_set_style(tx_bsc->tx_am.Am_Freq.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_am.Am_Freq.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_am.Am_Freq.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_am.Am_Freq.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_am.Am_Freq.obj_unit,&tx_bsc->tx_grp_style.UnitStyle30);
//AM depth
	lv_obj_set_style(tx_bsc->tx_am.Am_Depth.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_am.Am_Depth.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_am.Am_Depth.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_am.Am_Depth.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_am.Am_Depth.obj_unit,&tx_bsc->tx_grp_style.UnitStyle30);

//AM duty
	lv_obj_set_style(tx_bsc->tx_am.Am_Duty.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_am.Am_Duty.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_am.Am_Duty.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_am.Am_Duty.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_am.Am_Duty.obj_unit,&tx_bsc->tx_grp_style.UnitStyle30);
//
//
//FM bck
	lv_obj_set_style(tx_bsc->tx_fm.Fm_bck,&tx_bsc->tx_grp_style.moduleBckStyle_black);
//FM freq
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Freq.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Freq.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Freq.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Freq.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Freq.obj_unit,&tx_bsc->tx_grp_style.UnitStyle30);
//FM Deviation
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Deviation.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Deviation.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Deviation.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Deviation.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Deviation.obj_unit,&tx_bsc->tx_grp_style.UnitStyle30);
//FM duty
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Duty.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Duty.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Duty.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Duty.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_Duty.obj_unit,&tx_bsc->tx_grp_style.UnitStyle30);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_DevMsgBck,&tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_fm.Fm_DevMsg,&tx_bsc->tx_grp_style.NumNotSelStyle30);

//PM bck
	lv_obj_set_style(tx_bsc->tx_pm.Pm_bck,&tx_bsc->tx_grp_style.moduleBckStyle_black);
//PM freq
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Freq.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Freq.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Freq.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Freq.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Freq.obj_unit,&tx_bsc->tx_grp_style.UnitStyle30);
//PM Deviation
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Deviation.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Deviation.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Deviation.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Deviation.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Deviation.obj_unit,&tx_bsc->tx_grp_style.UnitStyle30);
//PM duty
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Duty.obj_bck, &tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Duty.obj_txt,&tx_bsc->tx_grp_style.TopNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Duty.num_bck, &tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Duty.num_txt,&tx_bsc->tx_grp_style.NumNotSelStyle30_w);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_Duty.obj_unit,&tx_bsc->tx_grp_style.UnitStyle30);

	lv_obj_set_style(tx_bsc->tx_pm.Pm_DevMsgBck,&tx_bsc->tx_grp_style.NumNotSelStyle30);
	lv_obj_set_style(tx_bsc->tx_pm.Pm_DevMsg,&tx_bsc->tx_grp_style.NumNotSelStyle30);
}
static void tx_bsc_obj_setSize(void)
{
	lv_obj_set_size(tx_bsc->bckObj[0],790,50);
	lv_obj_set_size(tx_bsc->bckObj[1],790,50);
	lv_obj_set_size(tx_bsc->bckObj[2],790,300);

	lv_obj_set_size(tx_bsc->tx_Freq.obj_bck, 80, 44);
	lv_obj_set_size(tx_bsc->tx_Freq.num_bck, 420, 44);
	//
	lv_obj_set_size(tx_bsc->tx_Port.obj_bck, 80, 44);
	lv_obj_set_size(tx_bsc->tx_Port.num_bck, 58, 44);

	lv_obj_set_size(tx_bsc->tx_Amp.obj_bck, 80, 44);
	lv_obj_set_size(tx_bsc->tx_Amp.num_bck, 100, 44);

	lv_obj_set_size(tx_bsc->tx_AmpTrig.obj_bck, 80, 44);
	lv_obj_set_size(tx_bsc->tx_AmpTrig.num_bck, 120, 44);

	lv_obj_set_size(tx_bsc->tx_AmpTrigKeyMode.obj_bck, 70, 44);
	lv_obj_set_size(tx_bsc->tx_AmpTrigKeyMode.num_bck, 70, 44);

	lv_obj_set_size(tx_bsc->tx_AmpTrigKeyAutoProg.obj_bck, 80, 22);
	lv_obj_set_size(tx_bsc->tx_AmpTrigKeyAutoProg.num_bck, 70, 22);

	lv_obj_set_size(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck, 80, 22);
	lv_obj_set_size(tx_bsc->tx_AmpTrigKeyAutoWpm.num_bck, 70, 22);

	lv_obj_set_size(tx_bsc->moduBckObj[0],790,50);
	lv_obj_set_size(tx_bsc->moduBckObj[1],790,50);
	lv_obj_set_size(tx_bsc->moduBckObj[2],790,202);


	lv_obj_set_size(tx_bsc->tx_moduONOFF.obj_bck, 80, 44);
	lv_obj_set_size(tx_bsc->tx_moduONOFF.num_bck, 55, 44);

	lv_obj_set_size(tx_bsc->tx_moduTrig.obj_bck, 80, 44);
	lv_obj_set_size(tx_bsc->tx_moduTrig.num_bck, 120, 44);

	lv_obj_set_size(tx_bsc->tx_moduTrigKeyMode.obj_bck, 70, 44);
	lv_obj_set_size(tx_bsc->tx_moduTrigKeyMode.num_bck, 70, 44);

	lv_obj_set_size(tx_bsc->tx_moduTrigKeyAutoProg.obj_bck, 80, 22);
	lv_obj_set_size(tx_bsc->tx_moduTrigKeyAutoProg.num_bck, 70, 22);

	lv_obj_set_size(tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck, 80, 22);
	lv_obj_set_size(tx_bsc->tx_moduTrigKeyAutoWpm.num_bck, 70, 22);

	lv_obj_set_size(tx_bsc->tx_moduMode.obj_bck, 135, 44);
	lv_obj_set_size(tx_bsc->tx_moduMode.num_bck, 80, 44);

	lv_obj_set_size(tx_bsc->tx_moduSignal.obj_bck, 180, 44);
	lv_obj_set_size(tx_bsc->tx_moduSignal.num_bck, 100, 44);

	lv_obj_set_size(tx_bsc->tx_moduSignalType.obj_bck, 80, 44);
	lv_obj_set_size(tx_bsc->tx_moduSignalType.num_bck, 150, 44);

//
//	lv_obj_set_size(tx_bsc->moduModeBckObj[0],784,149);
	lv_obj_set_size(tx_bsc->tx_am.Am_bck, 784, 149);

	lv_obj_set_size(tx_bsc->tx_am.Am_Freq.obj_bck, 150, 35);
	lv_obj_set_size(tx_bsc->tx_am.Am_Freq.num_bck, 140, 35);

	lv_obj_set_size(tx_bsc->tx_am.Am_Depth.obj_bck, 150, 35);
	lv_obj_set_size(tx_bsc->tx_am.Am_Depth.num_bck, 140, 35);

	lv_obj_set_size(tx_bsc->tx_am.Am_Duty.obj_bck, 150, 35);
	lv_obj_set_size(tx_bsc->tx_am.Am_Duty.num_bck, 140, 35);


	lv_obj_set_size(tx_bsc->tx_fm.Fm_bck, 784, 149);
	lv_obj_set_size(tx_bsc->tx_fm.Fm_Freq.obj_bck, 150, 35);
	lv_obj_set_size(tx_bsc->tx_fm.Fm_Freq.num_bck, 140, 35);
	lv_obj_set_size(tx_bsc->tx_fm.Fm_Deviation.obj_bck, 150, 35);
	lv_obj_set_size(tx_bsc->tx_fm.Fm_Deviation.num_bck, 140, 35);
	lv_obj_set_size(tx_bsc->tx_fm.Fm_DevMsgBck, 400, 35);
	lv_obj_set_size(tx_bsc->tx_fm.Fm_Duty.obj_bck, 150, 35);
	lv_obj_set_size(tx_bsc->tx_fm.Fm_Duty.num_bck, 140, 35);

	lv_obj_set_size(tx_bsc->tx_pm.Pm_bck, 784, 149);
	lv_obj_set_size(tx_bsc->tx_pm.Pm_Freq.obj_bck, 150, 35);
	lv_obj_set_size(tx_bsc->tx_pm.Pm_Freq.num_bck, 140, 35);
	lv_obj_set_size(tx_bsc->tx_pm.Pm_Deviation.obj_bck, 150, 35);
	lv_obj_set_size(tx_bsc->tx_pm.Pm_Deviation.num_bck, 140, 35);
	lv_obj_set_size(tx_bsc->tx_pm.Pm_Duty.obj_bck, 150, 35);
	lv_obj_set_size(tx_bsc->tx_pm.Pm_Duty.num_bck, 140, 35);
	lv_obj_set_size(tx_bsc->tx_pm.Pm_DevMsgBck, 400, 35);
}
static void tx_bsc_obj_setTxt(void)
{
//	freq
	lv_label_set_text(tx_bsc->tx_Freq.obj_txt,tx_lg_freq[str_tx.en_lan][APP_TX_NM]);
	txModuFreqRefresh(txSaveVal.freq_value);
////port
	lv_label_set_text(tx_bsc->tx_Port.obj_txt,tx_lg_outPort[str_tx.en_lan][APP_TX_NM]);
	txPortRefresh(txSaveVal.OutPort);
////amp
	lv_label_set_text(tx_bsc->tx_Amp.obj_txt,tx_lg_amp[str_tx.en_lan][APP_TX_NM]);
	txAmpRefresh(txSaveVal.amp_value);
////ampTrig
	lv_label_set_text(tx_bsc->tx_AmpTrig.obj_txt,tx_lg_Trig[str_tx.en_lan][APP_TX_NM]);
	txAmpTrigObjRefresh(txSaveVal.ampTrig_mode);
//ampTrigKeyMode
	lv_label_set_text(tx_bsc->tx_AmpTrigKeyMode.obj_txt,tx_lg_keyMode[str_tx.en_lan][APP_TX_NM]);
	txAmpTrigKeyModeObjRefresh(txSaveVal.ampTrig_KeyMode);
//ampTrigKeyAutoProg
	lv_label_set_text(tx_bsc->tx_AmpTrigKeyAutoProg.obj_txt,tx_lg_keyProg[str_tx.en_lan][APP_TX_NM]);
	txAmpTrigKeyAutoProgObjRefresh(txSaveVal.ampTrig_KeyAutoProgMode);

//ampTrigKeyAutoWpm
	lv_label_set_text(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_txt,tx_lg_keywpm[str_tx.en_lan][APP_TX_NM]);
	txAmpTrigKeyAutoWpmObjRefresh(txSaveVal.ampTrig_AutoWpm);

////moduONOFF
	lv_label_set_text(tx_bsc->tx_moduONOFF.obj_txt,tx_lg_ModuOnOff[str_tx.en_lan][APP_TX_NM]);
	txModuOnOFFRefresh(txSaveVal.moduONOFF_value);
////moduTrig
	lv_label_set_text(tx_bsc->tx_moduTrig.obj_txt,tx_lg_Trig[str_tx.en_lan][APP_TX_NM]);
	txModuTrigObjRefresh(txSaveVal.moduTrig_mode);
//moduTrigKeyMode
	lv_label_set_text(tx_bsc->tx_moduTrigKeyMode.obj_txt,tx_lg_keyMode[str_tx.en_lan][APP_TX_NM]);
	txModuTrigKeyModeObjRefresh(txSaveVal.moduTrig_KeyMode);
//moduTrigKeyAutoProg
	lv_label_set_text(tx_bsc->tx_moduTrigKeyAutoProg.obj_txt,tx_lg_keyProg[str_tx.en_lan][APP_TX_NM]);
	txModuTrigKeyAutoProgObjRefresh(txSaveVal.moduTrig_KeyAutoProgMode);

//moduTrigKeyAutoWpm
	lv_label_set_text(tx_bsc->tx_moduTrigKeyAutoWpm.obj_txt,tx_lg_keywpm[str_tx.en_lan][APP_TX_NM]);
	txModuTrigKeyAutoWpmObjRefresh(txSaveVal.moduTrig_AutoWpm);
//modu Mode
	lv_label_set_text(tx_bsc->tx_moduMode.obj_txt,tx_lg_ModuMode[str_tx.en_lan][APP_TX_NM]);
	txModuModeRefresh(txSaveVal.moduMode);
//moduSignalSource
	lv_label_set_text(tx_bsc->tx_moduSignal.obj_txt,tx_lg_signalSource[str_tx.en_lan][APP_TX_NM]);
	txModuSignalSrouceModeRefresh(txSaveVal.moduSigSrcMode);
//moduSignalSource_type
	lv_label_set_text(tx_bsc->tx_moduSignalType.obj_txt,tx_lg_type[str_tx.en_lan][APP_TX_NM]);
	txModuSignalSrouceTypeRefresh(txSaveVal.moduSigSrcType);


//AM freq
	lv_label_set_text(tx_bsc->tx_am.Am_Freq.obj_txt,tx_lg_AMFreq[str_tx.en_lan][APP_TX_NM]);
	txModuAmFreqRefresh(txSaveVal.AmFreq);
//AM depth
	lv_label_set_text(tx_bsc->tx_am.Am_Depth.obj_txt,tx_lg_AMDepth[str_tx.en_lan][APP_TX_NM]);
	lv_label_set_text(tx_bsc->tx_am.Am_Depth.obj_unit,"%");
	txModuAmDepthRefresh(txSaveVal.AmDepth);
//AM duty
	lv_label_set_text(tx_bsc->tx_am.Am_Duty.obj_txt,tx_lg_duty[str_tx.en_lan][APP_TX_NM]);
	lv_label_set_text(tx_bsc->tx_am.Am_Duty.obj_unit,"%");
	txModuAmDutyRefresh(txSaveVal.AmDuty);
//
//FM freq
	lv_label_set_text(tx_bsc->tx_fm.Fm_Freq.obj_txt,tx_lg_FMFreq[str_tx.en_lan][APP_TX_NM]);
	txModuFmFreqRefresh(txSaveVal.FmFreq);
//FM deviation
	lv_label_set_text(tx_bsc->tx_fm.Fm_Deviation.obj_txt,tx_lg_FMdeviation[str_tx.en_lan][APP_TX_NM]);
	txModuFmDeviationRefresh(txSaveVal.FmDeviation);
//FM duty
	lv_label_set_text(tx_bsc->tx_fm.Fm_Duty.obj_txt,tx_lg_duty[str_tx.en_lan][APP_TX_NM]);
	lv_label_set_text(tx_bsc->tx_fm.Fm_Duty.obj_unit,"%");
	txModuFmDutyRefresh(txSaveVal.FmDuty);

	txModuFmMsgRefresh("");
//
//PM freq
	lv_label_set_text(tx_bsc->tx_pm.Pm_Freq.obj_txt,tx_lg_PMFreq[str_tx.en_lan][APP_TX_NM]);
	txModuPmFreqRefresh(txSaveVal.PmFreq);
//PM deviation
	lv_label_set_text(tx_bsc->tx_pm.Pm_Deviation.obj_txt,tx_lg_PMdeviation[str_tx.en_lan][APP_TX_NM]);
	lv_label_set_text(tx_bsc->tx_pm.Pm_Deviation.obj_unit,"°");
	txModuPmDeviationRefresh(txSaveVal.PmDeviation);
//PM duty
	lv_label_set_text(tx_bsc->tx_pm.Pm_Duty.obj_txt,tx_lg_duty[str_tx.en_lan][APP_TX_NM]);
	lv_label_set_text(tx_bsc->tx_pm.Pm_Duty.obj_unit,"%");
	txModuPmDutyRefresh(txSaveVal.PmDuty);
	txModuPmMsgRefresh("");

}
static void tx_bsc_obj_setPos(void)
{
//bck
	lv_obj_set_pos(tx_bsc->bckObj[0],5,5);
	lv_obj_set_pos(tx_bsc->bckObj[1],5,54);
	lv_obj_set_pos(tx_bsc->bckObj[2],5,115);
//freq
	lv_obj_set_pos(tx_bsc->tx_Freq.obj_bck,3,3);
	lv_obj_align(tx_bsc->tx_Freq.obj_txt,tx_bsc->tx_Freq.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_Freq.num_bck,tx_bsc->tx_Freq.obj_bck ,LV_ALIGN_OUT_RIGHT_MID,2,0);
	lv_obj_align(tx_bsc->tx_Freq.num_txt,tx_bsc->tx_Freq.num_bck ,LV_ALIGN_IN_LEFT_MID,9,0);
	lv_obj_align(tx_bsc->tx_Freq.obj_unit,tx_bsc->tx_Freq.num_txt ,LV_ALIGN_OUT_RIGHT_MID,2,0);
//port
	lv_obj_align(tx_bsc->tx_Port.num_bck,tx_bsc->bckObj[1] ,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(tx_bsc->tx_Port.num_txt,tx_bsc->tx_Port.num_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_Port.obj_bck,tx_bsc->tx_Port.num_bck ,LV_ALIGN_OUT_LEFT_MID,-2,0);
	lv_obj_align(tx_bsc->tx_Port.obj_txt,tx_bsc->tx_Port.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
//amp
	lv_obj_align(tx_bsc->tx_Amp.obj_unit,tx_bsc->bckObj[0] ,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(tx_bsc->tx_Amp.num_bck,tx_bsc->tx_Amp.obj_unit,LV_ALIGN_OUT_LEFT_MID,-2,0);
	lv_obj_align(tx_bsc->tx_Amp.num_txt,tx_bsc->tx_Amp.num_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(tx_bsc->tx_Amp.obj_bck,tx_bsc->tx_Amp.num_bck,LV_ALIGN_OUT_LEFT_MID,-2,0);
	lv_obj_align(tx_bsc->tx_Amp.obj_txt,tx_bsc->tx_Amp.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_AmpTrig.obj_bck,3,3);
	lv_obj_align(tx_bsc->tx_AmpTrig.obj_txt,tx_bsc->tx_AmpTrig.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_AmpTrig.num_bck,tx_bsc->tx_AmpTrig.obj_bck ,LV_ALIGN_OUT_RIGHT_MID,2,0);
	lv_obj_align(tx_bsc->tx_AmpTrig.num_txt,tx_bsc->tx_AmpTrig.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_AmpTrigKeyMode.obj_bck,208,3);
	lv_obj_align(tx_bsc->tx_AmpTrigKeyMode.obj_txt,tx_bsc->tx_AmpTrigKeyMode.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_AmpTrigKeyMode.num_bck,tx_bsc->tx_AmpTrigKeyMode.obj_bck ,LV_ALIGN_OUT_RIGHT_MID,2,0);
	lv_obj_align(tx_bsc->tx_AmpTrigKeyMode.num_txt,tx_bsc->tx_AmpTrigKeyMode.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_AmpTrigKeyAutoProg.obj_bck,353,2);
	lv_obj_align(tx_bsc->tx_AmpTrigKeyAutoProg.obj_txt,tx_bsc->tx_AmpTrigKeyAutoProg.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_AmpTrigKeyAutoProg.num_bck,tx_bsc->tx_AmpTrigKeyAutoProg.obj_bck ,LV_ALIGN_OUT_RIGHT_MID,2,0);
	lv_obj_align(tx_bsc->tx_AmpTrigKeyAutoProg.num_txt,tx_bsc->tx_AmpTrigKeyAutoProg.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck,353,26);
	lv_obj_align(tx_bsc->tx_AmpTrigKeyAutoWpm.obj_txt,tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_AmpTrigKeyAutoWpm.num_bck,tx_bsc->tx_AmpTrigKeyAutoWpm.obj_bck ,LV_ALIGN_OUT_RIGHT_MID,2,0);
	lv_obj_align(tx_bsc->tx_AmpTrigKeyAutoWpm.num_txt,tx_bsc->tx_AmpTrigKeyAutoWpm.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);

	//moduBck
	lv_obj_set_pos(tx_bsc->moduBckObj[0],0,0);
	lv_obj_set_pos(tx_bsc->moduBckObj[1],0,49);
	lv_obj_set_pos(tx_bsc->moduBckObj[2],0,98);

	//moduONOFF
	lv_obj_set_pos(tx_bsc->tx_moduONOFF.obj_bck,3,3);
	lv_obj_align(tx_bsc->tx_moduONOFF.obj_txt,tx_bsc->tx_moduONOFF.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_moduONOFF.num_bck,tx_bsc->tx_moduONOFF.obj_bck ,LV_ALIGN_OUT_RIGHT_MID,2,0);
	lv_obj_align(tx_bsc->tx_moduONOFF.num_txt,tx_bsc->tx_moduONOFF.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_moduTrig.obj_bck,208,3);
	lv_obj_align(tx_bsc->tx_moduTrig.obj_txt,tx_bsc->tx_moduTrig.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_moduTrig.num_bck,tx_bsc->tx_moduTrig.obj_bck ,LV_ALIGN_OUT_RIGHT_MID,2,0);
	lv_obj_align(tx_bsc->tx_moduTrig.num_txt,tx_bsc->tx_moduTrig.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_moduTrigKeyMode.obj_bck,458,3);
	lv_obj_align(tx_bsc->tx_moduTrigKeyMode.obj_txt,tx_bsc->tx_moduTrigKeyMode.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_moduTrigKeyMode.num_bck,tx_bsc->tx_moduTrigKeyMode.obj_bck ,LV_ALIGN_OUT_RIGHT_MID,2,0);
	lv_obj_align(tx_bsc->tx_moduTrigKeyMode.num_txt,tx_bsc->tx_moduTrigKeyMode.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_moduTrigKeyAutoProg.obj_bck,634,2);
	lv_obj_align(tx_bsc->tx_moduTrigKeyAutoProg.obj_txt,tx_bsc->tx_moduTrigKeyAutoProg.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_moduTrigKeyAutoProg.num_bck,tx_bsc->tx_moduTrigKeyAutoProg.obj_bck ,LV_ALIGN_OUT_RIGHT_MID,2,0);
	lv_obj_align(tx_bsc->tx_moduTrigKeyAutoProg.num_txt,tx_bsc->tx_moduTrigKeyAutoProg.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck,634,26);
	lv_obj_align(tx_bsc->tx_moduTrigKeyAutoWpm.obj_txt,tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_moduTrigKeyAutoWpm.num_bck,tx_bsc->tx_moduTrigKeyAutoWpm.obj_bck ,LV_ALIGN_OUT_RIGHT_MID,2,0);
	lv_obj_align(tx_bsc->tx_moduTrigKeyAutoWpm.num_txt,tx_bsc->tx_moduTrigKeyAutoWpm.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	//moduMode
	lv_obj_set_pos(tx_bsc->tx_moduMode.obj_bck,3,3);
	lv_obj_align(tx_bsc->tx_moduMode.obj_txt,tx_bsc->tx_moduMode.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_moduMode.num_bck,tx_bsc->tx_moduMode.obj_bck ,LV_ALIGN_OUT_RIGHT_MID,2,0);
	lv_obj_align(tx_bsc->tx_moduMode.num_txt,tx_bsc->tx_moduMode.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);

	//moduSignal
	lv_obj_align(tx_bsc->tx_moduSignal.num_bck,tx_bsc->moduBckObj[1] ,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(tx_bsc->tx_moduSignal.obj_bck,tx_bsc->tx_moduSignal.num_bck ,LV_ALIGN_OUT_LEFT_MID,-2,0);
	lv_obj_align(tx_bsc->tx_moduSignal.obj_txt,tx_bsc->tx_moduSignal.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_moduSignal.num_txt,tx_bsc->tx_moduSignal.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);

	//modutype
	lv_obj_set_pos(tx_bsc->tx_moduSignalType.obj_bck,3,3);
	lv_obj_align(tx_bsc->tx_moduSignalType.obj_txt,tx_bsc->tx_moduSignalType.obj_bck ,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_moduSignalType.num_bck,tx_bsc->tx_moduSignalType.obj_bck ,LV_ALIGN_OUT_RIGHT_MID,2,0);
	lv_obj_align(tx_bsc->tx_moduSignalType.num_txt,tx_bsc->tx_moduSignalType.num_bck,LV_ALIGN_IN_LEFT_MID,4,0);

//AM bck
	lv_obj_set_pos(tx_bsc->tx_am.Am_bck,3,49);
	lv_obj_set_pos(tx_bsc->tx_am.Am_Freq.obj_bck,30,10);
	lv_obj_align(tx_bsc->tx_am.Am_Freq.obj_txt,tx_bsc->tx_am.Am_Freq.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_am.Am_Freq.num_bck,tx_bsc->tx_am.Am_Freq.obj_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(tx_bsc->tx_am.Am_Freq.num_txt,tx_bsc->tx_am.Am_Freq.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_am.Am_Freq.obj_unit,tx_bsc->tx_am.Am_Freq.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_am.Am_Depth.obj_bck,400,10);
	lv_obj_align(tx_bsc->tx_am.Am_Depth.obj_txt,tx_bsc->tx_am.Am_Depth.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_am.Am_Depth.num_bck,tx_bsc->tx_am.Am_Depth.obj_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(tx_bsc->tx_am.Am_Depth.num_txt,tx_bsc->tx_am.Am_Depth.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_am.Am_Depth.obj_unit,tx_bsc->tx_am.Am_Depth.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_am.Am_Duty.obj_bck,30,60);
	lv_obj_align(tx_bsc->tx_am.Am_Duty.obj_txt,tx_bsc->tx_am.Am_Duty.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_am.Am_Duty.num_bck,tx_bsc->tx_am.Am_Duty.obj_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(tx_bsc->tx_am.Am_Duty.num_txt,tx_bsc->tx_am.Am_Duty.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_am.Am_Duty.obj_unit,tx_bsc->tx_am.Am_Duty.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
//FM bck
	lv_obj_set_pos(tx_bsc->tx_fm.Fm_bck,3,49);
	lv_obj_set_pos(tx_bsc->tx_fm.Fm_Freq.obj_bck,30,10);
	lv_obj_align(tx_bsc->tx_fm.Fm_Freq.obj_txt,tx_bsc->tx_fm.Fm_Freq.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_fm.Fm_Freq.num_bck,tx_bsc->tx_fm.Fm_Freq.obj_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(tx_bsc->tx_fm.Fm_Freq.num_txt,tx_bsc->tx_fm.Fm_Freq.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_fm.Fm_Freq.obj_unit,tx_bsc->tx_fm.Fm_Freq.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_fm.Fm_Deviation.obj_bck,400,10);
	lv_obj_align(tx_bsc->tx_fm.Fm_Deviation.obj_txt,tx_bsc->tx_fm.Fm_Deviation.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_fm.Fm_Deviation.num_bck,tx_bsc->tx_fm.Fm_Deviation.obj_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(tx_bsc->tx_fm.Fm_Deviation.num_txt,tx_bsc->tx_fm.Fm_Deviation.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_fm.Fm_Deviation.obj_unit,tx_bsc->tx_fm.Fm_Deviation.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_fm.Fm_Duty.obj_bck,30,60);
	lv_obj_align(tx_bsc->tx_fm.Fm_Duty.obj_txt,tx_bsc->tx_fm.Fm_Duty.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_fm.Fm_Duty.num_bck,tx_bsc->tx_fm.Fm_Duty.obj_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(tx_bsc->tx_fm.Fm_Duty.num_txt,tx_bsc->tx_fm.Fm_Duty.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_fm.Fm_Duty.obj_unit,tx_bsc->tx_fm.Fm_Duty.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_fm.Fm_DevMsgBck,30,110);
//PM bck
	lv_obj_set_pos(tx_bsc->tx_pm.Pm_bck,3,49);
	lv_obj_set_pos(tx_bsc->tx_pm.Pm_Freq.obj_bck,30,10);
	lv_obj_align(tx_bsc->tx_pm.Pm_Freq.obj_txt,tx_bsc->tx_pm.Pm_Freq.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_pm.Pm_Freq.num_bck,tx_bsc->tx_pm.Pm_Freq.obj_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(tx_bsc->tx_pm.Pm_Freq.num_txt,tx_bsc->tx_pm.Pm_Freq.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_pm.Pm_Freq.obj_unit,tx_bsc->tx_pm.Pm_Freq.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_pm.Pm_Deviation.obj_bck,400,10);
	lv_obj_align(tx_bsc->tx_pm.Pm_Deviation.obj_txt,tx_bsc->tx_pm.Pm_Deviation.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_pm.Pm_Deviation.num_bck,tx_bsc->tx_pm.Pm_Deviation.obj_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(tx_bsc->tx_pm.Pm_Deviation.num_txt,tx_bsc->tx_pm.Pm_Deviation.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_pm.Pm_Deviation.obj_unit,tx_bsc->tx_pm.Pm_Deviation.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_pm.Pm_Duty.obj_bck,30,60);
	lv_obj_align(tx_bsc->tx_pm.Pm_Duty.obj_txt,tx_bsc->tx_pm.Pm_Duty.obj_bck,LV_ALIGN_IN_LEFT_MID,4,0);
	lv_obj_align(tx_bsc->tx_pm.Pm_Duty.num_bck,tx_bsc->tx_pm.Pm_Duty.obj_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);
	lv_obj_align(tx_bsc->tx_pm.Pm_Duty.num_txt,tx_bsc->tx_pm.Pm_Duty.num_bck,LV_ALIGN_IN_RIGHT_MID,-8,0);
	lv_obj_align(tx_bsc->tx_pm.Pm_Duty.obj_unit,tx_bsc->tx_pm.Pm_Duty.num_bck,LV_ALIGN_OUT_RIGHT_MID,4,0);

	lv_obj_set_pos(tx_bsc->tx_pm.Pm_DevMsgBck,30,110);
}
static void tx_bsc_obj_init(void)
{
	tx_bsc_obj_creat();
	tx_bsc_obj_setStyle();
	tx_bsc_obj_setSize();
	tx_bsc_obj_setTxt();
	tx_bsc_obj_setPos();
}

void tx_display_init(void)
{
	tx_basic_str_init();
	tx_basic_style_init();
	tx_bsc_obj_init();
//	extern void txEncodeUpCommonInit(void);
//	txEncodeUpCommonInit();
}
void tx_display_exit(void)
{
	tx_basic_str_exit();
}
