#include "app_itfomt_spec_basic.h"
#include "app_itfomt_basic.h"
#include "app_itfomt_common.h"
#include "app_itfomt_display.h"
//extern void itfomt_exit_mode0(void);
extern bool itfomtTaskFlag_spec;
itfomt_spec_basic_t * itfomt_spec_bsc = NULL;
extern itfomtSaveValue_t itfomtSaveValue;
extern itfomt_display_t * itfomt_dis;
static void itfomt_bsc_fft_refresh(void * param);
static void itfomtMarkerAutoPeak(void);
static void itfomtRefreshRBW_dis(float old_rbw);
static void refreshRefPort(void);
static void ablen_hid_dis(bool hd);
static void itfomtMrkDgtSet(void);
extern lv_font_t kcfont24equaldgt;
extern void itfomtReturnButtonColor(void);
static void itfomt_marker_dis_init(void);
static void itfomtCalSpan(int menu);
float ITFOMT_SPAN_MAX = 15.0;
itfomtRealFFT_data * itfomt_RealFFTdata = NULL;

uint32_t ITFOMT_GET_LEN  = 1761;

double itfomtRealSpan = 10.0;

/*
 *更新中心，扫宽，通道1和通道2的参考电平
 *并发送参数给底层
 *更新RBW,并更新显示。
 */
static void itf_refresh_main_param(void)
{
	int64_t cent_freq = (int64_t)(itfomtSaveValue.center_spec * 1e6);
	int64_t span_freq = (int64_t)(itfomtSaveValue.span_spec * 1e6);
	itfomt_RealFFTdata = itf_itfomt_set_basicSpec(itfomtSaveValue.RefLevA_spec,itfomtSaveValue.RefLevB_spec,
			cent_freq,span_freq);

	ITFOMT_GET_LEN = itfomt_RealFFTdata->itfomtFFT_len;
	itfomtRealSpan = itfomt_RealFFTdata->itfomtRealSpan;

	float old_rbw = itfomtSaveValue.rbw_spec;
//	printf_str("old_rbw = %lf",old_rbw);
	uint64_t now_rbw = (uint64_t)(itfomtSaveValue.rbw_spec * 1e3 + 0.5);
	uint64_t rbw_freq = itf_itfomt_set_rbw(now_rbw,itfomt_spec_bsc->RBW_manual);
//	printf_str("rbw_freq = %ld",rbw_freq);
	itfomtSaveValue.rbw_spec = (float)rbw_freq / 1e3;
//	printf_str("itfomtSaveValue.rbw_spec = %lf\n",itfomtSaveValue.rbw_spec);
	itfomtRefreshRBW_dis(old_rbw);
}
/*
 * 创建风格
 */
extern lv_font_t lv_font_dejavu_40;
static void itfomt_init_style_spec(void)
{
	/*表格的风格*/
	lv_style_copy(&itfomt_spec_bsc->chart_style,&lv_style_plain);
	itfomt_spec_bsc->chart_style.body.shadow.width = 0;
	itfomt_spec_bsc->chart_style.line.color = LV_COLOR_MAKE(0x36, 0x36, 0x36);//浅灰色
	itfomt_spec_bsc->chart_style.body.main_color = LV_COLOR_BLACK;
	itfomt_spec_bsc->chart_style.body.grad_color = LV_COLOR_BLACK;
	itfomt_spec_bsc->chart_style.body.border.color = LV_COLOR_SILVER;//银色
	itfomt_spec_bsc->chart_style.body.border.width = 1;
	itfomt_spec_bsc->chart_style.body.shadow.color = LV_COLOR_BLACK;
	itfomt_spec_bsc->chart_style.text.color = LV_COLOR_YELLOW;
	itfomt_spec_bsc->chart_style.text.font = LV_FONT_DEFAULT;
	itfomt_spec_bsc->chart_style.text.line_space = 2 * LV_DOWNSCALE;
	itfomt_spec_bsc->chart_style.text.letter_space = 1 * LV_DOWNSCALE;
	itfomt_spec_bsc->chart_style.line.width = 1 ;
	itfomt_spec_bsc->chart_style.body.radius = 0;
	/*表格中的reflev的风格--》划线的风格*/
	lv_style_copy(&itfomt_spec_bsc->line_style,&lv_style_plain);
	itfomt_spec_bsc->line_style.line.color = LV_COLOR_SILVER;//银色
	itfomt_spec_bsc->line_style.line.width = 1 ;
	itfomt_spec_bsc->line_style.text.font = &kcfont16_genp;
	itfomt_spec_bsc->line_style.text.color = LV_COLOR_WHITE;
	itfomt_spec_bsc->line_style.body.main_color = LV_COLOR_BLACK;
	itfomt_spec_bsc->line_style.body.grad_color = LV_COLOR_BLACK;

	/*表格中的refPort的风格--》划线的风格*/
	lv_style_copy(&itfomt_spec_bsc->Pline_style,&itfomt_spec_bsc->line_style);
	itfomt_spec_bsc->Pline_style.line.color = LV_COLOR_MAKE(0x00, 0xBF, 0xFF);//浅灰色

	/*菜单的标题的风格*/
	lv_style_copy(&itfomt_spec_bsc->menu_bck_style,&lv_style_plain);//菜单标题的风格
	itfomt_spec_bsc->menu_bck_style.text.font = LV_FONT_DEFAULT;
	itfomt_spec_bsc->menu_bck_style.text.color = LV_COLOR_WHITE;
	itfomt_spec_bsc->menu_bck_style.body.main_color = LV_COLOR_TEAL;
	itfomt_spec_bsc->menu_bck_style.body.grad_color = LV_COLOR_TEAL;
	itfomt_spec_bsc->menu_bck_style.text.letter_space = 2;
	itfomt_spec_bsc->menu_bck_style.text.line_space = 1;
	itfomt_spec_bsc->menu_bck_style.line.width = 1;
	itfomt_spec_bsc->menu_bck_style.body.empty = false;
	itfomt_spec_bsc->menu_bck_style.body.border.opa = LV_OPA_100;
	itfomt_spec_bsc->menu_bck_style.body.border.width = 0;
	itfomt_spec_bsc->menu_bck_style.body.padding.hor = 3;
	itfomt_spec_bsc->menu_bck_style.body.padding.ver = 2;
	itfomt_spec_bsc->menu_bck_style.body.radius = 1;
	/*菜单的内容的风格*/
	lv_style_copy(&itfomt_spec_bsc->menu_num_style,&lv_style_plain);
	itfomt_spec_bsc->menu_num_style.text.font = LV_FONT_DEFAULT;
	itfomt_spec_bsc->menu_num_style.text.color = LV_COLOR_WHITE;
	itfomt_spec_bsc->menu_num_style.body.main_color = LV_COLOR_BLACK;//LV_COLOR_BLUE;
	itfomt_spec_bsc->menu_num_style.body.grad_color = LV_COLOR_BLACK;


	/*菜单的内容的风格*/
	lv_style_copy(&itfomt_spec_bsc->mrk_chg_style,&itfomt_spec_bsc->menu_bck_style);
	itfomt_spec_bsc->mrk_chg_style.text.font = &kcfont24equaldgt;
	itfomt_spec_bsc->mrk_chg_style.text.color = LV_COLOR_BLACK;
	itfomt_spec_bsc->mrk_chg_style.body.main_color = LV_COLOR_WHITE;
	itfomt_spec_bsc->mrk_chg_style.body.grad_color = LV_COLOR_WHITE;
	itfomt_spec_bsc->mrk_chg_style.body.padding.hor = 1;
	itfomt_spec_bsc->mrk_chg_style.body.padding.ver = -2;


	/*菜单的内容的风格*/
	lv_style_copy(&itfomt_spec_bsc->chartStatus_style,&itfomt_spec_bsc->menu_bck_style);
	itfomt_spec_bsc->chartStatus_style.text.font = &lv_font_dejavu_40;
	itfomt_spec_bsc->chartStatus_style.text.color = LV_COLOR_WHITE;
	itfomt_spec_bsc->chartStatus_style.text.opa = LV_OPA_30;
//	itfomt_spec_bsc->chartStatus_style.body.main_color = LV_COLOR_WHITE;
//	itfomt_spec_bsc->chartStatus_style.body.grad_color = LV_COLOR_WHITE;
//	itfomt_spec_bsc->chartStatus_style.body.padding.hor = 1;
//	itfomt_spec_bsc->chartStatus_style.body.padding.ver = -2;

}
static void itfomtRefPort_display_refresh(void);
static void itfomtRefPort_display_init(void)
{
	static lv_point_t portA_line_points1[2] = {{0,30},{597,30}};//横
	static lv_point_t portA_line_points2[2] = {{0,30+179},{597,30+179}};//横
	static lv_point_t portA_line_points3[2] = {{0,30},{0,30+179}};//横
	static lv_point_t portA_line_points4[2] = {{597,30},{597,30+179}};

	static lv_point_t portB_line_points1[2] = {{0,30+179},{597,30+179}};//横
	static lv_point_t portB_line_points2[2] = {{0,30+358},{597,30+358}};//横
	static lv_point_t portB_line_points3[2] = {{0,30+179},{0,30+358}};//横
	static lv_point_t portB_line_points4[2] = {{597,30+179},{597,30+358}};//横

	int i = 0;

	for(i = 0;i < 4;i++)
	{
		itfomt_spec_bsc->bsc_RefPortDisA_obj[i] = lv_line_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建
		lv_line_set_style(itfomt_spec_bsc->bsc_RefPortDisA_obj[i] , &itfomt_spec_bsc->Pline_style);
		lv_obj_set_top(itfomt_spec_bsc->bsc_RefPortDisA_obj[i],true);
	}

	for(i = 0;i < 4;i++)
	{
		itfomt_spec_bsc->bsc_RefPortDisB_obj[i] = lv_line_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建
		lv_line_set_style(itfomt_spec_bsc->bsc_RefPortDisB_obj[i] , &itfomt_spec_bsc->Pline_style);
		lv_obj_set_top(itfomt_spec_bsc->bsc_RefPortDisB_obj[i],true);
	}

	lv_line_set_points(itfomt_spec_bsc->bsc_RefPortDisA_obj[0] ,portA_line_points1, 2);
	lv_line_set_points(itfomt_spec_bsc->bsc_RefPortDisA_obj[1] ,portA_line_points2, 2);
	lv_line_set_points(itfomt_spec_bsc->bsc_RefPortDisA_obj[2] ,portA_line_points3, 2);
	lv_line_set_points(itfomt_spec_bsc->bsc_RefPortDisA_obj[3] ,portA_line_points4, 2);

	lv_line_set_points(itfomt_spec_bsc->bsc_RefPortDisB_obj[0] ,portB_line_points1, 2);
	lv_line_set_points(itfomt_spec_bsc->bsc_RefPortDisB_obj[1] ,portB_line_points2, 2);
	lv_line_set_points(itfomt_spec_bsc->bsc_RefPortDisB_obj[2] ,portB_line_points3, 2);
	lv_line_set_points(itfomt_spec_bsc->bsc_RefPortDisB_obj[3] ,portB_line_points4, 2);
	itfomtRefPort_display_refresh();
}
/*
 * 创建多余的线条，因为创建表格后有些不足，需要部分线条掩盖
 */
static void itfomt_basic_crt_line(void)
{
	#define bck_line_base_x 0
	#define bck_line_base_y 30
	static lv_point_t bck_line_points1[2] = {{bck_line_base_x,bck_line_base_y},{bck_line_base_x+800,bck_line_base_y}};//横
	static lv_point_t bck_line_points2[2] = {{bck_line_base_x,bck_line_base_y+179},{bck_line_base_x+800,bck_line_base_y+179}};//横
	static lv_point_t bck_line_points3[2] = {{bck_line_base_x,bck_line_base_y+358},{bck_line_base_x+800,bck_line_base_y+358}};//横
	static lv_point_t bck_line_points4[2] = {{598,30},{598,386}};
	static lv_point_t bck_line_points6[2] = {{599,119},{800,119}};//横
	int i = 0;
	for(i = 0;i < 5;i++)
	{
		itfomt_spec_bsc->bsc_chart_obj_line[i] = lv_line_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建
		lv_line_set_style(itfomt_spec_bsc->bsc_chart_obj_line[i] , &itfomt_spec_bsc->line_style);
		lv_obj_set_top(itfomt_spec_bsc->bsc_chart_obj_line[i],true);
	}

	lv_line_set_points(itfomt_spec_bsc->bsc_chart_obj_line[0] ,bck_line_points1, 2);
	lv_line_set_points(itfomt_spec_bsc->bsc_chart_obj_line[1] ,bck_line_points2, 2);
	lv_line_set_points(itfomt_spec_bsc->bsc_chart_obj_line[2] ,bck_line_points3, 2);
	lv_line_set_points(itfomt_spec_bsc->bsc_chart_obj_line[3] ,bck_line_points4, 2);
	lv_line_set_points(itfomt_spec_bsc->bsc_chart_obj_line[4] ,bck_line_points6, 2);
	itfomtRefPort_display_init();
}

/**
 * @brief initial scale ruler
 * @param Ref:Reference level
 * @param dB_per_div: dB/div    1/2/5/10/20
 * 创建比例规则（初始化）
 */
static void itfomt_spec_init_scale(float RefA,float dB_per_divA,float RefB,float dB_per_divB)
{
	int i=0;
	float temp_i = RefA;
	for(i = 0; i < 7; i++ )
	{
		itfomt_spec_bsc->bsc_scale_lab[i] = lv_label_create(itfomt_spec_bsc->bsc_chart_obj,NULL);
		lv_obj_set_style(itfomt_spec_bsc->bsc_scale_lab[i], &itfomt_spec_bsc->line_style);
		lv_obj_set_top(itfomt_spec_bsc->bsc_scale_lab[i],true);

		temp_i = temp_i - dB_per_divA;
		snprintf(itfomt_spec_bsc->itfomt_spec_buf,ITFOMT_SPECBUFLEN,"%.1f",temp_i);
		lv_label_set_text(itfomt_spec_bsc->bsc_scale_lab[i],itfomt_spec_bsc->itfomt_spec_buf);
//		lv_label_set_body_draw(itfomt_spec_bsc->bsc_scale_lab[i],true);
	}

	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[0], 5, 15);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[1], 5, 38);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[2], 5, 60);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[3], 5, 83);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[4], 5, 105);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[5], 5, 128);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[6], 5, 149);
	lv_chart_get_div_obj(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_scale_lab);

	temp_i = RefB;
	for(i = 7; i < 14; i++ )
	{
		itfomt_spec_bsc->bsc_scale_lab[i] = lv_label_create(itfomt_spec_bsc->bsc_chart_obj2,NULL);
		lv_obj_set_style(itfomt_spec_bsc->bsc_scale_lab[i], &itfomt_spec_bsc->line_style);
		lv_obj_set_top(itfomt_spec_bsc->bsc_scale_lab[i],true);

		temp_i = temp_i - dB_per_divB;
		snprintf(itfomt_spec_bsc->itfomt_spec_buf,ITFOMT_SPECBUFLEN,"%.1f",temp_i);
		lv_label_set_text(itfomt_spec_bsc->bsc_scale_lab[i],itfomt_spec_bsc->itfomt_spec_buf);
//		lv_label_set_body_draw(itfomt_spec_bsc->bsc_scale_lab[i],true);
	}

	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[7], 5, 15);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[8], 5, 38);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[9], 5, 60);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[10], 5, 83);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[11], 5, 105);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[12], 5, 128);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[13], 5, 149);

	lv_chart_get_div_obj(itfomt_spec_bsc->bsc_chart_obj2,itfomt_spec_bsc->bsc_scale_lab + 7);
	lv_chart_set_range(itfomt_spec_bsc->bsc_chart_obj, (int16_t)(RefA - dB_per_divA*8 + 0.5), (int16_t)(RefA+0.5));
	lv_chart_set_range(itfomt_spec_bsc->bsc_chart_obj2, (int16_t)(RefB - dB_per_divB*8 + 0.5), (int16_t)(RefB+0.5));
}
/*
 * chan  通道
 * chan = 1 代表A通道  chan= 2 代表B通道
 * Ref = 当前参考电平
 * dB_per_div= 当前每隔多少DB
 * 改变比例规则，参考电平，可以分别修改两个通道
 */
static void itfomt_change_scale(uint8_t chan,float Ref,float dB_per_div)
{

	int i=0;
	float temp_i = Ref;
	if(chan == 1)
	{
		for(i = 0; i < 7; i++ )
		{
			temp_i = temp_i - dB_per_div;
			snprintf(itfomt_spec_bsc->itfomt_spec_buf,ITFOMT_SPECBUFLEN,"%.1f",temp_i);
			lv_label_set_text(itfomt_spec_bsc->bsc_scale_lab[i],itfomt_spec_bsc->itfomt_spec_buf);
		}

		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[0], 5, 15);
		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[1], 5, 38);
		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[2], 5, 60);
		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[3], 5, 83);
		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[4], 5, 105);
		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[5], 5, 128);
		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[6], 5, 149);
		lv_chart_get_div_obj(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_scale_lab);
		lv_chart_set_range(itfomt_spec_bsc->bsc_chart_obj, (int16_t)(Ref - dB_per_div*8 + 0.5), (int16_t)(Ref + 0.5));
	}
	else if(chan == 2)
	{
//		temp_i = Ref;
		for(i = 7; i < 14; i++ )
		{
			temp_i = temp_i - dB_per_div;
			snprintf(itfomt_spec_bsc->itfomt_spec_buf,ITFOMT_SPECBUFLEN,"%.1f",temp_i);
			lv_label_set_text(itfomt_spec_bsc->bsc_scale_lab[i],itfomt_spec_bsc->itfomt_spec_buf);
		}

		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[7], 5, 15);
		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[8], 5, 38);
		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[9], 5, 60);
		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[10], 5, 83);
		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[11], 5, 105);
		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[12], 5, 128);
		lv_obj_set_pos(itfomt_spec_bsc->bsc_scale_lab[13], 5, 149);
		lv_chart_get_div_obj(itfomt_spec_bsc->bsc_chart_obj2,itfomt_spec_bsc->bsc_scale_lab + 7);
		lv_chart_set_range(itfomt_spec_bsc->bsc_chart_obj2, (int16_t)(Ref - dB_per_div*8 + 0.5), (int16_t)(Ref + 0.5));
	}

}

/*
 *创建表格（初始化）两份表格（调用划线函数和比例函数）
 */
static void itfomt_init_chart_spec(void)
{
	/*创建表格1*/
	itfomt_spec_bsc->bsc_chart_obj = lv_chart_create(itfomt_init_str->app_itfomt_father_obj, NULL);
	lv_obj_set_size(itfomt_spec_bsc->bsc_chart_obj, ITFOMTDISLEN, 180);
	lv_obj_set_style(itfomt_spec_bsc->bsc_chart_obj, &itfomt_spec_bsc->chart_style);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_chart_obj,-1,30);
	lv_chart_set_range(itfomt_spec_bsc->bsc_chart_obj, -100, 100);
	lv_chart_set_div_line_count(itfomt_spec_bsc->bsc_chart_obj, 7, 9);
	lv_chart_set_point_count(itfomt_spec_bsc->bsc_chart_obj, ITFOMTDISLEN);//设置画线的点数
	lv_chart_set_series_width(itfomt_spec_bsc->bsc_chart_obj,1);//设置画线的宽度
	lv_chart_set_isNeed_label(itfomt_spec_bsc->bsc_chart_obj,true);
	/*创建表格2*/
	itfomt_spec_bsc->bsc_chart_obj2 = lv_chart_create(itfomt_init_str->app_itfomt_father_obj, NULL);
	lv_obj_set_size(itfomt_spec_bsc->bsc_chart_obj2, ITFOMTDISLEN, 180);
	lv_obj_set_style(itfomt_spec_bsc->bsc_chart_obj2, &itfomt_spec_bsc->chart_style);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_chart_obj2,-1,209);
	lv_chart_set_range(itfomt_spec_bsc->bsc_chart_obj2, -100, 100);
	lv_chart_set_div_line_count(itfomt_spec_bsc->bsc_chart_obj2, 7, 9);
    lv_chart_set_point_count(itfomt_spec_bsc->bsc_chart_obj2, ITFOMTDISLEN);//设置画线的点数
    lv_chart_set_series_width(itfomt_spec_bsc->bsc_chart_obj2,1);//设置画线的宽度
    lv_chart_set_isNeed_label(itfomt_spec_bsc->bsc_chart_obj2,true);
	/*创建多余的线条*/
	itfomt_basic_crt_line();
	itfomt_spec_init_scale(itfomtSaveValue.RefLevA_spec,itfomtSaveValue.RefA_scale_spec,
			itfomtSaveValue.RefLevB_spec,itfomtSaveValue.RefB_scale_spec);
}
/**
 * 函数名： FFTDisextration
 * 描述  : 从FFT 结果中抽取点送显示
 * 参数  ：trdata 抽取结果目标地址，保存抽取的点位置
 * 参数  : srdata FFT数据源地址
 * 参数  ： len FFT 结果长度
 * 参数  ： extp 要抽取的点的个数
 * 返回值： 抽取成功返回真否则返回假
 */
static bool FFTDisextration(int* trdata,float* srdata,int len,int extp)    //(__FFTData* Data,__strspeclineFIFO* spec,int extpoint)
{
	bool flag = true;
	if(0)
	{
		int firstnum = 0;
		int secnum = 0;
		float ExtractMax =  -2147483648;
		float dtest = 0;
		int offset = 0;
		int secpoint = len / extp;
		float dnum = (len % extp) / (float)(secpoint * extp);
		for(;firstnum < extp;firstnum++)
		{
			ExtractMax =  -2147483648;
			for(secnum = 0;secnum < secpoint;secnum++)
			{
				if(*(srdata + firstnum * secpoint + secnum + offset) > ExtractMax)
				{
					ExtractMax = *(srdata + firstnum * secpoint + secnum + offset);
					*(trdata + firstnum) =  firstnum * secpoint + secnum + offset;
				}
				dtest += dnum;
				if(dtest >= 1)
				{
					dtest--;
					offset++;
					if(*(srdata + firstnum * secpoint + secnum + offset) > ExtractMax)
					{
						ExtractMax = *(srdata + firstnum * secpoint + secnum + offset);
						*(trdata + firstnum) =  firstnum * secpoint + secnum + offset;
					}
				}
			}
		}
	}
	else
	{

	int firstnum = 0;
	int secnum;
	float ExtractMax =  -2147483648;
	float dtest = 0;
	if(trdata == NULL || srdata == NULL || extp == 0 || len == 0)
	{
		flag = false;
	}
	else
	{
		if(len > extp)
		{
			int offset = 0;
			int secpoint = len / extp;
			float dnum = (len % extp) / (float)(secpoint * extp);
			for(;firstnum < extp;firstnum++)
			{
				ExtractMax =  -2147483648;
				for(secnum = 0;secnum < secpoint;secnum++)
				{
					if(*(srdata + firstnum * secpoint + secnum + offset) > ExtractMax)
					{
						ExtractMax = *(srdata + firstnum * secpoint + secnum + offset);
						*(trdata + firstnum) =  firstnum * secpoint + secnum + offset;
					}
					dtest += dnum;
					if(dtest >= 1)
					{
						dtest--;
						offset++;
						if(*(srdata + firstnum * secpoint + secnum + offset) > ExtractMax)
						{
							ExtractMax = *(srdata + firstnum * secpoint + secnum + offset);
							*(trdata + firstnum) =  firstnum * secpoint + secnum + offset;
						}
					}
				}
			}
			return flag;
		}
		else
		{
			float dnum = 0;
			float step = (float)len / (float)extp;
			for(;firstnum < extp;firstnum++)
			{
				*(trdata + firstnum) = (int)dnum;
				dnum += step;
			}
		}
	}
	}
	return flag;
}
/*
 *根据当前地址映射访问映射中数组的值
 *bufptr -》地址映射表，存储数据的标号
 *len -》当前数据源的总长度
 *disdata -》目标数组，将获取到的值存入该数组
 *srcdata -》源数组，数据就是从该数组中获取
 */
static void itfomt_calculatebuf(int * bufptr,int len,float * disdata,float *srcdata)
{
	int i = 0;
	for (i =0;i < len;i ++)
	{
		*(disdata+i) = *(srcdata + bufptr[i]);
	}
}
/*
 *根据当前新数组中的位置，计算原始数组中的位置
 *now_point-》新数组中为绝对位置
 × bufptr-》地址映射表
 返回值：源是数组的位置
 */
static int itfomtCalSrcPoint(int now_point,int * bufptr)
{
	int src_point = bufptr[now_point];
	return  src_point;
}
/*
 * 根据参考端口，计算当前marker的原始位置
 *x->当前marker的标号
 */
static int itfomtCalSrcPoint_phase(uint8_t x)
{
	int point = 0;
	if(itfomtSaveValue.base_port == PORT2)// B
	{
		point = itfomtCalSrcPoint(itfomt_dis->mrk_xy[x].x,itfomt_spec_bsc->fftB_AbsPtr);
	}
	else//A
	{
		point = itfomtCalSrcPoint(itfomt_dis->mrk_xy[x].x,itfomt_spec_bsc->fftA_AbsPtr);
	}
	return point;
}
/*
 * 根据当前marker的标号,得到原始位置，从底层获取相位差和幅度差
 * 并计算相位差是否超出范围，并补偿相位差和幅度差（此函数在dis中调用，会一直刷新）
 *x->当前marker的标号
 */
void itfomtGetDifPhaseLev_param(uint8_t x)
{
	int point = 0;
	point = itfomtCalSrcPoint_phase(x);
	ift_itfomt_getDifPhaseLev(point,&itfomt_spec_bsc->GetDifPhaseLev);
	if(itfomt_dis->mrk_diffCpstPhase_flag[x] == true)
	{
		itfomt_dis->mrk_diffPhase[x] = itfomt_dis->mrk_diffCpstPhase[x] + itfomt_spec_bsc->GetDifPhaseLev.itfomtRelaPhase;
//		printf_str("mrk_diffPhase = %f;%f\n",itfomt_dis->mrk_diffCpstPhase[x],itfomt_spec_bsc->GetDifPhaseLev.itfomtRelaPhase);
		if(itfomt_dis->mrk_diffPhase[x] > 180)
		{
			itfomt_dis->mrk_diffPhase[x] = itfomt_dis->mrk_diffPhase[x] - 360;
		}
		else if(itfomt_dis->mrk_diffPhase[x] < -180)
		{
			itfomt_dis->mrk_diffPhase[x] = itfomt_dis->mrk_diffPhase[x] + 360;
		}
	}
	else
	{
		itfomt_dis->mrk_diffPhase[x] = itfomt_spec_bsc->GetDifPhaseLev.itfomtRelaPhase;
	}
	if(itfomt_dis->mrk_diffCpstLev_flag[x] == true)
	{
		itfomt_dis->mrk_diffLev[x] = itfomt_dis->mrk_diffCpstLev[x] + itfomt_spec_bsc->GetDifPhaseLev.itfomtRelaLevel;
	}
	else
	{
		itfomt_dis->mrk_diffLev[x] = itfomt_spec_bsc->GetDifPhaseLev.itfomtRelaLevel;
	}
}
/*
 * 根据中心和扫宽和地址映射表，计算处原始位置，并计算出当前位置的频率是多少
 *now_point-》当前Marker的位置
 */
static  int64_t itfomtCalNowFreq(double center,double span_t,int now_point,int * bufptr)
{
	int src_point = bufptr[now_point];
	int64_t now_freq = (int64_t)((center - span_t/2)*1e6 + (span_t / ITFOMT_GET_LEN) * 1e6 * src_point);
	return  now_freq;
}
/*
 * 根据参考端口获取当前marker的频率，写进buf中
 *
 */
 void itfomtCalNowFreqSet(int now_point)
 {
	if(itfomtSaveValue.base_port == PORT2)// B
	{
		itfomt_dis->mrk_xfreq[0][itfomt_dis->marker_cnt] = itfomtCalNowFreq(itfomtSaveValue.center_spec,itfomtRealSpan,
				now_point,itfomt_spec_bsc->fftB_AbsPtr);
		itfomt_dis->mrk_xfreq[1][itfomt_dis->marker_cnt] = itfomt_dis->mrk_xfreq[0][itfomt_dis->marker_cnt];
	}
	else//A
	{
		itfomt_dis->mrk_xfreq[0][itfomt_dis->marker_cnt] = itfomtCalNowFreq(itfomtSaveValue.center_spec,itfomtRealSpan,
				now_point,itfomt_spec_bsc->fftA_AbsPtr);
		itfomt_dis->mrk_xfreq[1][itfomt_dis->marker_cnt] = itfomt_dis->mrk_xfreq[0][itfomt_dis->marker_cnt];
	}
 }
 /*
  * 根据参考端口获取传递进来的marker的频率，写进buf中
  *
  */
static void itfomtCalFreqSet_refresh(uint8_t x)
 {
	if(itfomtSaveValue.base_port == PORT2)// B
	{
		itfomt_dis->mrk_xfreq[0][x] = itfomtCalNowFreq(itfomtSaveValue.center_spec,itfomtRealSpan,
				itfomt_dis->mrk_xy[x].x,itfomt_spec_bsc->fftB_AbsPtr);
		itfomt_dis->mrk_xfreq[1][x] = itfomt_dis->mrk_xfreq[0][x];
	}
	else//A
	{
		itfomt_dis->mrk_xfreq[0][x] = itfomtCalNowFreq(itfomtSaveValue.center_spec,itfomtRealSpan,
				itfomt_dis->mrk_xy[x].x,itfomt_spec_bsc->fftA_AbsPtr);
		itfomt_dis->mrk_xfreq[1][x] = itfomt_dis->mrk_xfreq[0][x];
	}
 }
/*
 * 第一次获取FFT数据，并创建线条，并更新至显示
 *
 */
static void itfomt_bsc_fft_value(void)
{


	for(uint16_t i = 0;i < ITFOMTDISLEN; i++)
	{
		itfomt_spec_bsc->fftA_AbsdataTemp[i] = -140;
		itfomt_spec_bsc->fftB_AbsdataTemp[i] = -140;
	}

	itfomt_spec_bsc->serObjA = lv_chart_add_series(itfomt_spec_bsc->bsc_chart_obj, LV_COLOR_YELLOW);
	itfomt_spec_bsc->serObjB = lv_chart_add_series(itfomt_spec_bsc->bsc_chart_obj2, LV_COLOR_CYAN);

	lv_chart_set_points_not_refresh(itfomt_spec_bsc->bsc_chart_obj, itfomt_spec_bsc->serObjA, itfomt_spec_bsc->fftA_AbsdataTemp);
	lv_chart_set_points_not_refresh(itfomt_spec_bsc->bsc_chart_obj2, itfomt_spec_bsc->serObjB, itfomt_spec_bsc->fftB_AbsdataTemp);
	lv_chart_refresh(itfomt_spec_bsc->bsc_chart_obj); /*Required after direct set*/
	lv_chart_refresh(itfomt_spec_bsc->bsc_chart_obj2); /*Required after direct set*/
}
/*
 * 更新trigger
 */
static void itfomt_bsc_trigger_refresh(void)
{
	int i = 0;
	/*********************通道A *********************/
	if(itfomtSaveValue.TrigA_flag == false)
	{
		if(itfomt_spec_bsc->TrigSerObjA != NULL)
		{
			itfomt_spec_bsc->TrigSerObjA = lv_chart_del_series(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->TrigSerObjA);
//			itfomt_spec_bsc->TrigSerObjA = NULL;
		}
	}
	else
	{
		if(itfomt_spec_bsc->TrigSerObjA == NULL)
		{
			itfomt_spec_bsc->TrigSerObjA = lv_chart_add_series(itfomt_spec_bsc->bsc_chart_obj, LV_COLOR_LIME);
		}
		for(i = 0; i < ITFOMTFFTBUF_LEN; i ++)
		{

			itfomt_spec_bsc->TrigA_data[i] = itfomtSaveValue.TrigA_spec;
		}
		lv_chart_set_points_not_refresh(itfomt_spec_bsc->bsc_chart_obj, itfomt_spec_bsc->TrigSerObjA, itfomt_spec_bsc->TrigA_data);
	}
	/*********************通道B *********************/
	if(itfomtSaveValue.TrigB_flag == false)
	{
		if(itfomt_spec_bsc->TrigSerObjB != NULL)
		{
			itfomt_spec_bsc->TrigSerObjB = lv_chart_del_series(itfomt_spec_bsc->bsc_chart_obj2,itfomt_spec_bsc->TrigSerObjB);
//			itfomt_spec_bsc->TrigSerObjB = NULL;
		}
	}
	else
	{
		if(itfomt_spec_bsc->TrigSerObjB == NULL)
		{
			itfomt_spec_bsc->TrigSerObjB = lv_chart_add_series(itfomt_spec_bsc->bsc_chart_obj2, LV_COLOR_LIME);
		}
		for(i = 0; i < ITFOMTFFTBUF_LEN; i ++)
		{

			itfomt_spec_bsc->TrigB_data[i] = itfomtSaveValue.TrigB_spec;
		}
		lv_chart_set_points_not_refresh(itfomt_spec_bsc->bsc_chart_obj2, itfomt_spec_bsc->TrigSerObjB, itfomt_spec_bsc->TrigB_data);
	}
	itf_itfomt_set_Trigger(itfomtSaveValue.TrigA_spec,itfomtSaveValue.TrigB_spec,
							itfomtSaveValue.TrigA_flag,itfomtSaveValue.TrigB_flag,1);
	lv_chart_refresh(itfomt_spec_bsc->bsc_chart_obj); /*Required after direct set*/
	lv_chart_refresh(itfomt_spec_bsc->bsc_chart_obj2); /*Required after direct set*/
}
/*
 * 更新当前Marker的幅度值，和显示
 *
 */
static void itfomt_bsc_freq_refresh(void)
{
	int i = 0;
	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			itfomtCalFreqSet_refresh(i);
			itfomt_dis->mrk_yamp[0][i] = *(itfomt_spec_bsc->fftA_AbsdataTemp + itfomt_dis->mrk_xy[i].x);
			itfomt_dis->mrk_yamp[1][i] = *(itfomt_spec_bsc->fftB_AbsdataTemp + itfomt_dis->mrk_xy[i].x);
		}
	}
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
}

void itfomt_spec_data_refresh(void)
{
	itfGetItfomtFFTdata(itfomt_spec_bsc->fftA_Absdata,itfomt_spec_bsc->fftB_Absdata,ITFOMT_GET_LEN);
	FFTDisextration(itfomt_spec_bsc->fftA_AbsPtr,itfomt_spec_bsc->fftA_Absdata,ITFOMT_GET_LEN,ITFOMTDISLEN);
	FFTDisextration(itfomt_spec_bsc->fftB_AbsPtr,itfomt_spec_bsc->fftB_Absdata,ITFOMT_GET_LEN,ITFOMTDISLEN);
	itfomt_calculatebuf(itfomt_spec_bsc->fftA_AbsPtr,ITFOMTDISLEN,itfomt_spec_bsc->fftA_AbsdataTemp_T,itfomt_spec_bsc->fftA_Absdata);
	itfomt_calculatebuf(itfomt_spec_bsc->fftB_AbsPtr,ITFOMTDISLEN,itfomt_spec_bsc->fftB_AbsdataTemp_T,itfomt_spec_bsc->fftB_Absdata);
}
/*
 * 更新FFT 数据，会在线程中一直调用
 */
static void itfomt_bsc_fft_refresh(void * param)
{
	memcpy(itfomt_spec_bsc->fftA_AbsdataTemp,itfomt_spec_bsc->fftA_AbsdataTemp_T,sizeof(float) * ITFOMTDISLEN);
	memcpy(itfomt_spec_bsc->fftB_AbsdataTemp,itfomt_spec_bsc->fftB_AbsdataTemp_T,sizeof(float) * ITFOMTDISLEN);
	lv_chart_set_points_not_refresh(itfomt_spec_bsc->bsc_chart_obj, itfomt_spec_bsc->serObjA, itfomt_spec_bsc->fftA_AbsdataTemp);
	lv_chart_set_points_not_refresh(itfomt_spec_bsc->bsc_chart_obj2, itfomt_spec_bsc->serObjB, itfomt_spec_bsc->fftB_AbsdataTemp);
	lv_chart_refresh(itfomt_spec_bsc->bsc_chart_obj); /*Required after direct set*/
	lv_chart_refresh(itfomt_spec_bsc->bsc_chart_obj2); /*Required after direct set*/
	itfomtMarkerAutoPeak();
	itfomt_bsc_freq_refresh();
}

extern int calculate_str(double str_data,uint8_t default_dec_len,char* strNum,char*strUnit,bool use_s);


/*
 *创建基本设置项，中心，扫宽，参考，等，基本对象
 */
static void itfomt_crt_status_top(void)
{
	char buf_num[100],buf_unit[100];
	memset(buf_num,0,sizeof(char)*100);
	memset(buf_unit,0,sizeof(char)*100);
	/******************参考电平************************/
	#define base_reflev_pos_x 4
	#define base_reflev_pos_y 3

	itfomt_spec_bsc->st_top_obj[0].obj_txt = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);
	lv_obj_set_pos(itfomt_spec_bsc->st_top_obj[0].obj_txt,base_reflev_pos_x,base_reflev_pos_y);
	lv_obj_set_style(itfomt_spec_bsc->st_top_obj[0].obj_txt,&itfomt_spec_bsc->menu_bck_style);
	lv_label_set_text(itfomt_spec_bsc->st_top_obj[0].obj_txt, itfomt_lang_RefA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_label_set_body_draw(itfomt_spec_bsc->st_top_obj[0].obj_txt,true);

	itfomt_spec_bsc->st_top_obj[0].num_txt = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_top_obj[0].num_txt,&itfomt_spec_bsc->menu_num_style);
	snprintf(itfomt_spec_bsc->itfomt_spec_buf,ITFOMT_SPECBUFLEN,"%.0f",itfomtSaveValue.RefLevA_spec);
	lv_label_set_text(itfomt_spec_bsc->st_top_obj[0].num_txt,itfomt_spec_bsc->itfomt_spec_buf);


	itfomt_spec_bsc->st_top_obj[0].obj_unit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_top_obj[0].obj_unit,&itfomt_spec_bsc->menu_num_style);
	lv_label_set_text(itfomt_spec_bsc->st_top_obj[0].obj_unit,"dBm");
	lv_obj_align(itfomt_spec_bsc->st_top_obj[0].num_txt,itfomt_spec_bsc->st_top_obj[0].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(itfomt_spec_bsc->st_top_obj[0].obj_unit,itfomt_spec_bsc->st_top_obj[0].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);

	/*******************分辨率带宽***********************/
	#define base_rbw_pos_x 260
	#define base_rbw_pos_y 3

	itfomt_spec_bsc->st_top_obj[1].obj_txt = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);
	lv_obj_set_pos(itfomt_spec_bsc->st_top_obj[1].obj_txt,base_rbw_pos_x,base_rbw_pos_y);
	lv_obj_set_style(itfomt_spec_bsc->st_top_obj[1].obj_txt,&itfomt_spec_bsc->menu_bck_style);
	lv_label_set_text(itfomt_spec_bsc->st_top_obj[1].obj_txt,itfomt_lang_RBW[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_label_set_body_draw(itfomt_spec_bsc->st_top_obj[1].obj_txt,true);
	//
	calculate_str(itfomtSaveValue.rbw_spec/1000.0,6,buf_num,buf_unit,false);

	itfomt_spec_bsc->st_top_obj[1].num_txt = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_top_obj[1].num_txt,&itfomt_spec_bsc->menu_num_style);
	lv_label_set_text(itfomt_spec_bsc->st_top_obj[1].num_txt,buf_num);
	lv_obj_align(itfomt_spec_bsc->st_top_obj[1].num_txt,itfomt_spec_bsc->st_top_obj[1].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
//
	itfomt_spec_bsc->st_top_obj[1].obj_unit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_top_obj[1].obj_unit,&itfomt_spec_bsc->menu_num_style);
	lv_label_set_text(itfomt_spec_bsc->st_top_obj[1].obj_unit,buf_unit);
	lv_obj_align(itfomt_spec_bsc->st_top_obj[1].obj_unit,itfomt_spec_bsc->st_top_obj[1].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);

	/*******************Trigger 触发电平***********************/
	#define base_trig_pos_x 450
	#define base_trig_pos_y 3

	itfomt_spec_bsc->st_top_obj[2].obj_txt = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);
	lv_obj_set_pos(itfomt_spec_bsc->st_top_obj[2].obj_txt,base_trig_pos_x,base_trig_pos_y);
	lv_obj_set_style(itfomt_spec_bsc->st_top_obj[2].obj_txt,&itfomt_spec_bsc->menu_bck_style);
	lv_label_set_text(itfomt_spec_bsc->st_top_obj[2].obj_txt,itfomt_lang_triA[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_label_set_body_draw(itfomt_spec_bsc->st_top_obj[2].obj_txt,true);

	itfomt_spec_bsc->st_top_obj[2].num_txt = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_top_obj[2].num_txt,&itfomt_spec_bsc->menu_num_style);
	lv_label_set_text(itfomt_spec_bsc->st_top_obj[2].num_txt,"OFF");
//
	itfomt_spec_bsc->st_top_obj[2].obj_unit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_top_obj[2].obj_unit,&itfomt_spec_bsc->menu_num_style);
	lv_label_set_text(itfomt_spec_bsc->st_top_obj[2].obj_unit,"dBm");
	lv_obj_align(itfomt_spec_bsc->st_top_obj[2].num_txt,itfomt_spec_bsc->st_top_obj[2].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(itfomt_spec_bsc->st_top_obj[2].obj_unit,itfomt_spec_bsc->st_top_obj[2].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);

	/**********************参考端口********************/
	itfomt_spec_bsc->bsc_bsPort_lab = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);
//	lv_obj_set_pos(itfomt_spec_bsc->bsc_bsPort_lab,685,5);
	lv_obj_set_style(itfomt_spec_bsc->bsc_bsPort_lab,&itfomt_spec_bsc->menu_num_style);
	if(itfomtSaveValue.base_port == PORT1)
		lv_label_set_text(itfomt_spec_bsc->bsc_bsPort_lab,itfomt_lang_RefPortA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	else if(itfomtSaveValue.base_port == PORT2)
		lv_label_set_text(itfomt_spec_bsc->bsc_bsPort_lab,itfomt_lang_RefPortB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	else
	{
		lv_label_set_text(itfomt_spec_bsc->bsc_bsPort_lab,itfomt_lang_RefPortA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
		itfomtSaveValue.base_port = PORT1;
	}
	lv_label_set_recolor(itfomt_spec_bsc->bsc_bsPort_lab, true);
	lv_obj_align(itfomt_spec_bsc->bsc_bsPort_lab,itfomt_init_str->app_itfomt_father_obj,LV_ALIGN_IN_TOP_RIGHT,-4,4);
	/******************中心************************/
	#define base_cent_pos_x 4
	#define base_cent_pos_y 4

	itfomt_spec_bsc->st_btm_obj[0].obj_txt = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[3],NULL);
	lv_obj_set_pos(itfomt_spec_bsc->st_btm_obj[0].obj_txt,base_cent_pos_x,base_cent_pos_y);
	lv_obj_set_style(itfomt_spec_bsc->st_btm_obj[0].obj_txt,&itfomt_spec_bsc->menu_bck_style);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[0].obj_txt,itfomt_lang_center[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_label_set_body_draw(itfomt_spec_bsc->st_btm_obj[0].obj_txt,true);

	calculate_str(itfomtSaveValue.center_spec,6,buf_num,buf_unit,true);

	itfomt_spec_bsc->st_btm_obj[0].num_txt = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[3],NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_btm_obj[0].num_txt,&itfomt_spec_bsc->menu_num_style);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[0].num_txt,buf_num);
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[0].num_txt,itfomt_spec_bsc->st_btm_obj[0].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);

	itfomt_spec_bsc->st_btm_obj[0].obj_unit = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[3],NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_btm_obj[0].obj_unit,&itfomt_spec_bsc->menu_num_style);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[0].obj_unit,buf_unit);
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[0].obj_unit,itfomt_spec_bsc->st_btm_obj[0].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);
	/******************扫宽************************/
	#define base_span_pos_x 760
	#define base_span_pos_y 4

	itfomt_spec_bsc->st_btm_obj[1].obj_txt = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[3],NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_btm_obj[1].obj_txt,&itfomt_spec_bsc->menu_bck_style);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[1].obj_txt,itfomt_lang_span[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_label_set_body_draw(itfomt_spec_bsc->st_btm_obj[1].obj_txt,true);

    calculate_str(itfomtSaveValue.span_spec,6,buf_num,buf_unit,true);

	itfomt_spec_bsc->st_btm_obj[1].num_txt = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[3],NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_btm_obj[1].num_txt,&itfomt_spec_bsc->menu_num_style);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[1].num_txt,buf_num);

	itfomt_spec_bsc->st_btm_obj[1].obj_unit = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[3],NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_btm_obj[1].obj_unit,&itfomt_spec_bsc->menu_num_style);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[1].obj_unit,buf_unit);
//	lv_obj_set_pos(itfomt_spec_bsc->st_btm_obj[1].obj_unit,base_span_pos_x,base_span_pos_y);
//	lv_obj_align(itfomt_spec_bsc->st_btm_obj[1].num_txt,itfomt_spec_bsc->st_btm_obj[1].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
//	lv_obj_align(itfomt_spec_bsc->st_btm_obj[1].obj_txt,itfomt_spec_bsc->st_btm_obj[1].num_txt,LV_ALIGN_OUT_LEFT_MID,-10,0);
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[1].obj_unit,itfomt_spec_bsc->bsc_massage_bck[3],LV_ALIGN_IN_RIGHT_MID,-4,1);
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[1].num_txt,itfomt_spec_bsc->st_btm_obj[1].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[1].obj_txt,itfomt_spec_bsc->st_btm_obj[1].num_txt,LV_ALIGN_OUT_LEFT_MID,-10,0);

	/******************ABLEN************************/
	#define base_ablen_pos_x 300
	#define base_ablen_pos_y 4

	itfomt_spec_bsc->st_btm_obj[2].obj_txt = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[3],NULL);
	lv_obj_set_pos(itfomt_spec_bsc->st_btm_obj[2].obj_txt,base_ablen_pos_x,base_ablen_pos_y);
	lv_obj_set_style(itfomt_spec_bsc->st_btm_obj[2].obj_txt,&itfomt_spec_bsc->menu_bck_style);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[2].obj_txt,itfomt_lang_ABlen[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_label_set_body_draw(itfomt_spec_bsc->st_btm_obj[2].obj_txt,true);


	itfomt_spec_bsc->st_btm_obj[2].num_txt = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[3],NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_btm_obj[2].num_txt,&itfomt_spec_bsc->menu_num_style);
	snprintf(buf_num,100,"%4.2f",itfomtSaveValue.ABlen_spec);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[2].num_txt,buf_num);

	itfomt_spec_bsc->st_btm_obj[2].obj_unit = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[3],NULL);
	lv_obj_set_style(itfomt_spec_bsc->st_btm_obj[2].obj_unit,&itfomt_spec_bsc->menu_num_style);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[2].obj_unit,"cm");
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[2].num_txt,itfomt_spec_bsc->st_btm_obj[2].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[2].obj_unit,itfomt_spec_bsc->st_btm_obj[2].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);
	ablen_hid_dis(true);//初始化后隐藏
}
/*
 * 显示或隐藏ABlen
 * hd ->true 隐藏
 * false->显示
 */
static void ablen_hid_dis(bool hd)
{
	lv_obj_set_hidden(itfomt_spec_bsc->st_btm_obj[2].obj_txt,hd);
	lv_obj_set_hidden(itfomt_spec_bsc->st_btm_obj[2].num_txt,hd);
	lv_obj_set_hidden(itfomt_spec_bsc->st_btm_obj[2].obj_unit,hd);
}
/*
 * 更新ABLEN的显示和对齐方式
 */
//static void itfomt_change_ablenBut(char*str)
//{
//	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[2].obj_txt,str);
//	lv_obj_align(itfomt_spec_bsc->st_btm_obj[2].num_bck,itfomt_spec_bsc->st_btm_obj[2].obj_txt,LV_ALIGN_OUT_RIGHT_MID,3,0);
//	lv_obj_align(itfomt_spec_bsc->st_btm_obj[2].num_txt,itfomt_spec_bsc->st_btm_obj[2].num_bck,LV_ALIGN_IN_LEFT_MID,0,2);
//	lv_obj_align(itfomt_spec_bsc->st_btm_obj[2].obj_unit,itfomt_spec_bsc->st_btm_obj[2].num_bck,LV_ALIGN_OUT_RIGHT_MID,2,2);
//}
/*
 * 更新REF的显示和对齐方式
 */
static void itfomt_change_reftop(char * str)
{
	lv_label_set_text(itfomt_spec_bsc->st_top_obj[0].obj_txt, str);
	lv_obj_align(itfomt_spec_bsc->st_top_obj[0].num_txt,itfomt_spec_bsc->st_top_obj[0].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(itfomt_spec_bsc->st_top_obj[0].obj_unit,itfomt_spec_bsc->st_top_obj[0].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);
}

/*
 * 更新trigger的显示和对齐方式
 */
static void change_trigger_spec(void)
{
	lv_obj_align(itfomt_spec_bsc->st_top_obj[2].num_txt,itfomt_spec_bsc->st_top_obj[2].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(itfomt_spec_bsc->st_top_obj[2].obj_unit,itfomt_spec_bsc->st_top_obj[2].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);
}
static void itfomt_change_triggertop(char * str)
{
	lv_label_set_text(itfomt_spec_bsc->st_top_obj[2].obj_txt, str);
	change_trigger_spec();
}
/*
 * 更新rbw
 */
static void itfomtRefreshRBW_dis(float old_rbw)
{
	if(old_rbw != itfomtSaveValue.rbw_spec)
	{
		char buf_num[100],buf_unit[100];
		calculate_str((double)itfomtSaveValue.rbw_spec/1000,6,buf_num,buf_unit,false);
		lv_label_set_text(itfomt_spec_bsc->st_top_obj[1].num_txt,buf_num);
		lv_obj_align(itfomt_spec_bsc->st_top_obj[1].num_txt,itfomt_spec_bsc->st_top_obj[1].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
		lv_label_set_text(itfomt_spec_bsc->st_top_obj[1].obj_unit,buf_unit);
		lv_obj_align(itfomt_spec_bsc->st_top_obj[1].obj_unit,itfomt_spec_bsc->st_top_obj[1].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);
	}
}
/*
 * 创建数字按键的对象，这里使用了这两种按键，所有创建两种，并创建显示幅度差和相位差的背景
 */
static void itfomt_init_other_spec(void)
{
	if(pubNumKey == NULL)
	{
		pubNumKey = (PubNumkey_t*)realloc(pubNumKey,sizeof(PubNumkey_t));
		memset(pubNumKey,0,sizeof(PubNumkey_t));
	}

	int i = 0;
	for(i = 0;i < 4;i++)
	{
		itfomt_spec_bsc->bsc_massage_bck[i] = lv_obj_create(itfomt_init_str->app_itfomt_father_obj,NULL);
		lv_obj_set_style(itfomt_spec_bsc->bsc_massage_bck[i] , &itfomt_spec_bsc->menu_num_style);
	}
	/* 相位差背景*/
	lv_obj_set_size(itfomt_spec_bsc->bsc_massage_bck[0] , 201, 87);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_massage_bck[0] ,599,32);
	/* 幅度差背景*/
	lv_obj_set_size(itfomt_spec_bsc->bsc_massage_bck[1] , 201, 89);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_massage_bck[1] ,599,120);
	/* 圆圈图像背景*/
	lv_obj_set_size(itfomt_spec_bsc->bsc_massage_bck[2] , 201, 177);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_massage_bck[2] ,599,210);
	/* 最下面控制栏背景，中心，扫宽*/
	lv_obj_set_size(itfomt_spec_bsc->bsc_massage_bck[3] , 800, 31);
	lv_obj_set_pos(itfomt_spec_bsc->bsc_massage_bck[3] ,0,389);
}
static void itfomt_basic_initChart_Status(void)
{
	itfomt_spec_bsc->bsc_chartAStatus_obj = lv_label_create(itfomt_spec_bsc->bsc_chart_obj,NULL);
	lv_obj_set_style(itfomt_spec_bsc->bsc_chartAStatus_obj,&itfomt_spec_bsc->chartStatus_style);
	lv_label_set_text(itfomt_spec_bsc->bsc_chartAStatus_obj,"P1");
	lv_obj_set_pos(itfomt_spec_bsc->bsc_chartAStatus_obj,50,0);

	itfomt_spec_bsc->bsc_chartBStatus_obj = lv_label_create(itfomt_spec_bsc->bsc_chart_obj2,NULL);
	lv_obj_set_style(itfomt_spec_bsc->bsc_chartBStatus_obj,&itfomt_spec_bsc->chartStatus_style);
	lv_label_set_text(itfomt_spec_bsc->bsc_chartBStatus_obj,"P2");
	lv_obj_set_pos(itfomt_spec_bsc->bsc_chartBStatus_obj,50,0);
}
/*
 *本界面的入口函数，初始化所有的接口函数
 */
void itfomt_basic_init_spec(void)
{
	if(itfomt_spec_bsc == NULL)
	itfomt_spec_bsc = (itfomt_spec_basic_t *)malloc(sizeof(itfomt_spec_basic_t));
	memset(itfomt_spec_bsc,0,sizeof(itfomt_spec_basic_t));
	itfomt_spec_bsc->RBW_manual = false;
	itfomt_spec_bsc->TrigSerObjA = NULL;
	itfomt_spec_bsc->TrigSerObjB = NULL;
	itfomt_spec_bsc->itfomtMarkerMenu_step = 0;
//	memset(itfomt_spec_bsc->TrigA_data,0,sizeof(float) * ITFOMTFFTBUF_LEN);
//	memset(itfomt_spec_bsc->TrigB_data,0,sizeof(float) * ITFOMTFFTBUF_LEN);
	itfomt_init_style_spec();

	itfomt_init_chart_spec();
	itfomt_init_other_spec();
	itfomt_crt_status_top();
	init_itfomt_dis();
	itfomt_bsc_fft_value();
//	itfomt_mx_enter_func(1,itfomt_spec_bsc->fftA_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj,
//												itfomt_spec_bsc->fftB_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj2,0);
	itfomt_marker_dis_init();
//	itfomtMainMenu.button1->background_color_index = 0;
	refreshRefPort();
//	itfomtCalSpan(3);//
	itf_refresh_main_param();
	itfomt_bsc_trigger_refresh();
	itfomt_basic_initChart_Status();

}
void run_stop_spec(void)
{
	void * param = NULL;
	itfomt_bsc_fft_refresh(param);
}
/*
 * 启动和停止函数。在外部被调用
 */
void run_stop_deal_spec(uint8_t menu)
{
	if(menu == 1)
	{
		itfomtTaskFlag_spec = true;
//		itfomt_spec_bsc->itfomt_crt_task=lv_task_create(itfomt_bsc_fft_refresh, 5, LV_TASK_PRIO_HIGH, NULL);
	}
	else if(menu == 0)
	{
		itfomtTaskFlag_spec = false;
//		lv_task_del(itfomt_spec_bsc->itfomt_crt_task);
	}
}
/*
 * 退出本界面的接口函数
 */
void itfomtexitBasic_spec(void)
{
	if(itfomtTaskFlag_spec == true)
	{
		itfomtTaskFlag_spec = false;
	}
	exit_itfomt_dis();
	free(itfomt_spec_bsc);
	itfomt_spec_bsc = NULL;
	pubFreedgtKey();
//	comFreedgtKey();

}



/**
 * @brief	search a maximum value on a array.
 * @param	x_array:array
 * @param	xdot:number of the point
 * @return	x_pos:the maximum position on array.
 */
static uint16_t itfomt_srh_maxamp(float * x_array,uint32_t xdot)
{
	uint32_t i;
	uint16_t x_pos = 0;
	float temp_max = x_array[0];

	for(i=1; i<xdot; i++)
	{
		if(x_array[i] > temp_max)
		{
			temp_max = x_array[i];
			x_pos = i;
		}
	}
	return (x_pos);
}
/*计算span 并更新显示参数
 * menu = 1 计算fullspan
 * menu = 2 计算center 是否超出正常范围，如果超出，则主动修改
 * menu = 3 计算span 是否超出正常范围，如果超出，则主动修改
 */
static void itfomtCalSpan(int menu)
{
//	if(itfomtSaveValue.center_spec < 0.0004)
//	{
//		itfomtSaveValue.center_spec = 0.0004;
//	}
	#define span_start_freq 0.0 //70MHz
	#define span_stop_freq itfomt_max_center //6G
	char buf_num[100];
	char buf_unit[100];
	memset(buf_num,0,sizeof(char)*100);
	memset(buf_unit,0,sizeof(char)*100);
	if(menu == 1)
	{
		itfomtSaveValue.span_spec = ITFOMT_SPAN_MAX;
//		if(itfomtSaveValue.center_spec - itfomtSaveValue.span_spec/2 <= span_start_freq)
//		{
//			itfomtSaveValue.span_spec = (itfomtSaveValue.center_spec - span_start_freq) * 2;
//		}
//		else if(itfomtSaveValue.center_spec  + itfomtSaveValue.span_spec/2 >= span_stop_freq)
//		{
//			itfomtSaveValue.span_spec = (span_stop_freq - itfomtSaveValue.center_spec) * 2;
//		}
	}
	else if(menu == 2)
	{
//		if(itfomtSaveValue.center_spec - itfomtSaveValue.span_spec/2 < span_start_freq)
//		{
//			itfomtSaveValue.span_spec = (itfomtSaveValue.center_spec - span_start_freq) * 2;
//		}
//		else if(itfomtSaveValue.center_spec  + itfomtSaveValue.span_spec/2 > span_stop_freq)
//		{
//			itfomtSaveValue.span_spec = (span_stop_freq - itfomtSaveValue.center_spec) * 2;
//		}
	}
	itf_refresh_main_param();//接口更新参数
	calculate_str(itfomtSaveValue.span_spec,6,buf_num,buf_unit,true);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[1].num_txt,buf_num);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[1].obj_unit,buf_unit);
//	lv_obj_align(itfomt_spec_bsc->st_btm_obj[1].num_txt,itfomt_spec_bsc->st_btm_obj[1].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
//	lv_obj_align(itfomt_spec_bsc->st_btm_obj[1].obj_txt,itfomt_spec_bsc->st_btm_obj[1].num_txt,LV_ALIGN_OUT_LEFT_MID,-10,0);
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[1].obj_unit,itfomt_spec_bsc->bsc_massage_bck[3],LV_ALIGN_IN_RIGHT_MID,-4,1);
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[1].num_txt,itfomt_spec_bsc->st_btm_obj[1].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[1].obj_txt,itfomt_spec_bsc->st_btm_obj[1].num_txt,LV_ALIGN_OUT_LEFT_MID,-10,0);
//	printf_str("span == %f,menu = %d\n",itfomtSaveValue.span_spec,menu);
}

static int itfomtGotoFun(void (*goto_fun)(uint8_t x,uint8_t style))
{
	int marker_cnt = 0;
	int i = 0,temp_i =0;
	for (i = 0; i <4;i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			marker_cnt++;
			temp_i = i;
		}
	}
	if(marker_cnt == 1)
	{
		goto_fun(temp_i,0);
		return 1;
	}
	else
	return 0;
}
/*
 * 计算满带宽
 */
static void itfomtCenterDgtKeyInit(uint8_t style);
static void itfomtSpanDgtKeyInit(uint8_t style);
static int itfomtFullSpan(void * param)
{
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	itfomtCalSpan(1);//计算fullspan
	itfomtSpanDgtKeyInit(1);
	return 0;
}

/******************数字按键中设置中心的确认函数****************************/
static void itfomtSetCenter(uint8_t style)
{
	itfomtSaveValue.center_spec = pubNumKey->set_value;
	itfomtSaveValue.center_step_spec = pubNumKey->set_step;
	itfomtSaveValue.freq_value = pubNumKey->set_value;
	itfomtSaveValue.freq_step = pubNumKey->set_step;
	if(style == 1)return;

	char buf_num[100],buf_unit[100];
	memset(buf_num,0,sizeof(char)*100);
	memset(buf_unit,0,sizeof(char)*100);
	calculate_str(itfomtSaveValue.center_spec,6,buf_num,buf_unit,true);
//	printf_str("buf_num = %s \n",buf_num);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[0].num_txt,buf_num);
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[0].num_txt,itfomt_spec_bsc->st_btm_obj[0].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[0].obj_unit,buf_unit);
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[0].obj_unit,itfomt_spec_bsc->st_btm_obj[0].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);

	itfomtCalSpan(2);//计算cent
	itfomt_bsc_freq_refresh();
//	if(style == 0)
	itfomtCenterDgtKeyInit(1);
}
/******************数字按键中设置扫宽的确认函数****************************/

static void itfomtSetSpan(uint8_t style)
{
	itfomtSaveValue.span_spec = pubNumKey->set_value;
	itfomtSaveValue.span_step_spec = pubNumKey->set_step;
	if(style == 1)return;
	itfomtCalSpan(2);//计算cent
	itfomt_bsc_freq_refresh();
//	if(style == 0)
	itfomtSpanDgtKeyInit(1);
}
/******************数字按键中设置REFA的确认函数****************************/
static void itfomtSetRefLevA(uint8_t style)
{
	itfomtSaveValue.RefLevA_spec = (float)pubNumKey->set_value;
	itfomtSaveValue.RefLevA_step_spec = (float)pubNumKey->set_step;
	itfomtSaveValue.ps_gain1 = (float)pubNumKey->set_value;
	itfomtSaveValue.ps_gain1_step = (float)pubNumKey->set_step;
	if(style == 1)return;
	itfomt_change_scale(1,(float)pubNumKey->set_value,itfomtSaveValue.RefA_scale_spec);
	itf_refresh_main_param();//更新参数
}
/******************数字按键中设置REFB的确认函数****************************/
static void itfomtSetRefLevB(uint8_t style )
{
	itfomtSaveValue.RefLevB_spec = (float)pubNumKey->set_value;
	itfomtSaveValue.RefLevB_step_spec = (float)pubNumKey->set_step;
	itfomtSaveValue.ps_gain2 = (float)pubNumKey->set_value;
	itfomtSaveValue.ps_gain2_step = (float)pubNumKey->set_step;
	if(style == 1)return;
	itfomt_change_scale(2,(float)pubNumKey->set_value,itfomtSaveValue.RefB_scale_spec);
	itf_refresh_main_param();//更新参数
}

static void centMenu_spec(void);
//static int itfomt_RefLev(void *param);
static int itfomtLevMenu2_spec_exit(void *param);
/******************数字按键中设置REFA REFB的退出函数****************************/
static void itfomtExitNumKeyBasicRefLev_spec(void)
{
	void * param = NULL;
	itfomtInitButton_spec();
	itfomtLevMenu2_spec_exit(param);
}
/******************数字按键中设置中心 扫宽的退出函数****************************/
static void itfomtExitNumKeyBasic_spec(void)
{
	itfomtInitButton_spec();
	centMenu_spec();
}
/******************数字按键中初始化按键-》中心****************************/
//extern float itfomt_max_center;
static void itfomtCenterDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 5;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 12;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = KC908FreqRange.RX_PORT12_MAXFREQ;
	pubNumKey->set_min_value = KC908FreqRange.RX_PORT12_MINFREQ;
	pubNumKey->set_step =itfomtSaveValue.center_step_spec;
	pubNumKey->set_value =itfomtSaveValue.center_spec;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasic_spec;
	pubNumKey->set_value_fun = itfomtSetCenter;
	pubNumKey->topObjBck = itfomt_spec_bsc->st_btm_obj[0].obj_txt;
	pubNumKey->numObj = itfomt_spec_bsc->st_btm_obj[0].num_txt;
	pubNumKey->unitObj = itfomt_spec_bsc->st_btm_obj[0].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &itfomt_spec_bsc->menu_bck_style;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 6;
	pubNumKey->enableDisStr = true;
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
/******************数字按键中初始化按键-》扫宽****************************/
static void itfomtSpanDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 2;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 9;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = ITFOMT_SPAN_MAX;
	pubNumKey->set_min_value = 0.0008;
	pubNumKey->set_step =itfomtSaveValue.span_step_spec;
	pubNumKey->set_value =itfomtSaveValue.span_spec;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasic_spec;
	pubNumKey->set_value_fun = itfomtSetSpan;
	pubNumKey->topObjBck = itfomt_spec_bsc->st_btm_obj[1].obj_txt;
	pubNumKey->numObj = itfomt_spec_bsc->st_btm_obj[1].num_txt;
	pubNumKey->unitObj = itfomt_spec_bsc->st_btm_obj[1].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &itfomt_spec_bsc->menu_bck_style;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 7;
	pubNumKey->fullSpan = itfomtFullSpan;
	pubNumKey->enableDisStr = true;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = itfomt_spec_bsc->bsc_massage_bck[3];
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
/******************数字按键中初始化按键-》REFA****************************/
static void itfomtRefLevADgtKeyInit(void *param)
{
	pubNumKey->data_accuracy.interger_long = 2;
	pubNumKey->data_accuracy.decimal_long = 1;
	pubNumKey->data_accuracy.bufsize_long = 4;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 20.0;
	pubNumKey->set_min_value = -140.0;
	pubNumKey->set_step =(double)itfomtSaveValue.RefLevA_step_spec;
	pubNumKey->set_value =(double)itfomtSaveValue.RefLevA_spec;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasicRefLev_spec;
	pubNumKey->set_value_fun = itfomtSetRefLevA;
	pubNumKey->topObjBck = itfomt_spec_bsc->st_top_obj[0].obj_txt;
	pubNumKey->numObj = itfomt_spec_bsc->st_top_obj[0].num_txt;
	pubNumKey->unitObj = itfomt_spec_bsc->st_top_obj[0].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &itfomt_spec_bsc->menu_bck_style;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 11;
	pubNumKey->enableDisStr = true;
	snprintf(pubNumKey->unit,20,"%s","dBm");
	pub_numkey_init();
}
/******************数字按键中初始化按键-》REFB****************************/
static void itfomtRefLevBDgtKeyInit(void *param)
{
	pubNumKey->data_accuracy.interger_long = 2;
	pubNumKey->data_accuracy.decimal_long = 1;
	pubNumKey->data_accuracy.bufsize_long = 4;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 20.0;
	pubNumKey->set_min_value = -140.0;
	pubNumKey->set_step =(double)itfomtSaveValue.RefLevB_step_spec;
	pubNumKey->set_value =(double)itfomtSaveValue.RefLevB_spec;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasicRefLev_spec;
	pubNumKey->set_value_fun = itfomtSetRefLevB;
	pubNumKey->topObjBck = itfomt_spec_bsc->st_top_obj[0].obj_txt;
	pubNumKey->numObj = itfomt_spec_bsc->st_top_obj[0].num_txt;
	pubNumKey->unitObj = itfomt_spec_bsc->st_top_obj[0].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &itfomt_spec_bsc->menu_bck_style;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 11;
	pubNumKey->enableDisStr = true;
	snprintf(pubNumKey->unit,20,"%s","dBm");
	pub_numkey_init();
}
/******************设置参考端口****************************/
static void refreshRefPort(void)
{
	if(itfomtSaveValue.base_port == PORT1)
	{
		lv_label_set_text(itfomt_spec_bsc->bsc_bsPort_lab,itfomt_lang_RefPortA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	}
	else
	{
		lv_label_set_text(itfomt_spec_bsc->bsc_bsPort_lab,itfomt_lang_RefPortB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	}
	lv_obj_align(itfomt_spec_bsc->bsc_bsPort_lab,itfomt_init_str->app_itfomt_father_obj,LV_ALIGN_IN_TOP_RIGHT,-4,4);
	itf_itfomt_RefPort(itfomtSaveValue.base_port);
//	itfomtRefPort_display_refresh();
}
///**********************参考端口A 即通道1************************/
//static int refPotrA(void * param)
//{
//	itfomtSaveValue.base_port = PORT1;
//	refresh_port_color();
//	lv_label_set_text(itfomt_spec_bsc->bsc_bsPort_lab,itfomt_lang_RefPortA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
//	itf_itfomt_RefPort(itfomtSaveValue.base_port);
//	return 0;
//}
///**********************参考端口B 即通道2************************/
//static int refPotrB(void * param)
//{
//	itfomtSaveValue.base_port = PORT2;
//	refresh_port_color();
//	lv_label_set_text(itfomt_spec_bsc->bsc_bsPort_lab,itfomt_lang_RefPortB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
//	itf_itfomt_RefPort(itfomtSaveValue.base_port);
//	return 0;
//}
static void itfomtRefPort_display_refresh(void)
{
	uint8_t i = 0;
	if(itfomtSaveValue.base_port == PORT1)
	{
		for(i = 0;i < 4;i++)
		{
			lv_obj_set_hidden(itfomt_spec_bsc->bsc_RefPortDisB_obj[i],true);
			lv_obj_set_hidden(itfomt_spec_bsc->bsc_RefPortDisA_obj[i],false);
		}

	}
	else
	{
		for(i = 0;i < 4;i++)
		{
			lv_obj_set_hidden(itfomt_spec_bsc->bsc_RefPortDisB_obj[i],false);
			lv_obj_set_hidden(itfomt_spec_bsc->bsc_RefPortDisA_obj[i],true);
		}
	}
}



int itfomtRefPortChg_Spec(void * param)
{
	if(itfomtSaveValue.base_port == PORT1)
	{
		itfomtSaveValue.base_port = PORT2;
//		refresh_port_color();
		lv_label_set_text(itfomt_spec_bsc->bsc_bsPort_lab,itfomt_lang_RefPortB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
		itf_itfomt_RefPort(itfomtSaveValue.base_port);
	}
	else if(itfomtSaveValue.base_port == PORT2)
	{
		itfomtSaveValue.base_port = PORT1;
//		refresh_port_color();
		lv_label_set_text(itfomt_spec_bsc->bsc_bsPort_lab,itfomt_lang_RefPortA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
		itf_itfomt_RefPort(itfomtSaveValue.base_port);
	}
	lv_obj_align(itfomt_spec_bsc->bsc_bsPort_lab,itfomt_init_str->app_itfomt_father_obj,LV_ALIGN_IN_TOP_RIGHT,-4,4);
	itfomtRefPort_display_refresh();
	return 0;
}
/***********************按键***********************/
/**********************设置端口的按键函数************************/
int itfomtRefPortMenu5_spec(void * param)
{
	itfomtRefPortChg_Spec(param);
//	refresh_port_color();
//	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtBackMainBtn);
//	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_gain_port1[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],refPotrA);
//	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_gain_port2[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],refPotrB);
//	itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
//	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
/*
 * 更新自动相位补偿，（获取当前相位差，直接设定为当前相位补偿值）
 */
static void refreshAutoCalMrkPhase(uint8_t x,uint8_t style)
{
	char str_mrk_amp[8];
	itfomt_dis->mrk_diffCpstPhase_flag[x] = true;
	int point = itfomtCalSrcPoint_phase(x);
	ift_itfomt_getDifPhaseLev(point,&itfomt_spec_bsc->GetDifPhaseLev);
	itfomt_dis->mrk_diffCpstPhase[x] = - itfomt_spec_bsc->GetDifPhaseLev.itfomtRelaPhase;
	snprintf(str_mrk_amp,8,"%3.2f",itfomt_dis->mrk_diffCpstPhase[x]);
	lv_label_set_text(itfomt_dis->specMrkDifPhaseCNum[x], str_mrk_amp);
	lv_obj_align(itfomt_dis->specMrkDifPhaseCNum[x],itfomt_dis->specMrkDifPhaseCNumBck[x],LV_ALIGN_IN_RIGHT_MID,0,0);
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
}
static int itfomtPhaseAutoCalM1(void * param)
{
	refreshAutoCalMrkPhase(0,0);
	return 0;
}
static int itfomtPhaseAutoCalM2(void * param)
{
	refreshAutoCalMrkPhase(1,0);
	return 0;
}
static int itfomtPhaseAutoCalM3(void * param)
{
	refreshAutoCalMrkPhase(2,0);
	return 0;
}
static int itfomtPhaseAutoCalM4(void * param)
{
	refreshAutoCalMrkPhase(3,0);
	return 0;
}
/*
 * 自动校零相位补偿的按键函数，这里需要判断有哪些marker打开了
 */

static int itfomtPhaseAutoCal(void * param)
{
	if(itfomtGotoFun(refreshAutoCalMrkPhase) == 1)
	{
		return 0;
	}
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtPhaseMenu2_spec);
	if(itfomt_dis->mrk_onoff[0] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"M1",itfomtPhaseAutoCalM1);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[1] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"M2",itfomtPhaseAutoCalM2);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[2] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"M3",itfomtPhaseAutoCalM3);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[3] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"M4",itfomtPhaseAutoCalM4);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	}

	return 0;
}
/*****************相位补偿 补偿开关*****************************/

static void refreshSwitchCalMrkPhase(uint8_t x,uint8_t style)
{
	if(itfomt_dis->mrk_diffCpstPhase_flag[x] == true)
	{
		itfomt_dis->mrk_diffCpstPhase_flag[x] = false;
		lv_label_set_text(itfomt_dis->specMrkDifPhaseCNum[x], "OFF");
		lv_obj_align(itfomt_dis->specMrkDifPhaseCNum[x],itfomt_dis->specMrkDifPhaseCNumBck[x],LV_ALIGN_IN_RIGHT_MID,0,0);
	}
	else
	{
		itfomt_dis->mrk_diffCpstPhase_flag[x] = true;
		char str_mrk_amp[8];
		snprintf(str_mrk_amp,8,"%3.2f",itfomt_dis->mrk_diffCpstPhase[x]);
		lv_label_set_text(itfomt_dis->specMrkDifPhaseCNum[x], str_mrk_amp);
		lv_obj_align(itfomt_dis->specMrkDifPhaseCNum[x],itfomt_dis->specMrkDifPhaseCNumBck[x],LV_ALIGN_IN_RIGHT_MID,0,0);
	}
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
}
static int itfomtPhaseSwitchCalM1(void * param)
{
	refreshSwitchCalMrkPhase(0,0);
	return 0;
}
static int itfomtPhaseSwitchCalM2(void * param)
{
	refreshSwitchCalMrkPhase(1,0);
	return 0;
}
static int itfomtPhaseSwitchCalM3(void * param)
{
	refreshSwitchCalMrkPhase(2,0);
	return 0;
}
static int itfomtPhaseSwitchCalM4(void * param)
{
	refreshSwitchCalMrkPhase(3,0);
	return 0;
}
static int itfomtPhaseSwitchCal(void * param)
{
	if(itfomtGotoFun(refreshSwitchCalMrkPhase) == 1)
	{
		return 0;
	}
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtPhaseMenu2_spec);
	if(itfomt_dis->mrk_onoff[0] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"M1",itfomtPhaseSwitchCalM1);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[1] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"M2",itfomtPhaseSwitchCalM2);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[2] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"M3",itfomtPhaseSwitchCalM3);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[3] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"M4",itfomtPhaseSwitchCalM4);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	}
	return 0;
}
/*********************手动补偿，更新按键，调用数字按键接口*************************/
static uint8_t now_x = 0;
static int itfomtPhaseManualCal(void * param);
static void itfomtCpstPhaseDgtKeyInit(uint8_t x,uint8_t style);
static void exitCpstPhaseDgtKey(void)
{
	void * param = NULL;
	itfomtInitButton_spec();
	int marker_cnt =0;
	int i = 0;
	for (i = 0; i <4;i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			marker_cnt++;
		}
	}
	if(marker_cnt == 1)
	{
		itfomtPhaseMenu2_spec(param);
		return;
	}
	itfomtPhaseManualCal(param);
}
static void setCpstPhaseDgtKey(uint8_t style)
{
	itfomt_dis->mrk_diffCpstPhase[now_x] = (float)pubNumKey->set_value;
	itfomt_dis->mrk_diffCpstPhase_step[now_x] = (float)pubNumKey->set_step;
	if(style == 1)return;
//	lv_obj_set_pos(itfomt_dis->specMrkDifPhaseCNum[now_x],2,0);
	lv_obj_align(itfomt_dis->specMrkDifPhaseCNum[now_x],itfomt_dis->specMrkDifPhaseCNumBck[now_x],LV_ALIGN_IN_RIGHT_MID,0,0);
	lv_obj_set_style(itfomt_dis->specMrkDifPhaseCNum[now_x], &itfomt_dis->style_MxLabPhase_t[now_x]);
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
//	itfomtCpstPhaseDgtKeyInit(now_x,1);

}
static void itfomtCpstPhaseDgtKeyInit(uint8_t x,uint8_t style)
{
	now_x = x;
	itfomt_dis->mrk_diffCpstPhase_flag[x] = true;
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 2;
	pubNumKey->data_accuracy.bufsize_long = 6;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 180;
	pubNumKey->set_min_value = -180;
	pubNumKey->set_step =(double)itfomt_dis->mrk_diffCpstPhase_step[x];
	pubNumKey->set_value =(double)itfomt_dis->mrk_diffCpstPhase[x];
	pubNumKey->exit_refresh_button = exitCpstPhaseDgtKey;
	pubNumKey->set_value_fun = setCpstPhaseDgtKey;
	pubNumKey->topObjBck = NULL;
	pubNumKey->numObj = itfomt_dis->specMrkDifPhaseCNum[x];
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &itfomt_spec_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu = &itfomtMainMenu;
	pubNumKey->align_style = 31;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = itfomt_dis->specMrkDifPhaseCNumBck[x];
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
static int itfomtPhaseManualCalM1(void * param)
{
	itfomtCpstPhaseDgtKeyInit(0,0);
	return 0;
}
static int itfomtPhaseManualCalM2(void * param)
{
	itfomtCpstPhaseDgtKeyInit(1,0);
	return 0;
}
static int itfomtPhaseManualCalM3(void * param)
{
	itfomtCpstPhaseDgtKeyInit(2,0);
	return 0;
}
static int itfomtPhaseManualCalM4(void * param)
{
	itfomtCpstPhaseDgtKeyInit(3,0);
	return 0;
}
//extern void itfomt_ClearDgtBut(void);
static int itfomtPhaseManualCal(void * param)
{
//	pubNumKey_enter_exit();
//	itfomt_ClearDgtBut();
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtPhaseMenu2_spec);
	if(itfomt_dis->mrk_onoff[0] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"M1",itfomtPhaseManualCalM1);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[1] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"M2",itfomtPhaseManualCalM2);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[2] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"M3",itfomtPhaseManualCalM3);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[3] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"M4",itfomtPhaseManualCalM4);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	}
	return 0;
}
static int itfomtPhaseManualCal_all(void * param)
{
	if(itfomtGotoFun(itfomtCpstPhaseDgtKeyInit) == 1)
	{
		return 0;
	}
	itfomtPhaseManualCal(param);
	return 0;
}
int itfomtPhaseMenu2_spec(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCalMenu2_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_menuAutoCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtPhaseAutoCal);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_menuManualCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtPhaseManualCal_all);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_menuCalSwitch[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtPhaseSwitchCal);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}

/**********************marker 寻找最大值************************/



static int itfomt_marker_max(void * param)
{
	itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] = OFF0;
	if(itfomtSaveValue.base_port == PORT1)//A
		itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = itfomt_srh_maxamp(itfomt_spec_bsc->fftA_AbsdataTemp,ITFOMTDISLEN);
	else if(itfomtSaveValue.base_port == PORT2)
		itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = itfomt_srh_maxamp(itfomt_spec_bsc->fftB_AbsdataTemp,ITFOMTDISLEN);
	else
		itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = 0;
	itfomtSaveValue.mrk_x[itfomt_dis->marker_cnt] = itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x;
	itfomtCalNowFreqSet(itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_dis->mrk_yamp[0][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftA_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_dis->mrk_yamp[1][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftB_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
	return 0;
}
/*********************marker寻找中心点*************************/
static int itfomt_marker_cent(void * param)
{
	itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] = OFF0;
	itfomtMainMenu.button2->background_color_index = 0;
	itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = 300;
	itfomtSaveValue.mrk_x[itfomt_dis->marker_cnt] = itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x;
	itfomtCalNowFreqSet(itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_dis->mrk_yamp[0][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftA_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_dis->mrk_yamp[1][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftB_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
	return 0;
}
/*********************marker寻找下一个峰值*************************/
static int itfomt_marker_nextmax(void * param)
{
	itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] = OFF0;
	if(itfomtSaveValue.base_port == PORT1)//A
		itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = itfomt_search_next_maxamp(itfomt_spec_bsc->fftA_AbsdataTemp
					,itfomt_dis->mrk_yamp[0][itfomt_dis->marker_cnt],2);
	else if(itfomtSaveValue.base_port == PORT2)
		itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x =itfomt_search_next_maxamp(itfomt_spec_bsc->fftB_AbsdataTemp
				    ,itfomt_dis->mrk_yamp[1][itfomt_dis->marker_cnt],2);
	else
		itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = 0;
	itfomtSaveValue.mrk_x[itfomt_dis->marker_cnt] = itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x;
	itfomtCalNowFreqSet(itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_dis->mrk_yamp[0][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftA_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_dis->mrk_yamp[1][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftB_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);

	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
	return 0;
}

static void itfomtMarkerAutoPeak(void)
{
	int i = 0;
	int cnt_mrk = 0;
	for(i = 0; i <4;i++)
	{
		if(itfomt_dis->mrkAutoOnOff[i] == ON1)
		{
//
			if(itfomtSaveValue.base_port == PORT1)//A
				itfomt_dis->mrk_xy[i].x = itfomt_search_Auto_maxamp(itfomt_spec_bsc->fftA_AbsdataTemp
							,0,cnt_mrk);//第三种模式
			else if(itfomtSaveValue.base_port == PORT2)
				itfomt_dis->mrk_xy[i].x =itfomt_search_Auto_maxamp(itfomt_spec_bsc->fftB_AbsdataTemp
							,0,cnt_mrk);
			else
				itfomt_dis->mrk_xy[i].x = 0;
			itfomtSaveValue.mrk_x[i] = itfomt_dis->mrk_xy[i].x;
			cnt_mrk++;
			if(cnt_mrk >=4)cnt_mrk = 0;
//			printf_str("itfomt_dis->mrk_xy[i].x = %d\n",itfomt_dis->mrk_xy[i].x);
		}
	}
}
static int itfomt_marker_more(void * param);
static void itfomtMrkDgtSet(void);
static void itfomtMarkerMenuButton(void);
/********************关掉当前marker（处于第-页marker）**************************/
static int itfomtCloseCurrentMarker1(void * param)
{
	if(itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] == ON1)
	{
		itfomt_dis->mrk_on_list[itfomt_dis->marker_cnt] = -1;
		if(itfomt_dis->mark_on_cnt > 0)
			itfomt_dis->mark_on_cnt = itfomt_dis->mark_on_cnt - 1;
		else
		{
			itfomt_dis->mark_on_cnt = 0;
		}
	}

	itfomt_on_off_current_mrk(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2,0);
	itfomtMarkerMenu3_spec(param);
	 itfomtMrkDgtSet();
	 if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == OFF0)
	 {
		 itfomtInitButton();
		 itfomtMarkerMenuButton();
	 }
	 itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
	return 0;
}
/********************关掉当前marker（处于第二页marker）**************************/
static int itfomtCloseCurrentMarker2(void * param)
{
	if(itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] == ON1)
	{
		itfomt_dis->mrk_on_list[itfomt_dis->marker_cnt] = -1;
		if(itfomt_dis->mark_on_cnt > 0)
		itfomt_dis->mark_on_cnt = itfomt_dis->mark_on_cnt - 1;
		else
		{
			itfomt_dis->mark_on_cnt = 0;
		}
	}
	itfomt_on_off_current_mrk(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2,1);
	itfomt_marker_more(param);


	 itfomtMrkDgtSet();
	 if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == OFF0)
	 {
		 itfomtInitButton();
		 itfomtMarkerMenuButton();
	 }
	 itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
	return 0;
}
static void itfomt_cal_markermenu(uint8_t marker_num,uint8_t page);
/********************当前marker功能更多的退出**************************/
static int itfomtMarkerMoreExit(void * param)
{
	itfomtMainMenu.button2->background_color_index = 0;
	if(itfomt_dis->marker_cnt < 2)
	{
		itfomt_cal_markermenu(itfomt_dis->marker_cnt+1,0);
	}
	else
	{
		itfomt_cal_markermenu(itfomt_dis->marker_cnt+1,1);
	}
	return 0;
}
////int mark_on_cnt = 0;
//static int itfomtcalon_list(int list)
//{
//	int i = 0;
//	int cnt = 0;
//	for (i = 0;i <4;i ++)
//	{
//		if(list == itfomt_dis->mrk_on_list[itfomt_dis->marker_cnt])
//		{
//			cnt = i;
//			break;
//		}
//
//	}
//	for(i = 0; i < 4-cnt; i ++)
//	{
//		itfomt_dis->mrk_on_list[cnt + i] = itfomt_dis->mrk_on_list[cnt + i + 1];
//	}
////	printf_str("mrk1 = %d;mrk2=%d",itfomt_dis->mrk_on_list[0],itfomt_dis->mrk_on_list[1]);
////	printf_str("mrk3 = %d;mrk4=%d",itfomt_dis->mrk_on_list[2],itfomt_dis->mrk_on_list[3]);
//	return 0;
//}
static int itfomtMarkerAutoMax(void * param)
{
	if(itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] == ON1)
	{
		itfomtMainMenu.button2->background_color_index = 0;
		if(itfomt_dis->mark_on_cnt > 0)
		itfomt_dis->mark_on_cnt = itfomt_dis->mark_on_cnt - 1;
		else
		{
			itfomt_dis->mark_on_cnt = 0;
		}
//		itfomtcalon_list(itfomt_dis->marker_cnt);
		itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] = OFF0;
		itfomt_dis->mrk_on_list[itfomt_dis->marker_cnt] = -1;//0代表关闭
		itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
	}
	else
	{
		itfomtMainMenu.button2->background_color_index = 4;
		if(itfomt_dis->mark_on_cnt < 4)
		itfomt_dis->mark_on_cnt = itfomt_dis->mark_on_cnt + 1;
		else
		{
			itfomt_dis->mark_on_cnt = 4;
		}
		itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] = ON1;
		itfomt_dis->mrk_on_list[itfomt_dis->mark_on_cnt - 1] = itfomt_dis->marker_cnt;
		itfomtMarkerAutoPeak();
		itfomt_bsc_freq_refresh();
	}
	return 0;
}
/********************当前marker功能更多**************************/
static int itfomtMarkerMore(void * param)
{
	if(itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] == ON1)
	{
		itfomtMainMenu.button2->background_color_index = 4;
	}
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtMarkerMoreExit);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_markerCenter[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_marker_cent);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_AutoPeak[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtMarkerAutoMax);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,NULL_LAN[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],NULL);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
/********************当前marker功能菜单，区分第一页marker和第二页marker
 * marker_num 1 2 3 4
 * page 0 1
 * **************************/
static void itfomt_cal_markermenu(uint8_t marker_num,uint8_t page)
{
	if(itfomt_dis->mrk_onoff[marker_num-1] == ON1)
	{
		itfomt_dis->marker_cnt = marker_num-1;
		itfomtMainMenu.button1->background_color_index = 0;
		itfomtMainMenu.button2->background_color_index = 0;
		itfomtMainMenu.button4->background_color_index = 0;
		if(page)
			itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_marker_more);
		else
			itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtMarkerMenu3_spec);
		itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_markerMax[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_marker_max);
		itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_markerNextMax[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_marker_nextmax);
		itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_markerOther[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtMarkerMore);
		if(page)
			itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_markeroff[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],
					itfomtCloseCurrentMarker2);
		else
			itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_markeroff[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCloseCurrentMarker1);
		itfomt_move_mrkx_arrow_lab();

	}
	else
	{

		itfomt_mx_enter_func(marker_num,itfomt_spec_bsc->fftA_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj,
										itfomt_spec_bsc->fftB_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj2,page,true);
	}

	if(itfomt_dis->edit_mrk_flag[itfomt_dis->marker_cnt] ==  false)
	{
		pubNumKey_enter_exit();
		itfomtMrkDgtSet();
	}

	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
}

static void itfomt_marker_dis_init(void)
{
	int i = 0;
	bool on_flag = false;
	for(i = 0;i<4;i++)
	{
		if(itfomtSaveValue.mrk_OnOff_flag[i] == 1)
		{
//			printf_str("090\r\n");
			itfomt_mx_enter_func(i+1,itfomt_spec_bsc->fftA_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj,
											itfomt_spec_bsc->fftB_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj2,0,false);
			itfomtReturnButtonColor();

			itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] = OFF0;
			itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = itfomtSaveValue.mrk_x[i];
			itfomtCalNowFreqSet(itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
			itfomt_dis->mrk_yamp[0][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftA_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
			itfomt_dis->mrk_yamp[1][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftB_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
			itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
			on_flag = true;
		}
	}
	if(on_flag ==  false)
	{
	  itfomt_mx_enter_func(1,itfomt_spec_bsc->fftA_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj,
													itfomt_spec_bsc->fftB_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj2,0,true);
	  itfomtReturnButtonColor();
	}
}

static int itfomt_marker1(void*param)
{
	itfomt_cal_markermenu(1,0);
	return 0;
}

static int itfomt_marker2(void*param)
{
	itfomt_cal_markermenu(2,0);
	return 0;
}
static int itfomt_marker3(void*param)
{
	itfomt_cal_markermenu(3,1);
	return 0;
}

static int itfomt_marker4(void*param)
{
	itfomt_cal_markermenu(4,1);
	return 0;
}
/********************关掉所有Marker**************************/
static int itfomt_marker_closeAll(void * param)
{
	pubNumKey_enter_exit();
	itfomt_spec_mrk_alloff_func(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
	itfomtInitButton();
	itfomtMarkerMenuButton();
	return 0;
}
/********************退出marker的界面**************************/
static int itfomt_marker_back(void* param)
{
	itfomt_spec_bsc->itfomtMarkerMenu_step = 0;
	itfomtMainMenu.button1->background_color_index = 0;
	itfomtMainMenu.button2->background_color_index = 0;
	itfomtBackMainBtn(param);
	return 0;
}
extern void itfomt_mrk_delta(float *arrayA,lv_obj_t*chartA,float *arrayB,lv_obj_t*chartB,uint8_t page);
//itfomt_mx_enter_func(i+1,itfomt_spec_bsc->fftA_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj,
//								itfomt_spec_bsc->fftB_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj2,0,false);
static int itfmotMrkDelta0(void * param)
{
	itfomt_mrk_delta(itfomt_spec_bsc->fftA_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj,
											itfomt_spec_bsc->fftB_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj2,0);
	return 0;
}
static void itfomtMarker_deltaMenuButColor(void)
{
	itfomtReturnButtonColor();
	switch(itfomtSaveValue.mrk_delta_ref)
	{
		case 1:{
				itfomtMainMenu.button1->background_color_index = 4;
					break;
			   }
		case 2:{
			    itfomtMainMenu.button2->background_color_index = 4;
					break;
				}
		case 3:{
				itfomtMainMenu.button3->background_color_index = 4;
					break;
				}
		case 4:{
				itfomtMainMenu.button4->background_color_index = 4;
					break;
				}
		default:{break;}
	}
}
static int itfomt_marker_deltaRefM1(void * param)
{
	if(itfomtSaveValue.mrk_delta_ref != 1)
	{
		itfomtSaveValue.mrk_delta_ref = 1;

	}
	else
	{
		itfomtSaveValue.mrk_delta_ref = 0;

	}
	itfmotMrkDelta0(param);
	itfomtMarker_deltaMenuButColor();
	return 0;
}

static int itfomt_marker_deltaRefM2(void * param)
{
	if(itfomtSaveValue.mrk_delta_ref != 2)
	{
		itfomtSaveValue.mrk_delta_ref = 2;

	}
	else
	{
		itfomtSaveValue.mrk_delta_ref = 0;

	}
	itfmotMrkDelta0(param);
	itfomtMarker_deltaMenuButColor();
	return 0;
}

static int itfomt_marker_deltaRefM3(void * param)
{
	if(itfomtSaveValue.mrk_delta_ref != 3)
	{
		itfomtSaveValue.mrk_delta_ref = 3;

	}
	else
	{
		itfomtSaveValue.mrk_delta_ref = 0;

	}
	itfmotMrkDelta0(param);
	itfomtMarker_deltaMenuButColor();
	return 0;
}
static int itfomt_marker_deltaRefM4(void * param)
{
	if(itfomtSaveValue.mrk_delta_ref != 4)
	{
		itfomtSaveValue.mrk_delta_ref = 4;

	}
	else
	{
		itfomtSaveValue.mrk_delta_ref = 0;

	}
	itfmotMrkDelta0(param);
	itfomtMarker_deltaMenuButColor();
	return 0;
}
static int itfomt_marker_deltaMenu0(void * param)
{
	itfomtMarker_deltaMenuButColor();
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtMarkerMenu3_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,"REF M1",itfomt_marker_deltaRefM1);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,"REF M2",itfomt_marker_deltaRefM2);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"REF M3",itfomt_marker_deltaRefM3);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"REF M4",itfomt_marker_deltaRefM4);
	return 0;
}
//static int itfmotMrkDelta1(void * param)
//{
//	itfomt_mrk_delta(itfomt_spec_bsc->fftA_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj,
//											itfomt_spec_bsc->fftB_AbsdataTemp,itfomt_spec_bsc->bsc_chart_obj2,1);
//	return 0;
//}
/********************marker的第二页界面的按键**************************/
static int itfomt_marker_more(void * param)
{
	itfomt_spec_bsc->itfomtMarkerMenu_step = 2;
	uint8_t i;
	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			switch(i)
			{
				case 2:	itfomtMainMenu.button1->background_color_index = 3;	break;
				case 3:	itfomtMainMenu.button2->background_color_index = 3;	break;
				default:break;
			}
			if(i == itfomt_dis->marker_cnt)
			{
				switch(i)
				{
					case 2:	itfomtMainMenu.button1->background_color_index = 4;	break;
					case 3:	itfomtMainMenu.button2->background_color_index = 4;	break;
					default:break;
				}
			}
		}
		else
		{
			switch(i)
			{
				case 2:	itfomtMainMenu.button1->background_color_index = 0;	break;
				case 3:	itfomtMainMenu.button2->background_color_index = 0;	break;
				default:break;
			}
		}
	}
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtMarkerMenu3_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_marker3[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_marker3);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_marker4[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_marker4);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_markerCloseAll[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_marker_closeAll);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
//	int i_o = 0;
	return 0;
}

static void itfomtMarkerMenuButton(void)
{
	itfomt_spec_bsc->itfomtMarkerMenu_step = 1;
		uint8_t i;
		for(i=0; i<4; i++)
		{
			if(itfomt_dis->mrk_onoff[i] == ON1)
			{
				switch(i)
				{
					case 0:	itfomtMainMenu.button1->background_color_index = 3;	break;
					case 1:	itfomtMainMenu.button2->background_color_index = 3;	break;
					default:break;
				}
				if(i == itfomt_dis->marker_cnt)
				{
					switch(i)
					{
						case 0:	itfomtMainMenu.button1->background_color_index = 4;	break;
						case 1:	itfomtMainMenu.button2->background_color_index = 4;	break;
						default:break;
					}
				}
			}
			else
			{
				switch(i)
				{
					case 0:	itfomtMainMenu.button1->background_color_index = 0;	break;
					case 1:	itfomtMainMenu.button2->background_color_index = 0;	break;
					default:break;
				}
			}
		}
		itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_marker_back);
		itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_marker1[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_marker1);
		itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_marker2[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_marker2);
		itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_moreMarker[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_marker_more);
		itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_delta[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_marker_deltaMenu0);

}
/********************进入marker的界面**************************/
int itfomtMarkerMenu3_spec(void * param)
{
	itfomtReturnButtonColor();
	itfomtMarkerMenuButton();
	if(itfomt_dis->edit_mrk_flag[itfomt_dis->marker_cnt] ==  false)
	{
		pubNumKey_enter_exit();
		itfomtMrkDgtSet();
	}
	return 0;
}

/******************数字按键中设置扫宽的确认函数****************************/
/*
 * 根据中心和扫宽和地址映射表,计算处原始位置,并计算出当前位置的频率是多少
 *now_point-》当前Marker的位置
 */
static int16_t itfomtCalNowFreq_x(double center,double span_t,double now_freq)
{

	int64_t freq = (int64_t)(now_freq* 1e6);
	int16_t n = 0;
	int16_t x = 0;
	if(freq <= itfomtCalNowFreq(
			itfomtSaveValue.center_spec,
			itfomtRealSpan,
			0,itfomt_spec_bsc->fftA_AbsPtr))
	{
//		printf_str("0freq = %ld;",freq);
		x = 0;
	}
	else if(freq >= itfomtCalNowFreq(
			itfomtSaveValue.center_spec,
			itfomtRealSpan,
			 ITFOMTDISLEN - 1,itfomt_spec_bsc->fftA_AbsPtr))
	{
//		printf_str("1freq = %ld;",freq);
       x = ITFOMTDISLEN - 1;
	}
	else
	{
//		printf_str("2freq = %ld;",freq);
		n = (int16_t)((now_freq - (center - span_t/2))/span_t*ITFOMTDISLEN);
//		printf_str("n = %d;",n);
		uint32_t delta1,delta2,delta3;
				delta1 = freq - itfomtCalNowFreq(
						itfomtSaveValue.center_spec,
						itfomtRealSpan,
						 n - 1,itfomt_spec_bsc->fftA_AbsPtr);

				if(freq > itfomtCalNowFreq(
						itfomtSaveValue.center_spec,
						itfomtRealSpan,
						 n,itfomt_spec_bsc->fftA_AbsPtr))
				{
					delta2 = freq - itfomtCalNowFreq(
							itfomtSaveValue.center_spec,
							itfomtRealSpan,
							 n,itfomt_spec_bsc->fftA_AbsPtr);
				}
				else
				{
					delta2 = itfomtCalNowFreq(
							itfomtSaveValue.center_spec,
							itfomtRealSpan,
							 n,itfomt_spec_bsc->fftA_AbsPtr) - freq;
				}

				delta3 = itfomtCalNowFreq(
						itfomtSaveValue.center_spec,
						itfomtRealSpan,
						 n+1,itfomt_spec_bsc->fftA_AbsPtr) - freq;

				if(delta1 < delta2)
				{
					if(delta1 < delta3)
					{
						x = n-1;
					}
					else
					{
						x = n+1;
					}
				}
				else
				{
					if(delta2 < delta3)
					{
						x = n;
					}
					else
					{
						x = n+1;
					}
				}
	}
//	printf_str("xxxx= %d\r\n",x);
	return x;
}
void itfomt_mrkx_freq_set(double freq)
{
	itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = itfomtCalNowFreq_x(itfomtSaveValue.center_spec,
			itfomtRealSpan,freq);

	itfomtSaveValue.mrk_x[itfomt_dis->marker_cnt] = itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x;
	itfomtCalNowFreqSet(itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_dis->mrk_yamp[0][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftA_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
}
static void itfomtSetMkr(uint8_t style )
{
//	appitfomtSaveValue[appitfomt_base_chan].span = pubNumKey->set_value;
//	appitfomtSaveValue[appitfomt_base_chan].span_step = pubNumKey->set_step;
	if(style == 1)return;
//	itfomtCalSpan(2);//计算cent
//	itfomtbsc_freq_refresh(appitfomtSaveValue[appitfomt_base_chan].style);

	if(itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] == ON1)
	{
		if(itfomt_dis->mark_on_cnt > 0)
			itfomt_dis->mark_on_cnt = itfomt_dis->mark_on_cnt - 1;
		else
		{
			itfomt_dis->mark_on_cnt = 0;
		}
		itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] = OFF0;
		itfomt_dis->mrk_on_list[itfomt_dis->marker_cnt] = -1;//0代表关闭
	}

	itfomt_mrkx_freq_set(pubNumKey->set_value);
	itfomtMrkDgtSet();
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
}
/******************数字按键中设置中心 扫宽的退出函数****************************/
extern void itfomt_mrk_taStyle_return(uint8_t style);
extern void itfomtInitButton_AddSub(void);
static void itfomtExitNumKeyMrk(void)
{
	if(itfomt_dis->edit_mrk_flag[itfomt_dis->marker_cnt] == false)
	{
		itfomt_mrk_taStyle_return(0);
	}
	else
	{
		itfomt_mrk_taStyle_return(0);
		itfomtInitButton();
		itfomtMarkerMenu3_spec(NULL);
		itfomtInitButton_AddSub();
		itfomt_dis->edit_mrk_flag[itfomt_dis->marker_cnt] = false;
	}
}
static void add_mrk_set_refresh(void)
{
	if(itfomt_dis->edit_mrk_flag[itfomt_dis->marker_cnt] == true)
	{
		pubNumKey_enter_exit();
		itfomtMrkDgtSet();
	}
}

extern void itfomt_Mrk_MHz_set(void);
void itfomt_SetMrk_other(void)
{
	itfomt_dis->edit_mrk_flag[itfomt_dis->marker_cnt] = true;
	itfomt_Mrk_MHz_set();
}
//extern float itfomt_max_center;
static void itfomtMrkDgtSet(void)
{
	if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == ON1)
	{
		pubNumKey->data_accuracy.interger_long = 5;
		pubNumKey->data_accuracy.decimal_long = 6;
		pubNumKey->data_accuracy.bufsize_long = 12;
		pubNumKey->data_redefine_uint = true;
		pubNumKey->data_symbol =false;
		pubNumKey->set_max_value = KC908FreqRange.RX_PORT12_MAXFREQ;
		pubNumKey->set_min_value = KC908FreqRange.RX_PORT12_MINFREQ;
		pubNumKey->set_step = 0;
		pubNumKey->set_value = itfomt_dis->mrk_xfreq[0][itfomt_dis->marker_cnt];
		pubNumKey->exit_refresh_button = itfomtExitNumKeyMrk;
		pubNumKey->set_value_fun = itfomtSetMkr;
		pubNumKey->dgt_other_set = itfomt_SetMrk_other;
		pubNumKey->topObjBck = itfomt_dis->spec_mrkx_lab[0][itfomt_dis->marker_cnt];
		pubNumKey->numObj = itfomt_dis->ta_mrkx[0][itfomt_dis->marker_cnt];
		pubNumKey->unitObj = NULL;
		pubNumKey->font = &kcfont24equaldgt;
		pubNumKey->now_num_style = &itfomt_spec_bsc->mrk_chg_style;
		pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
		pubNumKey->pubdgtbtn = &itfomtDgtBtn;
		pubNumKey->pubMainMenu =&itfomtMainMenu;
		pubNumKey->align_style = 15;
		pubNumKey->enableDisStr = false;
		other_pubnumkey_enterinit();
		itfomt_mrk_taStyle_return(0);
		itfomtInitButton_AddSub();
	}
}




/********************轨迹**************************/
//static int itfomtTraceMenu4_spec(void * param)
//{
////	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtBackMainBtn);
////	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_menuAutoCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],NULL);
////	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_menuManualCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],NULL);
////	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_menuCalSwitch[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],NULL);
////	itfomtModifybutton(&itfomtMainMenuVFO.key5,"--",NULL);
//	return 0;
//}
/********************设置中心的入口函数（数字按键），先退出当前设置，再进入中心设置**************************/
static int itfomtCentSpec(void * param)
{
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	itfomtCenterDgtKeyInit(0);
	return 0;
}
/********************设置扫宽的入口函数（数字按键），先退出当前设置，再进入扫宽设置**************************/
static int itfomtSpanSpec(void * param)
{
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	itfomtSpanDgtKeyInit(0);
	return 0;
}
void itfomt_get_span_fun(void)
{
	itfomtSpanSpec(NULL);
}
/********************设置中心的返回函数，因为设置中心时候有可能没有先进入设置界面**************************/
int itfomtMenuExitBtn(void *param)
{
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	itfomtBackMainBtn(param);
	itfomt_spec_bsc->EnterCent_flag = false;
	return 0;
}
static int itfomtRBWMenu_spec(void * param);
static int itfomtModuMenu_graphic_spec(void * param);
static void centMenu_spec(void)
{
	itfomtMainMenu.button1->background_color_index = 0;
	itfomtMainMenu.button2->background_color_index = 0;
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtMenuExitBtn);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_center[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCentSpec);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_span[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtSpanSpec);
//	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_fullspan[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtFullSpan);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_rbw[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtRBWMenu_spec);
//	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_Graphic[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtModuMenu_graphic_spec);
}
/********************设置中心的进入函数，但是不进入设置界面**************************/

int itfomtCentMenu_spec(void *param)
{
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	itfomtCenterDgtKeyInit(0);
	centMenu_spec();
	return 0;
}
/***************************rbw*********************************************/
static void itfomtRbwManualDgtKeyInit(uint8_t style);
static int itfomtRbwAuto(void * param)
{
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	itfomt_spec_bsc->RBW_manual = false;
	itfomtMainMenu.button1->background_color_index = 4;
	itfomtMainMenu.button2->background_color_index = 0;
	itf_refresh_main_param();
	return 0;
}
static int itfomtRBWMenu_spec(void * param);
static void itfomtRBWMenu_Real_spec(uint8_t style);
static void itfomtExitNumKeyrbw_spec(void)
{
	itfomtInitButton_spec();
//	void * param = NULL;
//	itfomtRBWMenu_spec(param);
	itfomtRBWMenu_Real_spec(1);
}
static void itfomtSetRbw(uint8_t style)
{
	itfomtSaveValue.rbw_spec = (float)pubNumKey->set_value * 1000.0;
	itfomtSaveValue.rbw_step_spec = (float)pubNumKey->set_step * 1000.0;
	if(style == 1)return;
	itf_refresh_main_param();
//	if(style == 0)
	itfomtRbwManualDgtKeyInit(1);
//	lv_label_set_body_draw(itfomt_spec_bsc->st_top_obj[1].num_txt,false);
}
static void itfomtRbwManualDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 8;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 10.0;
	pubNumKey->set_min_value = 0.000001;
	pubNumKey->set_step =(double)itfomtSaveValue.rbw_step_spec/1000.0;
	pubNumKey->set_value =(double)itfomtSaveValue.rbw_spec/1000.0;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyrbw_spec;
	pubNumKey->set_value_fun = itfomtSetRbw;
	pubNumKey->topObjBck = itfomt_spec_bsc->st_top_obj[1].obj_txt;
	pubNumKey->numObj = itfomt_spec_bsc->st_top_obj[1].num_txt;
	pubNumKey->unitObj = itfomt_spec_bsc->st_top_obj[1].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &itfomt_spec_bsc->menu_bck_style;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style =12;
	pubNumKey->enableDisStr = true;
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
static int itfomtRbwManual(void * param)
{
	itfomt_spec_bsc->RBW_manual = true;
	itfomtMainMenu.button1->background_color_index = 0;
	itfomtMainMenu.button2->background_color_index = 0;
	itfomtRbwManualDgtKeyInit(0);
	return 0;
}
static void itfomtRBWMenu_Real_spec(uint8_t style)
{
	if(style == 0)
	{
		pubNumKey_enter_exit();
//		comNumKey_enter_exit(NULL);
	}
	if(itfomt_spec_bsc->RBW_manual == false)
	{
		itfomtMainMenu.button1->background_color_index = 4;
		itfomtMainMenu.button2->background_color_index = 0;
	}
	else
	{
		itfomtMainMenu.button1->background_color_index = 0;
		itfomtMainMenu.button2->background_color_index = 4;
		itfomtRbwManualDgtKeyInit(1);
	}
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCentMenu_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_autorbw[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtRbwAuto);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_manualrbw[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtRbwManual);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,NULL_LAN[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],NULL);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
}
static int itfomtRBWMenu_spec(void * param)
{
	itfomtRBWMenu_Real_spec(0);

	return 0;
}
static void refresh_grpha_pd(bool hi_dis)
{
	int i = 0;
	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			lv_obj_set_hidden(itfomt_dis->itfomtdir_line_mirror[i],hi_dis);
		}
	}
}
static int itfomtModuMenu_graphic_spec(void * param);
static void itfomtExitNumKeyABlen_spec(void)
{
	itfomtInitButton_spec();
	void * param = NULL;
	itfomtModuMenu_graphic_spec(param);
}
static void itfomtSetABlen(uint8_t style )
{
	itfomtSaveValue.ABlen_spec = (float)pubNumKey->set_value;
	itfomtSaveValue.ABlen_step_spec = (float)pubNumKey->set_step;
	if(style == 1)return;
	lv_label_set_text(itfomt_spec_bsc->st_btm_obj[2].obj_unit,"cm");
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[2].num_txt,itfomt_spec_bsc->st_btm_obj[2].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(itfomt_spec_bsc->st_btm_obj[2].obj_unit,itfomt_spec_bsc->st_btm_obj[2].num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
}
static void itfomtABlenDgtKeyInit(void)
{
	pubNumKey->data_accuracy.interger_long = 4;
	pubNumKey->data_accuracy.decimal_long = 2;
	pubNumKey->data_accuracy.bufsize_long = 7;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 1000.0;
	pubNumKey->set_min_value = 0.01;
	pubNumKey->set_step =(double)itfomtSaveValue.ABlen_step_spec;
	pubNumKey->set_value =(double)itfomtSaveValue.ABlen_spec;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyABlen_spec;
	pubNumKey->set_value_fun = itfomtSetABlen;
	pubNumKey->topObjBck = itfomt_spec_bsc->st_btm_obj[2].obj_txt;
	pubNumKey->numObj = itfomt_spec_bsc->st_btm_obj[2].num_txt;
	pubNumKey->unitObj = itfomt_spec_bsc->st_btm_obj[2].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &itfomt_spec_bsc->menu_bck_style;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 11;
	pubNumKey->enableDisStr = true;
	snprintf(pubNumKey->unit,20,"%s","cm");
	pub_numkey_init();
}
static void itfomtModuGraphicBuColorRefresh(void)
{

	if(itfomt_dis->dir_flag == false)
	{
		itfomtMainMenu.button1->background_color_index = 4;
		itfomtMainMenu.button2->background_color_index = 0;
	}
	else
	{
		itfomtMainMenu.button1->background_color_index = 0;
		itfomtMainMenu.button2->background_color_index = 4;
	}
}
static int itfomtPhase_graphic_spec(void * param)
{
	itfomt_dis->dir_flag = false;
	refresh_grpha_pd(true);
	ablen_hid_dis(true);
	itfomtModuGraphicBuColorRefresh();
	return 0;
}

static int itfomtdir_graphic_spec(void * param)
{
	itfomt_dis->dir_flag = true;
	refresh_grpha_pd(false);
	ablen_hid_dis(false);
	itfomtABlenDgtKeyInit();
	itfomtReturnButtonColor();
	return 0;
}

static int itfomtModuMenu_graphic_spec(void * param)
{
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	itfomtModuGraphicBuColorRefresh();
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCentMenu_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_menuPhase[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtPhase_graphic_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_dir[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtdir_graphic_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
int itfomtModuMenu_Exit(void * param)
{
	itfomt_spec_bsc->EnterModu_flag = false;
	itfomtBackMainBtn(param);
	return 0;
}
/********************Modu的界面**************************/
int itfomtModuMenu_spec(void *param)
{
//	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
//	itfomtMainMenu.button1->background_color_index = 0;
//	itfomtMainMenu.button2->background_color_index = 0;
//	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtModuMenu_Exit);
//	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_rbw[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtRBWMenu_spec);
//	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_Graphic[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtModuMenu_graphic_spec);
//	itfomtModifybutton(&itfomtMainMenuVFO.key3,NULL_LAN[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],NULL);
//	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
/********************设置RefA入口函数（数字按键），先退出当前设置，再进入RefA设置**************************/
static int itfomt_RefLevA(void * param)
{
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	itfomt_change_reftop(itfomt_lang_RefA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	itfomtRefLevADgtKeyInit(param);
	return 0;
}
/********************设置RefB入口函数（数字按键），先退出当前设置，再进入RefB设置**************************/
static int itfomt_RefLevB(void * param)
{
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	itfomt_change_reftop(itfomt_lang_RefB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	itfomtRefLevBDgtKeyInit(param);
	return 0;
}
///********************设置REF的菜单入口**************************/
//static int itfomt_RefLev(void *param)
//{
//	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevMenu_spec);
//	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_RefA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_RefLevA);
//	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_RefB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_RefLevB);
//	itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
//	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
//	return 0;
//}
static int itfomtLevMenu2_spec(void * param);
/*
 * 参考前面设置相位的备注，内容基本相同
 */
static void refreshAutoCalMrkLev(uint8_t x,uint8_t style)
{
	char str_mrk_amp[8];
	itfomt_dis->mrk_diffCpstLev_flag[x] = true;
	int point = itfomtCalSrcPoint_phase(x);
	ift_itfomt_getDifPhaseLev(point,&itfomt_spec_bsc->GetDifPhaseLev);
	itfomt_dis->mrk_diffCpstLev[x] = - itfomt_spec_bsc->GetDifPhaseLev.itfomtRelaLevel;
	snprintf(str_mrk_amp,8,"%3.2f",itfomt_dis->mrk_diffCpstLev[x]);
	lv_label_set_text(itfomt_dis->specMrkDifLevCNum[x], str_mrk_amp);
	lv_obj_align(itfomt_dis->specMrkDifLevCNum[x],itfomt_dis->specMrkDifLevCNumBck[x],LV_ALIGN_IN_RIGHT_MID,0,0);
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
}
static int itfomtLevAutoCalM1(void * param)
{
	refreshAutoCalMrkLev(0,0);
	return 0;
}
static int itfomtLevAutoCalM2(void * param)
{
	refreshAutoCalMrkLev(1,0);
	return 0;
}
static int itfomtLevAutoCalM3(void * param)
{
	refreshAutoCalMrkLev(2,0);
	return 0;
}
static int itfomtLevAutoCalM4(void * param)
{
	refreshAutoCalMrkLev(3,0);
	return 0;
}
static int itfomtLevAutoCal(void * param)
{
	if(itfomtGotoFun(refreshAutoCalMrkLev) == 1)
	{
		return 0;
	}
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevMenu2_spec);
	if(itfomt_dis->mrk_onoff[0] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"M1",itfomtLevAutoCalM1);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[1] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"M2",itfomtLevAutoCalM2);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[2] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"M3",itfomtLevAutoCalM3);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[3] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"M4",itfomtLevAutoCalM4);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	}
	return 0;
}
/*
 * 参考前面设置相位的备注，内容基本相同
 */
static void refreshSwitchCalMrkLev(uint8_t x,uint8_t style)
{
	if(itfomt_dis->mrk_diffCpstLev_flag[x] == true)
	{
		itfomt_dis->mrk_diffCpstLev_flag[x] = false;
		lv_label_set_text(itfomt_dis->specMrkDifLevCNum[x], "OFF");
		lv_obj_align(itfomt_dis->specMrkDifLevCNum[x],itfomt_dis->specMrkDifLevCNumBck[x],LV_ALIGN_IN_RIGHT_MID,0,0);
	}
	else
	{
		itfomt_dis->mrk_diffCpstLev_flag[x] = true;
		char str_mrk_amp[8];
		snprintf(str_mrk_amp,8,"%3.2f",itfomt_dis->mrk_diffCpstLev[x]);
		lv_label_set_text(itfomt_dis->specMrkDifLevCNum[x], str_mrk_amp);
		lv_obj_align(itfomt_dis->specMrkDifLevCNum[x],itfomt_dis->specMrkDifLevCNumBck[x],LV_ALIGN_IN_RIGHT_MID,0,0);
	}
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
}
static int itfomtLevSwitchCalM1(void * param)
{
	refreshSwitchCalMrkLev(0,0);
	return 0;
}
static int itfomtLevSwitchCalM2(void * param)
{
	refreshSwitchCalMrkLev(1,0);
	return 0;
}
static int itfomtLevSwitchCalM3(void * param)
{
	refreshSwitchCalMrkLev(2,0);
	return 0;
}
static int itfomtLevSwitchCalM4(void * param)
{
	refreshSwitchCalMrkLev(3,0);
	return 0;
}
static int itfomtLevSwitchCal(void * param)
{
	if(itfomtGotoFun(refreshSwitchCalMrkLev) == 1)
	{
		return 0;
	}
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevMenu2_spec);
	if(itfomt_dis->mrk_onoff[0] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"M1",itfomtLevSwitchCalM1);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[1] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"M2",itfomtLevSwitchCalM2);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[2] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"M3",itfomtLevSwitchCalM3);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[3] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"M4",itfomtLevSwitchCalM4);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	}
	return 0;
}
/*
 * 参考前面设置相位的备注，内容基本相同
 */
static int itfomtLevManualCal(void * param);
static int itfomtLevManualCal_all(void *param);
static void itfomtCpstLevDgtKeyInit(uint8_t x,uint8_t style);
static void exitCpstLevDgtKey(void)
{
	void * param = NULL;
	itfomtInitButton_spec();
	int marker_cnt =0;
	int i = 0;
	for (i = 0; i <4;i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			marker_cnt++;
		}
	}
	if(marker_cnt == 1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCalMenu2_spec);
		itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_menuAutoCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevAutoCal);
		itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_menuManualCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevManualCal_all);
		itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_menuCalSwitch[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevSwitchCal);
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
		return;
	}
	itfomtLevManualCal(param);
}
static void setCpstLevDgtKey(uint8_t style)
{
	itfomt_dis->mrk_diffCpstLev[now_x] = (float)pubNumKey->set_value;
	itfomt_dis->mrk_diffCpstLev_step[now_x] = (float)pubNumKey->set_step;
	if(style == 1)return;
	lv_obj_align(itfomt_dis->specMrkDifLevCNum[now_x],itfomt_dis->specMrkDifLevCNumBck[now_x],LV_ALIGN_IN_RIGHT_MID,0,0);
	lv_obj_set_style(itfomt_dis->specMrkDifLevCNum[now_x], &itfomt_dis->style_MxLabPhase_t[now_x]);
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
//	itfomtCpstLevDgtKeyInit(now_x,1);
}
static void itfomtCpstLevDgtKeyInit(uint8_t x,uint8_t style)
{
	now_x = x;
	itfomt_dis->mrk_diffCpstLev_flag[x] = true;
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 2;
	pubNumKey->data_accuracy.bufsize_long = 6;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 180;
	pubNumKey->set_min_value = -180;
	pubNumKey->set_step =(double)itfomt_dis->mrk_diffCpstLev_step[x];
	pubNumKey->set_value =(double)itfomt_dis->mrk_diffCpstLev[x];
	pubNumKey->exit_refresh_button = exitCpstLevDgtKey;
	pubNumKey->set_value_fun = setCpstLevDgtKey;
	pubNumKey->topObjBck = NULL;
	pubNumKey->numObj = itfomt_dis->specMrkDifLevCNum[x];
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &itfomt_spec_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu = &itfomtMainMenu;
	pubNumKey->align_style = 31;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = itfomt_dis->specMrkDifLevCNumBck[x];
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
static int itfomtLevManualCalM1(void * param)
{
	itfomtCpstLevDgtKeyInit(0,0);
	return 0;
}
static int itfomtLevManualCalM2(void * param)
{
	itfomtCpstLevDgtKeyInit(1,0);
	return 0;
}
static int itfomtLevManualCalM3(void * param)
{
	itfomtCpstLevDgtKeyInit(2,0);
	return 0;
}
static int itfomtLevManualCalM4(void * param)
{
	itfomtCpstLevDgtKeyInit(3,0);
	return 0;
}
/*
 * 幅度补偿。。。。
 */

static int itfomtLevManualCal(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevMenu2_spec);
	if(itfomt_dis->mrk_onoff[0] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"M1",itfomtLevManualCalM1);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[1] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"M2",itfomtLevManualCalM2);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[2] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"M3",itfomtLevManualCalM3);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[3] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"M4",itfomtLevManualCalM4);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	}
	return 0;
}
static int itfomtLevManualCal_all(void *param)
{
	if(itfomtGotoFun(itfomtCpstLevDgtKeyInit) == 1)
	{
		return 0;
	}
	itfomtLevManualCal(param);
	return 0;
}
/*
 * 幅度补偿。。。。
 */

static int itfomtLevMenu2_spec(void * param)
{
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCalMenu2_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_menuAutoCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevAutoCal);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_menuManualCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevManualCal_all);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_menuCalSwitch[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevSwitchCal);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
/***************************db/div*******************************/
static int itfomtLevdBDiv(void * param);
static void itfomtLevdBDivButColorRefresh_ab(uint8_t more,uint8_t scale)
{
		if(more == 0)
		{
			if(scale == 20)
			{
				itfomtMainMenu.button1->background_color_index = 4;
			}
			else if(scale == 15)
			{
				itfomtMainMenu.button2->background_color_index = 4;
			}
			else if(scale == 10)
			{
				itfomtMainMenu.button3->background_color_index = 4;
			}
		}
		else if(more == 1)
		{
			if(scale == 5)
			{
				itfomtMainMenu.button1->background_color_index = 4;
			}
			else if(scale == 2)
			{
				itfomtMainMenu.button2->background_color_index = 4;
			}
			else if(scale == 1)
			{
				itfomtMainMenu.button3->background_color_index = 4;
			}
		}
}
static void itfomtLevdBDivButColorRefresh(uint8_t mode)
{
	itfomtReturnButtonColor();
	if(mode == 1)
	{
		itfomtLevdBDivButColorRefresh_ab(itfomt_spec_bsc->chanAdBDivMore,itfomtSaveValue.RefA_scale_spec);
	}
	else if(mode == 2)
	{
		itfomtLevdBDivButColorRefresh_ab(itfomt_spec_bsc->chanBdBDivMore,itfomtSaveValue.RefB_scale_spec);
	}
	else if(mode == 3)
	{
		if(itfomtSaveValue.RefA_scale_spec == itfomtSaveValue.RefB_scale_spec)
		itfomtLevdBDivButColorRefresh_ab(itfomt_spec_bsc->chanABdBDivMore,itfomtSaveValue.RefA_scale_spec);
	}
}
static void itfomtLevDBDivScaleSet(uint8_t mode,uint8_t scale)
{
	if(mode == 1)
	{
		itfomtSaveValue.RefA_scale_spec = scale;
		itfomt_change_scale(1,itfomtSaveValue.RefLevA_spec,itfomtSaveValue.RefA_scale_spec);
	}
	else if(mode == 2)
	{
		itfomtSaveValue.RefB_scale_spec = scale;
		itfomt_change_scale(2,itfomtSaveValue.RefLevB_spec,itfomtSaveValue.RefB_scale_spec);
	}
	else if(mode == 3)
	{
		itfomtSaveValue.RefA_scale_spec = scale;
		itfomt_change_scale(1,itfomtSaveValue.RefLevA_spec,itfomtSaveValue.RefA_scale_spec);
		itfomtSaveValue.RefB_scale_spec = scale;
		itfomt_change_scale(2,itfomtSaveValue.RefLevB_spec,itfomtSaveValue.RefB_scale_spec);
	}
	itfomtLevdBDivButColorRefresh(mode);
}

static int itfomtLevDBDivA20(void * param)
{
	itfomtLevDBDivScaleSet(1,20);
	return 0;
}
static int itfomtLevDBDivA15(void * param)
{
	itfomtLevDBDivScaleSet(1,15);
	return 0;
}
static int itfomtLevDBDivA10(void * param)
{
	itfomtLevDBDivScaleSet(1,10);
	return 0;
}
static int itfomtLevDBDivA5(void * param)
{
	itfomtLevDBDivScaleSet(1,5);
	return 0;
}
static int itfomtLevDBDivA2(void * param)
{
	itfomtLevDBDivScaleSet(1,2);
	return 0;
}
static int itfomtLevDBDivA1(void * param)
{
	itfomtLevDBDivScaleSet(1,1);
	return 0;
}
static int itfomtLevdBDivA(void * param);
static int itfomtLevdBDivA2(void * param);
static int itfomtLevDBDiv_moreA(void *param)
{
	itfomt_spec_bsc->chanAdBDivMore++;
	if(itfomt_spec_bsc->chanAdBDivMore == 2)
	{
		itfomt_spec_bsc->chanAdBDivMore = 0;
	}
	switch(itfomt_spec_bsc->chanAdBDivMore)
	{
		case 0:itfomtLevdBDivA(param);break;
		case 1:itfomtLevdBDivA2(param);break;
		default:break;
	}
	itfomtLevdBDivButColorRefresh(1);
	return 0;
}
static int itfomtLevdBDivA(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevdBDiv);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,"20",itfomtLevDBDivA20);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,"15",itfomtLevDBDivA15);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"10",itfomtLevDBDivA10);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_menuMore12[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],
			itfomtLevDBDiv_moreA);
	itfomtLevdBDivButColorRefresh(1);
	return 0;
}
static int itfomtLevdBDivA2(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevdBDiv);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,"5",itfomtLevDBDivA5);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,"2",itfomtLevDBDivA2);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"1",itfomtLevDBDivA1);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_menuMore22[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],
			itfomtLevDBDiv_moreA);
	itfomtLevdBDivButColorRefresh(1);
	return 0;
}

static int itfomtLevDBDivB20(void * param)
{
	itfomtLevDBDivScaleSet(2,20);
	return 0;
}
static int itfomtLevDBDivB15(void * param)
{
	itfomtLevDBDivScaleSet(2,15);
	return 0;
}
static int itfomtLevDBDivB10(void * param)
{
	itfomtLevDBDivScaleSet(2,10);
	return 0;
}
static int itfomtLevDBDivB5(void * param)
{
	itfomtLevDBDivScaleSet(2,5);
	return 0;
}
static int itfomtLevDBDivB2(void * param)
{
	itfomtLevDBDivScaleSet(2,2);
	return 0;
}
static int itfomtLevDBDivB1(void * param)
{
	itfomtLevDBDivScaleSet(2,1);
	return 0;
}
static int itfomtLevdBDivB(void * param);
static int itfomtLevdBDivB2(void * param);
static int itfomtLevDBDiv_moreB(void *param)
{
	itfomt_spec_bsc->chanBdBDivMore++;
	if(itfomt_spec_bsc->chanBdBDivMore == 2)
	{
		itfomt_spec_bsc->chanBdBDivMore = 0;
	}
	switch(itfomt_spec_bsc->chanBdBDivMore)
	{
		case 0:itfomtLevdBDivB(param);break;
		case 1:itfomtLevdBDivB2(param);break;
		default:break;
	}
	itfomtLevdBDivButColorRefresh(2);
	return 0;
}
static int itfomtLevdBDivB(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevdBDiv);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,"20",itfomtLevDBDivB20);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,"15",itfomtLevDBDivB15);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"10",itfomtLevDBDivB10);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_menuMore12[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],
			itfomtLevDBDiv_moreB);
	itfomtLevdBDivButColorRefresh(2);
	return 0;
}
static int itfomtLevdBDivB2(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevdBDiv);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,"5",itfomtLevDBDivB5);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,"2",itfomtLevDBDivB2);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"1",itfomtLevDBDivB1);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_menuMore22[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],
			itfomtLevDBDiv_moreB);
	itfomtLevdBDivButColorRefresh(2);
	return 0;
}

static int itfomtLevDBDivAB20(void * param)
{
	itfomtLevDBDivScaleSet(3,20);
	return 0;
}
static int itfomtLevDBDivAB15(void * param)
{
	itfomtLevDBDivScaleSet(3,15);
	return 0;
}
static int itfomtLevDBDivAB10(void * param)
{
	itfomtLevDBDivScaleSet(3,10);
	return 0;
}
static int itfomtLevDBDivAB5(void * param)
{
	itfomtLevDBDivScaleSet(3,5);
	return 0;
}
static int itfomtLevDBDivAB2(void * param)
{
	itfomtLevDBDivScaleSet(3,2);
	return 0;
}
static int itfomtLevDBDivAB1(void * param)
{
	itfomtLevDBDivScaleSet(3,1);
	return 0;
}
static int itfomtLevdBDivAB(void * param);
static int itfomtLevdBDivAB2(void * param);
static int itfomtLevDBDiv_moreAB(void *param)
{
	itfomt_spec_bsc->chanABdBDivMore++;
	if(itfomt_spec_bsc->chanABdBDivMore == 2)
	{
		itfomt_spec_bsc->chanABdBDivMore = 0;
	}
	switch(itfomt_spec_bsc->chanABdBDivMore)
	{
		case 0:itfomtLevdBDivAB(param);break;
		case 1:itfomtLevdBDivAB2(param);break;
		default:break;
	}
	itfomtLevdBDivButColorRefresh(3);
	return 0;
}
static int itfomtLevdBDivAB(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevdBDiv);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,"20",itfomtLevDBDivAB20);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,"15",itfomtLevDBDivAB15);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"10",itfomtLevDBDivAB10);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_menuMore12[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],
			itfomtLevDBDiv_moreAB);
	itfomtLevdBDivButColorRefresh(3);
	return 0;
}
static int itfomtLevdBDivAB2(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevdBDiv);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,"5",itfomtLevDBDivAB5);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,"2",itfomtLevDBDivAB2);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,"1",itfomtLevDBDivAB1);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_menuMore22[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],
			itfomtLevDBDiv_moreAB);
	itfomtLevdBDivButColorRefresh(3);
	return 0;
}

static int itfomtLevdBDiv(void * param)
{
	itfomtReturnButtonColor();
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevMenu2_spec_exit);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_scaleA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevdBDivA);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_scaleB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevdBDivB);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_scaleAB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevdBDivAB);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}
static int itfomtLevMenuExit(void * param)
{
	itfomt_spec_bsc->EnterLev_flag = false;
	itfomtBackMainBtn(param);
	return 0;
}

int itfomtLevMenu_spec(void *param)
{
	itfomtReturnButtonColor();
	pubNumKey_enter_exit();
//	comNumKey_enter_exit(param);
	itfomt_change_reftop(itfomt_lang_RefA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	itfomtRefLevADgtKeyInit(param);
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevMenuExit);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_RefA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_RefLevA);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_RefB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_RefLevB);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_db_div[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevdBDiv);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_ampCpst[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevMenu2_spec);
	return 0;
}
static int itfomtLevMenu2_spec_exit(void *param)
{
//	itfomtMainMenu.button1->background_color_index = 0;
//	itfomtMainMenu.button2->background_color_index = 0;
	itfomtReturnButtonColor();
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtBackMainBtn);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_RefA_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_RefLevA);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_RefB_spec[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomt_RefLevB);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_db_div[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevdBDiv);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,itfomt_lang_ampCpst[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevMenu2_spec);
	return 0;
}
static int itfomtLevPhaseAutoCalM1(void * param)
{
	refreshAutoCalMrkLev(0,0);
	refreshAutoCalMrkPhase(0,0);
	return 0;
}
static int itfomtLevPhaseAutoCalM2(void * param)
{
	refreshAutoCalMrkLev(1,0);
	refreshAutoCalMrkPhase(1,0);
	return 0;
}
static int itfomtLevPhaseAutoCalM3(void * param)
{
	refreshAutoCalMrkLev(2,0);
	refreshAutoCalMrkPhase(2,0);
	return 0;
}
static int itfomtLevPhaseAutoCalM4(void * param)
{
	refreshAutoCalMrkLev(3,0);
	refreshAutoCalMrkPhase(3,0);
	return 0;
}
static int itfomtLevPhaseAutoCal(void * param)
{
	if((itfomtGotoFun(refreshAutoCalMrkLev) == 1) && (itfomtGotoFun(refreshAutoCalMrkPhase) == 1))
	{
		return 0;
	}
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtCalMenu2_spec);
	if(itfomt_dis->mrk_onoff[0] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"M1",itfomtLevPhaseAutoCalM1);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key1,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[1] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"M2",itfomtLevPhaseAutoCalM2);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key2,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[2] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"M3",itfomtLevPhaseAutoCalM3);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key3,"--",NULL);
	}
	if(itfomt_dis->mrk_onoff[3] == ON1)
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"M4",itfomtLevPhaseAutoCalM4);
	}
	else
	{
		itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	}
	return 0;
}
int itfomtCalMenu2_spec(void *param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtBackMainBtn);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_ampCpst[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevMenu2_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_phaseCpst[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtPhaseMenu2_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_menuAutoCal[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtLevPhaseAutoCal);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	return 0;
}

/**
 *	@brief	function:marker x freq++
 *	@param
 */
static void itfomt_mrkx_freq_add(uint8_t step)
{
	add_mrk_set_refresh();
	itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x += step;
	if(itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x > ITFOMTDISLEN-1)
	{
		itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = 0;
	}
	itfomtSaveValue.mrk_x[itfomt_dis->marker_cnt] = itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x;
	itfomtCalNowFreqSet(itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_dis->mrk_yamp[0][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftA_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_dis->mrk_yamp[1][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftB_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
}
/**
 *	@brief	function:marker x freq--
 *	@param
 */

static void itfomt_mrkx_freq_sub(uint8_t step)
{
	add_mrk_set_refresh();
	itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x -= step;
	if(itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x < 0)
	{
		itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = ITFOMTDISLEN-1;
	}
	itfomtSaveValue.mrk_x[itfomt_dis->marker_cnt] = itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x;
	itfomtCalNowFreqSet(itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_dis->mrk_yamp[0][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftA_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_dis->mrk_yamp[1][itfomt_dis->marker_cnt] = *(itfomt_spec_bsc->fftB_AbsdataTemp + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
}
/*
 * 	float  step = ((float)common_subkey_speed_value() / 15.2588) + 1.0593;
	uint8_t step_fin = (uint8_t)(logf(step)/logf(1.6)*4.0);
 */
#include "math.h"
static uint8_t itfomt_cal_markStepAdd(void)
{
//	static uint8_t data = 0;
//	data++;
//	float  step = ((float)data / 15.2588) + 1.0593;

	float  step = ((float)common_addkey_speed_value() / 15.2588) + 1.0593;
	uint8_t step_fin = (uint8_t)(logf(step)/logf(1.6)*4.0);

//	printf_str("************step = %f,add_step == %d\n",step,step_fin);
	return step_fin;
}

static uint8_t itfomt_cal_markStepSub(void)
{
//	static uint8_t data = 0;
//	data++;
//	float  step = ((float)data / 15.2588) + 1.0593;

	float  step = ((float)common_subkey_speed_value() / 15.2588) + 1.0593;
	uint8_t step_fin = (uint8_t)(logf(step)/logf(1.6)*4.0);

//	printf_str("************step = %f,add_step == %d\n",step,step_fin);
	return step_fin;
}
int itfomtMarkerAdd_spec(void * param)
{
	if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == ON1)
	{
		itfomt_mrkx_freq_add(itfomt_cal_markStepAdd());
	}
	return 0;
}
int itfomtMarkerAdd_spec_ctu(void * param)
{
	if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == ON1)
	{
		itfomt_mrkx_freq_add(itfomt_cal_markStepAdd());
	}
	return 0;
}
int itfomtMarkerAdd_spec_lang(void * param)
{
	if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == ON1)
	{
		itfomt_mrkx_freq_add(itfomt_cal_markStepAdd());
	}
	return 0;
}
int itfomtMarkerSub_spec(void * param)
{
	if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == ON1)
	{
		itfomt_mrkx_freq_sub(itfomt_cal_markStepSub());
	}
	return 0;
}
int itfomtMarkerSub_spec_ctu(void * param)
{
	if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == ON1)
	{
		itfomt_mrkx_freq_sub(itfomt_cal_markStepSub());
	}
	return 0;
}
int itfomtMarkerSub_spec_lang(void * param)
{
	if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == ON1)
	{
		itfomt_mrkx_freq_sub(itfomt_cal_markStepSub());
	}
	return 0;
}

int itfomtMarkerAddEncode_spec(void * param)
{
	if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == ON1)
	{
		uint8_t encode_value = pow(2,common_encoder_up_value()) - 1;
//		printf_str("encode_up_up = %d\n",encode_value);
		itfomt_mrkx_freq_add(encode_value);
	}
	return 0;
}

int itfomtMarkerSubEncode_spec(void * param)
{
	if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == ON1)
	{
		uint8_t encode_value = pow(2,common_encoder_up_value()) - 1;
//		printf_str("encode_up_down = %d\n",encode_value);
		itfomt_mrkx_freq_sub(encode_value);
	}
	return 0;
}
/********************触发**************************/
static void itfomtTrigButColorRefresh(void)
{
	if(itfomtSaveValue.TrigA_flag == true)
		itfomtMainMenu.button1->background_color_index = 4;
	else
		itfomtMainMenu.button1->background_color_index = 0;
	if(itfomtSaveValue.TrigB_flag == true)
		itfomtMainMenu.button2->background_color_index = 4;
	else
		itfomtMainMenu.button2->background_color_index = 0;
}
/******************数字按键中初始化按键-》TrigA****************************/
static void itfomtExitNumKeyBasicTrigA_spec(void)
{
	void * param = NULL;
	itfomtInitButton_spec();
	itfomtTriggerMenu4_spec(param);
}
/******************数字按键中设置TrigA的确认函数****************************/
static void itfomtSetTrigA(uint8_t style )
{
	itfomtSaveValue.TrigA_spec = (float)pubNumKey->set_value;
	itfomtSaveValue.TrigA_step_spec = (float)pubNumKey->set_step;
	if(style == 1)return;
	itfomt_bsc_trigger_refresh();
}
static void itfomtTrigADgtKeyInit(void *param)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 1;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 20.0;
	pubNumKey->set_min_value = -160.0;
	pubNumKey->set_step =(double)itfomtSaveValue.TrigA_step_spec;
	pubNumKey->set_value =(double)itfomtSaveValue.TrigA_spec;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasicTrigA_spec;
	pubNumKey->set_value_fun = itfomtSetTrigA;
	pubNumKey->topObjBck = itfomt_spec_bsc->st_top_obj[2].obj_txt;
	pubNumKey->numObj = itfomt_spec_bsc->st_top_obj[2].num_txt;
	pubNumKey->unitObj = itfomt_spec_bsc->st_top_obj[2].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &itfomt_spec_bsc->menu_bck_style;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 11;
	pubNumKey->enableDisStr = true;
	snprintf(pubNumKey->unit,20,"%s","dBm");
	pub_numkey_init();
}
static int itfomtTrigA_spec(void * param)
{
	itfomt_change_triggertop(itfomt_lang_triA[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	itfomtSaveValue.TrigA_flag = true;
	itfomtSaveValue.TrigB_flag = false;
	itfomtTrigADgtKeyInit(param);
	itfomt_bsc_trigger_refresh();
	itfomtReturnButtonColor();
	return 0;
}
/******************数字按键中初始化按键-》TrigB****************************/
static void itfomtExitNumKeyBasicTrigB_spec(void)
{
	void * param = NULL;
	itfomtInitButton_spec();
	itfomtTriggerMenu4_spec(param);
}
/******************数字按键中设置TrigB的确认函数****************************/
static void itfomtSetTrigB(uint8_t style )
{
	itfomtSaveValue.TrigB_spec = (float)pubNumKey->set_value;
	itfomtSaveValue.TrigB_step_spec = (float)pubNumKey->set_step;
	if(style == 1)return;
	itfomt_bsc_trigger_refresh();
}
static void itfomtTrigBDgtKeyInit(void *param)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 1;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 20.0;
	pubNumKey->set_min_value = -160.0;
	pubNumKey->set_step =(double)itfomtSaveValue.TrigB_step_spec;
	pubNumKey->set_value =(double)itfomtSaveValue.TrigB_spec;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasicTrigB_spec;
	pubNumKey->set_value_fun = itfomtSetTrigB;
	pubNumKey->topObjBck = itfomt_spec_bsc->st_top_obj[2].obj_txt;
	pubNumKey->numObj = itfomt_spec_bsc->st_top_obj[2].num_txt;
	pubNumKey->unitObj = itfomt_spec_bsc->st_top_obj[2].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &itfomt_spec_bsc->menu_bck_style;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 11;
	pubNumKey->enableDisStr = true;
	snprintf(pubNumKey->unit,20,"%s","dBm");
	pub_numkey_init();
}
static int itfomtTrigB_spec(void * param)
{
	itfomt_change_triggertop(itfomt_lang_triB[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	itfomtSaveValue.TrigB_flag = true;
	itfomtSaveValue.TrigA_flag = false;
	itfomtTrigBDgtKeyInit(param);
	itfomt_bsc_trigger_refresh();
	itfomtReturnButtonColor();
	return 0;
}
static int itfomtTrigOFF_spec(void * param)
{
	lv_label_set_text(itfomt_spec_bsc->st_top_obj[2].num_txt, "OFF");
	change_trigger_spec();
	itfomtSaveValue.TrigB_flag = false;
	itfomtSaveValue.TrigA_flag = false;
	itfomt_bsc_trigger_refresh();
	itfomtTrigButColorRefresh();
	return 0;
}
/********************触发**************************/
int itfomtTriggerMenu4_spec(void * param)
{
	itfomtModifybutton(&itfomtMainMenuVFO.key5,itfomt_lang_menuback[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtBackMainBtn);
	itfomtModifybutton(&itfomtMainMenuVFO.key1,itfomt_lang_triA[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtTrigA_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key2,itfomt_lang_triB[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtTrigB_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key3,itfomt_lang_triOFF[str_interferometer.en_lan][APP_INTERFEROMETER_NAME],itfomtTrigOFF_spec);
	itfomtModifybutton(&itfomtMainMenuVFO.key4,"--",NULL);
	itfomtTrigButColorRefresh();
	return 0;
}


int itfomt_mrkFastChange(void * param)
{
	uint8_t mrk_onid[4];
	uint8_t On_flag = 0;
	uint8_t now_mrk_id = 0;
	int i = 0;
	for(i = 0;i < 4;i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			mrk_onid[On_flag] = i;
//			printf_str("On_flag = %d\n",On_flag);
//			printf_str("mrk_onid[On_flag] = %d\n",mrk_onid[On_flag]);
			if(itfomt_dis->marker_cnt == i)
			{
				now_mrk_id = On_flag;
			}
			On_flag++;
		}
	}
//	printf_str("itfomt_dis->marker_cnt = %d\n",itfomt_dis->marker_cnt);
//	printf_str("now_mrk_id = %d\n",now_mrk_id);
	if(On_flag > 1)
	{
		if(now_mrk_id >= On_flag - 1)
		{
			now_mrk_id = 0;
		}
		else
		{
			now_mrk_id++;
		}
		itfomt_dis->marker_cnt = mrk_onid[now_mrk_id];
		itfomt_move_mrkx_arrow_lab();
	}
	if(itfomt_spec_bsc->itfomtMarkerMenu_step == 1 && itfomtMainMenuVFO.key2.shortdownfun == itfomt_marker2)
	{
		for(i=0; i<2; i++)
		{
			if(itfomt_dis->mrk_onoff[i] == ON1)
			{
				switch(i)
				{
					case 0:	itfomtMainMenu.button1->background_color_index = 4;	break;
					case 1:	itfomtMainMenu.button2->background_color_index = 4;	break;
					default:break;
				}
				if(i == itfomt_dis->marker_cnt)
				{
					switch(i)
					{
						case 0:	itfomtMainMenu.button1->background_color_index = 3;	break;
						case 1:	itfomtMainMenu.button2->background_color_index = 3;	break;
						default:break;
					}
				}
			}
			else
			{
				switch(i)
				{
					case 0:	itfomtMainMenu.button1->background_color_index = 0;	break;
					case 1:	itfomtMainMenu.button2->background_color_index = 0;	break;
					default:break;
				}
			}
		}
	}
//
	if(itfomt_spec_bsc->itfomtMarkerMenu_step == 2 && itfomtMainMenuVFO.key2.shortdownfun == itfomt_marker4)
	{
		for(i=2; i<4; i++)
		{
			if(itfomt_dis->mrk_onoff[i] == ON1)
			{
				switch(i - 2)
				{
					case 0:	itfomtMainMenu.button1->background_color_index = 4;	break;
					case 1:	itfomtMainMenu.button2->background_color_index = 4;	break;
					default:break;
				}
				if(i == itfomt_dis->marker_cnt)
				{
					switch(i - 2)
					{
						case 0:	itfomtMainMenu.button1->background_color_index = 3;	break;
						case 1:	itfomtMainMenu.button2->background_color_index = 3;	break;
						default:break;
					}
				}
			}
			else
			{
				switch(i - 2)
				{
					case 0:	itfomtMainMenu.button1->background_color_index = 0;	break;
					case 1:	itfomtMainMenu.button2->background_color_index = 0;	break;
					default:break;
				}
			}
		}
	}
	if(itfomt_dis->edit_mrk_flag[itfomt_dis->marker_cnt] ==  false)
	{
		pubNumKey_enter_exit();
		itfomtMrkDgtSet();
	}
	itfomt_marker_refresh(itfomt_spec_bsc->bsc_chart_obj,itfomt_spec_bsc->bsc_chart_obj2);
	return 0;
}

