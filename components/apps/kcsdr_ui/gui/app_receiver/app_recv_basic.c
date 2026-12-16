#include <math.h>
#include "app_recv_display.h"
#include "app_recv_waterfall.h"
#include "app_recv_af.h"
#include "app_recv_encode_down.h"
#include "app_recv_dpx.h"
#include "../app_config/app_cfg_sysset_basic.h"
extern apprecv_display_t * recv_dis;
apprecv_basic_t * apprecv_bsc = NULL;
uint8_t apprecv_base_chan = 0;//0==A  1 == B
uint8_t AFVol = 50;
uint8_t AFVol_step = 1;
uint16_t RECV_GET_LEN = 4096;
recvRealFFT_data * recv_RealFFTdata = NULL;
recvThread_runStopFlag_t recvThread_RS_flag={false,false,false,false};
int64_t  recv_demod_freq_offset = 0;
bool recv_demod_is_sound_flag = false;
double recvRealSpan = 10;
float recv_max_span = 15.0;
extern uint8_t dpx_onoff;
#define USE_AUTO_HIGHLIGHT_COLOR
apprecvSaveValue_t apprecvSaveValue[CH_OTHER];
static bool recvAnalogMenuActive;


//0->没有发开win,1->解调窗口，2->解调带宽的窗口，3->AFbw
//4->瀑布图  5->模拟亚音   8-dpx (maxmin color)
//9-antGain  // 10 - lev Offset//11 - dpx (color select)//12->dpx_add_sub//13 ->gainlimit_msg
//14-> marker step  //15 marker_demod_freqRound
uint8_t appRecv_win_mode_now_dis = 0;

uint8_t recv_data_refresh_is_first = 0;//判断marker解调的初始化刷新标志，更新数据端调用
uint8_t recv_data_refresh_is_first_temp = 0;
double appRecv_demod_freq = 435.0;

static void apprecv_init_other(void);
static void apprecv_init_span_dis_but(bool if_init,uint8_t chan);
extern int calculate_str(double str_data,uint8_t default_dec_len,char* strNum,char*strUnit,bool use_s);
static void recvbsc_freq_refresh(uint8_t style);
static void recvMarkerAutoPeak(void);
static void itf_recv_refresh_main_param(void);
static void recvcal_maxhold_array(float * x_array,float * y_array,uint16_t dot);
static void recvcal_minhold_array(float * x_array,float * y_array,uint16_t dot);

static void recvRetrundBmToUnit(float * data);

static double recvCalNowFreq_forFreq(double center,double span_t,double now_freq);
static void recv_init_other_demodbw(bool if_init,uint8_t style);
//static int appRecv_config(void * param);

static void recvCalSpan(int menu);
static void recvRefreshCenter(uint8_t style);

static int recvMarkerSpanSpec(void * param);
static void recvAnalogDemodButColorRefresh(void);
static void recvDemodMenuColorRefresh(void);
extern void recvGainFollowIconRefresh(uint8_t wfStyle);
/*
 * 创建风格
 */
extern lv_font_t kcfont40_genp;
extern lv_font_t kcfont24equaldgt;
#include "../common/statusBar.h"
static warnStr warn_recvMsg =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};

void recv_warning(char * str)
{
	strfunc_statusBar.warn_on(&warn_recvMsg, str);
	itf_beep_sound(1);
}
static void apprecv_init_style(void)
{
	/*表格的风格*/
	lv_style_copy(&apprecv_bsc->chart_style,&lv_style_plain);
	apprecv_bsc->chart_style.body.shadow.width = 0;
	apprecv_bsc->chart_style.line.color = LV_COLOR_MAKE(0x36, 0x36, 0x36);//浅灰色
	apprecv_bsc->chart_style.body.main_color = LV_COLOR_BLACK;
	apprecv_bsc->chart_style.body.grad_color = LV_COLOR_BLACK;
	apprecv_bsc->chart_style.body.border.color = LV_COLOR_SILVER;//银色
	apprecv_bsc->chart_style.body.border.width = 1;
	apprecv_bsc->chart_style.body.shadow.color = LV_COLOR_BLACK;
	apprecv_bsc->chart_style.text.color = LV_COLOR_YELLOW;
	apprecv_bsc->chart_style.text.font = LV_FONT_DEFAULT;
	apprecv_bsc->chart_style.text.line_space = 2 * LV_DOWNSCALE;
	apprecv_bsc->chart_style.text.letter_space = 1 * LV_DOWNSCALE;
	apprecv_bsc->chart_style.line.width = 1 ;
	apprecv_bsc->chart_style.body.radius = 0;
	/*表格中的reflev的风格--》划线的风格*/
	lv_style_copy(&apprecv_bsc->line_style,&lv_style_plain);
	apprecv_bsc->line_style.line.color = LV_COLOR_SILVER;//银色
	apprecv_bsc->line_style.text.font = &kcfont16_genp;
	apprecv_bsc->line_style.text.color = LV_COLOR_WHITE;
	apprecv_bsc->line_style.body.main_color = LV_COLOR_BLACK;
	apprecv_bsc->line_style.body.grad_color = LV_COLOR_BLACK;
//	apprecv_bsc->line_style.body.radius = 2;
//	apprecv_bsc->line_style.text.line_space = 0;
//	apprecv_bsc->line_style.text.letter_space = 0;
	apprecv_bsc->line_style.body.padding.hor = 0;
	apprecv_bsc->line_style.body.padding.ver = -2;
	apprecv_bsc->line_style.line.width = 1 ;


	lv_style_copy(&apprecv_bsc->vfo_segMsg_style,&apprecv_bsc->line_style);
	apprecv_bsc->vfo_segMsg_style.body.main_color = LV_COLOR_WHITE;
	apprecv_bsc->vfo_segMsg_style.body.grad_color = LV_COLOR_WHITE;
	apprecv_bsc->vfo_segMsg_style.text.color = LV_COLOR_BLACK;

	apprecv_bsc->vfo_segMsg_style.body.radius = 1;
	apprecv_bsc->vfo_segMsg_style.text.line_space = 0;
	apprecv_bsc->vfo_segMsg_style.text.letter_space = 0;
	apprecv_bsc->vfo_segMsg_style.body.padding.hor = 2;
	apprecv_bsc->vfo_segMsg_style.body.padding.ver = -2;


	lv_style_copy(&apprecv_bsc->line_style_1,&lv_style_plain);
	apprecv_bsc->line_style_1.line.color = LV_COLOR_MAKE(0x30,0x30,0x30);//银色
	apprecv_bsc->line_style_1.line.width = 1 ;
	/*菜单的标题的风格*/
	lv_style_copy(&apprecv_bsc->menu_bck_style,&lv_style_plain);//菜单标题的风格
	apprecv_bsc->menu_bck_style.text.font = LV_FONT_DEFAULT;
	apprecv_bsc->menu_bck_style.text.color = LV_COLOR_WHITE;
	apprecv_bsc->menu_bck_style.body.main_color = LV_COLOR_TEAL;
	apprecv_bsc->menu_bck_style.body.grad_color = LV_COLOR_TEAL;
	apprecv_bsc->menu_bck_style.text.letter_space = 2;
	apprecv_bsc->menu_bck_style.text.line_space = 1;
	apprecv_bsc->menu_bck_style.line.width = 1;
	apprecv_bsc->menu_bck_style.line.color = LV_COLOR_WHITE;
	apprecv_bsc->menu_bck_style.body.empty = false;
	apprecv_bsc->menu_bck_style.body.border.opa = LV_OPA_100;
	apprecv_bsc->menu_bck_style.body.border.width = 0;
	apprecv_bsc->menu_bck_style.body.padding.hor = 3;
	apprecv_bsc->menu_bck_style.body.padding.ver = 2;
	apprecv_bsc->menu_bck_style.body.radius = 1;

	lv_style_copy(&apprecv_bsc->menu_bck_style_cannotseld,&apprecv_bsc->menu_bck_style);//
//	apprecv_bsc->menu_bck_style_cannotseld.body.main_color = LV_COLOR_MAKE(0x46,0x82,0xB4);
//	apprecv_bsc->menu_bck_style_cannotseld.body.grad_color = LV_COLOR_MAKE(0x46,0x82,0xB4);
	apprecv_bsc->menu_bck_style_cannotseld.body.main_color = LV_COLOR_MAKE(0x0F,0x4C,0x8A);
	apprecv_bsc->menu_bck_style_cannotseld.body.grad_color = LV_COLOR_MAKE(0x0F,0x4C,0x8A);

	lv_style_copy(&apprecv_bsc->menu_bck_style_cannotseld_forAmp,&apprecv_bsc->menu_bck_style_cannotseld);//
	apprecv_bsc->menu_bck_style_cannotseld_forAmp.body.main_color = LV_COLOR_MAKE(0xFF,0x00,0x00);
	apprecv_bsc->menu_bck_style_cannotseld_forAmp.body.grad_color = LV_COLOR_MAKE(0xFF,0x00,0x00);

	lv_style_copy(&apprecv_bsc->menu_bck_style_ecdsel,&apprecv_bsc->menu_bck_style);//菜单标题的风格
	apprecv_bsc->menu_bck_style_ecdsel.body.main_color = LV_COLOR_WHITE;
	apprecv_bsc->menu_bck_style_ecdsel.body.grad_color = LV_COLOR_WHITE;
	apprecv_bsc->menu_bck_style_ecdsel.text.color = LV_COLOR_BLACK;

	lv_style_copy(&apprecv_bsc->menu_bck_style_notsel,&apprecv_bsc->menu_bck_style);//菜单标题的风格
	apprecv_bsc->menu_bck_style_notsel.body.main_color = LV_COLOR_WHITEa;
	apprecv_bsc->menu_bck_style_notsel.body.grad_color = LV_COLOR_WHITEa;


	/*菜单的内容的风格*/
	lv_style_copy(&apprecv_bsc->menu_num_style,&apprecv_bsc->menu_bck_style);
	apprecv_bsc->menu_num_style.text.font = LV_FONT_DEFAULT;
	apprecv_bsc->menu_num_style.text.color = LV_COLOR_WHITE;
	apprecv_bsc->menu_num_style.body.main_color = LV_COLOR_BLACK;
	apprecv_bsc->menu_num_style.body.grad_color = LV_COLOR_BLACK;

//	bckempty_style
	lv_style_copy(&apprecv_bsc->bckempty_style,&lv_style_plain);
//	apprecv_bsc->bckempty_style.text.font = LV_FONT_DEFAULT;
//	apprecv_bsc->bckempty_style.text.color = LV_COLOR_RED;
	apprecv_bsc->bckempty_style.body.main_color = LV_COLOR_BLUE;
	apprecv_bsc->bckempty_style.body.grad_color = LV_COLOR_TEAL;
	apprecv_bsc->bckempty_style.body.opa = 0;


	/*菜单的内容的风格*/
	lv_style_copy(&apprecv_bsc->mrk_chg_style,&apprecv_bsc->menu_bck_style);
	apprecv_bsc->mrk_chg_style.text.font = &kcfont24equaldgt;
	apprecv_bsc->mrk_chg_style.text.color = LV_COLOR_BLACK;
	apprecv_bsc->mrk_chg_style.body.main_color = LV_COLOR_WHITE;
	apprecv_bsc->mrk_chg_style.body.grad_color = LV_COLOR_WHITE;
	apprecv_bsc->mrk_chg_style.body.padding.hor = 1;
	apprecv_bsc->mrk_chg_style.body.padding.ver = -2;

	/*菜单的标题的风格*/
	lv_style_copy(&apprecv_bsc->menu_bck_style_18,&lv_style_plain);//菜单标题的风格
	apprecv_bsc->menu_bck_style_18.text.font = LV_FONT_DEFAULT;
	apprecv_bsc->menu_bck_style_18.text.color = LV_COLOR_WHITE;
	apprecv_bsc->menu_bck_style_18.body.main_color = LV_COLOR_TEAL;
	apprecv_bsc->menu_bck_style_18.body.grad_color = LV_COLOR_TEAL;
	apprecv_bsc->menu_bck_style_18.text.letter_space = 2;
	apprecv_bsc->menu_bck_style_18.text.line_space = 1;
	apprecv_bsc->menu_bck_style_18.line.width = 1;
	apprecv_bsc->menu_bck_style_18.body.empty = false;
	apprecv_bsc->menu_bck_style_18.body.border.opa = LV_OPA_100;
	apprecv_bsc->menu_bck_style_18.body.border.width = 0;
	apprecv_bsc->menu_bck_style_18.body.padding.hor = 3;
	apprecv_bsc->menu_bck_style_18.body.padding.ver = -0;
	apprecv_bsc->menu_bck_style_18.body.radius = 1;
	/*菜单的内容的风格*/
	lv_style_copy(&apprecv_bsc->menu_num_style_18,&apprecv_bsc->menu_bck_style_18);
	apprecv_bsc->menu_num_style_18.text.font = LV_FONT_DEFAULT;
	apprecv_bsc->menu_num_style_18.text.color = LV_COLOR_WHITE;
	apprecv_bsc->menu_num_style_18.body.main_color = LV_COLOR_BLACK;
	apprecv_bsc->menu_num_style_18.body.grad_color = LV_COLOR_BLACK;
	/* Only this readout is constrained to the 20 px gap between plots. */
	extern lv_font_t kcfont20_readout;
	lv_style_copy(&apprecv_bsc->demod_bw_style, &apprecv_bsc->menu_num_style_18);
	apprecv_bsc->demod_bw_style.text.font = &kcfont20_readout;
//	apprecv_bsc->menu_num_style_18.line.color = LV_COLOR_WHITE;

//	menu_num_style_18_forDemodFreq
	lv_style_copy(&apprecv_bsc->menu_num_style_18_forDemodFreq,&apprecv_bsc->menu_num_style_18);
	apprecv_bsc->menu_num_style_18_forDemodFreq.body.border.color = LV_COLOR_WHITE;
	apprecv_bsc->menu_num_style_18_forDemodFreq.body.border.width = 1;
	apprecv_bsc->menu_num_style_18_forDemodFreq.body.padding.ver = -2;
	apprecv_bsc->menu_num_style_18_forDemodFreq.line.color = LV_COLOR_WHITE;

	lv_style_copy(&apprecv_bsc->menu_num_style_18_forDemodFreq_M,&apprecv_bsc->menu_num_style_18_forDemodFreq);
	apprecv_bsc->menu_num_style_18_forDemodFreq_M.body.main_color = LV_COLOR_RED;
	apprecv_bsc->menu_num_style_18_forDemodFreq_M.body.grad_color = LV_COLOR_RED;
	apprecv_bsc->menu_num_style_18_forDemodFreq_M.body.padding.ver = -3;
	apprecv_bsc->menu_num_style_18_forDemodFreq_M.body.border.width = 0;
//	apprecv_bsc->menu_num_style_18_forDemodFreq_M.text.color = LV_COLOR_BLACK;

	lv_style_copy(&apprecv_bsc->bsc_massage_3bck_style,&apprecv_bsc->menu_bck_style_18);
	apprecv_bsc->bsc_massage_3bck_style.body.opa = 0;

	//peak_lev_unit_style
//	extern lv_font_t msyh30_genp;
	lv_style_copy(&apprecv_bsc->peak_lev_unit_style,&apprecv_bsc->menu_bck_style_18);
//	apprecv_bsc->peak_lev_unit_style.text.font = &msyh30_genp;
	/*菜单的内容的风格*/
	lv_style_copy(&apprecv_bsc->bar_bck_style,&lv_style_plain);
	apprecv_bsc->bar_bck_style.text.font = LV_FONT_DEFAULT;
//	apprecv_bsc->bar_bck_style.text.color = LV_COLOR_WHITE;
	apprecv_bsc->bar_bck_style.body.main_color = LV_COLOR_MAKE(0x24,0x24,0x24);
	apprecv_bsc->bar_bck_style.body.grad_color = LV_COLOR_MAKE(0x24,0x24,0x24);

	/*明显的风格*/
	lv_style_copy(&apprecv_bsc->menu_style_ob,&lv_style_plain);//菜单标题的风格
	apprecv_bsc->menu_style_ob.text.color = LV_COLOR_WHITE;
	apprecv_bsc->menu_style_ob.body.main_color = LV_COLOR_BLUE;
	apprecv_bsc->menu_style_ob.body.grad_color = LV_COLOR_BLUE;
	apprecv_bsc->menu_style_ob.text.letter_space = 2;
	apprecv_bsc->menu_style_ob.text.line_space = 1;
	apprecv_bsc->menu_style_ob.line.width = 1;
	apprecv_bsc->menu_style_ob.body.empty = false;
	apprecv_bsc->menu_style_ob.body.border.opa = LV_OPA_100;
	apprecv_bsc->menu_style_ob.body.border.width = 0;
	apprecv_bsc->menu_style_ob.body.padding.hor = 4;
	apprecv_bsc->menu_style_ob.body.padding.ver = -3;
	apprecv_bsc->menu_style_ob.body.radius = 1;
	apprecv_bsc->menu_style_ob.body.border.part = LV_BORDER_BOTTOM;
	apprecv_bsc->menu_style_ob.text.font = &kcfont40_genp;

	/*明显的风格*/
	lv_style_copy(&apprecv_bsc->menu_style_ob_txt,&apprecv_bsc->menu_style_ob);//菜单标题的风格
	apprecv_bsc->menu_style_ob_txt.text.color = LV_COLOR_WHITE;
	apprecv_bsc->menu_style_ob_txt.body.main_color = LV_COLOR_TEAL;
	apprecv_bsc->menu_style_ob_txt.body.grad_color = LV_COLOR_TEAL;
	apprecv_bsc->menu_style_ob_txt.text.font = &kcfont40_genp;

	/*明显的风格*/
	lv_style_copy(&apprecv_bsc->menu_style_ob_txt_ecdsel,&apprecv_bsc->menu_style_ob);//菜单标题的风格
	apprecv_bsc->menu_style_ob_txt_ecdsel.text.color = LV_COLOR_BLACK;
	apprecv_bsc->menu_style_ob_txt_ecdsel.body.main_color = LV_COLOR_WHITE;
	apprecv_bsc->menu_style_ob_txt_ecdsel.body.grad_color = LV_COLOR_WHITE;
	apprecv_bsc->menu_style_ob_txt_ecdsel.text.font = &kcfont40_genp;

	lv_style_copy(&apprecv_bsc->topic_style,&apprecv_bsc->menu_bck_style);
	apprecv_bsc->topic_style.text.color = LV_COLOR_WHITE;
	apprecv_bsc->topic_style.body.main_color =  LV_COLOR_MAKE(0x10,0x4E,0x88);
	apprecv_bsc->topic_style.body.grad_color = LV_COLOR_MAKE(0x10,0x4E,0x88);
	apprecv_bsc->topic_style.body.radius = 0;

	lv_style_copy(&apprecv_bsc->demod_bck_style,&apprecv_bsc->menu_bck_style);
	apprecv_bsc->demod_bck_style.text.color = LV_COLOR_WHITE;
	apprecv_bsc->demod_bck_style.body.main_color = LV_COLOR_TEAL;
	apprecv_bsc->demod_bck_style.body.grad_color = LV_COLOR_TEAL;
	apprecv_bsc->demod_bck_style.body.radius = 0;

	lv_style_copy(&apprecv_bsc->newMsgWinstyle,&lv_style_plain);
	apprecv_bsc->newMsgWinstyle.body.main_color = LV_COLOR_MAKE(0x00,0xC5,0xCD);
	apprecv_bsc->newMsgWinstyle.body.grad_color = LV_COLOR_MAKE(0x00,0x8B,0x8B);
	apprecv_bsc->newMsgWinstyle.body.radius = 1;
	apprecv_bsc->newMsgWinstyle.body.opa = 150;

//	lv_style_copy(&apprecv_bsc->selMsgWinstyle,&lv_style_btn_tgl_pr);
//	lv_style_copy(&apprecv_bsc->notselMsgWinstyle,&lv_style_pretty);

	lv_style_copy(&apprecv_bsc->selMsgWinstyle,&lv_style_plain);
	apprecv_bsc->selMsgWinstyle.text.color = LV_COLOR_BLACK;
//	apprecv_bsc->selMsgWinstyle.text.font = HX908_MENU_FONT;
	apprecv_bsc->selMsgWinstyle.text.line_space = 2 * 1;
	apprecv_bsc->selMsgWinstyle.text.letter_space = 1 * 1;
	apprecv_bsc->selMsgWinstyle.body.border.width = 1;
	apprecv_bsc->selMsgWinstyle.body.main_color = LV_COLOR_SKY_BLUE;
	apprecv_bsc->selMsgWinstyle.body.grad_color = LV_COLOR_SKY_BLUE;
	apprecv_bsc->selMsgWinstyle.body.border.opa =  LV_OPA_COVER;
	apprecv_bsc->selMsgWinstyle.line.width = 1 * 1;
	apprecv_bsc->selMsgWinstyle.body.radius = 1;

	lv_style_copy(&apprecv_bsc->notselMsgWinstyle,&apprecv_bsc->selMsgWinstyle);
//	apprecv_bsc->notselMsgWinstyle.text.color = LV_COLOR_WHITE;
	apprecv_bsc->notselMsgWinstyle.body.main_color = LV_COLOR_SILVER;
	apprecv_bsc->notselMsgWinstyle.body.grad_color = LV_COLOR_SILVER;

	lv_style_copy(&apprecv_bsc->canNotselMsgWinstyle,&apprecv_bsc->notselMsgWinstyle);
	apprecv_bsc->canNotselMsgWinstyle.text.color = LV_COLOR_WHITE;

	lv_style_copy(&apprecv_bsc->chartBwDisstyle,&lv_style_plain);
	apprecv_bsc->chartBwDisstyle.body.main_color = LV_COLOR_MAKE(0xFF,0xFF,0xFF);
	apprecv_bsc->chartBwDisstyle.body.grad_color = LV_COLOR_MAKE(0xFF,0xFF,0xFF);
	apprecv_bsc->chartBwDisstyle.body.radius = 0;
	apprecv_bsc->chartBwDisstyle.body.opa = LV_OPA_20;
	apprecv_bsc->chartBwDisstyle.line.color = LV_COLOR_SILVER;//银色
	apprecv_bsc->chartBwDisstyle.line.width = 1;//银色
	apprecv_bsc->chartBwDisstyle.line.opa = LV_OPA_50;
//	apprecv_bsc->chartBwDisstyle.line.color = LV_COLOR_WHITE;//银色
}

/*
 * 创建多余的线条,因为创建表格后有些不足,需要部分线条掩盖
 */
static void apprecv_basic_crt_line(void)
{
	static lv_point_t bck_line_points[32][2] = {
			{{0,60},{800,60}},{{0,29},{160,29}},
			{{160,0},{160,60}},{{599,0},{599,60}},
			{{0,0},{0,419}},{{599,61},{599,420}},
			{{799,0},{799,418}},{{110,0},{110,60}},

			{{0,26},{200,26}},
			{{0,55},{200,55}},{{0,84},{200,84}},
			{{0,113},{200,113}},{{0,142},{200,142}},
			{{0,171},{200,171}},{{0,200},{200,200}},
			{{0,229},{200,229}},{{0,258},{200,258}},
			{{0,287},{200,287}},{{0,316},{200,316}},
			{{0,345},{200,345}},

			{{0,26},{200,26}},
			{{0,55},{200,55}},{{0,84},{200,84}},
			{{0,113},{200,113}},{{0,142},{200,142}},
			{{0,171},{200,171}},{{0,200},{200,200}},
			{{0,229},{200,229}},{{0,258},{200,258}},
			{{0,287},{200,287}},{{0,316},{200,316}},
			{{0,345},{200,345}},
	};//
		int i = 0;
		for(i = 0;i < 8;i++)
		{
			apprecv_bsc->bsc_chart_obj_line[i] = lv_line_create(recv_init_str->app_recv_father_obj, NULL);//创建
			lv_line_set_style(apprecv_bsc->bsc_chart_obj_line[i] , &apprecv_bsc->line_style);
			lv_obj_set_top(apprecv_bsc->bsc_chart_obj_line[i],true);
			lv_line_set_points(apprecv_bsc->bsc_chart_obj_line[i] ,bck_line_points[i], 2);
		}
		for(i = 8;i < 20;i++)
		{
			apprecv_bsc->bsc_chart_obj_line[i] = lv_line_create(apprecv_bsc->bsc_massage_bck[1], NULL);//创建
			lv_line_set_style(apprecv_bsc->bsc_chart_obj_line[i] , &apprecv_bsc->line_style_1);
			lv_obj_set_top(apprecv_bsc->bsc_chart_obj_line[i],true);
			lv_line_set_points(apprecv_bsc->bsc_chart_obj_line[i] ,bck_line_points[i], 2);
		}

		for(i = 20;i < 32;i++)
		{
			apprecv_bsc->bsc_chart_obj_line[i] = lv_line_create(apprecv_bsc->bsc_massage_bck[5], NULL);//创建
			lv_line_set_style(apprecv_bsc->bsc_chart_obj_line[i] , &apprecv_bsc->line_style_1);
			lv_obj_set_top(apprecv_bsc->bsc_chart_obj_line[i],true);
			lv_line_set_points(apprecv_bsc->bsc_chart_obj_line[i] ,bck_line_points[i], 2);
		}
		lv_line_set_style(apprecv_bsc->bsc_chart_obj_line[1] , &apprecv_bsc->line_style_1);
		lv_line_set_style(apprecv_bsc->bsc_chart_obj_line[4] , &apprecv_bsc->line_style_1);
		lv_line_set_style(apprecv_bsc->bsc_chart_obj_line[6] , &apprecv_bsc->line_style_1);
}
/*
 * 创建瀑布图需要的刻度线
 */
static void apprecv_wf_crt_line(bool if_init)
{
	static lv_point_t wf_line_points[17] = {
			{5,0},{0,0},{0,49},{5,49},{0,49},{0,99},
			{5,99},{0,99},{0,149},{5,149},{0,149},{0,199},
			{5,199},{0,199},{0,249},{5,249},{0,249},
	};//
	if(if_init == true)
	{
		apprecv_bsc->bsc_wf_obj_line = lv_line_create(apprecv_bsc->bsc_massage_bck[4], NULL);//创建
		lv_line_set_style(apprecv_bsc->bsc_wf_obj_line , &apprecv_bsc->menu_bck_style);
		lv_obj_set_top(apprecv_bsc->bsc_wf_obj_line,true);
	}
	lv_line_set_points(apprecv_bsc->bsc_wf_obj_line ,wf_line_points, 17);
}
/**
 * @brief initial scale ruler //瀑布图的比例
 * per_div_s 单位秒
 */
void recv_wf_init_scale(bool if_init,float per_div_s,lv_color_t color)
{
	int i=0;
	char buf[20];
	float temp_i = 0;
	for(i = 0; i < 6; i++ )
	{
		if(if_init == true)
		{
			apprecv_bsc->bsc_wf_scale_lab[i] = lv_label_create(apprecv_bsc->bsc_massage_bck[4],NULL);
			lv_obj_set_top(apprecv_bsc->bsc_wf_scale_lab[i],true);

		}
		apprecv_bsc->line_style.text.color = color;
		lv_obj_set_style(apprecv_bsc->bsc_wf_scale_lab[i], &apprecv_bsc->line_style);
		snprintf(buf,20,"%.1f",temp_i);
		lv_label_set_text(apprecv_bsc->bsc_wf_scale_lab[i],buf);
		lv_obj_set_hidden(apprecv_bsc->bsc_wf_scale_lab[i], false);
		temp_i = temp_i + per_div_s;
	}
	lv_label_set_text(apprecv_bsc->bsc_wf_scale_lab[0],"(S)");
	lv_obj_set_pos(apprecv_bsc->bsc_wf_scale_lab[0], 2, 0);
	lv_obj_set_pos(apprecv_bsc->bsc_wf_scale_lab[1], 7, 42);
	lv_obj_set_pos(apprecv_bsc->bsc_wf_scale_lab[2], 7, 93);
	lv_obj_set_pos(apprecv_bsc->bsc_wf_scale_lab[3], 7, 143);
	lv_obj_set_pos(apprecv_bsc->bsc_wf_scale_lab[4], 7, 193);
	lv_obj_set_pos(apprecv_bsc->bsc_wf_scale_lab[5], 2, 236);
}

/**
 * @brief initial scale ruler
 *  @param : if_init  是否是初始化
 * @param Ref:Reference level
 * @param dB_per_div: dB/div    1/2/5/10/20
 * 创建比例规则（初始化）(以及改变)
 */
//#define USE_OLD_WINDIS_STYLE

static void recv_init_scale(bool if_init,float Ref,float dB_per_div,uint8_t style)
{
	int i=0;
	char buf[40];
	float temp_i = Ref;

	if(if_init == true)
	{
		apprecv_bsc->bsc_FollowGainIcon = lv_label_create(apprecv_bsc->bsc_chart_obj,NULL);
		lv_obj_set_style(apprecv_bsc->bsc_FollowGainIcon, &apprecv_bsc->line_style);
		lv_obj_set_top(apprecv_bsc->bsc_FollowGainIcon,true);
		lv_label_set_recolor(apprecv_bsc->bsc_FollowGainIcon, true);
//		lv_obj_set_hidden(apprecv_bsc->bsc_FollowGainIcon, true);
	}
	recvGainFollowIconRefresh(style);
	for(i = 0;i < 4; i++)//bsc_windowdis_lab
	{
		if(if_init == true)
		{
			apprecv_bsc->bsc_windowdis_lab[i] = lv_label_create(apprecv_bsc->bsc_chart_obj,NULL);
			lv_obj_set_style(apprecv_bsc->bsc_windowdis_lab[i], &apprecv_bsc->line_style);
//			lv_obj_set_top(apprecv_bsc->bsc_windowdis_lab[i],true);
			if(i == 1 || i == 0)lv_label_set_recolor(apprecv_bsc->bsc_windowdis_lab[i], true);
		}
		if(i == 0)
		{
			snprintf(buf,40,"#FF0000 %s#",apprecv_bsc->lev_unit);
			lv_label_set_text(apprecv_bsc->bsc_windowdis_lab[i],buf);
			lv_obj_set_pos(apprecv_bsc->bsc_windowdis_lab[i], 5, 0);
		}
		else if(i == 1)
		{
			if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
			{
				if(apprecvSaveValue[apprecv_base_chan].IFGain_manual_byRef == true)
				{
					snprintf(buf,40,"IFGain:%ddB",apprecvSaveValue[apprecv_base_chan].IFGain_byRef);
				}
				else
				{
					snprintf(buf,40,"#FFFF00 IFGain:%ddB#",apprecvSaveValue[apprecv_base_chan].IFGain_byRef);
				}
			}
			else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
			{
				if(apprecvSaveValue[apprecv_base_chan].IFGain_manual_byAlc == true)
				{
					snprintf(buf,40,"IFGain:%ddB",apprecvSaveValue[apprecv_base_chan].IFGain_byAlc);
				}
				else
				{
					snprintf(buf,40,"#FFFF00 IFGain:%ddB#",apprecvSaveValue[apprecv_base_chan].IFGain_byAlc);
				}
			}

			lv_label_set_text(apprecv_bsc->bsc_windowdis_lab[i],buf);
			lv_obj_set_pos(apprecv_bsc->bsc_windowdis_lab[i], 65, 0);
		}
		else if(i == 2)
		{
			lv_obj_set_hidden(apprecv_bsc->bsc_windowdis_lab[i], false);
			if(apprecvSaveValue[apprecv_base_chan].levUnit_mode < 3)
			{
				if(apprecvSaveValue[apprecv_base_chan].LevOffset == 0)
				{
					lv_obj_set_hidden(apprecv_bsc->bsc_windowdis_lab[i], true);
				}
				else
				{
					snprintf(buf,40,"Offset:%.2fdB",apprecvSaveValue[apprecv_base_chan].LevOffset);
				}
			}
			else
			{
				snprintf(buf,40,"AntGain:%.2fdB",apprecvSaveValue[apprecv_base_chan].antGain);
			}
			lv_label_set_text(apprecv_bsc->bsc_windowdis_lab[i],buf);
			lv_obj_set_pos(apprecv_bsc->bsc_windowdis_lab[i], 65, 20);
		}
		else if(i == 3)
		{
			lv_obj_set_hidden(apprecv_bsc->bsc_windowdis_lab[i], false);
			if(apprecvSaveValue[apprecv_base_chan].LevOffset != 0 && apprecvSaveValue[apprecv_base_chan].levUnit_mode >= 3)
			{
				snprintf(buf,40,"Offset:%.2fdB",apprecvSaveValue[apprecv_base_chan].LevOffset);
			}
			else
			{
				lv_obj_set_hidden(apprecv_bsc->bsc_windowdis_lab[i], true);
			}
			lv_label_set_text(apprecv_bsc->bsc_windowdis_lab[i],buf);
			lv_obj_set_pos(apprecv_bsc->bsc_windowdis_lab[i], 65, 40);
		}
	}


	for(i = 0; i < 7; i++ )
	{
		if(if_init == true)
		{
			apprecv_bsc->bsc_scale_lab[i] = lv_label_create(apprecv_bsc->bsc_chart_obj,NULL);
			lv_obj_set_style(apprecv_bsc->bsc_scale_lab[i], &apprecv_bsc->line_style);
//			lv_obj_set_top(apprecv_bsc->bsc_scale_lab[i],true);
//			lv_label_set_body_draw(apprecv_bsc->bsc_scale_lab[i],true);
		}
		temp_i = temp_i - dB_per_div;
		snprintf(buf,40,"%.1f",temp_i);
		lv_label_set_text(apprecv_bsc->bsc_scale_lab[i],buf);
		lv_obj_set_hidden(apprecv_bsc->bsc_scale_lab[i], false);
	}

	switch(style)
		{
			case 0://1:1
			case 4:
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[0], 5, 16);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[1], 5, 38);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[2], 5, 60);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[3], 5, 83);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[4], 5, 105);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[5], 5, 128);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[6], 5, 149);
				lv_chart_get_div_obj(apprecv_bsc->bsc_chart_obj,apprecv_bsc->bsc_scale_lab);
				break;
			case 1:
			case 5:
				lv_obj_set_hidden(apprecv_bsc->bsc_scale_lab[0], true);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[1], 5, 16);
				lv_obj_set_hidden(apprecv_bsc->bsc_scale_lab[2], true);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[3], 5, 38);
				lv_obj_set_hidden(apprecv_bsc->bsc_scale_lab[4], true);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[5], 5, 59);
				lv_obj_set_hidden(apprecv_bsc->bsc_scale_lab[6], true);

				lv_obj_t *bsc_scale_lab[3];
				bsc_scale_lab[0] = apprecv_bsc->bsc_scale_lab[1];
				bsc_scale_lab[1] = apprecv_bsc->bsc_scale_lab[3];
				bsc_scale_lab[2] = apprecv_bsc->bsc_scale_lab[5];

				lv_chart_get_div_obj(apprecv_bsc->bsc_chart_obj,bsc_scale_lab);
				break;
			case 2:
			case 6:
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[0], 5, 27);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[1], 5, 60);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[2], 5, 94);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[3], 5, 128);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[4], 5, 161);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[5], 5, 195);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[6], 5, 228);
				lv_chart_get_div_obj(apprecv_bsc->bsc_chart_obj,apprecv_bsc->bsc_scale_lab);
				break;
			case  3:
			case  7:
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[0], 5, 36);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[1], 5, 78);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[2], 5, 120);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[3], 5, 163);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[4], 5, 206);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[5], 5, 248);
				lv_obj_set_pos(apprecv_bsc->bsc_scale_lab[6], 5, 290);
				lv_chart_get_div_obj(apprecv_bsc->bsc_chart_obj,apprecv_bsc->bsc_scale_lab);
				break;
			default:break;
		}
	lv_chart_set_range(apprecv_bsc->bsc_chart_obj, (int16_t)(Ref - dB_per_div * 8 + 0.5), (int16_t)(Ref + 0.5));
	if(if_init == false)
	{
		apprecv_wf_reflev_recover();
	}
}
static int apprecv_culNowdemodBwPosXDis(double now_demodBW,double now_span,uint8_t style)
{
	if(style < 4)
	{
		if(now_demodBW  >=  now_span * 2)
		{
			return 800;
		}
		else
		{
			return (int)(now_demodBW/now_span * 400 + 0.5);
		}
	}
	else
	{
		if(now_demodBW >=  now_span * 2)
		{
			return 600;
		}
		else
		{
			return (int)(now_demodBW/now_span * 300 + 0.5);
		}
	}
}
/********
 * if_init 是否初始化
 * style 表格的风格
 * if_dis  是否显示bw的白色框框 （0->关掉所有,1代表显示所有,2->只显示左边,3->只显示右边）
 */
static void apprecv_refreshDemodBwDisplay(uint8_t style,
		double now_demodBW,double now_span,int16_t now_marker_pos)
{
//	uint8_t style = appRecv_WinStyle;
	int nowPosX = 0;
//	printf_str("now disMode = %d\n",apprecvSaveValue[apprecv_base_chan].demodbw_dis_mode);
	switch(apprecvSaveValue[apprecv_base_chan].demodbw_dis_mode)
	{
		case 0://1:1
			nowPosX = apprecv_culNowdemodBwPosXDis(now_demodBW,now_span,style);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisLeftObj,true);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisRightObj,true);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisMrkObj,true);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisMrkLineObj,true);
			lv_obj_set_hidden(apprecv_bsc->bsc_span_bck_line,true);
			if(apprecv_bsc->WfDisMrkObj != NULL)
			lv_obj_set_hidden(apprecv_bsc->WfDisMrkObj,true);
			break;
		case 1:
			nowPosX = apprecv_culNowdemodBwPosXDis(now_demodBW,now_span,style);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisLeftObj,false);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisRightObj,false);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisMrkObj,false);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisMrkLineObj,false);
			lv_obj_set_hidden(apprecv_bsc->bsc_span_bck_line,false);
			if(apprecv_bsc->WfDisMrkObj != NULL)
			lv_obj_set_hidden(apprecv_bsc->WfDisMrkObj,false);
			break;
		case 2:
			nowPosX = apprecv_culNowdemodBwPosXDis(now_demodBW * 2,now_span,style);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisLeftObj,false);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisRightObj,true);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisMrkObj,false);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisMrkLineObj,false);
			lv_obj_set_hidden(apprecv_bsc->bsc_span_bck_line,false);
			if(apprecv_bsc->WfDisMrkObj != NULL)
			lv_obj_set_hidden(apprecv_bsc->WfDisMrkObj,false);
			break;
		case 3:
			nowPosX = apprecv_culNowdemodBwPosXDis(now_demodBW * 2,now_span,style);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisLeftObj,true);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisRightObj,false);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisMrkObj,false);
			lv_obj_set_hidden(apprecv_bsc->chartBwDisMrkLineObj,false);
			lv_obj_set_hidden(apprecv_bsc->bsc_span_bck_line,false);
			if(apprecv_bsc->WfDisMrkObj != NULL)
			lv_obj_set_hidden(apprecv_bsc->WfDisMrkObj,false);
			break;
		default:break;
	}
//	lv_obj_set_hidden(apprecv_bsc->chartBwDisMrkLineObj,true);
//	lv_obj_set_top(apprecv_bsc->bsc_chart_obj,true);
	nowPosX++;
	switch(style)
	{
		case 0://1:1
			lv_obj_set_size(apprecv_bsc->chartBwDisLeftObj, nowPosX, 180);
			lv_obj_set_size(apprecv_bsc->chartBwDisRightObj, nowPosX, 180);
			lv_obj_set_pos(apprecv_bsc->chartBwDisLeftObj,now_marker_pos - nowPosX,0);
			lv_obj_set_pos(apprecv_bsc->chartBwDisRightObj,now_marker_pos+1,0);break;
		case 1:
			lv_obj_set_size(apprecv_bsc->chartBwDisLeftObj, nowPosX, 90);
			lv_obj_set_size(apprecv_bsc->chartBwDisRightObj, nowPosX, 90);
			lv_obj_set_pos(apprecv_bsc->chartBwDisLeftObj,now_marker_pos - nowPosX,0);
			lv_obj_set_pos(apprecv_bsc->chartBwDisRightObj,now_marker_pos+1,0);break;
		case 2:
			lv_obj_set_size(apprecv_bsc->chartBwDisLeftObj, nowPosX, 270);
			lv_obj_set_size(apprecv_bsc->chartBwDisRightObj, nowPosX, 270);
			lv_obj_set_pos(apprecv_bsc->chartBwDisLeftObj,now_marker_pos - nowPosX,0);
			lv_obj_set_pos(apprecv_bsc->chartBwDisRightObj,now_marker_pos+1,0);break;
		case 3:
			lv_obj_set_size(apprecv_bsc->chartBwDisLeftObj, nowPosX, 341);
			lv_obj_set_size(apprecv_bsc->chartBwDisRightObj, nowPosX, 341);
			lv_obj_set_pos(apprecv_bsc->chartBwDisLeftObj,now_marker_pos - nowPosX,0);
			lv_obj_set_pos(apprecv_bsc->chartBwDisRightObj,now_marker_pos+1,0);break;
		case 4://1:1
			lv_obj_set_size(apprecv_bsc->chartBwDisLeftObj, nowPosX, 180);
			lv_obj_set_size(apprecv_bsc->chartBwDisRightObj, nowPosX, 180);
			lv_obj_set_pos(apprecv_bsc->chartBwDisLeftObj,now_marker_pos - nowPosX,0);
			lv_obj_set_pos(apprecv_bsc->chartBwDisRightObj,now_marker_pos+1,0);break;
		case 5:
			lv_obj_set_size(apprecv_bsc->chartBwDisLeftObj, nowPosX, 90);
			lv_obj_set_size(apprecv_bsc->chartBwDisRightObj, nowPosX, 90);
			lv_obj_set_pos(apprecv_bsc->chartBwDisLeftObj,now_marker_pos - nowPosX,0);
			lv_obj_set_pos(apprecv_bsc->chartBwDisRightObj,now_marker_pos+1,0);break;
		case 6:
			lv_obj_set_size(apprecv_bsc->chartBwDisLeftObj, nowPosX, 270);
			lv_obj_set_size(apprecv_bsc->chartBwDisRightObj, nowPosX, 270);
			lv_obj_set_pos(apprecv_bsc->chartBwDisLeftObj,now_marker_pos - nowPosX,0);
			lv_obj_set_pos(apprecv_bsc->chartBwDisRightObj,now_marker_pos+1,0);break;
		case 7:
			lv_obj_set_size(apprecv_bsc->chartBwDisLeftObj, nowPosX, 341);
			lv_obj_set_size(apprecv_bsc->chartBwDisRightObj, nowPosX, 341);
			lv_obj_set_pos(apprecv_bsc->chartBwDisLeftObj,now_marker_pos - nowPosX,0);
			lv_obj_set_pos(apprecv_bsc->chartBwDisRightObj,now_marker_pos+1,0);break;
		default:break;
	}
}
static  int64_t recvCalNowFreq(double center,double span_t,int now_point,int * bufptr);
static void apprecv_refresh_demodFreq(int now_point,int abs_ptr)
{
//	printf_str("now_point = %d\n",now_point);
	int64_t now_freq = 0;
	if((apprecvSaveValue[apprecv_base_chan].demod_status != 0) && (now_point != 400))
	 {
			int src_point = abs_ptr;
			now_freq = (int64_t)((apprecvSaveValue[apprecv_base_chan].center - recvRealSpan/2) * 1e6 +
					(recvRealSpan / RECV_GET_LEN) * 1e6 * src_point);
	 }
	 else
	 {
		 now_freq = (int64_t)(apprecvSaveValue[apprecv_base_chan].center * 1e6 + 0.5);
	 }
	extern int64_t recvMrkDemodFreqRealFreqGetFromFreq_int64_t(int64_t now_freq);
	int64_t freq_t  = recvMrkDemodFreqRealFreqGetFromFreq_int64_t(now_freq);

	apprecvSaveValue[apprecv_base_chan].demod_freq = freq_t;
	char buf_num[30],buf_unit[30],buf[30];
	calculate_str((double)freq_t/1e6,6,buf_num,buf_unit,true);
	snprintf(buf,30,"%s%s",buf_num,buf_unit);
//	printf_str("buf = %s\n",buf);
	lv_label_set_text(apprecv_bsc->bsc_span_bck[1],buf);
	lv_obj_align(apprecv_bsc->bsc_span_bck[1],apprecv_bsc->bsc_massage_bck[3],LV_ALIGN_CENTER,0,0);
}
//static int point_temp;
static void recvDemodMarkerEnterSet_refresh(double freq)
{
	extern double recvMrkDemodFreqRealFreqGetFromFreq(double now_freq);
	double freq_t  = recvMrkDemodFreqRealFreqGetFromFreq(freq);
//	point_temp = recv_dis->mrk_xy[recv_dis->marker_cnt].x;
	int64_t  now_freq_delta = (int64_t)((freq_t - apprecvSaveValue[apprecv_base_chan].center) * 1e6 + 0.5);
	recv_demod_freq_offset = now_freq_delta;
	recv_demod_is_sound_flag = apprecvSaveValue[apprecv_base_chan].demod_mode <= DEMOD_IQ;
	itf_recv_set_marker_demod_freq(now_freq_delta,recv_demod_is_sound_flag);

//	printf_str("freq = %f;freq_t = %f,	apprecvSaveValue[apprecv_base_chan].center = %f\n"
//			,freq,freq_t,apprecvSaveValue[apprecv_base_chan].center);

	apprecvSaveValue[apprecv_base_chan].demod_freq = (int64_t)(freq_t * 1e6 + 0.5);
	char buf_num[30],buf_unit[30],buf[30];
	calculate_str(freq_t,6,buf_num,buf_unit,true);
	snprintf(buf,30,"%s%s",buf_num,buf_unit);
//	printf_str("buf = %s\n",buf);
	lv_label_set_text(apprecv_bsc->bsc_span_bck[1],buf);
	lv_obj_align(apprecv_bsc->bsc_span_bck[1],apprecv_bsc->bsc_massage_bck[3],LV_ALIGN_CENTER,0,0);
	lv_obj_align(apprecv_bsc->bac_span_bck_M,apprecv_bsc->bsc_span_bck[1],LV_ALIGN_OUT_LEFT_MID,-7,0);
}
static void recvDemodFreqSetItf(int now_point)
{
	static int abs_ptr;
	abs_ptr = apprecv_bsc->fft_AbsPtr[now_point];
	if((apprecvSaveValue[apprecv_base_chan].demod_status != 0) && (now_point != 400))
	{
		 int64_t now_freq = (recvRealSpan / RECV_GET_LEN) * 1e6 * (abs_ptr - RECV_GET_LEN / 2);
		 int64_t center_freq = (int64_t)(apprecvSaveValue[apprecv_base_chan].center * 1e6 + 0.5);
		 extern int64_t recvMrkDemodFreqRealFreqGetFromFreq_int64_t(int64_t now_freq);
		 int64_t new_freq = recvMrkDemodFreqRealFreqGetFromFreq_int64_t(now_freq + center_freq) - center_freq;
		 recv_demod_freq_offset = new_freq;
		 recv_demod_is_sound_flag = apprecvSaveValue[apprecv_base_chan].demod_mode <= DEMOD_IQ;
		 itf_recv_set_marker_demod_freq(new_freq,recv_demod_is_sound_flag);
	}
	else
	{
		recv_demod_freq_offset = 0;
		recv_demod_is_sound_flag = apprecvSaveValue[apprecv_base_chan].demod_mode <= DEMOD_IQ;
		itf_recv_set_marker_demod_freq(0,recv_demod_is_sound_flag);
	}
	apprecv_refresh_demodFreq(now_point,abs_ptr);
}
extern apprecv_wf_t * apprecv_wf ;
static void apprecv_init_wf_marker(bool if_init,uint8_t style,int marker_pos,bool is_exit)
{
	if(is_exit == true)return;

	if(if_init == true)
	{
//		printf_str("WF_OBJ_CREATE\n");
		apprecv_bsc->WfDisMrkObj = lv_line_create(apprecv_wf->wf_obj, NULL);
		lv_obj_set_style(apprecv_bsc->WfDisMrkObj , &apprecv_bsc->menu_num_style_18_forDemodFreq);
	}
	if(apprecv_bsc->WfDisMrkObj == NULL)return;
	int wf_xyy = 16;
	int wf_xyx = marker_pos;
	static lv_point_t wf_dis_mrk_buf[17];

	if(style == 0 || style == 4)
	{
		wf_xyy = wf_xyy + 72;
	}
	else if(style == 1 || style == 5)
	{
		wf_xyy = wf_xyy + 117;
	}
	else if(style == 2 || style == 6)
	{
		wf_xyy = wf_xyy + 27;
	}
	else if(style == 3 || style == 7)
	{
		wf_xyy = wf_xyy + 1;
	}
	wf_xyy *= 2;
	wf_xyy -= 24;
	uint8_t base = 8;
	uint8_t temp_px = 0;
	for(temp_px=0; temp_px<base; temp_px++)
	{
		wf_dis_mrk_buf[temp_px*2+0].x = (wf_xyx -(base - temp_px));
		wf_dis_mrk_buf[temp_px*2+0].y = wf_xyy+(base - temp_px);
		wf_dis_mrk_buf[temp_px*2+1].x = (wf_xyx +(base - temp_px));
		wf_dis_mrk_buf[temp_px*2+1].y = wf_xyy+(base - temp_px);
	}
	wf_dis_mrk_buf[16].x = wf_xyx;
	wf_dis_mrk_buf[16].y = wf_xyy;
	lv_line_set_points(apprecv_bsc->WfDisMrkObj, wf_dis_mrk_buf, 17);
}
int16_t apprecv_GetMarkerPos(uint8_t style)
{
	int16_t marker_pos =0;
	uint8_t ix = 0;
	int16_t temp = 0;
	if(apprecvSaveValue[apprecv_base_chan].demod_status > 0 && apprecvSaveValue[apprecv_base_chan].demod_status < 5)
	{
		ix = apprecvSaveValue[apprecv_base_chan].demod_status - 1;
		if(ix > 3)ix = 0;
		if(recv_dis == NULL)
		{
			temp = 400;
		}
		else
		{
			temp = recv_dis->mrk_xy[ix].x;
		}
		if(style > 3)
		{
			marker_pos = (int16_t)((float) temp * 0.75 + 0.5);
		}
		else
		{
			marker_pos =  temp;
		}
	}
	else
	{
		if(style > 3)
		{
			marker_pos = 300;
		}
		else
		{
			marker_pos =  400;
		}
	}
	return marker_pos;
}
static void apprecv_init_chart_bwDis(bool if_init,uint8_t style,
		double now_demodBW,double now_span,bool is_refresh_freq_itf)
{
	int16_t marker_pos =0;
	marker_pos = apprecv_GetMarkerPos(style);
//	printf_str("marker _ pos = %d\n",marker_pos);
	if(if_init == true)
	{
		apprecv_bsc->chartBwDisLeftObj = lv_obj_create(apprecv_bsc->bsc_chart_obj,NULL);
		lv_obj_set_style(apprecv_bsc->chartBwDisLeftObj , &apprecv_bsc->chartBwDisstyle);
		apprecv_bsc->chartBwDisRightObj = lv_obj_create(apprecv_bsc->bsc_chart_obj,NULL);
		lv_obj_set_style(apprecv_bsc->chartBwDisRightObj , &apprecv_bsc->chartBwDisstyle);
		apprecv_bsc->chartBwDisMrkObj = lv_line_create(apprecv_bsc->bsc_chart_obj, NULL);
		lv_obj_set_style(apprecv_bsc->chartBwDisMrkObj , &apprecv_bsc->menu_num_style_18_forDemodFreq);
		apprecv_bsc->chartBwDisMrkLineObj = lv_line_create(apprecv_bsc->bsc_chart_obj, NULL);
		lv_obj_set_style(apprecv_bsc->chartBwDisMrkLineObj , &apprecv_bsc->chartBwDisstyle);
//		printf_str("obj_create = %d\n",marker_pos);
//		lv_obj_set_top(apprecv_bsc->chartBwDisMrkLineObj,false);
//		lv_obj_set_hidden(apprecv_bsc->chartBwDisMrkLineObj,true);
	}
	lv_obj_set_top(apprecv_bsc->bsc_chart_obj,true);
	if((if_init == false) && (is_refresh_freq_itf == true))
	{
		if(style > 3)
		{
			recvDemodFreqSetItf(marker_pos * 4/3);
		}
		else
		{
			recvDemodFreqSetItf(marker_pos);
		}
	}

//	printf_str("marker_pos = %d;apprecvSaveValue[apprecv_base_chan].demod_status = %d\n",marker_pos,apprecvSaveValue[apprecv_base_chan].demod_status);
	apprecv_refreshDemodBwDisplay(style,now_demodBW,now_span,marker_pos);

	int xyy = 16;
	int xyx = marker_pos;
	int temp_px = 0;
	static lv_point_t dis_mrk_buf[17];

	if(style == 0 || style == 4)
	{
		xyy = xyy + 81;
	}
	else if(style == 1 || style == 5)
	{
		xyy = xyy + 36;
	}
	else if(style == 2 || style == 6)
	{
		xyy = xyy + 126;
	}
	else if(style == 3 || style == 7)
	{
		xyy = xyy + 162;
	}
	xyy *= 2;
	xyy -= 24;
	int base = 8;
	for(temp_px=0; temp_px<base; temp_px++)
	{
		dis_mrk_buf[temp_px*2+0].x = (xyx -(base - temp_px));
		dis_mrk_buf[temp_px*2+0].y = xyy+(base - temp_px);
		dis_mrk_buf[temp_px*2+1].x = (xyx +(base - temp_px));
		dis_mrk_buf[temp_px*2+1].y = xyy+(base - temp_px);

//				printf_str("indexX%d = %d;",temp_px*2+0,dis_mrk_buf[temp_px*2+0].x);
//				printf_str("indexY%d = %d;",temp_px*2+0,dis_mrk_buf[temp_px*2+0].y);
//				printf_str("indexX%d = %d;",temp_px*2+1,dis_mrk_buf[temp_px*2+1].x);
//				printf_str("indexY%d = %d;\n",temp_px*2+1,dis_mrk_buf[temp_px*2+1].y);

	}

	dis_mrk_buf[16].x = xyx;
	dis_mrk_buf[16].y = xyy;
//			printf_str("indexX16 = %d;",dis_mrk_buf[17].x);
//			printf_str("indexY16 = %d;\n",dis_mrk_buf[17].y);
	lv_line_set_points(apprecv_bsc->chartBwDisMrkObj, dis_mrk_buf, 17);

	apprecv_init_wf_marker(false,style,marker_pos,if_init);


	static lv_point_t dis_mrk_line_buf[2];
	dis_mrk_line_buf[0].x = xyx;
	dis_mrk_line_buf[0].y = 0;

	dis_mrk_line_buf[1].x = xyx;
	dis_mrk_line_buf[1].y = xyy;
	lv_line_set_points(apprecv_bsc->chartBwDisMrkLineObj, dis_mrk_line_buf, 2);

	static lv_point_t dis_span_line_buf[2];
	if(style > 3)
	{
		if(xyx < 300)
		{
			dis_span_line_buf[0].x = xyx - 8;
		}
		else
		{
			dis_span_line_buf[0].x = xyx + 8;
		}
		dis_span_line_buf[1].x = 300;
	}
	else
	{
		if(xyx < 400)
		{
			dis_span_line_buf[0].x = xyx - 8;
		}
		else
		{
			dis_span_line_buf[0].x = xyx + 8;
		}
		dis_span_line_buf[1].x = 400;
	}

	dis_span_line_buf[0].y = 0;


	dis_span_line_buf[1].y = 0;
	lv_line_set_points(apprecv_bsc->bsc_span_bck_line, dis_span_line_buf, 2);


	if(style > 3)
	{
//		marker_pos = 300;
		if(marker_pos == 300)
		{
			lv_label_set_body_draw(apprecv_bsc->bsc_span_bck[1],false);
			lv_obj_set_hidden(apprecv_bsc->bsc_span_bck_line,true);
		}
		else
		{
			lv_label_set_body_draw(apprecv_bsc->bsc_span_bck[1],true);
			if(apprecvSaveValue[apprecv_base_chan].demodbw_dis_mode != 0)
			lv_obj_set_hidden(apprecv_bsc->bsc_span_bck_line,false);
		}
	}
	else
	{
//		marker_pos =  400;
		if(marker_pos == 400)
		{
			lv_label_set_body_draw(apprecv_bsc->bsc_span_bck[1],false);
			lv_obj_set_hidden(apprecv_bsc->bsc_span_bck_line,true);
		}
		else
		{
			lv_label_set_body_draw(apprecv_bsc->bsc_span_bck[1],true);
			if(apprecvSaveValue[apprecv_base_chan].demodbw_dis_mode != 0)
			lv_obj_set_hidden(apprecv_bsc->bsc_span_bck_line,false);
		}
	}
	if(apprecvSaveValue[apprecv_base_chan].demod_status > 0 && apprecvSaveValue[apprecv_base_chan].demod_status < 5)
	{
		lv_obj_set_hidden(apprecv_bsc->bac_span_bck_M,false);
		char buf[20];
		snprintf(buf,20,"M%d",apprecvSaveValue[apprecv_base_chan].demod_status);
		lv_label_set_text(apprecv_bsc->bac_span_bck_M,buf);
		lv_label_set_body_draw(apprecv_bsc->bac_span_bck_M,true);
		lv_obj_align(apprecv_bsc->bac_span_bck_M,apprecv_bsc->bsc_span_bck[1],LV_ALIGN_OUT_LEFT_MID,-7,0);

			switch(apprecvSaveValue[apprecv_base_chan].demod_status)
			{
				case(1):
					{
						apprecv_bsc->menu_num_style_18_forDemodFreq_M.body.main_color = LV_COLOR_MRK1;
						apprecv_bsc->menu_num_style_18_forDemodFreq_M.body.grad_color = LV_COLOR_MRK1;
						lv_obj_set_style(apprecv_bsc->bac_span_bck_M , &apprecv_bsc->menu_num_style_18_forDemodFreq_M);
						break;
					}
				case(2):
					{
						apprecv_bsc->menu_num_style_18_forDemodFreq_M.body.main_color = LV_COLOR_MRK2;
						apprecv_bsc->menu_num_style_18_forDemodFreq_M.body.grad_color = LV_COLOR_MRK2;
						lv_obj_set_style(apprecv_bsc->bac_span_bck_M , &apprecv_bsc->menu_num_style_18_forDemodFreq_M);
						break;
					}
				case(3):
					{
						apprecv_bsc->menu_num_style_18_forDemodFreq_M.body.main_color = LV_COLOR_MRK3;
						apprecv_bsc->menu_num_style_18_forDemodFreq_M.body.grad_color = LV_COLOR_MRK3;
						lv_obj_set_style(apprecv_bsc->bac_span_bck_M , &apprecv_bsc->menu_num_style_18_forDemodFreq_M);
						break;
					}
				case(4):
					{
						apprecv_bsc->menu_num_style_18_forDemodFreq_M.body.main_color = LV_COLOR_MRK4;
						apprecv_bsc->menu_num_style_18_forDemodFreq_M.body.grad_color = LV_COLOR_MRK4;
						lv_obj_set_style(apprecv_bsc->bac_span_bck_M , &apprecv_bsc->menu_num_style_18_forDemodFreq_M);
						break;
					}
		}
	}
	else
	{
		lv_obj_set_hidden(apprecv_bsc->bac_span_bck_M,true);
	}

}
void appRecv_markerDemodRefresh(uint8_t demod_status)
{
	apprecvSaveValue[apprecv_base_chan].demod_status = demod_status;
//	printf_str("apprecvSaveValue[apprecv_base_chan].demod_status  = %d\n",apprecvSaveValue[apprecv_base_chan].demod_status );
	apprecv_init_chart_bwDis(false,appRecv_WinStyle,
				apprecvSaveValue[apprecv_base_chan].demodbw/1000.0,apprecvSaveValue[apprecv_base_chan].span,true);
}
static void apprecv_wf_bck_init(bool if_init,uint8_t style)
{
	lv_obj_set_hidden(apprecv_bsc->bsc_massage_bck[4],false);
	switch(style)
		{
			case 0://1:1
				lv_obj_set_size(apprecv_bsc->bsc_massage_bck[4] , 799, 161);
				break;
			case 1:
				lv_obj_set_size(apprecv_bsc->bsc_massage_bck[4] , 799, 251);
				break;
			case 2:
				lv_obj_set_size(apprecv_bsc->bsc_massage_bck[4] , 799, 71);
				break;
			case 3:
				lv_obj_set_size(apprecv_bsc->bsc_massage_bck[4] , 799, 20);
				lv_obj_set_hidden(apprecv_bsc->bsc_massage_bck[4],true);
				break;
			case 4://1:1
				lv_obj_set_size(apprecv_bsc->bsc_massage_bck[4] , 599, 161);
				break;
			case 5:
				lv_obj_set_size(apprecv_bsc->bsc_massage_bck[4] , 599, 251);
				break;
			case 6:
				lv_obj_set_size(apprecv_bsc->bsc_massage_bck[4] , 599, 71);
				break;
			case 7:
				lv_obj_set_size(apprecv_bsc->bsc_massage_bck[4] , 599, 20);
				lv_obj_set_hidden(apprecv_bsc->bsc_massage_bck[4],true);
				break;
			default:break;
		}
	lv_obj_set_style(apprecv_bsc->bsc_massage_bck[4] , &apprecv_bsc->bar_bck_style);
	lv_obj_align(apprecv_bsc->bsc_massage_bck[4] ,apprecv_bsc->bsc_massage_bck[3],LV_ALIGN_OUT_BOTTOM_MID,0,0);
}
/*
 *创建表格（初始化）（调用划线函数和比例函数）
 *@param : if_init  是否是初始化
*chan = 0 = A
*chan = 1 = B
 */
static void apprecv_init_chart(bool if_init,uint8_t style,uint8_t chan)
{
	if(if_init == true)
	{
		/*创建表格1*/
		apprecv_bsc->bsc_chart_obj = lv_chart_create(recv_init_str->app_recv_father_obj, NULL);
		lv_obj_set_style(apprecv_bsc->bsc_chart_obj, &apprecv_bsc->chart_style);
		lv_obj_set_pos(apprecv_bsc->bsc_chart_obj,0,60);
		lv_chart_set_series_width(apprecv_bsc->bsc_chart_obj,1);//设置画线的宽度
		lv_chart_set_point_count(apprecv_bsc->bsc_chart_obj, RECVDISLEN);//设置画线的点数
		lv_chart_set_isNeed_label(apprecv_bsc->bsc_chart_obj,true);
//		lv_obj_set_top(apprecv_bsc->bsc_chart_obj,true);
	}
	switch(style)
	{
		case 0://1:1
			lv_obj_set_size(apprecv_bsc->bsc_chart_obj, RECVDISLEN, 180);
			lv_chart_set_div_line_count(apprecv_bsc->bsc_chart_obj, 7, 9);break;
		case 1:
			lv_obj_set_size(apprecv_bsc->bsc_chart_obj, RECVDISLEN, 90);
			lv_chart_set_div_line_count(apprecv_bsc->bsc_chart_obj, 3, 9);break;
		case 2:
			lv_obj_set_size(apprecv_bsc->bsc_chart_obj, RECVDISLEN, 270);
			lv_chart_set_div_line_count(apprecv_bsc->bsc_chart_obj, 7, 9);break;
		case 3:
			lv_obj_set_size(apprecv_bsc->bsc_chart_obj, RECVDISLEN, 341);
			lv_chart_set_div_line_count(apprecv_bsc->bsc_chart_obj, 7, 9);break;
		case 4://1:1
			lv_obj_set_size(apprecv_bsc->bsc_chart_obj, RECVDISLENmini, 180);
			lv_chart_set_div_line_count(apprecv_bsc->bsc_chart_obj, 7, 9);break;
		case 5:
			lv_obj_set_size(apprecv_bsc->bsc_chart_obj, RECVDISLENmini, 90);
			lv_chart_set_div_line_count(apprecv_bsc->bsc_chart_obj, 3, 9);break;
		case 6:
			lv_obj_set_size(apprecv_bsc->bsc_chart_obj, RECVDISLENmini, 270);
			lv_chart_set_div_line_count(apprecv_bsc->bsc_chart_obj, 7, 9);break;
		case 7:
			lv_obj_set_size(apprecv_bsc->bsc_chart_obj, RECVDISLENmini, 341);
			lv_chart_set_div_line_count(apprecv_bsc->bsc_chart_obj, 7, 9);break;
		default:break;
	}
//	if(style < 4)
//		lv_chart_set_point_count(apprecv_bsc->bsc_chart_obj, RECVDISLEN);//设置画线的点数
//	else
//		lv_chart_set_point_count(apprecv_bsc->bsc_chart_obj, RECVDISLENmini);//设置画线的点数
	recv_init_scale(if_init,apprecvSaveValue[chan].RefLev,apprecvSaveValue[chan].Ref_scale,style);
	if(if_init == true)
	{
		/*****创建其他副对象×××××××××××*/
		apprecv_init_other();
	}
	if(if_init == true)
	{
		/*创建多余的线条*/
		apprecv_basic_crt_line();
	}

	/*********根据风格调整副对象中span跟踪栏的宽度的××××××××××××*/
	if(style >= 4)
		lv_obj_set_size(apprecv_bsc->bsc_massage_bck[3] , 599, 20);
	else
		lv_obj_set_size(apprecv_bsc->bsc_massage_bck[3] , 799, 20);
	lv_obj_set_style(apprecv_bsc->bsc_massage_bck[3] , &apprecv_bsc->bar_bck_style);
	lv_obj_align(apprecv_bsc->bsc_massage_bck[3] ,apprecv_bsc->bsc_chart_obj,LV_ALIGN_OUT_BOTTOM_MID,-1,-1);
	/*********创建瀑布图的背景框××××××××*/

	apprecv_wf_bck_init( if_init,style);
	/*********创建表格底部的span宽度的起始和终止××××××××××××*/
	apprecv_init_span_dis_but(if_init,chan);
	/*********创建解调端带宽在频谱上显示的半透明框框××××××××××××*/
	apprecv_init_chart_bwDis(if_init,style,apprecvSaveValue[chan].demodbw/1000.0,apprecvSaveValue[chan].span,true);
	/****************根据风格判断是否有对象需要隐藏×××××××××××××××××*/
	mode_hid_dis_style1(style);
	if(if_init == false)
	{
		refresh_mrk_dis_pos(style);
		recvbsc_freq_refresh(style);
	}
	recv_init_other_demodbw(if_init,style);
	if(if_init == true)
	{
//		extern void display_for_ctcss_init(lv_obj_t * farther_obj);
//		display_for_ctcss_init(apprecv_bsc->bsc_chart_obj);

		extern void display_for_ctdt_init(lv_obj_t * farther_obj,bool display);
		if(apprecvSaveValue[apprecv_base_chan].ctcss_display == 1)
		{
			display_for_ctdt_init(lv_scr_act(),true);
		}
		else
		{
			display_for_ctdt_init(lv_scr_act(),false);
		}

	}
}
static void recv_init_other_demodbw(bool if_init,uint8_t style)
{
	int i = 0;
	char buf[30];
	if(if_init == true)
	{
		for(i = 0; i < 2;i++)
		{
			apprecv_bsc->bsc_massage_3bck[i] = lv_obj_create(apprecv_bsc->bsc_massage_bck[3],NULL);
			lv_obj_set_style(apprecv_bsc->bsc_massage_3bck[i] , &apprecv_bsc->bsc_massage_3bck_style);


			apprecv_bsc->demodBwDisObj[i] = lv_label_create(apprecv_bsc->bsc_massage_3bck[i],NULL);
			lv_obj_set_style(apprecv_bsc->demodBwDisObj[i], &apprecv_bsc->demod_bw_style);
		}
	}
	for(i = 0; i < 2;i++)
	{
		if(style >= 4)
		{
			lv_obj_set_size(apprecv_bsc->bsc_massage_3bck[i] , 299, 20);
		}
		else
		{
			lv_obj_set_size(apprecv_bsc->bsc_massage_3bck[i] , 399, 20);
		}
	}

	if(style >= 4)
	{
		lv_obj_set_pos(apprecv_bsc->bsc_massage_3bck[0],0,0);
		lv_obj_set_pos(apprecv_bsc->bsc_massage_3bck[1],299,0);
	}
	else
	{
		lv_obj_set_pos(apprecv_bsc->bsc_massage_3bck[0],0,0);
		lv_obj_set_pos(apprecv_bsc->bsc_massage_3bck[1],399,0);
	}


	if(style <4)
	{
		lv_obj_set_hidden(apprecv_bsc->demodBwDisObj[1],false);
		switch(apprecvSaveValue[apprecv_base_chan].demod_mode)
		{
			case DEMOD_OFF:	snprintf(buf,30,"%s%s",cp_recv_Demod1[str_recv.en_lan][APP_RECEIVER_NAME],"OFF");break;
			case DEMOD_AM:	snprintf(buf,30,"%s%s",cp_recv_Demod1[str_recv.en_lan][APP_RECEIVER_NAME],cp_recv_demodulatorAM[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_FM:	snprintf(buf,30,"%s%s",cp_recv_Demod1[str_recv.en_lan][APP_RECEIVER_NAME],cp_recv_demodulatorFM[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_USB:	snprintf(buf,30,"%s%s",cp_recv_Demod1[str_recv.en_lan][APP_RECEIVER_NAME],cp_recv_demodulatorUsb[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_LSB:	snprintf(buf,30,"%s%s",cp_recv_Demod1[str_recv.en_lan][APP_RECEIVER_NAME],cp_recv_demodulatorLsb[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_CW:	snprintf(buf,30,"%s%s",cp_recv_Demod1[str_recv.en_lan][APP_RECEIVER_NAME],cp_recv_demodulatorCW[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_IQ:	snprintf(buf,30,"%s%s",cp_recv_Demod1[str_recv.en_lan][APP_RECEIVER_NAME],"IQ");break;
			default:break;
		}

		if(apprecvSaveValue[apprecv_base_chan].demod_mode_onoff == 0)
		{
			snprintf(buf,30,"%s%s",cp_recv_Demod1[str_recv.en_lan][APP_RECEIVER_NAME],"OFF");
		}

		lv_label_set_text(apprecv_bsc->demodBwDisObj[0],buf);
		lv_obj_align(apprecv_bsc->demodBwDisObj[0] ,apprecv_bsc->bsc_massage_3bck[0],LV_ALIGN_CENTER,0,0);

		char buf_num[100],buf_unit[100];
		calculate_str(apprecvSaveValue[apprecv_base_chan].demodbw/1000.0,6,buf_num,buf_unit,false);
		snprintf(buf,30,"%s%s%s",cp_recv_BW1[str_recv.en_lan][APP_RECEIVER_NAME],buf_num,buf_unit);
		lv_label_set_text(apprecv_bsc->demodBwDisObj[1],buf);
		lv_obj_align(apprecv_bsc->demodBwDisObj[1] ,apprecv_bsc->bsc_massage_3bck[1],LV_ALIGN_CENTER,0,0);
	}
	else
	{
		switch(apprecvSaveValue[apprecv_base_chan].demod_mode)
		{
			case DEMOD_OFF:	snprintf(buf,30,"%s","OFF");break;
			case DEMOD_AM:	snprintf(buf,30,"%s",cp_recv_demodulatorAM[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_FM:	snprintf(buf,30,"%s",cp_recv_demodulatorFM[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_USB:	snprintf(buf,30,"%s",cp_recv_demodulatorUsb[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_LSB:	snprintf(buf,30,"%s",cp_recv_demodulatorLsb[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_CW:	snprintf(buf,30,"%s",cp_recv_demodulatorCW[str_recv.en_lan][APP_RECEIVER_NAME]);break;
			case DEMOD_IQ:	snprintf(buf,30,"%s","IQ");break;
			default:break;
		}
		if(apprecvSaveValue[apprecv_base_chan].demod_mode_onoff == 0)
		{
			snprintf(buf,30,"%s","OFF");
		}
		lv_label_set_text(apprecv_bsc->demodBwDisObj[0],buf);
		lv_obj_align(apprecv_bsc->demodBwDisObj[0] ,apprecv_bsc->bsc_massage_3bck[0],LV_ALIGN_CENTER,0,0);

		lv_obj_set_hidden(apprecv_bsc->demodBwDisObj[1],true);
	}
}
void recvRefreshDemodModeAndBWForDisplayMid(void)
{
	recv_init_other_demodbw(false,appRecv_WinStyle);
}
/*apprecv_init_span_dis_but ：设置下面span状态栏的起始和结束
 *chan:通道
 * @param : if_init  是否是初始化
 */
static void apprecv_init_span_dis_but(bool if_init,uint8_t chan)
{
//	printf_str("span = %lf\n",apprecvSaveValue[chan].span);
	char buf_num[100],buf_unit[100];
	char buf[100];
	int i = 0;
	if(if_init == true)
	{
		for(i = 0;i < 3;i++)
		{
			apprecv_bsc->bsc_span_bck[i] = lv_label_create(apprecv_bsc->bsc_massage_bck[3],NULL);
			if(i != 1)
			lv_obj_set_style(apprecv_bsc->bsc_span_bck[i] , &apprecv_bsc->menu_num_style_18);
			else
			{
				lv_obj_set_style(apprecv_bsc->bsc_span_bck[i] , &apprecv_bsc->menu_num_style_18_forDemodFreq);
			}
		}
		apprecv_bsc->bsc_span_bck_line = lv_line_create(apprecv_bsc->bsc_massage_bck[3], NULL);
		lv_obj_set_style(apprecv_bsc->bsc_span_bck_line , &apprecv_bsc->menu_num_style_18_forDemodFreq);

		apprecv_bsc->bac_span_bck_M = lv_label_create(apprecv_bsc->bsc_massage_bck[3], NULL);
		lv_obj_set_style(apprecv_bsc->bac_span_bck_M , &apprecv_bsc->menu_num_style_18_forDemodFreq_M);
	}
//	calculate_str(apprecvSaveValue[chan].center -  apprecvSaveValue[chan].span / 2.0,6,buf_num,buf_unit,true);
	calculate_str(apprecvSaveValue[chan].span / 2.0,6,buf_num,buf_unit,true);
	snprintf(buf,100,"-%s%s",buf_num,buf_unit);
	lv_label_set_text(apprecv_bsc->bsc_span_bck[0],buf);
	lv_obj_align(apprecv_bsc->bsc_span_bck[0],apprecv_bsc->bsc_massage_bck[3],LV_ALIGN_IN_LEFT_MID,3,0);

//	calculate_str(apprecvSaveValue[chan].center,6,buf_num,buf_unit,true);
//	snprintf(buf,100,"%s%s",buf_num,buf_unit);
//	lv_label_set_text(apprecv_bsc->bsc_span_bck[1],buf);
//	lv_obj_align(apprecv_bsc->bsc_span_bck[1],apprecv_bsc->bsc_massage_bck[3],LV_ALIGN_CENTER,0,0);

//	calculate_str(apprecvSaveValue[chan].center +  apprecvSaveValue[chan].span / 2.0,6,buf_num,buf_unit,true);
	calculate_str(apprecvSaveValue[chan].span / 2.0,6,buf_num,buf_unit,true);
	snprintf(buf,100,"+%s%s",buf_num,buf_unit);
	lv_label_set_text(apprecv_bsc->bsc_span_bck[2],buf);
	lv_obj_align(apprecv_bsc->bsc_span_bck[2],apprecv_bsc->bsc_massage_bck[3],LV_ALIGN_IN_RIGHT_MID,0,0);
}
/*
 * 创建数字按键的对象,这里使用了这两种按键,所有创建两种,并创建显示幅度差和相位差的背景
 */
static void apprecv_init_other(void)
{
	if(pubNumKey == NULL)
	{
		pubNumKey = (PubNumkey_t*)realloc(pubNumKey,sizeof(PubNumkey_t));
		memset(pubNumKey,0,sizeof(PubNumkey_t));
	}
	int i = 0;
	for(i = 0;i < 6;i++)
	{
		apprecv_bsc->bsc_massage_bck[i] = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
		lv_obj_set_style(apprecv_bsc->bsc_massage_bck[i] , &apprecv_bsc->menu_num_style);
	}
	apprecv_bsc->bsc_massage_bck_next = lv_obj_create(apprecv_bsc->bsc_massage_bck[2],NULL);
	lv_obj_set_style(apprecv_bsc->bsc_massage_bck_next , &apprecv_bsc->bar_bck_style);

	/********************创建level的模板父对象××××××××××××××*/
	lv_obj_set_size(apprecv_bsc->bsc_massage_bck[0] , 200, 60);
	lv_obj_set_pos(apprecv_bsc->bsc_massage_bck[0] ,600,0);
	/********************创建demod的模板父对象××××××××××××××*/
	lv_obj_set_size(apprecv_bsc->bsc_massage_bck[1] , 200, 359);
	lv_obj_set_pos(apprecv_bsc->bsc_massage_bck[1] ,600,61);
//	/********************创建AF的模板父对象××××××××××××××*/
	lv_obj_set_size(apprecv_bsc->bsc_massage_bck[5] , 200, 359);
	lv_obj_set_pos(apprecv_bsc->bsc_massage_bck[5] ,600,61);
	/********************创建freq的模板父对象××××××××××××××*/
	lv_obj_set_size(apprecv_bsc->bsc_massage_bck[2] , 438, 60);
	lv_obj_set_pos(apprecv_bsc->bsc_massage_bck[2] ,161,0);
	/********************创建freq的模板子对象,span的父对象××××××××××××××*/
	lv_obj_set_size(apprecv_bsc->bsc_massage_bck_next , 438, 25);
	lv_obj_set_pos(apprecv_bsc->bsc_massage_bck_next ,0,35);
}

void mode_hid_dis_style1(uint8_t style)
{
//	printf_str("style = %d \n",apprecv_bsc->DisModu_flag);
	bool hd = true;
	if(style >= 4)
	{
		hd = false;
		if(apprecv_bsc->DisModu_flag == true)
		{

			lv_obj_set_hidden(apprecv_bsc->bsc_massage_bck[1],false);
			lv_obj_set_hidden(apprecv_bsc->bsc_massage_bck[5],true);
			apprecv_bsc->DisModu_flag = false;
		}
		if(apprecv_bsc->DisAF_flag == true)
		{
			lv_obj_set_hidden(apprecv_bsc->bsc_massage_bck[1],true);
			lv_obj_set_hidden(apprecv_bsc->bsc_massage_bck[5],false);
			apprecv_bsc->DisAF_flag = false;
		}
	}
	else
	{
		lv_obj_set_hidden(apprecv_bsc->bsc_massage_bck[1],hd);
		lv_obj_set_hidden(apprecv_bsc->bsc_massage_bck[5],hd);
	}
	lv_obj_set_hidden(apprecv_bsc->bsc_chart_obj_line[5],hd);
}
void appRecv_refresh_levUnit(void)
{
//	printf_str("now Change unit\n");
	switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
	{
		case 0:	snprintf(apprecv_bsc->lev_unit,20,"%s","dBm");break;
		case 1:	snprintf(apprecv_bsc->lev_unit,20,"%s","dBμV");break;
		case 2:	snprintf(apprecv_bsc->lev_unit,20,"%s","dBμA");break;
		case 3:	snprintf(apprecv_bsc->lev_unit,20,"%s","dBμV/m");break;
		case 4:	snprintf(apprecv_bsc->lev_unit,20,"%s","dBW/m²");break;
		default:snprintf(apprecv_bsc->lev_unit,20,"%s","dBm");break;
	}
}
void appRecv_refresh_modulevUnit(void)
{
	switch(apprecvSaveValue[apprecv_base_chan].modulevUnit_mode)
	{
		case 0:	snprintf(apprecv_bsc->modulev_unit,20,"%s","dBm");break;
		case 1:	snprintf(apprecv_bsc->modulev_unit,20,"%s","dBμV");break;
		case 2:	snprintf(apprecv_bsc->modulev_unit,20,"%s","dBμA");break;
		case 3:	snprintf(apprecv_bsc->modulev_unit,20,"%s","dBμV/m");break;
		case 4:	snprintf(apprecv_bsc->modulev_unit,20,"%s","dBW/m²");break;
		default:snprintf(apprecv_bsc->modulev_unit,20,"%s","dBm");break;
	}
}
static void itf_refresh_detMode(void)
{
	switch(apprecvSaveValue[apprecv_base_chan].det_mode)
	{
		case 0:	itf_rec_det_set(PEAK);break;
		case 1:	itf_rec_det_set(NPEAK);break;
		case 2:	itf_rec_det_set(AVERAGE);break;
		case 3:	itf_rec_det_set(RMS);break;
		case 4:	itf_rec_det_set(APEAK);break;
		case 5:	itf_rec_det_set(SAMPLE);break;
		case 6:	itf_rec_det_set(NONE);break;
		default:itf_rec_det_set(PEAK);break;
	}
}
static void itf_refresh_levdetMode(void)
{
	switch(apprecvSaveValue[apprecv_base_chan].lev_det_mode)
	{
		case 0:	itf_rec_levdet_set(PEAK);break;
		case 1:	itf_rec_levdet_set(NPEAK);break;
		case 2:	itf_rec_levdet_set(AVERAGE);break;
		case 3:	itf_rec_levdet_set(RMS);break;
		case 4:	itf_rec_levdet_set(NONE);break;
		default:itf_rec_levdet_set(PEAK);break;
	}
}
static void apprecv_refresh_attRef(void)
{
	recvGainRefATTAMPIFGainRefresh(2);
	recvGainRefATTAMPIFGainRefresh(0);
	recv_init_scale(false,apprecvSaveValue[apprecv_base_chan].RefLev,apprecvSaveValue[apprecv_base_chan].Ref_scale,
			appRecv_WinStyle);
}

static void apprecv_refresh_ref_dbdivForChgCenter(float old_ref)
{
//		float new_ref = 0.0;
		switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
		{
			case 3:
			{
				apprecvSaveValue[apprecv_base_chan].RefLev = old_ref + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset + 0.005;
			}break;
			case 4:
			{
				apprecvSaveValue[apprecv_base_chan].RefLev = old_ref + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset + 0.005;
			}break;
		}
		apprecv_refresh_attRef();
}
static void recvRfreshDet(void)
{
	switch(apprecvSaveValue[apprecv_base_chan].det_mode)
	{
		case 0:	lv_label_set_text(apprecv_bsc->det_obj,"Pk.");	break;
		case 1:	lv_label_set_text(apprecv_bsc->det_obj,"NPk.");break;
		case 2:	lv_label_set_text(apprecv_bsc->det_obj,"Avg.");	break;
		case 3:	lv_label_set_text(apprecv_bsc->det_obj,"RMS");	break;
		case 4:	lv_label_set_text(apprecv_bsc->det_obj,"APk.");	break;
		case 5:	lv_label_set_text(apprecv_bsc->det_obj,"Sp.");	break;
		case 6:	lv_label_set_text(apprecv_bsc->det_obj,"None");	break;
		default:break;
	}
	lv_obj_align(apprecv_bsc->det_obj,apprecv_bsc->bsc_massage_bck_next,LV_ALIGN_IN_RIGHT_MID,-3,1);
	lv_obj_align(apprecv_bsc->det_top_obj,apprecv_bsc->det_obj,LV_ALIGN_OUT_LEFT_MID,-10,0);
	itf_refresh_detMode();
}

float UNIT_ADD_DBUV_M1(void)
{
	float freq = (float)apprecvSaveValue[apprecv_base_chan].center;
	int64_t freq_temp1 = (int64_t)(apprecvSaveValue[apprecv_base_chan].center *1e6);
	static int64_t freq_temp = -1;
	static float logfreq = -1;
	if(freq_temp != freq_temp1)
	{
		if(freq <= 0.000001)
		{
			freq = 0.000001;
		}
		logfreq = (77.23 + 20*log10f(freq));
		freq_temp = freq_temp1;
	}
	return logfreq - apprecvSaveValue[apprecv_base_chan].antGain;
}

float UNIT_ADD_DBW_M2(void)
{
	float freq = (float)apprecvSaveValue[apprecv_base_chan].center;
	int64_t freq_temp1 = (int64_t)(apprecvSaveValue[apprecv_base_chan].center *1e6);
	static int64_t freq_temp = -1;
	static float logfreq = -1;
	if(freq_temp != freq_temp1)
	{
		if(freq <= 0.000001)
		{
			freq = 0.000001;
		}
		logfreq =  -68.55 + 20*log10f(freq);
		freq_temp = freq_temp1;
//		printf_str("-1-\n");
	}
	return logfreq - apprecvSaveValue[apprecv_base_chan].antGain ;
}
float recvRefToDBM(float *ref,uint8_t levUnit_mode)
{
	float ref_dB = 0;
	switch(levUnit_mode)
	{
		case 0:
		{
			ref_dB = *ref - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		}
		case 1:
		{
			ref_dB = *ref - 107.0 - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		}
		case 2:
		{
			ref_dB = *ref - 73.0 - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		}
		case 3:
		{
			ref_dB = *ref - UNIT_ADD_DBUV_M1() - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		}
		case 4:
		{
			ref_dB = *ref - UNIT_ADD_DBW_M2() - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		}
	}
	return ref_dB;
}

static void recvRfreshLevDet(void)
{
	switch(apprecvSaveValue[apprecv_base_chan].lev_det_mode)
	{
		case 0:	lv_label_set_text(apprecv_bsc->lev_det_obj,"Pk.");	break;
		case 1:	lv_label_set_text(apprecv_bsc->lev_det_obj,"NPk.");break;
		case 2:	lv_label_set_text(apprecv_bsc->lev_det_obj,"Avg.");	break;
		case 3:	lv_label_set_text(apprecv_bsc->lev_det_obj,"RMS");	break;
		case 4:	lv_label_set_text(apprecv_bsc->lev_det_obj,"None");	break;
		default:break;
	}
	lv_obj_align(apprecv_bsc->lev_det_obj,apprecv_bsc->lev_det_top_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
	itf_refresh_levdetMode();
}

static void recvRfreshDemod(void)
{
    static const char *const modes[] = {"OFF", "FM", "AM", "USB", "LSB", "CW", "IQ"};
    const unsigned mode = apprecvSaveValue[apprecv_base_chan].demod_mode;
    const int base_id = 0;
    const char *disp_demod_buf = mode <= DEMOD_IQ && apprecvSaveValue[apprecv_base_chan].demod_mode_onoff
        ? modes[mode] : modes[DEMOD_OFF];
    if (apprecvSaveValue[apprecv_base_chan].demodbw_dis_mode != 0)
        apprecvSaveValue[apprecv_base_chan].demodbw_dis_mode = 1;
    lv_label_set_text(apprecv_bsc->ms_obj[base_id].num_txt,disp_demod_buf);


	apprecv_init_chart_bwDis(false,appRecv_WinStyle,
				apprecvSaveValue[apprecv_base_chan].demodbw/1000.0,apprecvSaveValue[apprecv_base_chan].span,true);

	lv_obj_align(apprecv_bsc->ms_obj[base_id].num_txt,apprecv_bsc->ms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	if(apprecvSaveValue[apprecv_base_chan].demod_mode_onoff == 0)
	{
		ift_recv_demod_mode(DEMOD_OFF);
	}
	else
	{
		ift_recv_demod_mode(apprecvSaveValue[apprecv_base_chan].demod_mode);
	}
	recvRefreshCWTone();
	recv_init_other_demodbw(false,appRecv_WinStyle);
}


static void recvRetrundBmToUnit(float * data)
{
	switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
	{
		case 0:	*data = *data + 0 + apprecvSaveValue[apprecv_base_chan].LevOffset;	break;
		case 1:	*data = *data + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		case 2:	*data = *data + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;	break;
		case 3:	*data = *data + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		case 4:	*data = *data + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		default:break;
	}
}
static void recvModuRetrundBmToUnit(float * data)
{
	switch(apprecvSaveValue[apprecv_base_chan].modulevUnit_mode)
	{
		case 0:	*data = *data + 0 + apprecvSaveValue[apprecv_base_chan].LevOffset;	break;
		case 1:	*data = *data + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		case 2:	*data = *data + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;	break;
		case 3:	*data = *data + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		case 4:	*data = *data + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		default:break;
	}
}

static void recvRefreshAboutUnit(void)
{
	apprecv_refresh_attRef();
}
static void recv_vfo_segmentation_init(void)
{
	apprecv_bsc->vfo_seg_obj = lv_label_create(apprecv_bsc->bsc_massage_bck[2],NULL);
	lv_obj_set_style(apprecv_bsc->vfo_seg_obj,&apprecv_bsc->vfo_segMsg_style);
	lv_label_set_body_draw(apprecv_bsc->vfo_seg_obj,true);
	lv_label_set_text(apprecv_bsc->vfo_seg_obj,"S");
	lv_obj_align(apprecv_bsc->vfo_seg_obj,apprecv_bsc->bsc_massage_bck[2],LV_ALIGN_IN_TOP_RIGHT,-2,-2);
	lv_obj_set_hidden(apprecv_bsc->vfo_seg_obj,true);
}

static void recv_ctdtcss_icon_init(void)
{
	apprecv_bsc->vfo_ctdtcss_icon_obj = lv_label_create(apprecv_bsc->bsc_massage_bck[2],NULL);
	lv_obj_set_style(apprecv_bsc->vfo_ctdtcss_icon_obj,&apprecv_bsc->vfo_segMsg_style);
	lv_label_set_body_draw(apprecv_bsc->vfo_ctdtcss_icon_obj,true);
	lv_label_set_text(apprecv_bsc->vfo_ctdtcss_icon_obj,"CT");
	lv_obj_align(apprecv_bsc->vfo_ctdtcss_icon_obj,apprecv_bsc->bsc_massage_bck[2],LV_ALIGN_IN_TOP_RIGHT,-2,14);
	lv_obj_set_hidden(apprecv_bsc->vfo_ctdtcss_icon_obj,true);
}
void recv_vfo_segmentation_icon_refresh(void)
{
	if(apprecv_base_chan != 2)
	{
		if(cfg_set_value.vfo_segmentation == 1)
		{
			lv_obj_set_hidden(apprecv_bsc->vfo_seg_obj,false);
		}
		else
		{
			lv_obj_set_hidden(apprecv_bsc->vfo_seg_obj,true);
		}
	}
	else
	{
		lv_obj_set_hidden(apprecv_bsc->vfo_seg_obj,true);
	}
}

void recv_ctdtcss_icon_refresh(void)
{
	if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 1 || apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 2)
	{
		lv_obj_set_hidden(apprecv_bsc->vfo_ctdtcss_icon_obj,false);
		if(apprecvSaveValue[apprecv_base_chan].ctdtsql_mode == 1)
			lv_label_set_text(apprecv_bsc->vfo_ctdtcss_icon_obj,"CTS");
		else
			lv_label_set_text(apprecv_bsc->vfo_ctdtcss_icon_obj,"DCS");
		lv_obj_align(apprecv_bsc->vfo_ctdtcss_icon_obj,apprecv_bsc->bsc_massage_bck[2],LV_ALIGN_IN_TOP_RIGHT,-2,14);
	}
	else
	{
		lv_obj_set_hidden(apprecv_bsc->vfo_ctdtcss_icon_obj,true);
	}

}
int recv_shift_dot_vfo_segmentation_chg(void * param)
{
	if(cfg_set_value.vfo_segmentation == 1)
	{
		cfg_set_value.vfo_segmentation = 0;
	}
	else
	{
		cfg_set_value.vfo_segmentation = 1;
	}
	recv_vfo_segmentation_icon_refresh();
	return 0;
}
/*
 *创建基本设置项,中心,扫宽,参考,等,基本对象
*chan = 0 = A
*chan = 1 = B
 */
static void apprecv_crt_status_top(uint8_t chan)
{
	char buf_num[100],buf_unit[100];
	memset(buf_num,0,sizeof(char)*100);
	memset(buf_unit,0,sizeof(char)*100);
    /*************LEV***********************/
	/***********************lev det*****************/
	apprecv_bsc->lev_det_top_obj = lv_label_create(apprecv_bsc->bsc_massage_bck[0],NULL);
	lv_obj_set_style(apprecv_bsc->lev_det_top_obj,&apprecv_bsc->menu_bck_style_18);
	lv_label_set_text(apprecv_bsc->lev_det_top_obj,"DET");
	lv_label_set_body_draw(apprecv_bsc->lev_det_top_obj,true);
	lv_obj_set_pos(apprecv_bsc->lev_det_top_obj,5,0);

	apprecv_bsc->lev_det_obj = lv_label_create(apprecv_bsc->bsc_massage_bck[0],NULL);
	lv_obj_set_style(apprecv_bsc->lev_det_obj,&apprecv_bsc->menu_num_style_18);
	recvRfreshLevDet();



	apprecv_bsc->lev_obj.num_txt = lv_label_create(apprecv_bsc->bsc_massage_bck[0],NULL);
	lv_obj_set_style(apprecv_bsc->lev_obj.num_txt,&apprecv_bsc->menu_style_ob);
	snprintf(buf_num,100,"%.2f",apprecv_bsc->peak_lev);
	lv_label_set_text(apprecv_bsc->lev_obj.num_txt,buf_num);
	lv_obj_align(apprecv_bsc->lev_obj.num_txt,apprecv_bsc->bsc_massage_bck[0],LV_ALIGN_IN_BOTTOM_MID,0,0);

	apprecv_bsc->lev_obj.obj_unit = lv_label_create(apprecv_bsc->bsc_massage_bck[0],NULL);
	lv_obj_set_style(apprecv_bsc->lev_obj.obj_unit,&apprecv_bsc->peak_lev_unit_style);
	appRecv_refresh_levUnit();
	appRecv_refresh_modulevUnit();
	snprintf(buf_num,100,"%s",apprecv_bsc->lev_unit);
	lv_label_set_text(apprecv_bsc->lev_obj.obj_unit,buf_num);
	lv_obj_align(apprecv_bsc->lev_obj.obj_unit,apprecv_bsc->bsc_massage_bck[0],LV_ALIGN_IN_TOP_RIGHT,-5,0);
   /****************chan********************/
	apprecv_bsc->chan_obj = lv_label_create(apprecv_bsc->bsc_massage_bck[2],NULL);
	lv_obj_set_style(apprecv_bsc->chan_obj,&apprecv_bsc->menu_style_ob);
	lv_label_set_body_draw(apprecv_bsc->chan_obj,true);
	lv_obj_set_pos(apprecv_bsc->chan_obj,5,-2);
	if(chan == 1)
		lv_label_set_text(apprecv_bsc->chan_obj, "B");
	else if(chan == 0)
		lv_label_set_text(apprecv_bsc->chan_obj, "A");
	else if(chan == 2)
	{
		snprintf(buf_num,100,"C%s",apprecvSaveValue[chan].data_ID);
		lv_label_set_text(apprecv_bsc->chan_obj,buf_num);
	}
	else if(chan == 3)
	{
		snprintf(buf_num,100,"P%s",apprecvSaveValue[chan].data_ID);
//		printf_str("buf_num = ^^^^%s^^^\n",buf_num);
		lv_label_set_text(apprecv_bsc->chan_obj,buf_num);
	}
    /******************center FREQ *********************/
	apprecv_bsc->freq_obj.obj_txt = lv_label_create(apprecv_bsc->bsc_massage_bck[2],NULL);
	lv_obj_set_style(apprecv_bsc->freq_obj.obj_txt,&apprecv_bsc->menu_style_ob_txt);
	lv_label_set_body_draw(apprecv_bsc->freq_obj.obj_txt,true);

	apprecv_bsc->freq_obj.num_txt = lv_label_create(apprecv_bsc->bsc_massage_bck[2],NULL);
	lv_obj_set_style(apprecv_bsc->freq_obj.num_txt,&apprecv_bsc->menu_style_ob_txt);

	apprecv_bsc->freq_obj.obj_unit = lv_label_create(apprecv_bsc->bsc_massage_bck[2],NULL);
	lv_obj_set_style(apprecv_bsc->freq_obj.obj_unit,&apprecv_bsc->menu_style_ob_txt);
	lv_label_set_text(apprecv_bsc->freq_obj.obj_txt, cp_recv_Center[str_recv.en_lan][APP_RECEIVER_NAME]);

	calculate_str(apprecvSaveValue[chan].center,6,buf_num,buf_unit,true);
	lv_label_set_text(apprecv_bsc->freq_obj.num_txt,buf_num);
	lv_label_set_text(apprecv_bsc->freq_obj.obj_unit,buf_unit);

	lv_obj_align(apprecv_bsc->freq_obj.obj_txt,apprecv_bsc->chan_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(apprecv_bsc->freq_obj.num_txt,apprecv_bsc->freq_obj.obj_txt,LV_ALIGN_OUT_RIGHT_MID,9,0);
	lv_obj_align(apprecv_bsc->freq_obj.obj_unit,apprecv_bsc->freq_obj.num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);
	/******************span FREQ *********************/
	apprecv_bsc->span_obj.obj_txt = lv_label_create(apprecv_bsc->bsc_massage_bck_next,NULL);
	lv_obj_set_style(apprecv_bsc->span_obj.obj_txt,&apprecv_bsc->menu_bck_style_18);
	lv_label_set_body_draw(apprecv_bsc->span_obj.obj_txt,true);

	apprecv_bsc->span_obj.num_txt = lv_label_create(apprecv_bsc->bsc_massage_bck_next,NULL);
	lv_obj_set_style(apprecv_bsc->span_obj.num_txt,&apprecv_bsc->menu_num_style_18);

	apprecv_bsc->span_obj.obj_unit = lv_label_create(apprecv_bsc->bsc_massage_bck_next,NULL);
	lv_obj_set_style(apprecv_bsc->span_obj.obj_unit,&apprecv_bsc->menu_num_style_18);

	lv_obj_set_pos(apprecv_bsc->span_obj.obj_txt,4,1);
	lv_label_set_text(apprecv_bsc->span_obj.obj_txt, "SPAN");

	calculate_str(apprecvSaveValue[chan].span,6,buf_num,buf_unit,false);
	lv_label_set_text(apprecv_bsc->span_obj.num_txt,buf_num);
	lv_label_set_text(apprecv_bsc->span_obj.obj_unit,buf_unit);

	lv_obj_align(apprecv_bsc->span_obj.num_txt,apprecv_bsc->span_obj.obj_txt,LV_ALIGN_OUT_RIGHT_MID,7,0);
	lv_obj_align(apprecv_bsc->span_obj.obj_unit,apprecv_bsc->span_obj.num_txt,LV_ALIGN_OUT_RIGHT_MID,3,0);
	/******************RBW FREQ *********************/
	apprecv_bsc->rbw_obj.obj_txt = lv_label_create(apprecv_bsc->bsc_massage_bck_next,NULL);
//	lv_obj_set_style(apprecv_bsc->rbw_obj.obj_txt,&apprecv_bsc->menu_bck_style_18);
	lv_obj_set_style(apprecv_bsc->rbw_obj.obj_txt,&apprecv_bsc->menu_bck_style_cannotseld);
	lv_label_set_body_draw(apprecv_bsc->rbw_obj.obj_txt,true);
	apprecv_bsc->rbw_obj.num_txt = lv_label_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->rbw_obj.num_txt,&apprecv_bsc->menu_num_style_18);
	apprecv_bsc->rbw_obj.obj_unit = lv_label_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->rbw_obj.obj_unit,&apprecv_bsc->menu_num_style_18);

	lv_obj_set_pos(apprecv_bsc->rbw_obj.obj_txt,200,1);
	lv_label_set_text(apprecv_bsc->rbw_obj.obj_txt, cp_recv_RBW[str_recv.en_lan][APP_RECEIVER_NAME]);

	lv_label_set_recolor(apprecv_bsc->rbw_obj.num_txt, true);
	lv_label_set_recolor(apprecv_bsc->rbw_obj.obj_unit, true);

	calculate_str(apprecvSaveValue[chan].rbw/1000.0,6,buf_num,buf_unit,false);

	if(apprecvSaveValue[chan].RBW_manual == false)
	{
		char buf_num1[100],buf_unit1[100];
		snprintf(buf_num1,100,"#FFFF00 %s#",buf_num);
		snprintf(buf_unit1,100,"#FFFF00 %s#",buf_unit);
		lv_label_set_text(apprecv_bsc->rbw_obj.num_txt,buf_num1);
		lv_label_set_text(apprecv_bsc->rbw_obj.obj_unit,buf_unit1);
	}
	else
	{
		lv_label_set_text(apprecv_bsc->rbw_obj.num_txt,buf_num);
		lv_label_set_text(apprecv_bsc->rbw_obj.obj_unit,buf_unit);
	}


	lv_obj_align(apprecv_bsc->rbw_obj.num_txt,apprecv_bsc->rbw_obj.obj_txt,LV_ALIGN_OUT_RIGHT_MID,7,0);
	lv_obj_align(apprecv_bsc->rbw_obj.obj_unit,apprecv_bsc->rbw_obj.num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);


	itf_recv_refresh_main_param();


	/***********************det*****************/
	apprecv_bsc->det_top_obj = lv_label_create(apprecv_bsc->bsc_massage_bck_next,NULL);
	lv_obj_set_style(apprecv_bsc->det_top_obj,&apprecv_bsc->menu_bck_style_18);
	lv_label_set_body_draw(apprecv_bsc->det_top_obj,true);
	lv_label_set_text(apprecv_bsc->det_top_obj,"DET");

	apprecv_bsc->det_obj = lv_label_create(apprecv_bsc->bsc_massage_bck_next,NULL);
	lv_obj_set_style(apprecv_bsc->det_obj,&apprecv_bsc->menu_num_style_18);

	recvRfreshDet();


	int i = 0;
	for(i = 0; i < 2;i++)
	{
		apprecv_bsc->st_obj[i].obj_bck = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
		lv_obj_set_style(apprecv_bsc->st_obj[i].obj_bck,&apprecv_bsc->bckempty_style);


		apprecv_bsc->st_obj[i].obj_txt = lv_label_create(apprecv_bsc->st_obj[i].obj_bck,NULL);
		lv_obj_set_style(apprecv_bsc->st_obj[i].obj_txt,&apprecv_bsc->menu_bck_style);
		lv_label_set_body_draw(apprecv_bsc->st_obj[i].obj_txt,true);

		apprecv_bsc->st_obj[i].num_txt = lv_label_create(apprecv_bsc->st_obj[i].obj_bck,NULL);
		lv_obj_set_style(apprecv_bsc->st_obj[i].num_txt,&apprecv_bsc->menu_num_style);

		apprecv_bsc->st_obj[i].obj_unit = lv_label_create(apprecv_bsc->st_obj[i].obj_bck,NULL);
		lv_obj_set_style(apprecv_bsc->st_obj[i].obj_unit,&apprecv_bsc->menu_num_style);
	}
	lv_obj_set_size(apprecv_bsc->st_obj[0].obj_bck,110,29);
	lv_obj_set_pos(apprecv_bsc->st_obj[0].obj_bck,0,0);

	lv_obj_set_size(apprecv_bsc->st_obj[1].obj_bck,110,30);
	lv_obj_set_pos(apprecv_bsc->st_obj[1].obj_bck,0,30);



	i = 2;
	apprecv_bsc->st_obj[i].obj_bck = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->st_obj[i].obj_bck,&apprecv_bsc->bckempty_style);

	apprecv_bsc->st_obj[i].obj_txt = lv_label_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->st_obj[i].obj_txt,&apprecv_bsc->menu_bck_style);
	lv_label_set_body_draw(apprecv_bsc->st_obj[i].obj_txt,true);

	apprecv_bsc->st_obj[i].num_txt = lv_label_create(apprecv_bsc->st_obj[i].obj_bck,NULL);
	lv_obj_set_style(apprecv_bsc->st_obj[i].num_txt,&apprecv_bsc->menu_num_style);

	apprecv_bsc->st_obj[i].obj_unit = lv_label_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->st_obj[i].obj_unit,&apprecv_bsc->menu_num_style);

	lv_obj_set_size(apprecv_bsc->st_obj[2].obj_bck,49,30);
	lv_obj_set_pos(apprecv_bsc->st_obj[2].obj_bck,111,30);
	i = 0;
	/******************参考电平0************************/
	#define recv_att_pos_x 4
	#define recv_att_pos_y 3
	lv_obj_set_pos(apprecv_bsc->st_obj[0].obj_txt,recv_att_pos_x,recv_att_pos_y);
	lv_label_set_text(apprecv_bsc->st_obj[0].obj_txt, "ATT");
	lv_obj_set_style(apprecv_bsc->st_obj[0].obj_txt,&apprecv_bsc->menu_bck_style_cannotseld);
	#define recv_reflev_pos_x 4
	#define recv_reflev_pos_y 3
	lv_obj_set_pos(apprecv_bsc->st_obj[1].obj_txt,recv_reflev_pos_x,recv_reflev_pos_y);
	lv_label_set_text(apprecv_bsc->st_obj[1].obj_txt, cp_recv_REF_top[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_obj_set_hidden(apprecv_bsc->st_obj[1].obj_unit,true);
	lv_obj_set_pos(apprecv_bsc->st_obj[2].obj_txt,118,3);

	lv_obj_align(apprecv_bsc->st_obj[2].num_txt,apprecv_bsc->st_obj[2].obj_bck,LV_ALIGN_CENTER,0,0);
	lv_obj_set_hidden(apprecv_bsc->st_obj[2].obj_unit,true);
	lv_label_set_text(apprecv_bsc->st_obj[2].obj_txt, "AMP");
	lv_obj_set_style(apprecv_bsc->st_obj[2].obj_txt,&apprecv_bsc->menu_bck_style_cannotseld);

	lv_label_set_recolor(apprecv_bsc->st_obj[0].num_txt, true);
	lv_label_set_recolor(apprecv_bsc->st_obj[2].num_txt, true);
	lv_label_set_recolor(apprecv_bsc->st_obj[0].obj_unit, true);
	lv_label_set_recolor(apprecv_bsc->st_obj[2].obj_unit, true);

	recvGainRefATTAMPIFGainRefresh(3);
	/**********************************
	 *
	 * demod
	 *
	 **********************************/
	apprecv_bsc->demodTopic_obj = lv_label_create(apprecv_bsc->bsc_massage_bck[1],NULL);
	lv_obj_set_style(apprecv_bsc->demodTopic_obj,&apprecv_bsc->topic_style);
	lv_label_set_text(apprecv_bsc->demodTopic_obj,cp_recv_demodulator[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_body_draw(apprecv_bsc->demodTopic_obj,true);
	lv_obj_align(apprecv_bsc->demodTopic_obj,apprecv_bsc->bsc_massage_bck[1],LV_ALIGN_IN_TOP_MID,0,0);

	for(i = 0; i < 2; i++)
	{
		apprecv_bsc->ms_obj[i].obj_bck = lv_obj_create(apprecv_bsc->bsc_massage_bck[1],NULL);
		lv_obj_set_style(apprecv_bsc->ms_obj[i].obj_bck,&apprecv_bsc->bckempty_style);

		apprecv_bsc->ms_obj[i].obj_txt = lv_label_create(apprecv_bsc->ms_obj[i].obj_bck,NULL);
		lv_obj_set_style(apprecv_bsc->ms_obj[i].obj_txt,&apprecv_bsc->menu_bck_style);
		lv_label_set_body_draw(apprecv_bsc->ms_obj[i].obj_txt,true);

		apprecv_bsc->ms_obj[i].num_txt = lv_label_create(apprecv_bsc->ms_obj[i].obj_bck,NULL);
		lv_obj_set_style(apprecv_bsc->ms_obj[i].num_txt,&apprecv_bsc->menu_num_style);

		apprecv_bsc->ms_obj[i].obj_unit = lv_label_create(apprecv_bsc->ms_obj[i].obj_bck,NULL);
		lv_obj_set_style(apprecv_bsc->ms_obj[i].obj_unit,&apprecv_bsc->menu_num_style);
	}
	lv_obj_set_size(apprecv_bsc->ms_obj[0].obj_bck,200,28);
	lv_obj_set_pos(apprecv_bsc->ms_obj[0].obj_bck,0,27);

	lv_obj_set_size(apprecv_bsc->ms_obj[1].obj_bck,200,28);
	lv_obj_set_pos(apprecv_bsc->ms_obj[1].obj_bck,0,56);

	uint8_t baseID = 0;
	/****************解调方式**********/
	lv_obj_set_pos(apprecv_bsc->ms_obj[baseID].obj_txt,2,2);
	lv_label_set_text(apprecv_bsc->ms_obj[baseID].obj_txt, cp_recv_Demod[str_recv.en_lan][APP_RECEIVER_NAME]);
	recvRfreshDemod();
	lv_obj_set_hidden(apprecv_bsc->ms_obj[baseID].obj_unit,true);


	baseID++;
	lv_obj_set_pos(apprecv_bsc->ms_obj[baseID].obj_txt,2,2);
	lv_label_set_text(apprecv_bsc->ms_obj[baseID].obj_txt, cp_recv_BW[str_recv.en_lan][APP_RECEIVER_NAME]);
	calculate_str(apprecvSaveValue[chan].demodbw/1000.0,6,buf_num,buf_unit,false);
	lv_label_set_text(apprecv_bsc->ms_obj[baseID].num_txt,buf_num);
	lv_label_set_text(apprecv_bsc->ms_obj[baseID].obj_unit,buf_unit);


	lv_obj_align(apprecv_bsc->ms_obj[baseID].obj_unit,apprecv_bsc->ms_obj[baseID].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(apprecv_bsc->ms_obj[baseID].num_txt,apprecv_bsc->ms_obj[baseID].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
	itf_recv_demod_bw((int64_t)(apprecvSaveValue[chan].demodbw*1000+0.5));

	/**********************************
	 *
	 * AF
	 *
	 **********************************/
	appRecv_af_bscInit(chan);
	extern void recv_demod_para_main(lv_obj_t * bckgrd_obj);
	recv_vfo_segmentation_init();
	recv_ctdtcss_icon_init();
}

/*
 *根据当前地址映射访问映射中数组的值
 *bufptr -》地址映射表,存储数据的标号
 *len -》当前数据源的总长度
 *disdata -》目标数组,将获取到的值存入该数组
 *srcdata -》源数组,数据就是从该数组中获取
 */
static void recv_calculatebuf(int * bufptr,int len,float * disdata,float *srcdata)
{
	int i = 0;
	for (i =0;i < len;i ++)
	{
		*(disdata+i) = *(srcdata + bufptr[i]);
		recvRetrundBmToUnit(disdata+i);
	}
}


/**
 * 函数名： FFTDisextration
 * 描述  : 从FFT 结果中抽取点送显示
 * 参数  ：trdata 抽取结果目标地址,保存抽取的点位置
 * 参数  : srdata FFT数据源地址
 * 参数  ： len FFT 结果长度 1000
 * 参数  ： extp 要抽取的点的个数 800
 * det_type: 选择抽取的类型
 * 返回值： 抽取成功返回真否则返回假
 */

void FFTDisextration_ys(int* trdata,float* srdata,int len,int extp,uint8_t det_type)
{
	if(det_type == 0)//李云写的抽取最大值的代码，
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
   else if(det_type == 1)//抽取最大值//自己写的抽取最大值的算法
	{
		float index = (float)len/(float)extp;//求取浮点步进
		uint16_t acc_addNum = 0;//定义循环次数
		uint16_t real_index = 0;//定义真实步进
		uint16_t old_index = 0;//定义过去步进
		uint16_t acc_addr = 0;//累计存储步进值的地址
		uint16_t max_index_addr = 0;//每一个小段中最大值的地址
		float max_data = -300;//缓存中的最大值
		int i = 0;
		while(real_index < len)//真实索引不能超过数据总长度
		{
			old_index = (uint16_t)(index * acc_addNum);//求取当前索引位置
			acc_addNum++;
			real_index = (uint16_t)(index * acc_addNum);//求取下一个索引的位置（因为index肯定大于1,故real肯定大于old）
//			printf_str("old_index = %d;real_index = %d\n",old_index,real_index);
			if(real_index > len)real_index = len;//当新索引超出长度时候，直接等于该长度
			for(i = 0;i < real_index - old_index;i++)//根据新索引和旧索引的差，计算其中最大值的位置（区分一块小段）
			{
//				printf_str("*(srdata + %d) =%f;max_data = %f\n",old_index + i,*(srdata + old_index + i),max_data);
				if(*(srdata + old_index + i) > max_data)//求取当前索引段中的最大值
				{
					max_data = *(srdata + old_index + i);//最大值赋值
					max_index_addr = old_index + i;//并保存该索引的地址
				}
			}
			*(trdata + acc_addr) = max_index_addr;//该段中最大值的索引存储值队列中
			acc_addr++;//队列索引自增
			max_data = -300;//清空最大值
		}
//		printf_str("acc_addr = %d;\n",acc_addr);
	}
	else//抽取自动峰值//自己写的抽取最大值的算法
	{
		float index = (float)len/((float)(extp));//求取浮点步进，这里多求取2倍的原因是一次需要求取两个点
		uint16_t acc_addNum = 0;//定义循环次数
		uint16_t real_index = 0;//定义真实步进
		uint16_t old_index = 0;//定义过去步进
		uint16_t acc_addr = 0;//累计存储步进值的地址
		uint16_t max_index_addr = 0;//每一个小段中最大值的地址
		uint16_t min_index_addr = 0;//每一个小段中最小值的地址
		float max_data = -300;//缓存中的最大值
		float min_data = 50;//缓存中的最小值
		int i = 0;
		while(real_index < len)//真实索引不能超过数据总长度
		{
			old_index = (uint16_t)(index * acc_addNum);//求取当前索引位置
			acc_addNum++;
			real_index = (uint16_t)(index * acc_addNum);//求取下一个索引的位置（因为index肯定大于1,故real肯定大于old）
//			printf_str("old_index = %d;real_index = %d\n",old_index,real_index);
			if(real_index > len)real_index = len;//当新索引超出长度时候，直接等于该长度
			for(i = 0;i < real_index - old_index;i++)//根据新索引和旧索引的差，计算其中最大值的位置（区分一块小段）
			{
//				printf_str("*(srdata + %d) =%f;max_data = %f\n",old_index + i,*(srdata + old_index + i),max_data);
				if(*(srdata + old_index + i) > max_data)//求取当前索引段中的最大值
				{
					max_data = *(srdata + old_index + i);//最大值赋值
					max_index_addr = old_index + i;//并保存该索引的地址
				}

				if(*(srdata + old_index + i) < min_data)//求取当前索引段中的最小值
				{
					min_data = *(srdata + old_index + i);//最小值赋值
					min_index_addr = old_index + i;//并保存该索引的地址
				}
			}
			if(max_index_addr < min_index_addr)
			{
				*(trdata + acc_addr) = max_index_addr;
				*(trdata + acc_addr + 1) = min_index_addr;
			}
			else if(max_index_addr == min_index_addr)
			{
				*(trdata + acc_addr) = max_index_addr - 1;
				*(trdata + acc_addr + 1) = min_index_addr;
			}
			else
			{
				*(trdata + acc_addr) = min_index_addr;
				*(trdata + acc_addr + 1) = max_index_addr;
			}
			acc_addr = acc_addr + 2;
			max_data = -300;
			min_data = 50;
		}
//		printf_str("acc_addr = %d;\n",acc_addr);
	}
}
//#define USE_TEST_CIC_YS

#ifdef USE_TEST_CIC_YS
float srdata[10] = {10.0,1.0,1.5,1.8,1.8,1.5,1.6,1.8,20.4,560.0};
int trdata[10] = {0,0,0,0,0,0,0,0,0,0};
void test_CIC_YS_fun(void)
{
	FFTDisextration_ys(trdata,srdata,10,8,1);
	for(int i = 0;i<10;i++)
	{
		printf_str("trdata[%d] = %d\n",i,*(trdata+i));
	}
}
#endif
/*
 * runstop
 * true ->run
 * false ->stop
 */
static pthread_mutex_t getfft_lock = PTHREAD_MUTEX_INITIALIZER;
void apprecv_bsc_thread_runStop(bool runstop)
{
	if(runstop == true)
	{
		if(apprecv_bsc->runstop == true)
		{
			return;
		}
		apprecv_bsc->runstop = true;
//		printf_str("creating thread..........\n");
		if(recvThread_RS_flag.bsc_run == false)
		{
			pthread_create(&apprecv_bsc->getBscValue_ps,NULL,apprecv_bsc_get_value,NULL);
//			pthread_detach(apprecv_bsc->getBscValue_ps);
		}
		apprecv_bsc->thread_bsc_value_flag = true;
	}
	else
	{
		void *res;
		apprecv_bsc->runstop = false;
		if(apprecv_bsc->getBscValue_ps)
		{
			pthread_cancel(apprecv_bsc->getBscValue_ps);
			pthread_join(apprecv_bsc->getBscValue_ps,&res);
			pthread_mutex_trylock(&getfft_lock);
			pthread_mutex_unlock(&getfft_lock);
			recvThread_RS_flag.bsc_run = false;
		}
	}

}
void apprecv_pthread_bsc_exit(void)
{
	apprecv_bsc_thread_runStop(false);
}
static void apprecv_bsc_fft_value(bool is_init,uint8_t style);
extern void lv_chart_draw_dpx_refresh(lv_obj_t * chart);

bool recv_change_peakList_not_use_old_demod_freq = false;
void recv_demod_freq_refresh(void)
{
    if(recv_data_refresh_is_first_temp == 1)
    {
    	{
    		double set_freq_real = recvCalNowFreq_forFreq(apprecvSaveValue[apprecv_base_chan].center,
    				recvRealSpan,appRecv_demod_freq);
    		recvDemodMarkerEnterSet_refresh(set_freq_real);
    	}
    	apprecvSaveValue[apprecv_base_chan].demod_freq = (int64_t)(appRecv_demod_freq * 1e6 + 0.5);
//    	printf_str("now demod_freq = %f,apprecvSaveValue[apprecv_base_chan].demod_freq = %d\n",appRecv_demod_freq,apprecvSaveValue[apprecv_base_chan].demod_freq);

    	appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);

    	recv_data_refresh_is_first_temp = 0;

    	apprecv_init_chart_bwDis(false,appRecv_WinStyle,
    					apprecvSaveValue[apprecv_base_chan].demodbw/1000.0,apprecvSaveValue[apprecv_base_chan].span,false);

        //峰值列表切换的时候刷新一次解调频率
        if(recv_change_peakList_not_use_old_demod_freq == true)
        {
        	appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);
        	recv_change_peakList_not_use_old_demod_freq = false;
        }

    }
    else if(recv_data_refresh_is_first_temp == 2)
    {
    	recv_data_refresh_is_first_temp = 0;
    	apprecv_init_chart_bwDis(false,appRecv_WinStyle,
    	    					apprecvSaveValue[apprecv_base_chan].demodbw/1000.0,apprecvSaveValue[apprecv_base_chan].span,true);
    }
}
extern bool recv_refresh_ref_flag;
static int autoCalRef_index = 0;
extern void refresh_af_tone(void);
extern void recv_refresh_autoSetRef(void);
extern void refresh_af_levsql(void);
void *apprecv_bsc_get_value(void *arg)
{
	recvThread_RS_flag.bsc_run = true;
	bool getdata_flag = true;
	while(1)
	{
		if(apprecv_bsc->runstop == false)
		{
			break;
		}
		getdata_flag = itfGetRecvFFTdata(apprecv_bsc->fft_Absdata);
		if(getdata_flag == false) continue;
		FFTDisextration_ys(apprecv_bsc->fft_AbsPtr,apprecv_bsc->fft_Absdata,RECV_GET_LEN,RECVDISLEN,0);
		pthread_mutex_lock(&getfft_lock);
		recv_calculatebuf(apprecv_bsc->fft_AbsPtr,RECVDISLEN,apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->fft_Absdata);
		if(recv_data_refresh_is_first == 0)
		{
			recv_data_refresh_is_first = 1;
			recv_data_refresh_is_first_temp = 1;
		}
		else if(recv_data_refresh_is_first == 2)
		{
			recv_data_refresh_is_first = 1;
			recv_data_refresh_is_first_temp = 2;
		}
		pthread_mutex_unlock(&getfft_lock);

		if(dpx_onoff == 1)
		{
			pthread_mutex_lock(&getfft_lock);
			lv_chart_set_points_not_refresh(apprecv_bsc->bsc_chart_obj, apprecv_bsc->serObj, apprecv_bsc->fft_AbsdataTemp);
			pthread_mutex_unlock(&getfft_lock);
			lv_chart_draw_dpx_refresh(apprecv_bsc->bsc_chart_obj);
		}
		// 自动更新ref;
		if(recv_refresh_ref_flag == true)
		{
			autoCalRef_index++;
			if(autoCalRef_index > 10) // 大于0.5s
			{
				recv_refresh_ref_flag = false;
				autoCalRef_index = 0;
				recv_refresh_autoSetRef();

				if(apprecvSaveValue[apprecv_base_chan].tone_flag == true)
				{
					apprecvSaveValue[apprecv_base_chan].tone =  apprecv_bsc->peak_lev;
					refresh_af_tone();
				}

				refresh_af_levsql();//refresh disp
				recv_LevSql_refresh();//refresh line
			}
		}
//		lv_obj_set_top(apprecv_bsc->bsc_chart_obj,true);
	}
	apprecv_bsc_fft_value(false,appRecv_WinStyle);
	apprecv_bsc->thread_bsc_value_flag = false;
	recvThread_RS_flag.bsc_run = false;
	return NULL;
}
/*
 * 第一次获取FFT数据,并创建线条,并更新至显示
 *
 */
extern int  recv_exit_runstop_flag;
extern float recv_fft_AbsdataTemp[RECVFFTBUF_LEN];
static void apprecv_bsc_fft_value(bool is_init,uint8_t style)
{
	if(is_init == true)
	{
		apprecv_bsc->serObj = lv_chart_add_series(apprecv_bsc->bsc_chart_obj, LV_COLOR_YELLOW);
		if(recv_exit_runstop_flag == 1)
		{
			for(uint16_t i = 0;i < RECVFFTBUF_LEN; i++)
			{
				recv_fft_AbsdataTemp[i] = RECVMINREF;
			}
		}
		memcpy(apprecv_bsc->fft_AbsdataTemp,recv_fft_AbsdataTemp,sizeof(float) * RECVFFTBUF_LEN);
	}
	pthread_mutex_lock(&getfft_lock);
	lv_chart_set_points(apprecv_bsc->bsc_chart_obj, apprecv_bsc->serObj, apprecv_bsc->fft_AbsdataTemp);
	pthread_mutex_unlock(&getfft_lock);
	if(is_init == false)
	{
		apprecv_refresh_wf_ui();
	}
}
void recvStopDealline(void)
{
	if(dpx_onoff == 1)
	{
		pthread_mutex_lock(&getfft_lock);
		lv_chart_set_points_not_refresh(apprecv_bsc->bsc_chart_obj, apprecv_bsc->serObj, apprecv_bsc->fft_AbsdataTemp);
		pthread_mutex_unlock(&getfft_lock);
		lv_chart_draw_dpx_refresh(apprecv_bsc->bsc_chart_obj);
	}
	else
	{
		pthread_mutex_lock(&getfft_lock);
		lv_chart_set_points(apprecv_bsc->bsc_chart_obj, apprecv_bsc->serObj, apprecv_bsc->fft_AbsdataTemp);
		pthread_mutex_unlock(&getfft_lock);
	}
}
lv_chart_series_t * apprecv_return_lineser_ptr(void)
{
	if(apprecv_bsc != NULL)
	{
		return apprecv_bsc->serObj;
	}
	else
	{
		return NULL;
	}
}

lv_chart_series_t * apprecv_return_sqlser_ptr(void)
{
	if(apprecv_bsc != NULL  && apprecv_bsc->levSql_ser != NULL)
	{
		return apprecv_bsc->levSql_ser;
	}
	else
	{
		return NULL;
	}
}

lv_chart_series_t * apprecv_return_maxHoldser_ptr(void)
{
	if(apprecv_bsc != NULL  && apprecv_bsc->maxhold_ser != NULL)
	{
		return apprecv_bsc->maxhold_ser;
	}
	else
	{
		return NULL;
	}
}
/*
 * 根据中心和扫宽和地址映射表,计算处原始位置,并计算出当前位置的频率是多少
 *now_point-》当前Marker的位置
 */
static  int64_t recvCalNowFreq(double center,double span_t,int now_point,int * bufptr)
{
//	int64_t cent = (int64_t)(center * 1e6 + 0.5);
//	int64_t span = (int64_t)(span_t * 1e6 + 0.5);
	int src_point = bufptr[now_point];
//	int64_t start_freq = (int64_t)((center - span_t/2)*1e6 + 0.5);
//	int64_t step_freq = (int64_t)((span_t / RECV_GET_LEN) * 1e6 + 0.5);
	int64_t now_freq = (int64_t)((center - span_t/2) * 1e6 + (span_t / RECV_GET_LEN) * 1e6 * src_point);
	return  now_freq;
}
/*
 * 根据参考端口获取当前marker的频率,写进buf中
 *
 */
 void recvCalNowFreqSet(int now_point)
 {
	 recv_dis->mrk_xfreq[recv_dis->marker_cnt] = recvCalNowFreq(
			 apprecvSaveValue[apprecv_base_chan].center,
			 recvRealSpan,
			now_point,apprecv_bsc->fft_AbsPtr);
 }

 void recvEnter_flagFalse(void)
 {
	apprecv_bsc->EnterCent_flag = false;
	apprecv_bsc->EnterAF_flag = false;
	apprecv_bsc->EnterModu_flag = false;
	apprecv_bsc->EnterLev_flag = false;
	apprecv_bsc->DisModu_flag = false;
	apprecv_bsc->DisAF_flag = false;
	apprecv_bsc->recvMarkerMenu_step = 0;
	apprecv_bsc->EnterMarkerSpan_flag = false;
 }
 static void recvChartline_type_refresh(uint8_t type);
void app_recv_basic_init(void)
{
	if(apprecv_bsc == NULL)
	{
		apprecv_bsc = (apprecv_basic_t *)malloc(sizeof(apprecv_basic_t));
		memset(apprecv_bsc,0,sizeof(apprecv_basic_t));
	}
	apprecv_bsc->peak_lev = 107.00;//(dbm)
	apprecv_bsc->maxhold_ser = NULL;
	apprecv_bsc->minhold_ser = NULL;
//	apprecv_bsc->old_style = 0;
	apprecv_bsc->newMsgWinObj = NULL;
	apprecv_bsc->levsql_wake_up = false;

	apprecv_bsc->DisModu_flag = false;
	apprecv_bsc->DisAF_flag = false;

	apprecv_bsc->runstop = true;
    apprecv_bsc->thread_bsc_value_flag = true;

	recvEnter_flagFalse();
	apprecv_init_style();
//	printf_str("***&&&init recv_ui\n");
	apprecv_init_chart(true,appRecv_WinStyle,apprecv_base_chan);
	apprecv_crt_status_top(apprecv_base_chan);
	init_recv_dis();

	apprecv_bsc_fft_value(true,appRecv_WinStyle);
	apprecv_pthread_waterfall_init();

	apprecv_init_wf_marker(true,appRecv_WinStyle,apprecv_GetMarkerPos(appRecv_WinStyle),false);

	apprecv_wf_crt_line(true);

	recv_wf_init_scale(true,apprecvSaveValue[apprecv_base_chan].wf_div,LV_COLOR_WHITE);
	apprecv_refresh_attRef();

	recv_marker_dis_init();
	recvChartline_type_refresh(apprecvSaveValue[apprecv_base_chan].trace_type);


}
void app_recv_basic_exit(void)
{
	exit_recv_dis();
	pubFreedgtKey();
//	comFreedgtKey();
	free(apprecv_bsc);
	apprecv_bsc = NULL;

}
void apprecv_change_dis_grap(uint8_t style)
{
//	printf_str("style = %d \n",style);
//	apprecv_bsc->old_style = style;
	apprecv_init_chart(false,appRecv_WinStyle,apprecv_base_chan);
	apprecv_bsc_fft_value(false,appRecv_WinStyle);
	apprecv_wf_change_style();
}

void recv_startStop_wf(void)
{
	static bool run_wf = false;
	static bool run_wf_temp = false;
	if(appRecv_WinStyle == 3)
	{
		run_wf = false;
	}
	else
	{
		run_wf = true;
	}
	if(run_wf_temp != run_wf)
	{
		apprecv_wf_thread_runStop(run_wf);
	}
	run_wf_temp = run_wf;
}

int recvChange_dis(void * param)
{
	if(appRecv_WinStyle < 3)
	{
		appRecv_WinStyle = appRecv_WinStyle + 1;
	}
	else if(appRecv_WinStyle == 3)
	{
		appRecv_WinStyle = 0;
	}
	else if(appRecv_WinStyle > 3 && appRecv_WinStyle < 7)
	{
		appRecv_WinStyle = appRecv_WinStyle + 1;
	}
	else
	{
		appRecv_WinStyle = 4;
	}

//	printf_str("appRecv_WinStyle = %d\n",appRecv_WinStyle);
	apprecv_change_dis_grap(appRecv_WinStyle);

	recv_startStop_wf();
	recv_refresh_apeak_mask_display(appRecv_WinStyle);
	return 0;
}
/*
 * 根据参考端口获取传递进来的marker的频率,写进buf中
 *
 */
static void recvCalFreqSet_refresh(uint8_t x)
{
	recv_dis->mrk_xfreq[x] = recvCalNowFreq(apprecvSaveValue[apprecv_base_chan].center,recvRealSpan,
			recv_dis->mrk_xy[x].x,apprecv_bsc->fft_AbsPtr);
//	printf_str("mrk_xfreq->%ld-->x->%f\n",recv_dis->mrk_xfreq[x],apprecvSaveValue[apprecv_base_chan].span);
}

static int recvMarkJumpTrace(void * param)
{
	bool trace_flag = true;
	uint8_t trace_type_temp = apprecvSaveValue[apprecv_base_chan].mrk_trace_type[recv_dis->marker_cnt];
	while(trace_flag)
	{
		if(trace_type_temp < 3)
		{
			trace_type_temp++;
			if(apprecvSaveValue[apprecv_base_chan].trace_onoff[trace_type_temp-1] == 1)
			{
				trace_flag = false;
			}
		}
		else
		{
			trace_type_temp = 0;
			trace_flag = false;
		}
//		printf_str("trace_type_temp = %d;trace_onoff=%d",trace_type_temp,apprecvSaveValue[apprecv_base_chan].trace_onoff[trace_type_temp]);
	}
//	printf_str("trace_type_temp = %d\n",trace_type_temp);
	apprecvSaveValue[apprecv_base_chan].mrk_trace_type[recv_dis->marker_cnt] = trace_type_temp;
	return 0;
}

/*
 * 更新当前Marker的幅度值,和显示
 */
uint8_t autoPeakDelayMax = 0;
static void recvbsc_freq_refresh(uint8_t style)
{
	int i = 0;
	for(i=0; i<4; i++)
	{
		if(recv_dis->mrk_onoff[i] == ON1)
		{
			recvCalFreqSet_refresh(i);
			switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[i])
			{
				case(1):  recv_dis->mrk_yamp[i] = *(apprecv_bsc->fft_MaxHoldPtr + recv_dis->mrk_xy[i].x);  break; //最大值
				case(2):  recv_dis->mrk_yamp[i] = *(apprecv_bsc->fft_MinHoldPtr + recv_dis->mrk_xy[i].x);  break; //最小值
				case(3):  recv_dis->mrk_yamp[i] = *(apprecv_bsc->fft_HoldPtr + recv_dis->mrk_xy[i].x);    break; //本曲线
				default:  recv_dis->mrk_yamp[i] = *(apprecv_bsc->fft_AbsdataTemp + recv_dis->mrk_xy[i].x);  break;//原本曲线
			}
		}
	}
	static uint8_t cnt = 0;
	if(++cnt > cfg_autoPeakDelayMax())
	{
		cnt = 0;
		recvMarkerAutoPeak();
	}
	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,style);
}
static void apprecv_bsc_refresh_peakLev(void)
{
	char buf_num[30];
	snprintf(buf_num,100,"%.2f",apprecv_bsc->peak_lev);
	lv_label_set_text(apprecv_bsc->lev_obj.num_txt,buf_num);
	lv_obj_align(apprecv_bsc->lev_obj.num_txt,apprecv_bsc->bsc_massage_bck[0],LV_ALIGN_IN_BOTTOM_MID,0,0);


	snprintf(buf_num,100,"%s",apprecv_bsc->modulev_unit);
	lv_label_set_text(apprecv_bsc->lev_obj.obj_unit,buf_num);
	lv_obj_align(apprecv_bsc->lev_obj.obj_unit,apprecv_bsc->bsc_massage_bck[0],LV_ALIGN_IN_TOP_RIGHT,-5,0);
}
/*
 * 更新FFT 数据,会在线程中一直调用
 */

static void apprecv_bsc_fft_refresh(void * param)
{
	apprecv_bsc_fft_value(false,appRecv_WinStyle);
	recvbsc_freq_refresh(appRecv_WinStyle);
	if(apprecv_bsc->maxhold_ser != NULL)
	{
		recvcal_maxhold_array(apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->fft_MaxHoldPtr,RECVDISLEN);
		lv_chart_set_points_not_refresh(apprecv_bsc->bsc_chart_obj,apprecv_bsc->maxhold_ser,apprecv_bsc->fft_MaxHoldPtr);
	}
	if(apprecv_bsc->minhold_ser != NULL)
	{
		recvcal_minhold_array(apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->fft_MinHoldPtr,RECVDISLEN);
		lv_chart_set_points_not_refresh(apprecv_bsc->bsc_chart_obj,apprecv_bsc->minhold_ser,apprecv_bsc->fft_MinHoldPtr);
	}
	apprecv_bsc->peak_lev = itf_recv_get_level();
	recvModuRetrundBmToUnit(&apprecv_bsc->peak_lev);
	apprecv_bsc_refresh_peakLev();
//	recvRetrundBmToUnit(&apprecv_bsc->peak_lev);
//	char buf_num[30];
//	snprintf(buf_num,100,"%.2f%s",apprecv_bsc->peak_lev,apprecv_bsc->lev_unit);
//	lv_label_set_text(apprecv_bsc->lev_obj.num_txt,buf_num);
//	lv_obj_align(apprecv_bsc->lev_obj.num_txt,apprecv_bsc->bsc_massage_bck[0],LV_ALIGN_IN_BOTTOM_MID,0,0);
//    lv_mem_monitor_t mem_mon;
//    lv_mem_monitor(&mem_mon);
//    printf_str( "Total: %d bytes\nUsed: %d bytes\nFree: %d bytes\nFrag: %d %%\n",(int)mem_mon.total_size,(int)mem_mon.total_size - mem_mon.free_size, mem_mon.free_size, mem_mon.frag_pct);
}

void apprecv_run_stop_spec(void)
{
	void * param = NULL;
	apprecv_bsc_fft_refresh(param);
}

//以上为基础对象。
/***************************************************************************************************************
 *
 * 更新按键函数,
 *****以下是marker
 * **************************************************************************************************************/
static void recv_cal_markermenu(uint8_t marker_num,uint8_t page);
static void recvMrkDgtSet(void);
extern void recv_mrk_delta(float *arrayA,lv_obj_t*chart,uint8_t style,uint8_t page);
extern void recv_delete_mrk_delta_symbol(uint8_t mrk_x);
void recv_marker_dis_init(void)
{
	int i = 0;
	if(apprecvSaveValue[apprecv_base_chan].mrk_delta_ref >= 1 && apprecvSaveValue[apprecv_base_chan].mrk_delta_ref <= 4)
	{
		recv_dis->mrk_delta_mode = true;
	}

	for(i = 0;i<4;i++)
	{
		if(apprecvSaveValue[apprecv_base_chan].mrk_OnOff_flag[i] == 1)
		{
			recv_mx_enter_func(i+1,apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->bsc_chart_obj,0,appRecv_WinStyle,false);
			recvReturnButtonColor();
//			printf_str("recv_dis->marker_cnt = %d\n",recv_dis->marker_cnt);
//			recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = OFF0;1
			recv_dis->mrk_xy[recv_dis->marker_cnt].x = apprecvSaveValue[apprecv_base_chan].mrk_x[i];
			recvCalNowFreqSet(recv_dis->mrk_xy[recv_dis->marker_cnt].x);
			recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_AbsdataTemp + recv_dis->mrk_xy[recv_dis->marker_cnt].x);
			uint8_t style = appRecv_WinStyle;
				recv_marker_refresh(apprecv_bsc->bsc_chart_obj,style);
//			on_flag = true;
		}
	}

	if(apprecvSaveValue[apprecv_base_chan].mrk_delta_ref >= 1 && apprecvSaveValue[apprecv_base_chan].mrk_delta_ref <= 4)
	{
		recv_delete_mrk_delta_symbol(apprecvSaveValue[apprecv_base_chan].mrk_delta_ref - 1);
	}

//	printf_str("recv_dis->marker_cnt = %d\n",recv_dis->marker_cnt);
//	appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);
}

static int recv_marker1(void*param)
{
	recv_cal_markermenu(1,0);
	return 0;
}
//static int recv_marker2_t(void * param)
//{
//	return 0;
//}
static int recv_marker2(void*param)
{
	recv_cal_markermenu(2,0);
	return 0;
}
static int recv_marker3(void*param)
{
	recv_cal_markermenu(3,1);
	return 0;
}

static int recv_marker4(void*param)
{
	recv_cal_markermenu(4,1);
	return 0;
}
/********************关掉所有Marker**************************/
static void recvMarkerMenuButton(void);
static int recv_marker_closeAll(void * param)
{
	pubNumKey_enter_exit();
//	if(apprecvSaveValue[apprecv_base_chan].demod_status - 1 == recv_dis->marker_cnt)
//	{
		appRecv_markerDemodRefresh(0);
//	}
	recv_spec_mrk_alloff_func(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
//	if(recv_dis->edit_mrk_flag[recv_dis->marker_cnt] ==  false)
//	{
//		recvMrkDgtSet();
//	}
	recvInitButton();
//	recv_clearDgtButton();
	recvMarkerMenuButton();
	return 0;
}
/********************marker的第二页界面的按键**************************/
//extern void recv_mrk_delta(float *arrayA,lv_obj_t*chart,uint8_t style,uint8_t page,uint8_t is_init);

static int recv_mrk_delta_int0(void * param)
{
	switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[recv_dis->marker_cnt])
	{
		case(1): recv_mrk_delta(apprecv_bsc->fft_MaxHoldPtr,apprecv_bsc->bsc_chart_obj,appRecv_WinStyle,0); break; //最大值
		case(2): recv_mrk_delta(apprecv_bsc->fft_MinHoldPtr,apprecv_bsc->bsc_chart_obj,appRecv_WinStyle,0); break; //最小值
		case(3): recv_mrk_delta(apprecv_bsc->fft_HoldPtr,apprecv_bsc->bsc_chart_obj,appRecv_WinStyle,0);break; //本曲线
		default: recv_mrk_delta(apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->bsc_chart_obj,appRecv_WinStyle,0); break;//原本曲线
	}

	if(recv_dis->edit_mrk_flag[recv_dis->marker_cnt] ==  false)
	{
		pubNumKey_enter_exit();
		recvMrkDgtSet();
	}
	return 0;
}
//static int recv_mrk_delta_int1(void * param)
//{
////	printf_str("recv_dis->marker_cnt = %d\n",recv_dis->marker_cnt);
////	if(recv_dis->mrk_onoff[0] == OFF0 && recv_dis->mrk_onoff[1] == OFF0 && recv_dis->mrk_onoff[2] == OFF0 && recv_dis->mrk_onoff[3] == OFF0)
////	{
////		recv_dis->marker_cnt = 0;
////		apprecvSaveValue[apprecv_base_chan].mrk_trace_type[recv_dis->marker_cnt] = 0;
////	}
////	else if(recv_dis->mrk_onoff[1] == OFF0 && recv_dis->mrk_onoff[2] == OFF0 && recv_dis->mrk_onoff[3] == OFF0)
////	{
////
////	}
//	switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[recv_dis->marker_cnt])
//	{
//		case(1): recv_mrk_delta(apprecv_bsc->fft_MaxHoldPtr,apprecv_bsc->bsc_chart_obj,appRecv_WinStyle,1); break; //最大值
//		case(2): recv_mrk_delta(apprecv_bsc->fft_MinHoldPtr,apprecv_bsc->bsc_chart_obj,appRecv_WinStyle,1); break; //最小值
//		case(3): recv_mrk_delta(apprecv_bsc->fft_HoldPtr,apprecv_bsc->bsc_chart_obj,appRecv_WinStyle,1); break; //本曲线
//		default: recv_mrk_delta(apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->bsc_chart_obj,appRecv_WinStyle,1); break;//原本曲线
//	}
//	if(recv_dis->edit_mrk_flag[recv_dis->marker_cnt] ==  false)
//	{
//		pubNumKey_enter_exit();
//		recvMrkDgtSet();
//	}
//	return 0;
//}
static void recvMarker_deltaMenuButColor(void)
{
	recvReturnButtonColor();
	switch(apprecvSaveValue[apprecv_base_chan].mrk_delta_ref)
	{
		case 1:{
				recvMainMenu.button1->background_color_index = 4;
					break;
			   }
		case 2:{
				recvMainMenu.button2->background_color_index = 4;
					break;
				}
		case 3:{
				recvMainMenu.button3->background_color_index = 4;
					break;
				}
		case 4:{
				recvMainMenu.button4->background_color_index = 4;
					break;
				}
		default:{break;}
	}
}
static int recv_marker_deltaRefM1(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].mrk_delta_ref != 1)
	{
		apprecvSaveValue[apprecv_base_chan].mrk_delta_ref = 1;

	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].mrk_delta_ref = 0;

	}
	recv_mrk_delta_int0(param);
	recvMarker_deltaMenuButColor();
	return 0;
}

static int recv_marker_deltaRefM2(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].mrk_delta_ref != 2)
	{
		apprecvSaveValue[apprecv_base_chan].mrk_delta_ref = 2;

	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].mrk_delta_ref = 0;

	}
	recv_mrk_delta_int0(param);
	recvMarker_deltaMenuButColor();
	return 0;
}

static int recv_marker_deltaRefM3(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].mrk_delta_ref != 3)
	{
		apprecvSaveValue[apprecv_base_chan].mrk_delta_ref = 3;

	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].mrk_delta_ref = 0;

	}
	recv_mrk_delta_int0(param);
	recvMarker_deltaMenuButColor();
	return 0;
}
static int recv_marker_deltaRefM4(void * param)
{
	if(apprecvSaveValue[apprecv_base_chan].mrk_delta_ref != 4)
	{
		apprecvSaveValue[apprecv_base_chan].mrk_delta_ref = 4;

	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].mrk_delta_ref = 0;

	}
	recv_mrk_delta_int0(param);
	recvMarker_deltaMenuButColor();
	return 0;
}



static int recv_marker_deltaMenu0(void * param)
{
	recvMarker_deltaMenuButColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMenu3_spec);
	recvModifybutton(&recvMainMenuVFO.key1,"REF M1",recv_marker_deltaRefM1);
	recvModifybutton(&recvMainMenuVFO.key2,"REF M2",recv_marker_deltaRefM2);
	recvModifybutton(&recvMainMenuVFO.key3,"REF M3",recv_marker_deltaRefM3);
	recvModifybutton(&recvMainMenuVFO.key4,"REF M4",recv_marker_deltaRefM4);
	return 0;
}
//static int recv_marker_deltaMenu1(void * param)
//{
//
//	return 0;
//}
static int recv_marker_more(void * param)
{
	apprecv_bsc->recvMarkerMenu_step = 2;
	uint8_t i;
	for(i=2; i<4; i++)
	{
		if(recv_dis->mrk_onoff[i] == ON1)
		{
			switch(i)
			{
				case 2:	recvMainMenu.button1->background_color_index = 3;	break;
				case 3:	recvMainMenu.button2->background_color_index = 3;	break;
				default:break;
			}
			if(i == recv_dis->marker_cnt)
			{
				switch(i)
				{
					case 2:	recvMainMenu.button1->background_color_index = 4;	break;
					case 3:	recvMainMenu.button2->background_color_index = 4;	break;
					default:break;
				}
			}
		}
		else
		{
			switch(i)
			{
				case 2:	recvMainMenu.button1->background_color_index = 0;	break;
				case 3:	recvMainMenu.button2->background_color_index = 0;	break;
				default:break;
			}
		}
	}
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMenu3_spec);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_marker3[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker3);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_marker4[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker4);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_markercloseAll[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_closeAll);
	recvModifybutton(&recvMainMenuVFO.key4,"--",NULL);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_mrk_step[str_recv.en_lan][APP_RECEIVER_NAME],recvMrkStep_button_Enter);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_markerdelta[str_recv.en_lan][APP_RECEIVER_NAME],recv_mrk_delta_int1);
//	int i_o = 0;
	return 0;
}
void recvMrkStep_buttonExit(void)
{
	recv_marker_more(NULL);
	if(recv_dis->edit_mrk_flag[recv_dis->marker_cnt] ==  false)
	{
		pubNumKey_enter_exit();
		recvMrkDgtSet();
	}
}
/**
 * @brief	search a maximum value on a array.
 * @param	x_array:array
 * @param	xdot:number of the point
 * @return	x_pos:the maximum position on array.
 */
static uint16_t recv_srh_maxamp(float * x_array,uint32_t xdot)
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
/**********************marker == Center************************/
static int recv_marker_cent(void * param);
int recv_marker_ToCenter(void * param)
{
	ONOFF_fg mrkAutoOnOff = recv_dis->mrkAutoOnOff[recv_dis->marker_cnt];
	apprecvSaveValue[apprecv_base_chan].center = (double)recv_dis->mrk_xfreq[recv_dis->marker_cnt]/1e6;

	recvRefreshCenter(0);
	recvCalSpan(2);//计算cent

	if(mrkAutoOnOff == ON1)
	{
		recvMainMenu.button2->background_color_index = 0;
		if(recv_dis->mark_on_cnt < 4)
		recv_dis->mark_on_cnt = recv_dis->mark_on_cnt + 1;
		else
		{
			recv_dis->mark_on_cnt = 4;
		}
		recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = ON1;
		recv_dis->mrk_on_list[recv_dis->mark_on_cnt - 1] = recv_dis->marker_cnt;
//		recvMarkerAutoPeak();
	}
//    printf_str("mrkAutoOnOff = %d\n",recv_dis->mrkAutoOnOff[recv_dis->marker_cnt]);
	recv_marker_cent(param);
//	printf_str("mrkAutoOnOff = %d\n",recv_dis->mrkAutoOnOff[recv_dis->marker_cnt]);
	if(apprecvSetCenterChanCHG((int64_t)(apprecvSaveValue[apprecv_base_chan].center * 1e6 + 0.5),1,0) == 1)
	{
		return 0;
	}
//	printf_str("mrkAutoOnOff = %d\n",recv_dis->mrkAutoOnOff[recv_dis->marker_cnt]);
	recvbsc_freq_refresh(appRecv_WinStyle);
	printf_str("mrkAutoOnOff = %d\n",recv_dis->mrkAutoOnOff[recv_dis->marker_cnt]);
	return 0;
}
/*********************marker寻找下一个峰值*************************/
static void recv_marker_nextMaxFun(uint8_t now_marker)
{

	switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[now_marker])
	{
		case(1): recv_dis->mrk_xy[now_marker].x =recv_search_next_maxamp(apprecv_bsc->fft_MaxHoldPtr
				,recv_dis->mrk_yamp[now_marker],2); break; //最大值
		case(2): recv_dis->mrk_xy[now_marker].x =recv_search_next_maxamp(apprecv_bsc->fft_MinHoldPtr
				,recv_dis->mrk_yamp[now_marker],2); break; //最小值
		case(3): recv_dis->mrk_xy[now_marker].x =recv_search_next_maxamp(apprecv_bsc->fft_HoldPtr
				,recv_dis->mrk_yamp[now_marker],2); break; //本曲线
		default: 	recv_dis->mrk_xy[now_marker].x =recv_search_next_maxamp(apprecv_bsc->fft_AbsdataTemp
				,recv_dis->mrk_yamp[now_marker],2);break;//原本曲线
	}
	apprecvSaveValue[apprecv_base_chan].mrk_x[now_marker] = recv_dis->mrk_xy[now_marker].x;

	recvCalNowFreqSet(recv_dis->mrk_xy[now_marker].x);
	switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[now_marker])
	{
		case(1): recv_dis->mrk_yamp[now_marker] = *(apprecv_bsc->fft_MaxHoldPtr + recv_dis->mrk_xy[now_marker].x); break; //最大值
		case(2): recv_dis->mrk_yamp[now_marker] = *(apprecv_bsc->fft_MinHoldPtr + recv_dis->mrk_xy[now_marker].x);break; //最小值
		case(3): recv_dis->mrk_yamp[now_marker] = *(apprecv_bsc->fft_HoldPtr + recv_dis->mrk_xy[now_marker].x); break; //本曲线
		default: recv_dis->mrk_yamp[now_marker] = *(apprecv_bsc->fft_AbsdataTemp + recv_dis->mrk_xy[now_marker].x);break;//原本曲线
	}
	if(recv_dis->marker_cnt == apprecvSaveValue[apprecv_base_chan].demod_status - 1)
	appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);
}
static int recv_marker_nextmax(void * param)
{
	recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = OFF0;
	recvMainMenu.button3->background_color_index = 0;

	recv_marker_nextMaxFun(recv_dis->marker_cnt);

	uint8_t style = appRecv_WinStyle;
	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,style);
	return 0;
}
/**********************marker 寻找最大值************************/
static int recv_marker_max(void * param)
{
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == OFF0)
	{
		return 0;
	}
	recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = OFF0;
	switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[recv_dis->marker_cnt])
	{
		case(1): recv_dis->mrk_xy[recv_dis->marker_cnt].x = recv_srh_maxamp(apprecv_bsc->fft_MaxHoldPtr,RECVDISLEN); break; //最大值
		case(2): recv_dis->mrk_xy[recv_dis->marker_cnt].x = recv_srh_maxamp(apprecv_bsc->fft_MinHoldPtr,RECVDISLEN); break; //最小值
		case(3): recv_dis->mrk_xy[recv_dis->marker_cnt].x = recv_srh_maxamp(apprecv_bsc->fft_HoldPtr,RECVDISLEN); break; //本曲线
		default: recv_dis->mrk_xy[recv_dis->marker_cnt].x = recv_srh_maxamp(apprecv_bsc->fft_AbsdataTemp,RECVDISLEN);break;//原本曲线
	}

	apprecvSaveValue[apprecv_base_chan].mrk_x[recv_dis->marker_cnt] = recv_dis->mrk_xy[recv_dis->marker_cnt].x;
	recvCalNowFreqSet(recv_dis->mrk_xy[recv_dis->marker_cnt].x);
	switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[recv_dis->marker_cnt])
	{
		case(1): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_MaxHoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //最大值
		case(2): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_MinHoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //最小值
		case(3): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_HoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //本曲线
		default: recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_AbsdataTemp + recv_dis->mrk_xy[recv_dis->marker_cnt].x);break;//原本曲线
	}


	uint8_t style = appRecv_WinStyle;
	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,style);
	int64_t Marker_freq = recv_dis->mrk_xfreq[recv_dis->marker_cnt];
	int64_t rbw = (int64_t)(apprecvSaveValue[apprecv_base_chan].rbw * 1e3 + 0.5);

	if((Marker_freq < rbw
			&& Marker_freq >= 0)  ||
	   (Marker_freq < 0 && Marker_freq > -rbw))		//skip 0Hz
		recv_marker_nextmax(NULL);
	if(recv_dis->marker_cnt == apprecvSaveValue[apprecv_base_chan].demod_status - 1)
	appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);
	return 0;
}

void recvMarkerShiftMax(void)
{
	recv_marker_max(NULL);
}
/********************当前marker功能更多的退出**************************/
static int recvMarkerMoreExit(void * param)
{
	recvMainMenu.button3->background_color_index = 0;
	if(recv_dis->marker_cnt < 2)
	{
		recv_cal_markermenu(recv_dis->marker_cnt+1,0);
	}
	else
	{
		recv_cal_markermenu(recv_dis->marker_cnt+1,1);
	}
	return 0;
}
int recvMrkDemodMenuExit(void * param)
{
	recvMarkerMoreExit(param);
	return 0;
}
/*********************marker寻找中心点*************************/
static int recv_marker_cent(void * param)
{
	recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = OFF0;
	recvMainMenu.button3->background_color_index = 0;
	recv_dis->mrk_xy[recv_dis->marker_cnt].x = 400;
	apprecvSaveValue[apprecv_base_chan].mrk_x[recv_dis->marker_cnt] = recv_dis->mrk_xy[recv_dis->marker_cnt].x;
	recvCalNowFreqSet(recv_dis->mrk_xy[recv_dis->marker_cnt].x);
	switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[recv_dis->marker_cnt])
	{
		case(1): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_MaxHoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //最大值
		case(2): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_MinHoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //最小值
		case(3): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_HoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //本曲线
		default: recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_AbsdataTemp + recv_dis->mrk_xy[recv_dis->marker_cnt].x);break;//原本曲线
	}

	uint8_t style = appRecv_WinStyle;
		recv_marker_refresh(apprecv_bsc->bsc_chart_obj,style);
	if(recv_dis->marker_cnt == apprecvSaveValue[apprecv_base_chan].demod_status - 1)
	appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);
	return 0;
}

static void recvMarkerAutoPeak(void)
{
//	apprecvSaveValue[apprecv_base_chan].demod_status = 0;
	int i = 0;
	int cnt_mrk = 0;
	for(i = 0; i <4;i++)
	{
		if(recv_dis->mrkAutoOnOff[i] == ON1)
		{
			switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[i])
			{
				case(1):  recv_dis->mrk_xy[i].x =recv_search_Auto_maxamp(apprecv_bsc->fft_MaxHoldPtr,0,cnt_mrk); break; //最大值
				case(2):  recv_dis->mrk_xy[i].x =recv_search_Auto_maxamp(apprecv_bsc->fft_MinHoldPtr,0,cnt_mrk); break; //最小值
				case(3):  recv_dis->mrk_xy[i].x =recv_search_Auto_maxamp(apprecv_bsc->fft_HoldPtr,0,cnt_mrk); break; //本曲线
				default:  recv_dis->mrk_xy[i].x =recv_search_Auto_maxamp(apprecv_bsc->fft_AbsdataTemp,0,cnt_mrk);break;//原本曲线
			}

			apprecvSaveValue[apprecv_base_chan].mrk_x[i] = recv_dis->mrk_xy[i].x;
			cnt_mrk++;
			if(cnt_mrk >=4)cnt_mrk = 0;
//			printf_str("recv_dis->mrk_xy[i].x = %d\n",recv_dis->mrk_xy[i].x);
			int64_t Marker_freq = recvCalNowFreq(apprecvSaveValue[apprecv_base_chan].center,recvRealSpan,recv_dis->mrk_xy[i].x,apprecv_bsc->fft_AbsPtr);
			int64_t rbw = (int64_t)(apprecvSaveValue[apprecv_base_chan].rbw * 1e3 + 0.5);
//			printf_str("Marker_freq = %d\n",Marker_freq);
			if((Marker_freq < rbw
					&& Marker_freq >= 0)  ||
			   (Marker_freq < 0 && Marker_freq > -rbw))		//skip 0Hz
			{
				switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[i])
				{
					case(1): recv_dis->mrk_yamp[i] = *(apprecv_bsc->fft_MaxHoldPtr + recv_dis->mrk_xy[i].x); break; //最大值
					case(2): recv_dis->mrk_yamp[i] = *(apprecv_bsc->fft_MinHoldPtr + recv_dis->mrk_xy[i].x);break; //最小值
					case(3): recv_dis->mrk_yamp[i] = *(apprecv_bsc->fft_HoldPtr + recv_dis->mrk_xy[i].x); break; //本曲线
					default: recv_dis->mrk_yamp[i] = *(apprecv_bsc->fft_AbsdataTemp + recv_dis->mrk_xy[i].x);break;//原本曲线
				}
				recv_marker_nextMaxFun(i);
			}
			if(i == apprecvSaveValue[apprecv_base_chan].demod_status - 1)
			appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);
		}
	}

}
/*****
 *
 * autoPeak menu
 *
 */
static uint8_t recv_autoMarker_menuEnter = 1;

static int recvMarkerAutoMaxMainBut(void * param);
static int recvMarkerMore0(void * param);
static int recvMarkerMore1(void * param);
static int recvMarkerAutoMax(void * param);

void recv_apeak_mask_dis_init(void)
{
	recv_apeak_mask_display_init(apprecv_bsc->bsc_chart_obj);
}
//清空所有屏蔽的峰值频率
static int recv_clearAPeakAll(void * param)
{
//	extern void recv_clear_apeak_mask_list(void);
	recv_clear_apeak_mask_list();
	recv_refresh_apeak_mask_display(appRecv_WinStyle);
	return 0;
}
static int recv_maskNowAPeak(void * param)
{
//	extern void recv_maskNowAPeak_fun(uint16_t now_point);
	recv_maskNowAPeak_fun(recv_dis->mrk_xy[recv_dis->marker_cnt].x);
	recv_refresh_apeak_mask_display(appRecv_WinStyle);
	return 0;
}
static int recv_clearMaskNowAPeak(void * param)
{
//	extern void recv_clearMaskNowAPeak_fun(uint16_t now_point);
//	recv_clearMaskNowAPeak_fun(recv_dis->mrk_xy[recv_dis->marker_cnt].x);
	recv_clearMaskNowAPeak_fun(recv_get_apeakMask_nowEdit_point());
	recv_apeakMaskEdit_index = 0;
	recv_refresh_apeak_mask_display(appRecv_WinStyle);
	return 0;
}
static int recv_addRangAPeak(void * param)
{
//	extern void recv_addRangAPeak_fun(uint16_t now_point);
//	recv_addRangAPeak_fun(recv_dis->mrk_xy[recv_dis->marker_cnt].x);
	recv_addRangAPeak_fun(recv_get_apeakMask_nowEdit_point());
	recv_refresh_apeak_mask_display(appRecv_WinStyle);
	return 0;
}

static int recv_subRangAPeak(void * param)
{
//	extern void recv_subRangAPeak_fun(uint16_t now_point);
//	recv_subRangAPeak_fun(recv_dis->mrk_xy[recv_dis->marker_cnt].x);
	recv_subRangAPeak_fun(recv_get_apeakMask_nowEdit_point());
	recv_refresh_apeak_mask_display(appRecv_WinStyle);

	return 0;
}

static int recvMarkerAutoMaxMainButmore2(void * param)
{
	recvMainMenu.button1->background_color_index = 0;
	if(recv_autoMarker_menuEnter == 1)
	{
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMore0);
	}
	else
	{
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMore1);
	}
	recvModifybutton_longfun(&recvMainMenuVFO.key1,cp_recv_maskRangeAddAutoPeak[str_recv.en_lan][APP_RECEIVER_NAME],recv_addRangAPeak);
	recvModifybutton_longfun(&recvMainMenuVFO.key2,cp_recv_maskRangeSubAutoPeak[str_recv.en_lan][APP_RECEIVER_NAME],recv_subRangAPeak);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_maskClearAutoPeak[str_recv.en_lan][APP_RECEIVER_NAME],recv_clearAPeakAll);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore22[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerAutoMaxMainBut);
	return 0;
}
static int recvMarkerAutoMaxEditAddBut(void * param)
{
	if(recv_apeakMaskEdit_flag == false)return 0;
	int max = recv_get_apeakMask_nowEdit_MaxNumRange();
	if(recv_apeakMaskEdit_index < max - 1)
	{
		recv_apeakMaskEdit_index++;
	}
	else
	{
		recv_apeakMaskEdit_index = 0;
	}
	recv_refresh_apeak_mask_display(appRecv_WinStyle);
	return 0;
}
static int recvMarkerAutoMaxEditSubBut(void * param)
{
	if(recv_apeakMaskEdit_flag == false)return 0;
	int max = recv_get_apeakMask_nowEdit_MaxNumRange();
	if(recv_apeakMaskEdit_index > 0)
	{
		recv_apeakMaskEdit_index--;
	}
	else
	{
		recv_apeakMaskEdit_index = max - 1;
	}
	recv_refresh_apeak_mask_display(appRecv_WinStyle);
	return 0;
}
static void recvMarkerAutoMaxEditAddSubBut(void)
{
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvMarkerAutoMaxEditSubBut);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvMarkerAutoMaxEditAddBut);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvMarkerAutoMaxEditAddBut,recvMarkerAutoMaxEditAddBut,recvMarkerAutoMaxEditAddBut,recvMarkerAutoMaxEditAddBut);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvMarkerAutoMaxEditSubBut,recvMarkerAutoMaxEditSubBut,recvMarkerAutoMaxEditSubBut,recvMarkerAutoMaxEditSubBut);
}
static void recvMarkerAutoMaxEditAddSubBut_return(void)
{
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvMarkerSubEncode_spec);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvMarkerAddEncode_spec);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
				recvMarkerAdd_spec,recvMarkerAdd_spec_lang,recvMarkerAdd_spec_ctu,recvMarkerAdd_spec);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
				recvMarkerSub_spec,recvMarkerSub_spec_lang,recvMarkerSub_spec_ctu,recvMarkerSub_spec);
}
void recvMarkerAutoMaxEditDispClear(void)
{
	recv_apeakMaskEdit_flag = false;
	recv_apeakMaskEdit_index = 0;
	recv_refresh_apeak_mask_display(appRecv_WinStyle);
}
static int recvMarkerAutoMaxEditBut(void * param)
{
	recvMainMenu.button1->background_color_index = 0;

	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerAutoMaxMainBut);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_clearNowAutoPeak[str_recv.en_lan][APP_RECEIVER_NAME],recv_clearMaskNowAPeak);
	recvModifybutton_longfun(&recvMainMenuVFO.key2,cp_recv_maskRangeAddAutoPeak[str_recv.en_lan][APP_RECEIVER_NAME],recv_addRangAPeak);
	recvModifybutton_longfun(&recvMainMenuVFO.key3,cp_recv_maskRangeSubAutoPeak[str_recv.en_lan][APP_RECEIVER_NAME],recv_subRangAPeak);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvMarkerAutoMaxEditAddSubBut();

	recv_apeakMaskEdit_flag = true;
	recv_apeakMaskEdit_index = 0;

	recv_refresh_apeak_mask_display(appRecv_WinStyle);
	return 0;
}
static int recvMarkerAutoMaxMainBut(void * param)
{
	recvMainMenu.button2->background_color_index = 0;
	if(recv_autoMarker_menuEnter == 1)
	{
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMore0);
	}
	else
	{
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMore1);
	}
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_offAutoPeak[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerAutoMax);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_maskNowAutoPeak[str_recv.en_lan][APP_RECEIVER_NAME],recv_maskNowAPeak);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_clearNowAutoPeak[str_recv.en_lan][APP_RECEIVER_NAME],recv_clearMaskNowAPeak);
	//cp_recv_Edit
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_Edit[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerAutoMaxEditBut);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore12[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerAutoMaxMainButmore2);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_maskClearAutoPeak[str_recv.en_lan][APP_RECEIVER_NAME],recv_clearAPeakAll);
	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	recvMarkerAutoMaxEditAddSubBut_return();
	recvMarkerAutoMaxEditDispClear();
	return 0;
}

void recvFastChgMrkButColorRefreshForAutoPeak(void)
{
	if(recvMainMenuVFO.key1.shortdownfun == recvMarkerAutoMax)
	{
		recvMainMenu.button1->background_color_index = 0;
		if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
		{
			recvMainMenu.button1->background_color_index = 4;
		}
	}
}

static int recvMarkerAutoMax(void * param)
{
	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
	{
//		recvMarkerAutoMaxMainBut(NULL);
		recvMainMenu.button1->background_color_index = 0;
		if(recv_dis->mark_on_cnt > 0)
		recv_dis->mark_on_cnt = recv_dis->mark_on_cnt - 1;
		else
		{
			recv_dis->mark_on_cnt = 0;
		}
//		recvcalon_list(recv_dis->marker_cnt);
		recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = OFF0;
		recv_dis->mrk_on_list[recv_dis->marker_cnt] = -1;//0代表关闭
	}
	else
	{
		recvMainMenu.button1->background_color_index = 4;
		if(recv_dis->mark_on_cnt < 4)
		recv_dis->mark_on_cnt = recv_dis->mark_on_cnt + 1;
		else
		{
			recv_dis->mark_on_cnt = 4;
		}
		recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = ON1;
		recv_dis->mrk_on_list[recv_dis->mark_on_cnt - 1] = recv_dis->marker_cnt;
		recvMarkerAutoPeak();
		recvbsc_freq_refresh(appRecv_WinStyle);
	}
	return 0;
}

static int recvMarkerAutoMax1(void * param)
{

//	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
//	{
		recvMarkerAutoMaxMainBut(NULL);
		recv_autoMarker_menuEnter = 1;
//	}
//	else
//	{
//		recvMainMenu.button2->background_color_index = 3;
//		if(recv_dis->mark_on_cnt < 4)
//		recv_dis->mark_on_cnt = recv_dis->mark_on_cnt + 1;
//		else
//		{
//			recv_dis->mark_on_cnt = 4;
//		}
//		recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = ON1;
//		recv_dis->mrk_on_list[recv_dis->mark_on_cnt - 1] = recv_dis->marker_cnt;
//		recvMarkerAutoPeak();
//		recvbsc_freq_refresh(appRecv_WinStyle);
//	}
	return 0;
}

static int recvMarkerAutoMax2(void * param)
{
//	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
//	{
		recvMarkerAutoMaxMainBut(NULL);
		recv_autoMarker_menuEnter = 2;
//	}
//	else
//	{
//		recvMainMenu.button2->background_color_index = 3;
//		if(recv_dis->mark_on_cnt < 4)
//		recv_dis->mark_on_cnt = recv_dis->mark_on_cnt + 1;
//		else
//		{
//			recv_dis->mark_on_cnt = 4;
//		}
//		recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = ON1;
//		recv_dis->mrk_on_list[recv_dis->mark_on_cnt - 1] = recv_dis->marker_cnt;
//		recvMarkerAutoPeak();
//		recvbsc_freq_refresh(appRecv_WinStyle);
//	}
	return 0;
}

static int toSpec_current_mrk(void * param)
{
	extern int64_t spec_center;

	extern PORT		spec_port;

	spec_center = recv_dis->mrk_xfreq[recv_dis->marker_cnt];
//	spec_span = (int64_t)(apprecvSaveValue[apprecv_base_chan].span * 1e6);
	spec_port = apprecvSaveValue[apprecv_base_chan].input_port;
	program_generate_keyvalue(KEY_NOR_MODE_DOWN);
	program_generate_keyvalue(KEY_NOR_F2_DOWN);
	return 0;
}

/********************关掉当前marker（处于第-页marker）**************************/
static void recvMarkerMenu_spec(bool is_close_now);
static int  recvCloseCurrentMarker1(void * param)
{
	pubNumKey_enter_exit();

	if(apprecvSaveValue[apprecv_base_chan].demod_status - 1 == recv_dis->marker_cnt)
	{
		appRecv_markerDemodRefresh(0);
	}


	if( recv_dis->mrkAutoOnOff[ recv_dis->marker_cnt] == ON1)
	{
		 recv_dis->mrk_on_list[ recv_dis->marker_cnt] = -1;
		if( recv_dis->mark_on_cnt > 0)
			 recv_dis->mark_on_cnt =  recv_dis->mark_on_cnt - 1;
		else
		{
			 recv_dis->mark_on_cnt = 0;
		}
	}

	 recv_on_off_current_mrk(apprecv_bsc->bsc_chart_obj,0,appRecv_WinStyle);
//	 recvMarkerMenu3_spec(param);
	 recvMarkerMenu_spec(true);
//	 recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);

	 recvMrkDgtSet();
	 if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == OFF0)
	 {
		recvInitButton();
//		recv_clearDgtButton();
		recvMarkerMenuButton();
	 }
	 recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
	return 0;
}
/********************关掉当前marker（处于第二页marker）**************************/
static int recvCloseCurrentMarker2(void * param)
{
	pubNumKey_enter_exit();

	if(apprecvSaveValue[apprecv_base_chan].demod_status - 1 == recv_dis->marker_cnt)
	{
		appRecv_markerDemodRefresh(0);
	}

	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
	{
		recv_dis->mrk_on_list[recv_dis->marker_cnt] = -1;
		if(recv_dis->mark_on_cnt > 0)
		recv_dis->mark_on_cnt = recv_dis->mark_on_cnt - 1;
		else
		{
			recv_dis->mark_on_cnt = 0;
		}
	}
	recv_on_off_current_mrk(apprecv_bsc->bsc_chart_obj,1,appRecv_WinStyle);
	recv_marker_more(param);
//	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
	recvMrkDgtSet();
	 if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == OFF0)
	 {
		recvInitButton();
//		recv_clearDgtButton();
		recvMarkerMenuButton();
	 }
	 recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
	return 0;
}
static int recvMarkerMoreNext0(void * param)
{
	recvMainMenu.button2->background_color_index = 0;
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMenu3_spec);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_markerCenter[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_cent);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_markerJumpTrace[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkJumpTrace);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore33[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMoreExit);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_markerToSpec[str_recv.en_lan][APP_RECEIVER_NAME],toSpec_current_mrk);
	return 0;
}
static int recvMarkerMoreNext1(void * param)
{
	recvMainMenu.button2->background_color_index = 0;
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_more);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_markerCenter[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_cent);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_markerJumpTrace[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkJumpTrace);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore33[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMoreExit);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_markerToSpec[str_recv.en_lan][APP_RECEIVER_NAME],toSpec_current_mrk);
	return 0;
}

/********************当前marker功能更多**************************/
static int recvMarkerMore0(void * param)
{
	recvMainMenu.button1->background_color_index = 0;
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMenu3_spec);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_markerNextMax[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_nextmax);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_markerEqualCenter[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_ToCenter);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore23[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMoreNext0);

	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_autoPeak[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerAutoMax1);
	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
	{
		recvMainMenu.button2->background_color_index = 4;
	}

	if(recv_dis->marker_cnt == 0)
	{
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_markerOffM1[str_recv.en_lan][APP_RECEIVER_NAME],recvCloseCurrentMarker1);
	}
	else
	{
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_markerOffM2[str_recv.en_lan][APP_RECEIVER_NAME],recvCloseCurrentMarker1);
	}
	return 0;
}


void recvFastChgMrkButColorRefreshForAutoPeakMenu(void)
{
	if(recvMainMenuVFO.key1.shortdownfun == recv_marker_nextmax)
	{
		if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
		{
			recvMainMenu.button2->background_color_index = 4;
		}
		else
		{
			recvMainMenu.button2->background_color_index = 0;
		}
	}
}
static int recvMarkerMore1(void * param)
{
	recvMainMenu.button1->background_color_index = 0;
	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
	{
		recvMainMenu.button2->background_color_index = 4;
	}
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_more);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_markerNextMax[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_nextmax);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_markerEqualCenter[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_ToCenter);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore23[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMoreNext1);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_autoPeak[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerAutoMax2);
	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
	{
		recvMainMenu.button2->background_color_index = 4;
	}
	if(recv_dis->marker_cnt == 2)
	{
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_markerOffM3[str_recv.en_lan][APP_RECEIVER_NAME],recvCloseCurrentMarker2);
	}
	else
	{
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_markerOffM4[str_recv.en_lan][APP_RECEIVER_NAME],recvCloseCurrentMarker2);
	}


	return 0;
}

int recv_mrkFastChange(void * param)
{
	uint8_t mrk_onid[4];
	uint8_t On_flag = 0;
	uint8_t now_mrk_id = 0;
	int i = 0;
	for(i = 0;i < 4;i++)
	{
		if(recv_dis->mrk_onoff[i] == ON1)
		{
			mrk_onid[On_flag] = i;
//			printf_str("On_flag = %d\n",On_flag);
//			printf_str("mrk_onid[On_flag] = %d\n",mrk_onid[On_flag]);
			if(recv_dis->marker_cnt == i)
			{
				now_mrk_id = On_flag;
			}
			On_flag++;
		}
	}
//	printf_str("recv_dis->marker_cnt = %d\n",recv_dis->marker_cnt);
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
		recv_dis->marker_cnt = mrk_onid[now_mrk_id];
		recv_move_mrkx_arrow_lab(appRecv_WinStyle);
//		recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
	}
	if(apprecv_bsc->recvMarkerMenu_step == 1 && recvMainMenuVFO.key2.shortdownfun == recv_marker2)
	{
		for(i=0; i<2; i++)
		{
			if(recv_dis->mrk_onoff[i] == ON1)
			{
				switch(i)
				{
					case 0:	recvMainMenu.button1->background_color_index = 4;	break;
					case 1:	recvMainMenu.button2->background_color_index = 4;	break;
					default:break;
				}
				if(i == recv_dis->marker_cnt)
				{
					switch(i)
					{
						case 0:	recvMainMenu.button1->background_color_index = 3;	break;
						case 1:	recvMainMenu.button2->background_color_index = 3;	break;
						default:break;
					}
				}
			}
			else
			{
				switch(i)
				{
					case 0:	recvMainMenu.button1->background_color_index = 0;	break;
					case 1:	recvMainMenu.button2->background_color_index = 0;	break;
					default:break;
				}
			}
		}
	}

	if(apprecv_bsc->recvMarkerMenu_step == 2 && recvMainMenuVFO.key2.shortdownfun == recv_marker4)
	{
		for(i=2; i<4; i++)
		{
			if(recv_dis->mrk_onoff[i] == ON1)
			{
				switch(i - 2)
				{
					case 0:	recvMainMenu.button1->background_color_index = 4;	break;
					case 1:	recvMainMenu.button2->background_color_index = 4;	break;
					default:break;
				}
				if(i == recv_dis->marker_cnt)
				{
					switch(i - 2)
					{
						case 0:	recvMainMenu.button1->background_color_index = 3;	break;
						case 1:	recvMainMenu.button2->background_color_index = 3;	break;
						default:break;
					}
				}
			}
			else
			{
				switch(i - 2)
				{
					case 0:	recvMainMenu.button1->background_color_index = 0;	break;
					case 1:	recvMainMenu.button2->background_color_index = 0;	break;
					default:break;
				}
			}
		}
	}
	if(recv_dis->edit_mrk_flag[recv_dis->marker_cnt] ==  false)
	{
		pubNumKey_enter_exit();
		recvMrkDgtSet();
	}
	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
	recvFastChgMrkButColorRefreshForDemod();
	recvFastChgMrkButColorRefreshForDemodOnOff();
	recvFastChgMrkButColorRefreshForDemodFreqRound();
	recvFastChgMrkButColorRefreshForAutoPeak();
	recvFastChgMrkButColorRefreshForAutoPeakMenu();
	return 0;
}
#define USE_NEW_MRK_DEMOD_MENU
static void recvMarkMenu1ButColorRefresh(void);


static warnStr warn_recvMsg_for_mrkdemod =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20*5,
	.str_dis.str_disBase.u16_offCount = 10,
};

void recv_warning_for_mrkdemod(char * str)
{
	strfunc_statusBar.warn_on(&warn_recvMsg_for_mrkdemod, str);
	itf_beep_sound(1);
}


void recv_marker_demod_onOff(uint8_t status)
{
//	printf_str("apprecvSaveValue[apprecv_base_chan].demod_status = %d;status = %d\n",apprecvSaveValue[apprecv_base_chan].demod_status,status);
	if(apprecvSaveValue[apprecv_base_chan].demod_status != status)
	{
		apprecvSaveValue[apprecv_base_chan].demod_status = status;
		if(apprecvSaveValue[apprecv_base_chan].demod_mode_onoff == 0)
		{
			recv_warning_for_mrkdemod(cp_recv_demodSwitchNotOpen[str_recv.en_lan][APP_RECEIVER_NAME]);
		}
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].demod_status = 0;
	}


//	printf_str("apprecvSaveValue[apprecv_base_chan].demod_status = %d;status = %d\n",apprecvSaveValue[apprecv_base_chan].demod_status,status);
//	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
//	{
//		if(apprecvSaveValue[apprecv_base_chan].demod_status - 1 == recv_dis->marker_cnt)
//		{
//			recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = OFF0;
//		}
//	}
	appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);
	recvMarkMenu1ButColorRefresh();


}
static  int recv_marker1_demod_onOff(void * param)
{
#ifdef USE_NEW_MRK_DEMOD_MENU
	recvMrkDemodFreqRound_init(1);
#else
	recv_marker_demod_onOff(1);
#endif
	return 0;
}
static  int recv_marker2_demod_onOff(void * param)
{
#ifdef USE_NEW_MRK_DEMOD_MENU
	recvMrkDemodFreqRound_init(2);
#else
	recv_marker_demod_onOff(2);
#endif
	return 0;
}
static  int recv_marker3_demod_onOff(void * param)
{
#ifdef USE_NEW_MRK_DEMOD_MENU
	recvMrkDemodFreqRound_init(3);
#else
	recv_marker_demod_onOff(3);
#endif
	return 0;
}
static  int recv_marker4_demod_onOff(void * param)
{
#ifdef USE_NEW_MRK_DEMOD_MENU
	recvMrkDemodFreqRound_init(4);
#else
	recv_marker_demod_onOff(4);
#endif
	return 0;
}
/********************当前marker功能菜单,区分第一页marker和第二页marker
 * marker_num 1 2 3 4
 * page 0 1
 * **************************/
static void recvMarkMenu1ButColorRefresh(void)
{
	if(recv_dis->marker_cnt + 1 == apprecvSaveValue[apprecv_base_chan].demod_status)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	else
	{
		recvMainMenu.button1->background_color_index = 0;
	}
}
static void recv_cal_markermenu(uint8_t marker_num,uint8_t page)
{

	if(recv_dis->mrk_onoff[marker_num-1] == ON1)
	{
		recv_dis->marker_cnt = marker_num-1;
//		printf_str("recv_cal_markermenu -> cnt = %d\n",recv_dis->marker_cnt);
		recvReturnButtonColor();
		if(recv_dis->marker_cnt == 0)
		{
			recvModifybutton(&recvMainMenuVFO.key1,cp_recv_markerDemod[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker1_demod_onOff);
		}
		else if(recv_dis->marker_cnt == 1)
		{
			recvModifybutton(&recvMainMenuVFO.key1,cp_recv_markerDemod[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker2_demod_onOff);
		}
		else if(recv_dis->marker_cnt == 2)
		{
			recvModifybutton(&recvMainMenuVFO.key1,cp_recv_markerDemod[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker3_demod_onOff);
		}
		else if(recv_dis->marker_cnt == 3)
		{
			recvModifybutton(&recvMainMenuVFO.key1,cp_recv_markerDemod[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker4_demod_onOff);
		}
		else
		{
			recvModifybutton(&recvMainMenuVFO.key1,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
		}

		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_markerMax[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_max);
//		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_markerNextMax[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_nextmax);
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_markerEqualCenter[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_ToCenter);

		if(page)
			recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore13[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMore1);
		else
			recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore13[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMore0);

//		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_markerToSpec[str_recv.en_lan][APP_RECEIVER_NAME],toSpec_current_mrk);

		if(page)
			recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_more);
		else
			recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMenu3_spec);

		recv_move_mrkx_arrow_lab(appRecv_WinStyle);

		recvMarkMenu1ButColorRefresh();
//		recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
	}
	else
	{
		recv_mx_enter_func(marker_num,apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->bsc_chart_obj,page,appRecv_WinStyle,true);
	}
	if(recv_dis->edit_mrk_flag[recv_dis->marker_cnt] ==  false)
	{
		pubNumKey_enter_exit();
		recvMrkDgtSet();
	}
	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
}
void recvFastChgMrkButColorRefreshForDemod(void)
{
	if(recvMainMenuVFO.key2.shortdownfun == recv_marker_max)
	{
		recvReturnButtonColor();
		recvMarkMenu1ButColorRefresh();

		if(recv_dis->marker_cnt == 0 || recv_dis->marker_cnt == 1)
		{
			recv_cal_markermenu(recv_dis->marker_cnt+1,0);
		}
		else
		{
			recv_cal_markermenu(recv_dis->marker_cnt+1,1);
		}
	}
}

/********************退出marker的界面**************************/
static int recv_marker_back(void* param)
{
	apprecv_bsc->recvMarkerMenu_step = 0;
	recvBackMainBtn(param);
//	if(get_ct_ver_rf_status() == RB_V_4G)
//	{
//
//	}
//	else
//	{
		recvHighMenu(param);
//	}
	extern void recvEncodeUpCommonInit(void);
	recvEncodeUpCommonInit();
	return 0;
}

/********************进入marker的界面**************************/

static void recvMarkerMenuButton(void)
{
	recvReturnButtonColor();
	apprecv_bsc->recvMarkerMenu_step = 1;
		uint8_t i;
		for(i=0; i < 2; i++)
		{
			if(recv_dis->mrk_onoff[i] == ON1)
			{
				switch(i)
				{
					case 0:	recvMainMenu.button1->background_color_index = 3;	break;
					case 1:	recvMainMenu.button2->background_color_index = 3;	break;
					default:break;
				}
				if(i == recv_dis->marker_cnt)
				{
					switch(i)
					{
						case 0:	recvMainMenu.button1->background_color_index = 4;	break;
						case 1:	recvMainMenu.button2->background_color_index = 4;	break;
						default:break;
					}
				}
			}
			else
			{
				switch(i)
				{
					case 0:	recvMainMenu.button1->background_color_index = 0;	break;
					case 1:	recvMainMenu.button2->background_color_index = 0;	break;
					default:break;
				}
			}
		}
		recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_back);
		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_marker1[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker1);
		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_marker2[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker2);
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_markermore[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_more);
//		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_markercloseAll[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_closeAll);

		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_markerdelta[str_recv.en_lan][APP_RECEIVER_NAME],recv_marker_deltaMenu0);

}
static void recvMarkerMenu_spec(bool is_close_now)
{

	recvMarkerMenuButton();
	if(recv_dis->edit_mrk_flag[recv_dis->marker_cnt] ==  false)
	{
		pubNumKey_enter_exit();
		recvMrkDgtSet();
	}
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvMarkerSubEncode_spec);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvMarkerAddEncode_spec);

	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recv_mrkFastChange);
	extern void recvEcdUpCommonClearStyle(void);
	recvEcdUpCommonClearStyle();
	RecvEcdNotDgtMenu_Exit();
	if(is_close_now == false)
	{
		if((recv_dis->mrk_onoff[0] == OFF0)&&(recv_dis->mrk_onoff[1] == OFF0)&&(recv_dis->mrk_onoff[2] == OFF0)&&(recv_dis->mrk_onoff[3] == OFF0))
		{
			recv_marker1(NULL);
		}
	}
}
int recvMarkerMenu3_spec(void * param)
{
	recvMarkerMenu_spec(false);
	return 0;
}
void recvMarkerAutoPeak_otherSet(void)
{

	if(recv_dis->marker_cnt == 0 || recv_dis->marker_cnt == 1)
	{
		recv_cal_markermenu(recv_dis->marker_cnt+1,0);
		recvMarkerMore0(NULL);
		recvMarkerAutoMax1(NULL);
	}
	else
	{
		recv_cal_markermenu(recv_dis->marker_cnt+1,1);
		recvMarkerMore1(NULL);
		recvMarkerAutoMax2(NULL);
	}
}
/**************************输入键盘操作××××××××××××××××××××××××
 *
 *加减Marker
 *
 * ×××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××*/
/**
 *	@brief	function:marker x freq++
 *	@param
 */
static void add_mrk_set_refresh(void);
static void recv_mrkx_freq_add(uint8_t step)
{
	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
	{
		if(recvMainMenuVFO.key1.shortdownfun == recv_marker_nextmax)
		{
			recvMainMenu.button2->background_color_index = 0;
		}
		else if(recvMainMenuVFO.key1.shortdownfun == recvMarkerAutoMax)
		{
			recvMainMenu.button1->background_color_index = 0;
		}

		recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = OFF0;

	}
//	recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = OFF0;
//	if()recvMainMenu.button2->background_color_index = 0;
	add_mrk_set_refresh();
	recv_dis->mrk_xy[recv_dis->marker_cnt].x += step;
	if(recv_dis->mrk_xy[recv_dis->marker_cnt].x > RECVDISLEN-1)
	{
		recv_dis->mrk_xy[recv_dis->marker_cnt].x = 0;
	}
	apprecvSaveValue[apprecv_base_chan].mrk_x[recv_dis->marker_cnt] = recv_dis->mrk_xy[recv_dis->marker_cnt].x;
	recvCalNowFreqSet(recv_dis->mrk_xy[recv_dis->marker_cnt].x);
	switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[recv_dis->marker_cnt])
	{
		case(1): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_MaxHoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //最大值
		case(2): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_MinHoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //最小值
		case(3): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_HoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //本曲线
		default: recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_AbsdataTemp + recv_dis->mrk_xy[recv_dis->marker_cnt].x);break;//原本曲线
	}

	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
	if(recv_dis->marker_cnt == apprecvSaveValue[apprecv_base_chan].demod_status - 1)
	appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);
}
/**
 *	@brief	function:marker x freq--
 *	@param
 */
static void recv_mrkx_freq_sub(uint8_t step)
{
	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
	{
		if(recvMainMenuVFO.key1.shortdownfun == recv_marker_nextmax)
		{
			recvMainMenu.button2->background_color_index = 0;
		}
		else if(recvMainMenuVFO.key1.shortdownfun == recvMarkerAutoMax)
		{
			recvMainMenu.button1->background_color_index = 0;
		}
		recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = OFF0;
	}
	add_mrk_set_refresh();
	recv_dis->mrk_xy[recv_dis->marker_cnt].x -= step;
	if(recv_dis->mrk_xy[recv_dis->marker_cnt].x < 0)
	{
		recv_dis->mrk_xy[recv_dis->marker_cnt].x = RECVDISLEN-1;
	}
//	printf_str("recv_dis->mrk_xy[recv_dis->marker_cnt].x = %d\n",recv_dis->mrk_xy[recv_dis->marker_cnt].x);
	apprecvSaveValue[apprecv_base_chan].mrk_x[recv_dis->marker_cnt] = recv_dis->mrk_xy[recv_dis->marker_cnt].x;
	recvCalNowFreqSet(recv_dis->mrk_xy[recv_dis->marker_cnt].x);
	switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[recv_dis->marker_cnt])
	{
		case(1): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_MaxHoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //最大值
		case(2): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_MinHoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //最小值
		case(3): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_HoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //本曲线
		default: recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_AbsdataTemp + recv_dis->mrk_xy[recv_dis->marker_cnt].x);break;//原本曲线
	}
	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
	if(recv_dis->marker_cnt == apprecvSaveValue[apprecv_base_chan].demod_status - 1)
	appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);
}
#include "math.h"
static uint8_t recv_cal_markStepAdd(void)
{
//	static uint8_t data = 0;
//	data++;
//	float  step = ((float)data / 15.2588) + 1.0593;
	uint8_t step_fin = 0;

	if(apprecvSaveValue[apprecv_base_chan].mrk_step_by_normal == 1)
	{
		float  step = ((float)common_addkey_speed_value() / 15.2588) + 1.0593;
		step_fin = (uint8_t)(logf(step)/logf(1.6)*4.0);
	}
	else
	{
		step_fin = apprecvSaveValue[apprecv_base_chan].mrk_step;
	}


//	printf_str("************step = %f,add_step == %d\n",step,step_fin);
	return step_fin;
}

static uint8_t recv_cal_markStepSub(void)
{
//	static uint8_t data = 0;
//	data++;
//	float  step = ((float)data / 15.2588) + 1.0593;
	uint8_t step_fin = 0;
	if(apprecvSaveValue[apprecv_base_chan].mrk_step_by_normal == 1)
	{
		float  step = ((float)common_subkey_speed_value() / 15.2588) + 1.0593;
		step_fin = (uint8_t)(logf(step)/logf(1.6)*4.0);
	}
	else
	{
		step_fin = apprecvSaveValue[apprecv_base_chan].mrk_step;
	}

//	printf_str("************step = %f,add_step == %d\n",step,step_fin);
	return step_fin;
}
int recvMarkerAdd_spec(void * param)
{
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == ON1)
	{
		recv_mrkx_freq_add(recv_cal_markStepAdd());
	}
	return 0;
}
int recvMarkerAdd_spec_ctu(void * param)
{
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == ON1)
	{
		recv_mrkx_freq_add(recv_cal_markStepAdd());
	}
	return 0;
}
int recvMarkerAdd_spec_lang(void * param)
{
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == ON1)
	{
		recv_mrkx_freq_add(recv_cal_markStepAdd());
	}
	return 0;
}
int recvMarkerSub_spec(void * param)
{
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == ON1)
	{
		recv_mrkx_freq_sub(recv_cal_markStepSub());
	}
	return 0;
}
int recvMarkerSub_spec_ctu(void * param)
{
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == ON1)
	{
		recv_mrkx_freq_sub(recv_cal_markStepSub());
	}
	return 0;
}
int recvMarkerSub_spec_lang(void * param)
{
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == ON1)
	{
		recv_mrkx_freq_sub(recv_cal_markStepSub());
	}
	return 0;
}
static uint8_t recv_cal_markStepEncode(void)
{
	uint8_t encode_value = 0;

	if(apprecvSaveValue[apprecv_base_chan].mrk_step_by_normal == 1)
	{
		encode_value = pow(2,common_encoder_up_value()) - 1;
	}
	else
	{
		encode_value = apprecvSaveValue[apprecv_base_chan].mrk_step;
	}
//		printf_str("encode_up_up = %d\n",encode_value);
	return encode_value;
}
int recvMarkerAddEncode_spec(void * param)
{
	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)return 0;
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == ON1)
	{
		recv_mrkx_freq_add(recv_cal_markStepEncode());
	}
	return 0;
}

int recvMarkerSubEncode_spec(void * param)
{
	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)return 0;
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == ON1)
	{
		recv_mrkx_freq_sub(recv_cal_markStepEncode());
	}
	return 0;
}

/******************数字按键中设置扫宽的确认函数****************************/
/*
 * 根据中心和扫宽和地址映射表,计算处原始位置,并计算出当前位置的频率是多少
 *now_point-》当前Marker的位置
 */
static int16_t recvCalNowFreq_x(double center,double span_t,double now_freq)
{
//	int64_t cent = (int64_t)(center * 1e6);
//	int64_t span = (int64_t)(span_t * 1e6);
	int64_t freq = (int64_t)(now_freq* 1e6 + 0.5);
//	int64_t start_freq = (int64_t)((center - span_t/2) * 1e6);
	int16_t n = 0;
	int16_t x = 0;
	if(freq <= recvCalNowFreq(
			 apprecvSaveValue[apprecv_base_chan].center,
			 recvRealSpan,
			0,apprecv_bsc->fft_AbsPtr))
	{
//		printf_str("0freq = %ld;",freq);
		x = 0;
	}
	else if(freq >= recvCalNowFreq(
			 apprecvSaveValue[apprecv_base_chan].center,
			 recvRealSpan,
			 RECVDISLEN - 1,apprecv_bsc->fft_AbsPtr))
	{
//		printf_str("1freq = %ld;",freq);
       x = RECVDISLEN - 1;
	}
	else
	{
//		printf_str("2freq = %ld;",freq);
		n = (int16_t)((now_freq - (center - span_t/2))/span_t*RECVDISLEN);
//		printf_str("n = %d;",n);
		uint32_t delta1,delta2,delta3;
				delta1 = freq - recvCalNowFreq(
						 apprecvSaveValue[apprecv_base_chan].center,
						 recvRealSpan,
						 n - 1,apprecv_bsc->fft_AbsPtr);

				if(freq > recvCalNowFreq(
						 apprecvSaveValue[apprecv_base_chan].center,
						 recvRealSpan,
						 n,apprecv_bsc->fft_AbsPtr))
				{
					delta2 = freq - recvCalNowFreq(
							 apprecvSaveValue[apprecv_base_chan].center,
							 recvRealSpan,
							 n,apprecv_bsc->fft_AbsPtr);
				}
				else
				{
					delta2 = recvCalNowFreq(
							 apprecvSaveValue[apprecv_base_chan].center,
							 recvRealSpan,
							 n,apprecv_bsc->fft_AbsPtr) - freq;
				}

				delta3 = recvCalNowFreq(
						 apprecvSaveValue[apprecv_base_chan].center,
						 recvRealSpan,
						 n+1,apprecv_bsc->fft_AbsPtr) - freq;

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
static double recvCalNowFreq_forFreq(double center,double span_t,double now_freq)
{
	int64_t freq = (int64_t)(now_freq* 1e6 + 0.5);
	if(freq <= recvCalNowFreq(
			 apprecvSaveValue[apprecv_base_chan].center,
			 recvRealSpan,
			0,apprecv_bsc->fft_AbsPtr))
	{
//		printf_str("0freq = %ld;",freq);
		return recvCalNowFreq(
						 apprecvSaveValue[apprecv_base_chan].center,
						 recvRealSpan,
						0,apprecv_bsc->fft_AbsPtr)/1e6;
	}
	else if(freq >= recvCalNowFreq(
			 apprecvSaveValue[apprecv_base_chan].center,
			 recvRealSpan,
			 RECVDISLEN - 1,apprecv_bsc->fft_AbsPtr))
	{
		return recvCalNowFreq(
						 apprecvSaveValue[apprecv_base_chan].center,
						 recvRealSpan,
						 RECVDISLEN - 1,apprecv_bsc->fft_AbsPtr) / 1e6;
	}
	else
	{
		return now_freq;
	}
}
static void recv_mrkx_freq_set(double freq)
{
	recv_dis->mrk_xy[recv_dis->marker_cnt].x = recvCalNowFreq_x(apprecvSaveValue[apprecv_base_chan].center,
			recvRealSpan,freq);

	apprecvSaveValue[apprecv_base_chan].mrk_x[recv_dis->marker_cnt] = recv_dis->mrk_xy[recv_dis->marker_cnt].x;
	recvCalNowFreqSet(recv_dis->mrk_xy[recv_dis->marker_cnt].x);
	switch(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[recv_dis->marker_cnt])
	{
		case(1): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_MaxHoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //最大值
		case(2): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_MinHoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //最小值
		case(3): recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_HoldPtr + recv_dis->mrk_xy[recv_dis->marker_cnt].x); break; //本曲线
		default: recv_dis->mrk_yamp[recv_dis->marker_cnt] = *(apprecv_bsc->fft_AbsdataTemp + recv_dis->mrk_xy[recv_dis->marker_cnt].x);break;//原本曲线
	}

}
static void recvSetMkr(uint8_t style )
{
//	apprecvSaveValue[apprecv_base_chan].span = pubNumKey->set_value;
//	apprecvSaveValue[apprecv_base_chan].span_step = pubNumKey->set_step;
	if(style == 1)return;
//	recvCalSpan(2);//计算cent
//	recvbsc_freq_refresh(appRecv_WinStyle);

	if(recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] == ON1)
	{
		if(recv_dis->mark_on_cnt > 0)
		recv_dis->mark_on_cnt = recv_dis->mark_on_cnt - 1;
		else
		{
			recv_dis->mark_on_cnt = 0;
		}
		recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = OFF0;
		recv_dis->mrk_on_list[recv_dis->marker_cnt] = -1;//0代表关闭
	}


	recv_mrkx_freq_set(pubNumKey->set_value);

	if(recv_dis->marker_cnt == apprecvSaveValue[apprecv_base_chan].demod_status - 1)
	{
		double set_freq_real = recvCalNowFreq_forFreq(apprecvSaveValue[apprecv_base_chan].center,
				recvRealSpan,pubNumKey->set_value);
		recvDemodMarkerEnterSet_refresh(set_freq_real);

		apprecv_init_chart_bwDis(false,appRecv_WinStyle,
					apprecvSaveValue[apprecv_base_chan].demodbw/1000.0,apprecvSaveValue[apprecv_base_chan].span,false);
	}

//	else
//	{
//		appRecv_markerDemodRefresh(apprecvSaveValue[apprecv_base_chan].demod_status);
//	}

	recvMrkDgtSet();
	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
}
/******************数字按键中设置中心 扫宽的退出函数****************************/
extern void recv_mrk_taStyle_return(uint8_t style);

static void recvExitNumKeyMrk(void)
{
	if(recv_dis->edit_mrk_flag[recv_dis->marker_cnt] == false)
	{
		recv_mrk_taStyle_return(appRecv_WinStyle);
//		recv_delVirtual();
	}
	else
	{
		recv_mrk_taStyle_return(appRecv_WinStyle);
		recvInitButton();
//		recv_clearDgtButton();
		recvMarkerMenu3_spec(NULL);
//		recvMarkerMenu_spec(false);
		recvInitButton_AddSub();
//		recv_delVirtual();
		recv_dis->edit_mrk_flag[recv_dis->marker_cnt] = false;
	}
}
static void add_mrk_set_refresh(void)
{
	if(recv_dis->edit_mrk_flag[recv_dis->marker_cnt] == true)
	{
		pubNumKey_enter_exit();
		recvMrkDgtSet();
	}
}
void recv_mek_set_edit_return(void)
{
	if(recv_dis->edit_mrk_flag[recv_dis->marker_cnt] ==  false)
	{
		pubNumKey_enter_exit();
		recvMrkDgtSet();
	}
}

extern void recv_Mrk_MHz_set(void);
void recv_SetMrk_other(void)
{
	recv_dis->edit_mrk_flag[recv_dis->marker_cnt] = true;
	recv_Mrk_MHz_set();
}

static void recvMrkDgtSet(void)
{
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == ON1)
	{
		pubNumKey->data_accuracy.interger_long = 5;
		pubNumKey->data_accuracy.decimal_long = 6;
		pubNumKey->data_accuracy.bufsize_long = 12;
		pubNumKey->data_redefine_uint = true;
		pubNumKey->data_symbol =false;
		if(apprecvSaveValue[apprecv_base_chan].input_port == PORT2)
		{
			pubNumKey->set_max_value = KC908FreqRange.RX_PORT2_MAXFREQ + recv_max_span/2;
			pubNumKey->set_min_value = -(recv_max_span/2);
		}
		else
		{
			pubNumKey->set_max_value = KC908FreqRange.RX_PORT1_MAXFREQ + recv_max_span/2;
			pubNumKey->set_min_value = -(recv_max_span/2);
		}
		pubNumKey->set_step = 0;
		pubNumKey->set_value = recv_dis->mrk_xfreq[recv_dis->marker_cnt];
		pubNumKey->exit_refresh_button = recvExitNumKeyMrk;
		pubNumKey->set_value_fun = recvSetMkr;
		pubNumKey->dgt_other_set = recv_SetMrk_other;
		pubNumKey->topObjBck = recv_dis->spec_mrkx_lab[recv_dis->marker_cnt];
		pubNumKey->numObj = recv_dis->ta_mrkx[recv_dis->marker_cnt];
		pubNumKey->unitObj = NULL;
		pubNumKey->font = &kcfont24equaldgt;
		pubNumKey->now_num_style = &apprecv_bsc->mrk_chg_style;
		pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
		pubNumKey->pubdgtbtn = &recvDgtBtn;
		pubNumKey->pubMainMenu =&recvMainMenu;
		pubNumKey->align_style = 15;
		pubNumKey->enableDisStr = false;
		other_pubnumkey_enterinit();
		recv_mrk_taStyle_return(appRecv_WinStyle);
		recvInitButton_AddSub();
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvMarkerSubEncode_spec);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvMarkerAddEncode_spec);
//		printf_str("-----\n");
//		if(apprecv_base_chan > 1)

//		{
//			recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_front,KEY_ENCODER_USER_FORWARD,recvMarkerSubEncode_spec);
//			recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_front,KEY_ENCODER_USER_BACKWARD,  recvMarkerAddEncode_spec);
//		}

		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recv_mrkFastChange);

		recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
					recvMarkerAdd_spec,recvMarkerAdd_spec_lang,recvMarkerAdd_spec_ctu,recvMarkerAdd_spec);
		recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
					recvMarkerSub_spec,recvMarkerSub_spec_lang,recvMarkerSub_spec_ctu,recvMarkerSub_spec);

	}
}
/**************************输入键盘操作××××××××××××××××××××××××
 *
 *
 *
 * ×××××××××××××××××××××××××××××××××××××××××××××××××××××××××××××*/

static void centMenu_spec(void);
static void recvCenterDgtKeyInit(uint8_t style);
static void recvSpanDgtKeyInit(uint8_t style);
static void recvRefreshCenter(uint8_t style)
{
	char buf_num[100],buf_unit[100];
	memset(buf_num,0,sizeof(char)*100);
	memset(buf_unit,0,sizeof(char)*100);
	calculate_str(apprecvSaveValue[apprecv_base_chan].center,6,buf_num,buf_unit,true);
	lv_label_set_text(apprecv_bsc->freq_obj.num_txt,buf_num);
	lv_label_set_text(apprecv_bsc->freq_obj.obj_unit,buf_unit);
	lv_obj_align(apprecv_bsc->freq_obj.obj_txt,apprecv_bsc->chan_obj,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(apprecv_bsc->freq_obj.num_txt,apprecv_bsc->freq_obj.obj_txt,LV_ALIGN_OUT_RIGHT_MID,9,0);
	lv_obj_align(apprecv_bsc->freq_obj.obj_unit,apprecv_bsc->freq_obj.num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);

	if(style == 0)
	apprecv_refresh_attRef();
}
void recv_fast_changecenter_refresh(void)
{
	recvRefreshCenter(0);
	recvCalSpan(2);//计算cent
	recvbsc_freq_refresh(appRecv_WinStyle);
}
/******************数字按键中设置中心的确认函数****************************/
void recvSetCenterRefresh_onlyPeaklistUse(void)
{
	if(apprecv_base_chan == 3)
	{
		recvRefreshCenter(0);
		recvCalSpan(2);//计算cent
		recvbsc_freq_refresh(appRecv_WinStyle);
	}
}
static void recvSetCenter(uint8_t style)
{
	uint8_t is_enter = pubNumKey_isEnter_flag_get();
//	printf_str("---> is_enter = %d\n",is_enter);
	int64_t old_center = (int64_t)(apprecvSaveValue[apprecv_base_chan].center * 1e6 + 0.5);
	if(apprecvSaveValue[apprecv_base_chan].levUnit_mode == 3 || apprecvSaveValue[apprecv_base_chan].levUnit_mode == 4)
	{
		float ref = recvRefToDBM(&apprecvSaveValue[apprecv_base_chan].RefLev,apprecvSaveValue[apprecv_base_chan].levUnit_mode);
		apprecvSaveValue[apprecv_base_chan].center = pubNumKey->set_value;
		apprecvSaveValue[apprecv_base_chan].center_step = pubNumKey->set_step;
		apprecv_refresh_ref_dbdivForChgCenter(ref);
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].center = pubNumKey->set_value;
		apprecvSaveValue[apprecv_base_chan].center_step = pubNumKey->set_step;
	}
	if(old_center != (int64_t)(apprecvSaveValue[apprecv_base_chan].center * 1e6 + 0.5))
	{
		recvRefreshCenter(0);
	}
	if(style == 1)return;
//	printf_str("center enter style1 = %d\n",style);
	recvCalSpan(2);//计算cent
	//判断是否进行重新初始化，如果重新初始化了。则不执行之后的操作
	extern uint8_t vfo_segmentation_get(void);
	if(vfo_segmentation_get() == 1)
	{
		if(apprecvSetCenterChanCHG((int64_t)(apprecvSaveValue[apprecv_base_chan].center * 1e6 + 0.5),style,is_enter) == 1)
		{
			return;
		}
	}
//	printf_str("center enter style2 = %d\n",style);
	recvbsc_freq_refresh(appRecv_WinStyle);
	recvCenterDgtKeyInit(1);
}
static void recvFreqNumSetRefreshMaxMinValue(void)
{
	if(pubNumKey->numObj == apprecv_bsc->freq_obj.num_txt)
	{
		if(apprecvSaveValue[apprecv_base_chan].input_port == PORT2)
		{
			pubNumKey->set_max_value = KC908FreqRange.RX_PORT2_MAXFREQ;
			pubNumKey->set_min_value = KC908FreqRange.RX_PORT2_MINFREQ;
		}
		else
		{
			pubNumKey->set_max_value = KC908FreqRange.RX_PORT1_MAXFREQ;
			pubNumKey->set_min_value = KC908FreqRange.RX_PORT1_MINFREQ;
		}
		pubNumKey->set_value =apprecvSaveValue[apprecv_base_chan].center;
	}
}
/******************数字按键中设置扫宽的确认函数****************************/
static void recvSetSpan(uint8_t style )
{
	apprecvSaveValue[apprecv_base_chan].span = pubNumKey->set_value;
	apprecvSaveValue[apprecv_base_chan].span_step = pubNumKey->set_step;

	if(style == 1)return;
//	printf_str("span = %lf;\n",apprecvSaveValue[apprecv_base_chan].span);
	if(apprecv_bsc->EnterMarkerSpan_flag == true)
	{
		if(apprecvSaveValue[apprecv_base_chan].demod_status - 1 == recv_dis->marker_cnt)
		{
//			printf_str("maker demod is--->>>\n");
			recv_marker_ToCenter(NULL);
		}
	}
	recvCalSpan(2);//计算cent
	recvbsc_freq_refresh(appRecv_WinStyle);
	recvSpanDgtKeyInit(1);
}
/******************数字按键中设置中心 扫宽的退出函数****************************/
static void recvExitNumKeyBasic_spec(void)
{
	recvInitButton();
	centMenu_spec();
	recvRefreshCenter(1);
}
static void recvCenterDgtStepRefresh(void)
{
	apprecvSaveValue[apprecv_base_chan].center_step = pubNumKey->set_step;
}
/******************数字按键中初始化按键-》中心****************************/
static void recvCenterDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 5;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 12;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	if(apprecvSaveValue[apprecv_base_chan].input_port == PORT2)
	{
		pubNumKey->set_max_value = KC908FreqRange.RX_PORT2_MAXFREQ;
		pubNumKey->set_min_value = KC908FreqRange.RX_PORT2_MINFREQ;
	}
	else
	{
		pubNumKey->set_max_value = KC908FreqRange.RX_PORT1_MAXFREQ;
		pubNumKey->set_min_value = KC908FreqRange.RX_PORT1_MINFREQ;
	}

	pubNumKey->set_step =apprecvSaveValue[apprecv_base_chan].center_step;
	pubNumKey->set_value =apprecvSaveValue[apprecv_base_chan].center;
	pubNumKey->exit_refresh_button = recvExitNumKeyBasic_spec;
	pubNumKey->set_value_fun = recvSetCenter;
	pubNumKey->dgt_refresh_step = recvCenterDgtStepRefresh;
	pubNumKey->topObjBck = apprecv_bsc->freq_obj.obj_txt;
	pubNumKey->numObj = apprecv_bsc->freq_obj.num_txt;
	pubNumKey->unitObj = apprecv_bsc->freq_obj.obj_unit;
	pubNumKey->font = &kcfont40_genp;
	pubNumKey->now_num_style = &apprecv_bsc->menu_style_ob_txt;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style = 8;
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
static int recvFullSpan(void * param);

/******************数字按键中初始化按键-》扫宽****************************/
static void recvSpanDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 2;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 9;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = recv_max_span;
	pubNumKey->set_min_value = 0.001;
	pubNumKey->set_step =apprecvSaveValue[apprecv_base_chan].span_step;
	pubNumKey->set_value =apprecvSaveValue[apprecv_base_chan].span;
	pubNumKey->exit_refresh_button = recvExitNumKeyBasic_spec;
	pubNumKey->set_value_fun = recvSetSpan;
	pubNumKey->topObjBck = apprecv_bsc->span_obj.obj_txt;
	pubNumKey->numObj = apprecv_bsc->span_obj.num_txt;
	pubNumKey->unitObj = apprecv_bsc->span_obj.obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_bck_style_18;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style = 5;
	pubNumKey->fullSpan = recvFullSpan;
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
/********************设置中心的入口函数（数字按键）,先退出当前设置,再进入中心设置**************************/
static int recvCentSpec(void * param)
{
	recvReturnButtonColor();
	pubNumKey_enter_exit();
	recvCenterDgtKeyInit(0);
	extern void recvCenterEcdEnterInit(void);
	recvCenterEcdEnterInit();
	return 0;
}
/********************设置扫宽的入口函数（数字按键）,先退出当前设置,再进入扫宽设置**************************/
static int recvSpanSpec(void * param)
{
	recvReturnButtonColor();
	apprecv_bsc->EnterMarkerSpan_flag = false;
	pubNumKey_enter_exit();
	recvRefreshCenter(1);
	recvSpanDgtKeyInit(0);
	extern void recvSpanEcdEnterInit(void);
	recvSpanEcdEnterInit();
	return 0;
}
static int recvMarkerSpanSpec(void * param)
{
	apprecv_bsc->EnterMarkerSpan_flag = true;
	pubNumKey_enter_exit();
	recvRefreshCenter(1);
	recvSpanDgtKeyInit(0);
	extern void recvSpanEcdEnterInit(void);
	recvSpanEcdEnterInit();
	return 0;
}

void recv_get_span_fun(void)
{
	recvSpanSpec(NULL);
}
/*
 * 更新rbw
 */
static void recvRefreshRBW_dis(double old_rbw,bool is_refresh)
{
	if((old_rbw != apprecvSaveValue[apprecv_base_chan].rbw) || (is_refresh == true))
	{
		char buf_num[100],buf_unit[100];
		memset(buf_num,0,sizeof(char)*100);
		memset(buf_unit,0,sizeof(char)*100);
		calculate_str(apprecvSaveValue[apprecv_base_chan].rbw/1000.0,6,buf_num,buf_unit,false);
#ifdef USE_AUTO_HIGHLIGHT_COLOR
	if(apprecvSaveValue[apprecv_base_chan].RBW_manual == false)
	{
		char buf_num1[100],buf_unit1[100];
		snprintf(buf_num1,100,"#FFFF00 %s#",buf_num);
		snprintf(buf_unit1,100,"#FFFF00 %s#",buf_unit);
		lv_label_set_text(apprecv_bsc->rbw_obj.num_txt,buf_num1);
		lv_label_set_text(apprecv_bsc->rbw_obj.obj_unit,buf_unit1);
	}
	else
	{
		lv_label_set_text(apprecv_bsc->rbw_obj.num_txt,buf_num);
		lv_label_set_text(apprecv_bsc->rbw_obj.obj_unit,buf_unit);
	}
#else
		lv_label_set_text(apprecv_bsc->rbw_obj.num_txt,buf_num);
		lv_label_set_text(apprecv_bsc->rbw_obj.obj_unit,buf_unit);
#endif

		lv_obj_align(apprecv_bsc->rbw_obj.num_txt,apprecv_bsc->rbw_obj.obj_txt,LV_ALIGN_OUT_RIGHT_MID,7,0);
		lv_obj_align(apprecv_bsc->rbw_obj.obj_unit,apprecv_bsc->rbw_obj.num_txt,LV_ALIGN_OUT_RIGHT_MID,4,0);
	}
}
/*
 *更新中心,扫宽,通道1和通道2的参考电平
 *并发送参数给底层
 *更新RBW,并更新显示。
 */

static void itf_recv_refresh_main_param(void)
{
	int64_t cent_freq = (int64_t)(apprecvSaveValue[apprecv_base_chan].center * 1e6 + 0.5);
	int64_t span_freq = (int64_t)(apprecvSaveValue[apprecv_base_chan].span * 1e6 + 0.5);

	recv_RealFFTdata = itf_recv_set_basicSpec(cent_freq,span_freq);
	RECV_GET_LEN = recv_RealFFTdata->recvFFT_len;
	recvRealSpan = recv_RealFFTdata->recvRealSpan;
	double old_rbw = apprecvSaveValue[apprecv_base_chan].rbw;
//	printf_str("old_rbw = %lf",old_rbw);
	int64_t now_rbw = (int64_t)(apprecvSaveValue[apprecv_base_chan].rbw * 1e3 + 0.5);//rbw khz
	int64_t rbw_freq = itf_recv_set_rbw(now_rbw,apprecvSaveValue[apprecv_base_chan].RBW_manual);
//	printf_str("rbw_freq = %ld",rbw_freq);
	apprecvSaveValue[apprecv_base_chan].rbw = (double)rbw_freq / 1e3;
//	printf_str("recvSaveValue.rbw_spec = %lf\n",recvSaveValue.rbw_spec);
	recvRefreshRBW_dis(old_rbw,false);

}
#ifdef USE_AUTO_HIGHLIGHT_COLOR
/*
 *更新中心,扫宽,通道1和通道2的参考电平
 *并发送参数给底层
 *更新RBW,并更新显示。
 *注，自动rbw专用
 */
static void itf_recv_refresh_main_param_autoRbw(void)
{
	int64_t cent_freq = (int64_t)(apprecvSaveValue[apprecv_base_chan].center * 1e6 + 0.5);
	int64_t span_freq = (int64_t)(apprecvSaveValue[apprecv_base_chan].span * 1e6 + 0.5);

	recv_RealFFTdata = itf_recv_set_basicSpec(cent_freq,span_freq);
	RECV_GET_LEN = recv_RealFFTdata->recvFFT_len;
	recvRealSpan = recv_RealFFTdata->recvRealSpan;
	double old_rbw = apprecvSaveValue[apprecv_base_chan].rbw;
//	printf_str("old_rbw = %lf",old_rbw);
	int64_t now_rbw = (int64_t)(apprecvSaveValue[apprecv_base_chan].rbw * 1e3 + 0.5);//rbw khz
	int64_t rbw_freq = itf_recv_set_rbw(now_rbw,apprecvSaveValue[apprecv_base_chan].RBW_manual);
//	printf_str("rbw_freq = %ld",rbw_freq);
	apprecvSaveValue[apprecv_base_chan].rbw = (double)rbw_freq / 1e3;
//	printf_str("recvSaveValue.rbw_spec = %lf\n",recvSaveValue.rbw_spec);
	recvRefreshRBW_dis(old_rbw,true);

}
#endif
/*计算span 并更新显示参数
 * menu = 1 计算fullspan
 * menu = 2 计算center 是否超出正常范围,如果超出,则主动修改
 * menu = 3 计算span 是否超出正常范围,如果超出,则主动修改
 */
extern void recvDispMrkStepInChartRefresh(void);
static void recvCalSpan(int menu)
{
	char buf_num[100];
	char buf_unit[100];
	memset(buf_num,0,sizeof(char)*100);
	memset(buf_unit,0,sizeof(char)*100);
	if(menu == 1)
	{
		apprecvSaveValue[apprecv_base_chan].span = recv_max_span;
	}
	itf_recv_refresh_main_param();//接口更新参数
	calculate_str(apprecvSaveValue[apprecv_base_chan].span,6,buf_num,buf_unit,false);
	lv_label_set_text(apprecv_bsc->span_obj.num_txt,buf_num);
	lv_label_set_text(apprecv_bsc->span_obj.obj_unit,buf_unit);
	lv_obj_align(apprecv_bsc->span_obj.num_txt,apprecv_bsc->span_obj.obj_txt,LV_ALIGN_OUT_RIGHT_MID,7,0);
	lv_obj_align(apprecv_bsc->span_obj.obj_unit,apprecv_bsc->span_obj.num_txt,LV_ALIGN_OUT_RIGHT_MID,3,0);
	apprecv_init_span_dis_but(false,apprecv_base_chan);
//	apprecv_init_chart_bwDis(false,appRecv_WinStyle,
//			apprecvSaveValue[apprecv_base_chan].demodbw/1000.0,apprecvSaveValue[apprecv_base_chan].span,true);
	recv_data_refresh_is_first = 2;
//	printf_str("recv_data_refresh \n");
	recvDispMrkStepInChartRefresh();
}
/*
 * 计算满带宽
 */
static int recvFullSpan(void * param)
{
	pubNumKey_enter_exit();
	recvRefreshCenter(1);
	if(apprecv_bsc->EnterMarkerSpan_flag == true)
	{
		if(apprecvSaveValue[apprecv_base_chan].demod_status - 1 == recv_dis->marker_cnt)
		{
//			printf_str("maker demod is--->>>\n");
			recv_marker_ToCenter(NULL);
		}
	}
	recvCalSpan(1);//计算fullspan
	recvSpanDgtKeyInit(1);
	return 0;
}

/*
 * 将对应的span 放大至借条带宽的5倍
 */
int recvMarkerSpan_enlarge(void * param)
{
	pubNumKey_enter_exit();
	recvRefreshCenter(1);
	if(apprecvSaveValue[apprecv_base_chan].demod_status - 1 == recv_dis->marker_cnt)
	{
		recv_marker_ToCenter(NULL);
	}
	apprecvSaveValue[apprecv_base_chan].span = (apprecvSaveValue[apprecv_base_chan].demodbw * 5)/1000;
	recvCalSpan(0);//计算fullspan
	return 0;
}
int recvExitCentSet(void * param)
{
	recvBackMainBtn(param);
	recvRefreshCenter(1);
	return 0;
}
static void centMenu_spec(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].RBW_manual == false)
	{
		recvMainMenu.button3->background_color_index = 5;
	}
	else
	{
		recvMainMenu.button3->background_color_index = 2;
	}
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvExitCentSet);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_Center_1[str_recv.en_lan][APP_RECEIVER_NAME],recvCentSpec);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_Span[str_recv.en_lan][APP_RECEIVER_NAME],recvSpanSpec);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_FullSpan[str_recv.en_lan][APP_RECEIVER_NAME],recvFullSpan);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_RBW_en[str_recv.en_lan][APP_RECEIVER_NAME],recvRBWMenu);
//	if(apprecvSaveValue[apprecv_base_chan].demod_status - 1 == recv_dis->marker_cnt)
//	{
//		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_MarkerSpan[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerSpanSpec);
//	}
//	else
//	{
		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	}

}

/********************设置中心的进入函数,但是不进入设置界面**************************/
//extern void recv_shift_step_exit(void);

//style == 0 正常进入center
//style == 1 路过center
//style == 2 经过center 回到主页面
void recvCenterMenu_fun(uint8_t style)
{
	shift_fun_exit_all();
	if(style != 2)
	{
		recvInitButton();
	}
	recvEnter_flagFalse();
	apprecv_bsc->EnterCent_flag = true;
	recvReturnMenuMore();
	pubNumKey_enter_exit();
	recvExitMsgWin();
	if(style == 0)
	{
		recvCenterDgtKeyInit(0);
		centMenu_spec();
	}
	if(appRecv_WinStyle > 3)
	{
		switch(appRecv_WinStyle)
		{
			case 4:appRecv_WinStyle = 0; break;
			case 5:appRecv_WinStyle = 1; break;
			case 6:appRecv_WinStyle = 2; break;
			case 7:appRecv_WinStyle = 3; break;
		}
		apprecv_change_dis_grap(appRecv_WinStyle);
		recv_refresh_apeak_mask_display(appRecv_WinStyle);
	}
	strfunc_menuBar.changeHead((struct list_head *)&recvMainMenu.phead,MENU_LEV3);
	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
	if(style == 0)
	{
		extern void recvCenterEcdEnterInit(void);
		recvCenterEcdEnterInit();
	}

}
void appRecvVFOABchanCHG_setCenterMenuReturn(void)
{
	apprecv_bsc->EnterCent_flag = true;
	pubNumKey_enter_exit();
	recvCenterDgtKeyInit(1);
	centMenu_spec();
	strfunc_menuBar.changeHead((struct list_head *)&recvMainMenu.phead,MENU_LEV3);
	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
//	extern void recvCenterEcdEnterInit(void);
//	recvCenterEcdEnterInit();
}
int recvCentMenu_spec(void *param)
{
	recvCenterMenu_fun(0);
	return 0;
}
/***********************************************************
 * 创建设置att和ref的接口
	case SPEC_dBm: spec_reflev_send = spec_reflev;	break;
	case SPEC_dBuV: spec_reflev_send = spec_reflev - 107;	break;
	case SPEC_dBuA: spec_reflev_send = spec_reflev - 73;	break;
	case SPEC_VOLT: spec_reflev_send = 20*log10(spec_reflev) - 47;	break;	//volt = "mV"
	case SPEC_WATT: spec_reflev_send = 10*log10(spec_reflev);	break;	//watt = "mW"
 * *********************************************************/

static int recvLevMenu2_spec_exit(void *param);
static void recvRefLevADgtKeyInit(uint8_t style);
/******************数字按键中设置REF的退出函数****************************/
static void recvExitNumKeyBasicRefLev(void)
{
	void * param = NULL;
	recvInitButton();
//	recv_clearDgtButton();
	recvLevMenu2_spec_exit(param);
}
/******************数字按键中设置REF的确认函数****************************/
static void recvSetRefLev(uint8_t style )
{
	apprecvSaveValue[apprecv_base_chan].RefLev = (float)pubNumKey->set_value;
	apprecvSaveValue[apprecv_base_chan].RefLev_step = (float)pubNumKey->set_step;
	if(style == 1)return;

	apprecv_refresh_attRef();
	recvRefLevADgtKeyInit(1);
}

void recv_refresh_autoSetRef(void)
{
	float temp = 0;
	for(int i = 0;i < 800;i++)
	{
		if(apprecv_bsc->fft_AbsdataTemp[i] < temp)
		{
			temp = apprecv_bsc->fft_AbsdataTemp[i];
		}
	}
	int temp1 =  (int)(temp + 70);
	apprecvSaveValue[apprecv_base_chan].RefLev = temp1 - (temp1 % 10);

	apprecvSaveValue[apprecv_base_chan].levsql = (int)(temp + 10);
//	printf_str("apprecvSaveValue[apprecv_base_chan].RefLev = %d\n",apprecvSaveValue[apprecv_base_chan].RefLev);
	apprecv_refresh_attRef();


}
/******************数字按键中初始化按键-》REF****************************/
static void recvRefLevADgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 2;
	pubNumKey->data_accuracy.decimal_long = 1;
	pubNumKey->data_accuracy.bufsize_long = 4;
	pubNumKey->data_redefine_uint = false;//	if(style == 1)
	pubNumKey->data_symbol =true;
	switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
	{
		case 0:
		{
			pubNumKey->set_max_value = RECVMAXREF + apprecvSaveValue[apprecv_base_chan].LevOffset + 0.005;
			pubNumKey->set_min_value = RECVMINREF + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
		case 1:
		{
			pubNumKey->set_max_value = RECVMAXREF + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset + 0.005;
			pubNumKey->set_min_value = RECVMINREF + 107.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
		case 2:
		{
			pubNumKey->set_max_value = RECVMAXREF + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset + 0.005;
			pubNumKey->set_min_value = RECVMINREF + 73.0 + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
		case 3:
		{
			pubNumKey->set_max_value = RECVMAXREF + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset + 0.005;
			pubNumKey->set_min_value = RECVMINREF + UNIT_ADD_DBUV_M1() + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
		case 4:
		{
			pubNumKey->set_max_value = RECVMAXREF + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset + 0.005;
			pubNumKey->set_min_value = RECVMINREF + UNIT_ADD_DBW_M2() + apprecvSaveValue[apprecv_base_chan].LevOffset;
		}break;
	}

	pubNumKey->set_step =(double)apprecvSaveValue[apprecv_base_chan].RefLev_step;
	pubNumKey->set_value =(double)apprecvSaveValue[apprecv_base_chan].RefLev;
	pubNumKey->exit_refresh_button = recvExitNumKeyBasicRefLev;
	pubNumKey->set_value_fun = recvSetRefLev;
	pubNumKey->topObjBck = apprecv_bsc->st_obj[1].obj_txt;
	pubNumKey->numObj = apprecv_bsc->st_obj[1].num_txt;
	pubNumKey->unitObj = apprecv_bsc->st_obj[1].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style = 4;
	pubNumKey->enableDisStr = true;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = apprecv_bsc->st_obj[1].obj_bck;
	snprintf(pubNumKey->unit,20,"%s",apprecv_bsc->lev_unit);
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
/********************设置Ref入口函数（数字按键）,先退出当前设置,再进入RefA设置**************************/
static int recv_RefLev(void * param)
{
	pubNumKey_enter_exit();
	recvRefLevADgtKeyInit(0);
	extern void recvRefEcdEnterInit(void);
	recvRefEcdEnterInit();

//	test_CIC_YS_fun();
	return 0;
}
//#define USE_FIX_DBDIV

#ifdef USE_FIX_DBDIV
static int recvLevdBDiv(void * param);
#endif

extern int recv_setGain_menu1(void * param);

static int recvLevMenu2_spec_exit(void *param)
{
//	recv_init_str->dBDivMore = 0;
	recvReturnButtonColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvBackMainBtn);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_REF[str_recv.en_lan][APP_RECEIVER_NAME],recv_RefLev);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_ATTAMP[str_recv.en_lan][APP_RECEIVER_NAME],recv_setGain_menu1);
#ifdef USE_FIX_DBDIV
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_dbDiv[str_recv.en_lan][APP_RECEIVER_NAME],recvLevdBDiv);
#else

//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_dbDiv[str_recv.en_lan][APP_RECEIVER_NAME],apprecv_setdBDiv);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_detector[str_recv.en_lan][APP_RECEIVER_NAME],recvLevDetectorMenu);
#endif
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_LevOffset1[str_recv.en_lan][APP_RECEIVER_NAME],apprecv_setLevOffset);
	//recvLevMenuButtonMore
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_advanced[str_recv.en_lan][APP_RECEIVER_NAME],recvLevMenuAdvance);
	return 0;
}
int recvLevMenu2_GainExit(void * param)
{
	recvLevMenu2_spec_exit(NULL);
	return 0;
}
void recvLeaveReturnLevelOffset(void)
{
	apprecv_setLevOffset(NULL);
}
void recvLevMenuButtonReturn(void)
{
	recvInitButton();
//	recv_clearDgtButton();
	recvLevMenu2_spec_exit(NULL);
}
#ifdef USE_FIX_DBDIV
static void recvLevdBDivButColorRefresh(void)
{
	recvReturnButtonColor();
	if(recv_init_str->dBDivMore == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].Ref_scale == 20)
		{
			recvMainMenu.button1->background_color_index = 4;
		}
		else if(apprecvSaveValue[apprecv_base_chan].Ref_scale == 15)
		{
			recvMainMenu.button2->background_color_index = 4;
		}
		else if(apprecvSaveValue[apprecv_base_chan].Ref_scale == 10)
		{
			recvMainMenu.button3->background_color_index = 4;
		}
	}
	else if(recv_init_str->dBDivMore == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].Ref_scale == 5)
		{
			recvMainMenu.button1->background_color_index = 4;
		}
		else if(apprecvSaveValue[apprecv_base_chan].Ref_scale == 2)
		{
			recvMainMenu.button2->background_color_index = 4;
		}
		else if(apprecvSaveValue[apprecv_base_chan].Ref_scale == 1)
		{
			recvMainMenu.button3->background_color_index = 4;
		}
	}
}
#endif
static void recvLevdBDivSet(float Scale)
{
	apprecvSaveValue[apprecv_base_chan].Ref_scale = Scale;
	recv_init_scale(false,apprecvSaveValue[apprecv_base_chan].RefLev,
			apprecvSaveValue[apprecv_base_chan].Ref_scale,appRecv_WinStyle);
#ifdef USE_FIX_DBDIV
	recvLevdBDivButColorRefresh();
#endif
}
void recvdBDivSetEny(float dbdiv)
{
	recvLevdBDivSet(dbdiv);
}
#ifdef USE_FIX_DBDIV
static int recvLevDBDiv20(void * param)
{
	recvLevdBDivSet(20);
	return 0;
}
static int recvLevDBDiv15(void * param)
{
	recvLevdBDivSet(15);
	return 0;
}
static int recvLevDBDiv10(void * param)
{
	recvLevdBDivSet(10);
	return 0;
}
static int recvLevDBDiv5(void * param)
{
	recvLevdBDivSet(5);
	return 0;
}
static int recvLevDBDiv2(void * param)
{
	recvLevdBDivSet(2);
	return 0;
}
static int recvLevDBDiv1(void * param)
{
	recvLevdBDivSet(1);
	return 0;
}
static int recvLevdBDiv(void * param);
static int recvLevdBDiv_more(void *param);
static void recvLevdBDiv_more2(void)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvLevMenu2_spec_exit);
	recvModifybutton(&recvMainMenuVFO.key1,"5",recvLevDBDiv5);
	recvModifybutton(&recvMainMenuVFO.key2,"2",recvLevDBDiv2);
	recvModifybutton(&recvMainMenuVFO.key3,"1",recvLevDBDiv1);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore22[str_recv.en_lan][APP_RECEIVER_NAME],recvLevdBDiv_more);
}
static int recvLevdBDiv_more(void *param)
{
	recv_init_str->dBDivMore++;
	if(recv_init_str->dBDivMore == 2)
	{
		recv_init_str->dBDivMore = 0;
	}
	switch(recv_init_str->dBDivMore)
	{
		case 0:recvLevdBDiv(param);break;
		case 1:recvLevdBDiv_more2();break;
		default:break;
	}
	recvLevdBDivButColorRefresh();
	return 0;
}

static int recvLevdBDiv(void * param)
{
	pubNumKey_enter_exit();
//	recv_clearDgtButton();
	recvInitButton();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvLevMenu2_spec_exit);
	recvModifybutton(&recvMainMenuVFO.key1,"20",recvLevDBDiv20);
	recvModifybutton(&recvMainMenuVFO.key2,"15",recvLevDBDiv15);
	recvModifybutton(&recvMainMenuVFO.key3,"10",recvLevDBDiv10);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore12[str_recv.en_lan][APP_RECEIVER_NAME],recvLevdBDiv_more);
	recvLevdBDivButColorRefresh();
	return 0;
}
#endif
static void refreshHold_Unit_return(uint8_t unit_shift);
static void refreshHold_unit(void);
static void recvRetrunUnitTodBm(void)
{
	switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
	{
		case 0:
			break;
		case 1:
			apprecvSaveValue[apprecv_base_chan].RefLev = apprecvSaveValue[apprecv_base_chan].RefLev - 107;
			apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql - 107.0;
			apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone - 107.0;
//			apprecv_bsc->peak_lev = apprecv_bsc->peak_lev - 107.0;
			refreshHold_Unit_return(107);
			break;
		case 2:
			apprecvSaveValue[apprecv_base_chan].RefLev = apprecvSaveValue[apprecv_base_chan].RefLev - 73;
			apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql - 73.0;
			apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone - 73.0;
//			apprecv_bsc->peak_lev = apprecv_bsc->peak_lev - 73.0;
			refreshHold_Unit_return(73);
			break;
		case 3:
			apprecvSaveValue[apprecv_base_chan].RefLev = apprecvSaveValue[apprecv_base_chan].RefLev - UNIT_ADD_DBUV_M1();
			apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql - UNIT_ADD_DBUV_M1();
			apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone - UNIT_ADD_DBUV_M1();
//			apprecv_bsc->peak_lev = apprecv_bsc->peak_lev - UNIT_ADD_DBUV_M1();
			refreshHold_Unit_return(UNIT_ADD_DBUV_M1());
			break;
		case 4:
			apprecvSaveValue[apprecv_base_chan].RefLev = apprecvSaveValue[apprecv_base_chan].RefLev - UNIT_ADD_DBW_M2();
			apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql - UNIT_ADD_DBW_M2();
			apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone - UNIT_ADD_DBW_M2();
//			apprecv_bsc->peak_lev = apprecv_bsc->peak_lev - UNIT_ADD_DBW_M2();
			refreshHold_Unit_return(UNIT_ADD_DBW_M2());
			break;
		default:break;
	}
}
static void recvModuRetrunUnitTodBm(void)
{
	switch(apprecvSaveValue[apprecv_base_chan].modulevUnit_mode)
	{
		case 0:
			break;
		case 1:
//			apprecvSaveValue[apprecv_base_chan].RefLev = apprecvSaveValue[apprecv_base_chan].RefLev - 107;
//			apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql - 107.0;
//			apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone - 107.0;
			apprecv_bsc->peak_lev = apprecv_bsc->peak_lev - 107.0;
//			refreshHold_Unit_return(107);
			break;
		case 2:
//			apprecvSaveValue[apprecv_base_chan].RefLev = apprecvSaveValue[apprecv_base_chan].RefLev - 73;
//			apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql - 73.0;
//			apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone - 73.0;
			apprecv_bsc->peak_lev = apprecv_bsc->peak_lev - 73.0;
//			refreshHold_Unit_return(73);
			break;
		case 3:
//			apprecvSaveValue[apprecv_base_chan].RefLev = apprecvSaveValue[apprecv_base_chan].RefLev - UNIT_ADD_DBUV_M1();
//			apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql - UNIT_ADD_DBUV_M1();
//			apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone - UNIT_ADD_DBUV_M1();
			apprecv_bsc->peak_lev = apprecv_bsc->peak_lev - UNIT_ADD_DBUV_M1();
//			refreshHold_Unit_return(UNIT_ADD_DBUV_M1());
			break;
		case 4:
//			apprecvSaveValue[apprecv_base_chan].RefLev = apprecvSaveValue[apprecv_base_chan].RefLev - UNIT_ADD_DBW_M2();
//			apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql - UNIT_ADD_DBW_M2();
//			apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone - UNIT_ADD_DBW_M2();
			apprecv_bsc->peak_lev = apprecv_bsc->peak_lev - UNIT_ADD_DBW_M2();
//			refreshHold_Unit_return(UNIT_ADD_DBW_M2());
			break;
		default:break;
	}
}
void recvRetrunoffsetTobasic(bool is_moduUnit)
{
	if(is_moduUnit == true)
	{
		apprecv_bsc->peak_lev = apprecv_bsc->peak_lev - apprecvSaveValue[apprecv_base_chan].LevOffset;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].RefLev = apprecvSaveValue[apprecv_base_chan].RefLev - apprecvSaveValue[apprecv_base_chan].LevOffset;
		apprecvSaveValue[apprecv_base_chan].levsql = apprecvSaveValue[apprecv_base_chan].levsql - apprecvSaveValue[apprecv_base_chan].LevOffset;
		apprecvSaveValue[apprecv_base_chan].tone = apprecvSaveValue[apprecv_base_chan].tone - apprecvSaveValue[apprecv_base_chan].LevOffset;
		refreshHold_Unit_return(apprecvSaveValue[apprecv_base_chan].LevOffset);
	}
}
static void recvLevUnitRfreshColor(void)
{
	switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
		{
			case 0:if(recv_init_str->unitMore == 0)recvMainMenu.button1->background_color_index = 4;break;
			case 1:if(recv_init_str->unitMore == 0)recvMainMenu.button2->background_color_index = 4;break;
			case 2:if(recv_init_str->unitMore == 0)recvMainMenu.button3->background_color_index = 4;break;
			case 3:if(recv_init_str->unitMore == 1)recvMainMenu.button1->background_color_index = 4;break;
			case 4:if(recv_init_str->unitMore == 1)recvMainMenu.button2->background_color_index = 4;break;
			default:break;
		}
}
extern void recv_mrkx_lab_amp_unit_refresh(void);
static void recvLevSetUnitRefresh(void)
{
//	printf_str("RefLev = %f",apprecvSaveValue[apprecv_base_chan].RefLev);
	recvRetrundBmToUnit(&apprecvSaveValue[apprecv_base_chan].RefLev);
//	printf_str("RefLev = %f",apprecvSaveValue[apprecv_base_chan].RefLev);
	recvRefreshAboutUnit();
	recvReturnButtonColor();
	recvLevUnitRfreshColor();
	apprecv_bsc_refresh_peakLev();
	recvRefreshLevSql(false);
	recvRefreshTone(false);
	refreshHold_unit();
	recv_mrkx_lab_amp_unit_refresh();

}
static int recvLevSetUnitdBm(void * param)
{
	recvRetrunoffsetTobasic(false);
	recvRetrunUnitTodBm();
	apprecvSaveValue[apprecv_base_chan].levUnit_mode = 0;
	recvLevSetUnitRefresh();
	return 0;
}
static int recvLevSetUnitdBuV(void * param)
{
	recvRetrunoffsetTobasic(false);
	recvRetrunUnitTodBm();
	apprecvSaveValue[apprecv_base_chan].levUnit_mode = 1;
	recvLevSetUnitRefresh();
	return 0;
}
static int recvLevSetUnitdBuA(void * param)
{
	recvRetrunoffsetTobasic(false);
	recvRetrunUnitTodBm();
	apprecvSaveValue[apprecv_base_chan].levUnit_mode = 2;
	recvLevSetUnitRefresh();
	return 0;
}
static int recvLevSetUnitdBuVm(void * param)
{
	recvRetrunoffsetTobasic(false);
	recvRetrunUnitTodBm();
	apprecvSaveValue[apprecv_base_chan].levUnit_mode = 3;
	recvLevSetUnitRefresh();
	return 0;
}
static int recvLevSetUnitdBWm2(void * param)
{
	recvRetrunoffsetTobasic(false);
	recvRetrunUnitTodBm();
	apprecvSaveValue[apprecv_base_chan].levUnit_mode = 4;
	recvLevSetUnitRefresh();
	return 0;
}
void appRecvReturnOldGain(void)
{
	recvRetrunoffsetTobasic(false);
	recvRetrunUnitTodBm();
}
void appRecvReturnNewGain(void)
{
	recvRetrundBmToUnit(&apprecvSaveValue[apprecv_base_chan].RefLev);
	recvRefreshAboutUnit();
	recvReturnButtonColor();
	apprecv_bsc_refresh_peakLev();
	recvRefreshLevSql(false);
	recvRefreshTone(false);
	refreshHold_unit();
	recv_mrkx_lab_amp_unit_refresh();
}
static int recvLevSetUnit_exit(void * param)
{
	recv_init_str->unitMore = 0;
//	recvMenuMore3();
//	recvHighMenuMore3(NULL);
	recvLevUnitMenu(NULL);
	return 0;
}

static int recvUnitMore(void *param);
//static int recvLevSetUnitdBuVm(void * param)
int recvLevSetUnit(void * param)
{
//	recv_CP_LEN_Exit_Win();
	pubNumKey_enter_exit();
	recvLevUnitRfreshColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvLevSetUnit_exit);
	recvModifybutton(&recvMainMenuVFO.key1,"dBm",recvLevSetUnitdBm);
	recvModifybutton(&recvMainMenuVFO.key2,"dBμV",recvLevSetUnitdBuV);
	recvModifybutton(&recvMainMenuVFO.key3,"dBμA",recvLevSetUnitdBuA);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore12[str_recv.en_lan][APP_RECEIVER_NAME],recvUnitMore);
	return 0;
}

static int recvLevSetUnit_t(void * param)
{
//	recv_CP_LEN_Exit_Win();
	pubNumKey_enter_exit();
	recvLevUnitRfreshColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvLevSetUnit_exit);
	recvModifybutton(&recvMainMenuVFO.key1,"dBμV/m",recvLevSetUnitdBuVm);
	recvModifybutton(&recvMainMenuVFO.key2,"dBW/m²",recvLevSetUnitdBWm2);
	recvModifybutton(&recvMainMenuVFO.key3,"--",NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore22[str_recv.en_lan][APP_RECEIVER_NAME],recvUnitMore);
	return 0;
}

static int recvUnitMore(void *param)
{
	recv_init_str->unitMore++;
	if(recv_init_str->unitMore == 2)
	{
		recv_init_str->unitMore = 0;
	}
	switch(recv_init_str->unitMore)
	{
		case 0:recvLevSetUnit(param);break;
		case 1:recvLevSetUnit_t(param);break;
//		case 2:recvMenuMore3();break;
		default:break;
	}
	recvReturnButtonColor();
	recvLevUnitRfreshColor();
	return 0;
}

int recvLevMenu_spec(void *param)
{
	shift_fun_exit_all();
	recvInitButton();
	recvEnter_flagFalse();
	apprecv_bsc->EnterLev_flag = true;
	recvReturnMenuMore();
	pubNumKey_enter_exit();
	recvExitMsgWin();
	recvRefLevADgtKeyInit(0);
	recvLevMenu2_spec_exit(param);
	if(appRecv_WinStyle > 3)
	{
		switch(appRecv_WinStyle)
		{
			case 4:appRecv_WinStyle = 0; break;
			case 5:appRecv_WinStyle = 1; break;
			case 6:appRecv_WinStyle = 2; break;
			case 7:appRecv_WinStyle = 3; break;
		}
		apprecv_change_dis_grap(appRecv_WinStyle);
		recv_refresh_apeak_mask_display(appRecv_WinStyle);
	}
	strfunc_menuBar.changeHead((struct list_head *)&recvMainMenu.phead,MENU_LEV3);
	recv_marker_refresh(apprecv_bsc->bsc_chart_obj,appRecv_WinStyle);
	extern void recvRefEcdEnterInit(void);
	recvRefEcdEnterInit();

	return 0;
}
/***********************************************************
 * 创建设置rbw
 *
 *
 *
 * *********************************************************/
//static int recvRBWMenu(void * param);
static void recvRbwManualDgtKeyInit(uint8_t style);
static int recvRbwAuto(void * param)
{
	pubNumKey_enter_exit();
//	recvInitButton();
	apprecvSaveValue[apprecv_base_chan].RBW_manual = false;
	recvRBWMenu(param);
//	recvMainMenu.button1->background_color_index = 3;
//	recvMainMenu.button2->background_color_index = 0;
	itf_recv_refresh_main_param_autoRbw();
	extern void recvRBWEcdEnterInit(void);
	recvRBWEcdEnterInit();
	return 0;
}

void recvRbwAuto_other(void)
{
	recvRbwAuto(NULL);
}
static void recv_RBWMenu_real(uint8_t style);
static void recvExitNumKeyrbw_spec(void)
{
	recvInitButton();
//	recv_clearDgtButton();
//	void * param = NULL;
//	recvRBWMenu(param);
	recv_RBWMenu_real(1);
}
static void recvSetRbw(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].rbw = pubNumKey->set_value * 1000.0;
	apprecvSaveValue[apprecv_base_chan].rbw_step = pubNumKey->set_step * 1000.0;
	if(style == 1)return;
	itf_recv_refresh_main_param();
	recvRbwManualDgtKeyInit(1);
}
static void recvRbwManualDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 8;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 10;
	pubNumKey->set_min_value = 0.000001;
	pubNumKey->set_step = apprecvSaveValue[apprecv_base_chan].rbw_step/1000.0;
	pubNumKey->set_value = apprecvSaveValue[apprecv_base_chan].rbw/1000.0;
	pubNumKey->exit_refresh_button = recvExitNumKeyrbw_spec;
	pubNumKey->set_value_fun = recvSetRbw;
	pubNumKey->topObjBck = apprecv_bsc->rbw_obj.obj_txt;
	pubNumKey->numObj = apprecv_bsc->rbw_obj.num_txt;
	pubNumKey->unitObj = apprecv_bsc->rbw_obj.obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style_18;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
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
static int recvRbwManual(void * param)
{
	apprecvSaveValue[apprecv_base_chan].RBW_manual = true;
	recvReturnButtonColor();
	recvRbwManualDgtKeyInit(0);
	extern void recvRBWEcdEnterInit(void);
	recvRBWEcdEnterInit();
	return 0;
}
void recvRbwManual_other(void)
{
	recvRbwManual(NULL);
}
static int recvRbwExit(void * param)
{
//	pubNumKey_enter_exit();
//	recvInitButton();
//	recvMenuMore2();
	recvCenterMenu_fun(0);
	return 0;
}
static void recv_RBWMenu_real(uint8_t style)
{
	if(style == 0)
	{
		pubNumKey_enter_exit();
	}
	if(apprecvSaveValue[apprecv_base_chan].RBW_manual == false)
	{
		recvMainMenu.button1->background_color_index = 5;
		recvMainMenu.button2->background_color_index = 0;
	}
	else
	{
		recvMainMenu.button1->background_color_index = 0;
		recvMainMenu.button2->background_color_index = 2;
		recvRbwManualDgtKeyInit(1);
	}
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvRbwExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_RBW_auto[str_recv.en_lan][APP_RECEIVER_NAME],recvRbwAuto);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_RBW_manual[str_recv.en_lan][APP_RECEIVER_NAME],recvRbwManual);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,"--",NULL);
}

int recvRBWMenu(void * param)
{
	recvReturnButtonColor();
	recvInitButton();
//	recv_clearDgtButton();
	recv_RBWMenu_real(0);
	extern void recvRBWEcdEnterInit(void);
	recvRBWEcdEnterInit();
	if(apprecvSaveValue[apprecv_base_chan].RBW_manual == false)
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
	return 0;
}


/***********************************************************
 * Modu的界面*
 *
 *
 *
 * *********************************************************/
/***********************************************************
 * Modu的Demod界面*
 * */
//static int recvModuMenuMore(void *param);
void recvRfreshDemodBWCul(double freq,bool is_save);

void recvModuChangeDemod_mode_refresh(void)
{
	if(appRecv_win_mode_now_dis != 0)
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demod_mode],&apprecv_bsc->selMsgWinstyle);
	recvRfreshDemod();
	itf_recv_demod_bw((int64_t)(apprecvSaveValue[apprecv_base_chan].demodbw*1000+0.5));
}
static int recvModuDemodAdd(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demod_mode],&apprecv_bsc->notselMsgWinstyle);
	uint8_t max_demod_num = MAX_ANALOG_MODE;

	if(apprecvSaveValue[apprecv_base_chan].demod_mode < max_demod_num)
	{
		apprecvSaveValue[apprecv_base_chan].demod_mode++;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].demod_mode = DEMOD_OFF;
	}
	apprecvSaveValue[apprecv_base_chan].demod_mode_temp = apprecvSaveValue[apprecv_base_chan].demod_mode;
	apprecvSaveValue[apprecv_base_chan].demod_mode_analog = apprecvSaveValue[apprecv_base_chan].demod_mode;
	recvModuChangeDemod_mode_refresh();
	recvAnalogDemodButColorRefresh();
	return 0;
}
static int recvModuDemodsub(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demod_mode],&apprecv_bsc->notselMsgWinstyle);
	uint8_t max_demod_num = MAX_ANALOG_MODE;

	if(apprecvSaveValue[apprecv_base_chan].demod_mode > DEMOD_OFF)
	{
		apprecvSaveValue[apprecv_base_chan].demod_mode--;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].demod_mode = max_demod_num;
	}
	apprecvSaveValue[apprecv_base_chan].demod_mode_temp = apprecvSaveValue[apprecv_base_chan].demod_mode;
	apprecvSaveValue[apprecv_base_chan].demod_mode_analog = apprecvSaveValue[apprecv_base_chan].demod_mode;

	recvModuChangeDemod_mode_refresh();
	recvAnalogDemodButColorRefresh();
	return 0;
}
void recvModuDemodMenuColorRefresh(void)
{
	if(recvAnalogMenuActive)
	{
		recvAnalogDemodButColorRefresh();
	}
	else
	{
		recvDemodMenuColorRefresh();
	}
}
static int recvModuDemodOff(void * param)
{
	if(appRecv_win_mode_now_dis != 0)
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demod_mode],&apprecv_bsc->notselMsgWinstyle);
	printf_str("apprecvSaveValue[apprecv_base_chan].demodbw_old = %f\n",apprecvSaveValue[apprecv_base_chan].demodbw_old);
	if(apprecvSaveValue[apprecv_base_chan].demod_mode > MAX_ANALOG_MODE)
	{
		apprecvSaveValue[apprecv_base_chan].demodbw = apprecvSaveValue[apprecv_base_chan].demodbw_old;
		recvRfreshDemodBWCul(apprecvSaveValue[apprecv_base_chan].demodbw,false);
	}
	printf_str("apprecvSaveValue[apprecv_base_chan].demodbw_old = %f\n",apprecvSaveValue[apprecv_base_chan].demodbw);

	apprecvSaveValue[apprecv_base_chan].demod_mode = DEMOD_OFF;
	apprecvSaveValue[apprecv_base_chan].demod_mode_analog = DEMOD_OFF;
	recvModuChangeDemod_mode_refresh();
	printf_str("apprecvSaveValue[apprecv_base_chan].demodbw_old = %f\n",apprecvSaveValue[apprecv_base_chan].demodbw);

	recvModuDemodMenuColorRefresh();
	return 0;
}
//调频、调幅、上边带、下边带、等幅报、IQ。
static void recvModuDemodInitDis(void)
{
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&apprecv_bsc->newMsgWinstyle);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,380, 180);
	lv_obj_set_pos(apprecv_bsc->newMsgWinObj,110,130);
	appRecv_win_mode_now_dis = 1;
	int i = 0;
	int max_demod_num = MAX_ANALOG_MODE + 1;
	for(i = 0; i < max_demod_num; i ++)
	{
		apprecv_bsc->butMsgWinObj[i] = lv_obj_create(apprecv_bsc->newMsgWinObj,NULL);
		lv_obj_set_size(apprecv_bsc->butMsgWinObj[i] ,100, 30);
		if(i < 3)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + i*120,10);
		}
		else if(i < 6)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i - 3)*120,50);
		}
		else if(i < 9)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i - 6)*120,90);
		}
		else if(i < 12)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i - 9)*120,130);
		}

		lv_obj_set_style(apprecv_bsc->butMsgWinObj[i],&apprecv_bsc->notselMsgWinstyle);
		apprecv_bsc->labMsgWinObj[i] = lv_label_create(apprecv_bsc->butMsgWinObj[i],NULL);
	}

	if(apprecvSaveValue[apprecv_base_chan].demod_mode >= max_demod_num) apprecvSaveValue[apprecv_base_chan].demod_mode = DEMOD_OFF;

	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demod_mode],&apprecv_bsc->selMsgWinstyle);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_OFF],cp_recv_OFF[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_FM],cp_recv_demodulatorFM[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_AM],cp_recv_demodulatorAM[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_USB],cp_recv_demodulatorUsb[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_LSB],cp_recv_demodulatorLsb[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_CW],cp_recv_demodulatorCW[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[DEMOD_IQ],"IQ");
	for(i = 0;i < max_demod_num; i ++)
	{
		lv_obj_align(apprecv_bsc->labMsgWinObj[i],apprecv_bsc->butMsgWinObj[i],LV_ALIGN_CENTER,4,0);
	}
}
static void recvModuDemodDisInit(void)
{
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvModuDemodAdd,recvModuDemodAdd,recvModuDemodAdd,recvModuDemodAdd);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvModuDemodsub,recvModuDemodsub,recvModuDemodsub,recvModuDemodsub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvModuMenu);

	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvModuDemodsub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvModuDemodAdd);



	recvExitMsgWin_only();
	recvModuDemodInitDis();
}
extern int RecvVFOCHToSave_Exit(void * param);
void recvExitMsgWin(void)
{
	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		lv_obj_del(apprecv_bsc->newMsgWinObj);
		apprecv_bsc->newMsgWinObj = NULL;
		appRecv_win_mode_now_dis = 0;
		recvInitButton();
	}
	RecvVFOCHToSave_Exit(NULL);
}
void recvExitMsgWin_only(void)
{
	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		lv_obj_del(apprecv_bsc->newMsgWinObj);
		apprecv_bsc->newMsgWinObj = NULL;
		appRecv_win_mode_now_dis = 0;
	}
}

static int recvAMFast(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demod_mode],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].demod_mode = DEMOD_AM;
	apprecvSaveValue[apprecv_base_chan].demod_mode_temp = apprecvSaveValue[apprecv_base_chan].demod_mode;
	apprecvSaveValue[apprecv_base_chan].demod_mode_analog = apprecvSaveValue[apprecv_base_chan].demod_mode;
	recvModuChangeDemod_mode_refresh();
	recvAnalogDemodButColorRefresh();
	return 0;
}

static int recvFMFast(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demod_mode],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].demod_mode = DEMOD_FM;
	apprecvSaveValue[apprecv_base_chan].demod_mode_temp = apprecvSaveValue[apprecv_base_chan].demod_mode;
	apprecvSaveValue[apprecv_base_chan].demod_mode_analog = apprecvSaveValue[apprecv_base_chan].demod_mode;
	recvModuChangeDemod_mode_refresh();
	recvAnalogDemodButColorRefresh();
	return 0;
}


/*********************************
 ************************************************************
 * Modu的Demod-> BW 界面*
 * *
 *
 * **********************/
static int recvModuDemodBWAdd(void * param);
static int recvModuDemodBWSub(void * param);
void recvRfreshDemodBW(void);
static void recvdemodbwManualDgtKeyInit(uint8_t style);
static int recvAnalogDemodMenu(void * param);
extern uint8_t recvReturnRecoding_mode(void);

static int recvModuExitDemodBw(void * param)
{
	recvModuMenu(param);
#ifdef USE_NEW_MODU
	recvEncodeUpAddCommon(NULL);
#else
	recvAnalogDemodMenu(param);
#endif
	apprecv_init_chart_bwDis(false,appRecv_WinStyle,
				apprecvSaveValue[apprecv_base_chan].demodbw/1000.0,apprecvSaveValue[apprecv_base_chan].span,true);
	return 0;
}
static int recvModuBWCustom(void * param)
{
	recvMainMenu.button1->background_color_index = 0;
	recvdemodbwManualDgtKeyInit(0);
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demodbw_mode],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].demodbw_mode=16;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demodbw_mode],&apprecv_bsc->selMsgWinstyle);
	return 0;
}
static void recvDemod_ButtonColor(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].demodbw_dis_mode == 1)
	{
		recvMainMenu.button1->background_color_index = 4;
	}

	if(apprecvSaveValue[apprecv_base_chan].demodbw_mode == 8)
	{
		recvMainMenu.button2->background_color_index = 4;
	}

	if(apprecvSaveValue[apprecv_base_chan].demodbw_mode == 13)
	{
		recvMainMenu.button3->background_color_index = 4;
	}

}

static int recvModuBwDisChartOnOff(void * param)
{
	static uint8_t dis_onoff = 1;
	static uint8_t demodbw_dis_mode_temp = 0;
	if(dis_onoff == 1)
	{
		dis_onoff = 0;
		demodbw_dis_mode_temp = apprecvSaveValue[apprecv_base_chan].demodbw_dis_mode;
		apprecvSaveValue[apprecv_base_chan].demodbw_dis_mode = 0;
//		printf_str("1");
	}
	else
	{
//		printf_str("2");
		dis_onoff = 1;
		apprecvSaveValue[apprecv_base_chan].demodbw_dis_mode = demodbw_dis_mode_temp;
	}
//	printf_str("mode-> %d \n",apprecvSaveValue[apprecv_base_chan].demodbw_dis_mode);
	apprecv_init_chart_bwDis(false,appRecv_WinStyle,
						apprecvSaveValue[apprecv_base_chan].demodbw/1000.0,apprecvSaveValue[apprecv_base_chan].span,true);
	recvDemod_ButtonColor();
	return 0;
}
static int recvModuDemodBWFast12kHz(void * param);
static int recvModuDemodBWFast150kHz(void * param);
static void returnDemodBWDGTButton(void)
{
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvModuDemodBWAdd,recvModuDemodBWAdd,recvModuDemodBWAdd,recvModuDemodBWAdd);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvModuDemodBWSub,recvModuDemodBWSub,recvModuDemodBWSub,recvModuDemodBWSub);

	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvModuDemodBWSub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvModuDemodBWAdd);



}

static void returnDemodBWButton(void)
{

	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvModuExitDemodBw);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_disBwOnOff[str_recv.en_lan][APP_RECEIVER_NAME],recvModuBwDisChartOnOff);
	recvModifybutton(&recvMainMenuVFO.key2,"12kHz",recvModuDemodBWFast12kHz);
	recvModifybutton(&recvMainMenuVFO.key3,"150kHz",recvModuDemodBWFast150kHz);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_Custom[str_recv.en_lan][APP_RECEIVER_NAME],recvModuBWCustom);

	returnDemodBWDGTButton();
	recvDemod_ButtonColor();

}
static void recvExitNumKeydemodbw_spec(void)
{
	returnDemodBWButton();
}
static void recvModuBwDis_Custom(void)
{
	if(appRecv_win_mode_now_dis == 2)
	{
		char buf[100];
		char buf_num[100],buf_unit[100];
		calculate_str(apprecvSaveValue[apprecv_base_chan].demodbw_custom/1000.0,6,buf_num,buf_unit,false);
		snprintf(buf,100,"%s:%s%s",cp_recv_Custom[str_recv.en_lan][APP_RECEIVER_NAME],buf_num,buf_unit);
		lv_label_set_text(apprecv_bsc->labMsgWinObj[16],buf);
		lv_obj_align(apprecv_bsc->labMsgWinObj[16],apprecv_bsc->butMsgWinObj[16],LV_ALIGN_CENTER,4,0);
	}
}
static void recvSetdemodbw(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].demodbw_custom = pubNumKey->set_value * 1000.0;
	apprecvSaveValue[apprecv_base_chan].demodbw = pubNumKey->set_value * 1000.0;
	apprecvSaveValue[apprecv_base_chan].demodbw_step = pubNumKey->set_step * 1000.0;
	if(style == 1)return;
	recvRfreshDemodBW();
	recvModuBwDis_Custom();
	recvdemodbwManualDgtKeyInit(1);
	if(style == 0)
	returnDemodBWDGTButton();

}
static void recvdemodbwManualDgtKeyInit(uint8_t style)
{
	uint8_t base_id = 1;
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 8;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 0.3;
	pubNumKey->set_min_value = 0.000150;
	pubNumKey->set_step =apprecvSaveValue[apprecv_base_chan].demodbw_step/1000.0;
	pubNumKey->set_value =apprecvSaveValue[apprecv_base_chan].demodbw_custom/1000.0;
	pubNumKey->exit_refresh_button = recvExitNumKeydemodbw_spec;
	pubNumKey->set_value_fun = recvSetdemodbw;
	pubNumKey->topObjBck = apprecv_bsc->ms_obj[base_id].obj_txt;
	pubNumKey->numObj = apprecv_bsc->ms_obj[base_id].num_txt;
	pubNumKey->unitObj = apprecv_bsc->ms_obj[base_id].obj_unit;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &apprecv_bsc->menu_num_style;
	pubNumKey->Str_pubMainMenuVFO = &recvMainMenuVFO;
	pubNumKey->pubdgtbtn = &recvDgtBtn;
	pubNumKey->pubMainMenu =&recvMainMenu;
	pubNumKey->align_style =12;
	pubNumKey->enableDisStr = true;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = apprecv_bsc->ms_obj[base_id].obj_bck;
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
static int recvDemodBWinitDgtKey(void * param)
{
	recvdemodbwManualDgtKeyInit(0);
	return 0;
}
extern void recvChgBwRecordingStart(uint8_t mode);
extern void recvChgBwRecordingEnd(uint8_t mode);
void recvRfreshDemodBWCul(double freq,bool is_save)
{
	apprecvSaveValue[apprecv_base_chan].demodbw = freq;
	if(is_save == true)
	{
		apprecvSaveValue[apprecv_base_chan].demodbw_old = apprecvSaveValue[apprecv_base_chan].demodbw;
	}
	uint8_t base_id = 1;
	char buf_num[100],buf_unit[100];
	calculate_str(apprecvSaveValue[apprecv_base_chan].demodbw/1000.0,6,buf_num,buf_unit,false);
	lv_label_set_text(apprecv_bsc->ms_obj[base_id].num_txt,buf_num);
	lv_label_set_text(apprecv_bsc->ms_obj[base_id].obj_unit,buf_unit);
	lv_obj_align(apprecv_bsc->ms_obj[base_id].obj_unit,apprecv_bsc->ms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	lv_obj_align(apprecv_bsc->ms_obj[base_id].num_txt,apprecv_bsc->ms_obj[base_id].obj_unit,LV_ALIGN_OUT_LEFT_MID,-4,0);
	uint8_t recordingMode = recvReturnRecoding_mode();
	if(recordingMode == 2)
	{
		recvChgBwRecordingEnd(recordingMode);
		itf_recv_demod_bw((int64_t)(apprecvSaveValue[apprecv_base_chan].demodbw*1000+0.5));
//		recvChgBwRecordingStart(recordingMode);
	}

	else if(recordingMode == 4)
	{
		recvChgBwRecordingEnd(recordingMode);
		itf_recv_demod_bw((int64_t)(apprecvSaveValue[apprecv_base_chan].demodbw*1000+0.5));
//		recvChgBwRecordingStart(recordingMode);
	}
	else
	{
		itf_recv_demod_bw((int64_t)(apprecvSaveValue[apprecv_base_chan].demodbw*1000+0.5));
	}

}

void recvRfreshDemodBW(void)
{
//	printf_str("apprecvSaveValue[apprecv_base_chan].demodbw_mode = %d\n",apprecvSaveValue[apprecv_base_chan].demodbw_mode);
	int base_id = 0;
	switch(apprecvSaveValue[apprecv_base_chan].demodbw_mode)
	{
		case 0:	recvRfreshDemodBWCul(0.2,true);break;
		case 1:	recvRfreshDemodBWCul(0.5,true);break;
		case 2:	recvRfreshDemodBWCul(1,true);break;
		case 3:	recvRfreshDemodBWCul(1.5,true);break;
		case 4:	recvRfreshDemodBWCul(2.4,true);break;
		case 5:	recvRfreshDemodBWCul(3,true);break;
		case 6:	recvRfreshDemodBWCul(6,true);break;
		case 7:	recvRfreshDemodBWCul(9,true);break;
		case 8:	recvRfreshDemodBWCul(12,true);break;
		case 9: recvRfreshDemodBWCul(15,true);break;
		case 10: recvRfreshDemodBWCul(30,true);break;
		case 11: recvRfreshDemodBWCul(50,true);break;
		case 12: recvRfreshDemodBWCul(120,true);break;
		case 13: recvRfreshDemodBWCul(150,true);break;
		case 14: recvRfreshDemodBWCul(200,true);break;
		case 15: recvRfreshDemodBWCul(300,true);break;
		case 16:
			apprecvSaveValue[apprecv_base_chan].demodbw = apprecvSaveValue[apprecv_base_chan].demodbw_custom;
			recvRfreshDemodBWCul(apprecvSaveValue[apprecv_base_chan].demodbw,true);
			recvModuBwDis_Custom();
		break;
		default:break;
	}
//	lv_obj_align(apprecv_bsc->ms_obj[base_id].num_txt,apprecv_bsc->ms_obj[base_id].obj_txt,LV_ALIGN_OUT_RIGHT_MID,10,0);
	lv_obj_align(apprecv_bsc->ms_obj[base_id].num_txt,apprecv_bsc->ms_obj[base_id].obj_bck,LV_ALIGN_IN_RIGHT_MID,-4,0);
	apprecv_init_chart_bwDis(false,appRecv_WinStyle,
				apprecvSaveValue[apprecv_base_chan].demodbw/1000.0,apprecvSaveValue[apprecv_base_chan].span,true);
}
static int recvModuDemodBWAdd(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demodbw_mode],&apprecv_bsc->notselMsgWinstyle);
	if(apprecvSaveValue[apprecv_base_chan].demodbw_mode < 16)
	{
		apprecvSaveValue[apprecv_base_chan].demodbw_mode++;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].demodbw_mode=0;
	}
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demodbw_mode],&apprecv_bsc->selMsgWinstyle);

	if(apprecvSaveValue[apprecv_base_chan].demodbw_mode == 16)
	{
		recvdemodbwManualDgtKeyInit(1);
		returnDemodBWDGTButton();
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvDemodBWinitDgtKey);
	}
	else
	{

		pubNumKey_enter_exit();
		recvInitButton();
		returnDemodBWButton();
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvModuExitDemodBw);
	}
	recvRfreshDemodBW();
	recvDemod_ButtonColor();
//	printf_str("now_printf(bw)");
	return 0;
}
static int recvModuDemodBWSub(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demodbw_mode],&apprecv_bsc->notselMsgWinstyle);
	if(apprecvSaveValue[apprecv_base_chan].demodbw_mode > 0)
	{
		apprecvSaveValue[apprecv_base_chan].demodbw_mode--;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].demodbw_mode=16;
	}
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demodbw_mode],&apprecv_bsc->selMsgWinstyle);

	if(apprecvSaveValue[apprecv_base_chan].demodbw_mode == 16)
	{
		recvdemodbwManualDgtKeyInit(1);
		returnDemodBWDGTButton();
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvDemodBWinitDgtKey);
	}
	else
	{
		pubNumKey_enter_exit();
		recvInitButton();
//		recv_clearDgtButton();
		returnDemodBWButton();
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvModuExitDemodBw);
	}
	recvRfreshDemodBW();
	recvDemod_ButtonColor();
	return 0;
}
static int recvModuDemodBWFast12kHz(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demodbw_mode],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].demodbw_mode=8;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demodbw_mode],&apprecv_bsc->selMsgWinstyle);

	pubNumKey_enter_exit();
	recvInitButton();
//	recv_clearDgtButton();
	returnDemodBWButton();
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvModuExitDemodBw);

	recvRfreshDemodBW();
	return 0;
}

static int recvModuDemodBWFast150kHz(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demodbw_mode],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].demodbw_mode=13;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demodbw_mode],&apprecv_bsc->selMsgWinstyle);

	pubNumKey_enter_exit();
	recvInitButton();
//	recv_clearDgtButton();
	returnDemodBWButton();
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvModuExitDemodBw);

	recvRfreshDemodBW();
	return 0;
}

static void recvModuBwInitDis(void)
{
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&apprecv_bsc->newMsgWinstyle);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,380, 260);
	lv_obj_set_pos(apprecv_bsc->newMsgWinObj,110,90);
//	lv_obj_align(apprecv_bsc->newMsgWinObj,apprecv_bsc->bsc_chart_obj,LV_ALIGN_CENTER,0,0);
	appRecv_win_mode_now_dis = 2;
	int i = 0;
	int obj_num = 17;
	for(i = 0; i < obj_num; i ++)
	{
		apprecv_bsc->butMsgWinObj[i] = lv_obj_create(apprecv_bsc->newMsgWinObj,NULL);
		lv_obj_set_size(apprecv_bsc->butMsgWinObj[i] ,100, 30);
		if(i < 3)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + i*120,10);
		}
		else if(i >= 3 && i < 6)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i-3)*120,50);
		}
		else if(i >= 6 && i < 9)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i-6)*120,90);
		}
		else if(i >= 9 && i < 12)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i-9)*120,130);
		}
		else if(i >= 12 && i < 15)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i-12)*120,170);
		}
		else if(i >= 15 && i < 18)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i-15)*120,210);
		}
		if(i == 16)
		{
			lv_obj_set_size(apprecv_bsc->butMsgWinObj[i] ,220, 30);
		}
		lv_obj_set_style(apprecv_bsc->butMsgWinObj[i],&apprecv_bsc->notselMsgWinstyle);
		apprecv_bsc->labMsgWinObj[i] = lv_label_create(apprecv_bsc->butMsgWinObj[i],NULL);
	}
	if(apprecvSaveValue[apprecv_base_chan].demodbw_mode > obj_num - 1) apprecvSaveValue[apprecv_base_chan].demodbw_mode = 0;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].demodbw_mode],&apprecv_bsc->selMsgWinstyle);

	i = 0;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"200Hz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"500Hz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"1kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"1.5kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"2.4kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"3kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"6kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"9kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"12kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"15kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"30kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"50kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"120kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"150kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"200kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"300kHz");i++;
//	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_Custom[str_recv.en_lan][APP_RECEIVER_NAME]);
	recvModuBwDis_Custom();
	for(i = 0;i < obj_num; i ++)
	{
		lv_obj_align(apprecv_bsc->labMsgWinObj[i],apprecv_bsc->butMsgWinObj[i],LV_ALIGN_CENTER,4,0);
	}
}
uint8_t recv_DemodBWMakPos(double demodBw)
{
	uint64_t demodBw_Uint = (uint64_t)(demodBw*1e3+0.5);
	switch(demodBw_Uint)
	{
		case 200:{return 0;}
		case 500:{return 1;}
		case 1000:{return 2;}
		case 1500:{return 3;}
		case 2400:{return 4;}
		case 3000:{return 5;}
		case 6000:{return 6;}
		case 9000:{return 7;}
		case 12000:{return 8;}
		case 15000:{return 9;}
		case 30000:{return 10;}
		case 50000:{return 11;}
		case 120000:{return 12;}
		case 150000:{return 13;}
		case 200000:{return 14;}
		case 300000:{return 15;}
	}
	return 16;
}
int recvModuDemodBWMenu(void * param)
{
	recvModuDispClear();
	lv_obj_set_style(apprecv_bsc->ms_obj[1].num_txt,&apprecv_bsc->menu_bck_style_ecdsel);
	lv_label_set_body_draw(apprecv_bsc->ms_obj[1].num_txt,true);

	apprecvSaveValue[apprecv_base_chan].demodbw_mode = recv_DemodBWMakPos(apprecvSaveValue[apprecv_base_chan].demodbw);
	RecvEcdNotDgtMenu_Exit_onlyClearNum();
	returnDemodBWButton();
	if(apprecvSaveValue[apprecv_base_chan].demodbw_mode == 16)
	{
		recvdemodbwManualDgtKeyInit(1);
		returnDemodBWDGTButton();
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvDemodBWinitDgtKey);
	}
	else
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvModuExitDemodBw);
	}
	recvExitMsgWin_only();
	recvModuBwInitDis();
	extern void recvDEMODBWEcdEnterInit(void);
	recvDEMODBWEcdEnterInit();
	return 0;
}



/********************recvInitButtonMore的界面**************************/
int recvModuLevSetUnit(void * param);

void return_modeMenuStyle(void)
{
	if(appRecv_WinStyle > 3)
	{
		switch(appRecv_WinStyle)
		{
			case 4:appRecv_WinStyle = 0; break;
			case 5:appRecv_WinStyle = 1; break;
			case 6:appRecv_WinStyle = 2; break;
			case 7:appRecv_WinStyle = 3; break;
		}
		apprecv_change_dis_grap(appRecv_WinStyle);
		recv_refresh_apeak_mask_display(appRecv_WinStyle);
	}
}
/*
 * 保留该函数位置
 * 原因是退出全局函数接口
 *
 */
int return_moduMenu(void * param)
{
	shift_fun_exit_all();
	recvExitMsgWin();
	recvBackMainBtn(param);
	return_modeMenuStyle();
	extern void recvCenterEcdEnterInit(void);
	recvCenterEcdEnterInit();
	pubNumKey_enter_exit();
	extern void recvEcdSetInitChange(uint8_t ID,bool isOld);
	recvEcdSetInitChange(4,false);
	return 0;
}
/***
 *
 *
 * Modu Unit
 *
 *
 */
static void recvModuLevUnitRfreshColor(void);
static void recvModuLevSetUnitRefresh(void)
{
	recvReturnButtonColor();
	recvModuLevUnitRfreshColor();
	appRecv_refresh_modulevUnit();
	recvModuRetrundBmToUnit(&apprecv_bsc->peak_lev);
	apprecv_bsc_refresh_peakLev();
}
static int recvModuLevSetUnitdBm(void * param)
{
	recvRetrunoffsetTobasic(true);
	recvModuRetrunUnitTodBm();
	apprecvSaveValue[apprecv_base_chan].modulevUnit_mode = 0;
	recvModuLevSetUnitRefresh();
	return 0;
}
static int recvModuLevSetUnitdBuV(void * param)
{
	recvRetrunoffsetTobasic(true);
	recvModuRetrunUnitTodBm();
	apprecvSaveValue[apprecv_base_chan].modulevUnit_mode = 1;
	recvModuLevSetUnitRefresh();
	return 0;
}
static int recvModuLevSetUnitdBuA(void * param)
{
	recvRetrunoffsetTobasic(true);
	recvModuRetrunUnitTodBm();
	apprecvSaveValue[apprecv_base_chan].modulevUnit_mode = 2;
	recvModuLevSetUnitRefresh();
	return 0;
}
static int recvModuLevSetUnitdBuVm(void * param)
{
	recvRetrunoffsetTobasic(true);
	recvModuRetrunUnitTodBm();
	apprecvSaveValue[apprecv_base_chan].modulevUnit_mode = 3;
	recvModuLevSetUnitRefresh();
	return 0;
}
static int recvModuLevSetUnitdBWm2(void * param)
{
	recvRetrunoffsetTobasic(true);
	recvModuRetrunUnitTodBm();
	apprecvSaveValue[apprecv_base_chan].modulevUnit_mode = 4;
	recvModuLevSetUnitRefresh();
	return 0;
}
//static int recvModuMenuMore(void * param);
static int recvModuLevSetUnit_exit(void * param)
{
	recv_init_str->moduUnitMore = 0;
//	recvModuMenu(param);
//	recvModuMenuMore(param);
	recvLevUnitMenu(NULL);
	return 0;
}

static int recvModuUnitMore(void *param);
static void recvModuLevUnitRfreshColor(void)
{
	switch(apprecvSaveValue[apprecv_base_chan].modulevUnit_mode)
		{
			case 0:if(recv_init_str->moduUnitMore == 0)recvMainMenu.button1->background_color_index = 4;break;
			case 1:if(recv_init_str->moduUnitMore == 0)recvMainMenu.button2->background_color_index = 4;break;
			case 2:if(recv_init_str->moduUnitMore == 0)recvMainMenu.button3->background_color_index = 4;break;
			case 3:if(recv_init_str->moduUnitMore == 1)recvMainMenu.button1->background_color_index = 4;break;
			case 4:if(recv_init_str->moduUnitMore == 1)recvMainMenu.button2->background_color_index = 4;break;
			default:break;
		}
}
int recvModuLevSetUnit(void * param)
{
	pubNumKey_enter_exit();
	recvModuLevUnitRfreshColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvModuLevSetUnit_exit);
	recvModifybutton(&recvMainMenuVFO.key1,"dBm",recvModuLevSetUnitdBm);
	recvModifybutton(&recvMainMenuVFO.key2,"dBμV",recvModuLevSetUnitdBuV);
	recvModifybutton(&recvMainMenuVFO.key3,"dBμA",recvModuLevSetUnitdBuA);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore12[str_recv.en_lan][APP_RECEIVER_NAME],recvModuUnitMore);

	return 0;
}

static int recvModuLevSetUnit_t(void * param)
{
	pubNumKey_enter_exit();
	recvModuLevUnitRfreshColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvModuLevSetUnit_exit);
	recvModifybutton(&recvMainMenuVFO.key1,"dBμV/m",recvModuLevSetUnitdBuVm);
	recvModifybutton(&recvMainMenuVFO.key2,"dBW/m²",recvModuLevSetUnitdBWm2);
	recvModifybutton(&recvMainMenuVFO.key3,"--",NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore22[str_recv.en_lan][APP_RECEIVER_NAME],recvModuUnitMore);
	return 0;
}

static int recvModuUnitMore(void *param)
{
	recv_init_str->moduUnitMore++;
	if(recv_init_str->moduUnitMore == 2)
	{
		recv_init_str->moduUnitMore = 0;
	}
	switch(recv_init_str->moduUnitMore)
	{
		case 0:recvModuLevSetUnit(param);break;
		case 1:recvModuLevSetUnit_t(param);break;
//		case 2:recvMenuMore3();break;
		default:break;
	}
	recvReturnButtonColor();
	recvModuLevUnitRfreshColor();
	return 0;
}
/*********************************************/
static void recvAnalogDemodButColorRefresh(void)
{
	recvReturnButtonColor();
	if(apprecvSaveValue[apprecv_base_chan].demod_mode == DEMOD_OFF)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].demod_mode == DEMOD_FM)
	{
		recvMainMenu.button2->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].demod_mode == DEMOD_AM)
	{
		recvMainMenu.button3->background_color_index = 4;
	}

}
static void recvAnalogDemod_but(void)
{
	recvAnalogDemodButColorRefresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenu);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OFF[str_recv.en_lan][APP_RECEIVER_NAME],recvModuDemodOff);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_BW[str_recv.en_lan][APP_RECEIVER_NAME],recvModuDemodBWMenu);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_demodulatorFM[str_recv.en_lan][APP_RECEIVER_NAME],recvFMFast);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_demodulatorAM[str_recv.en_lan][APP_RECEIVER_NAME],recvAMFast);
}

static int recvAnalogDemodMenu(void * param)
{
	recvAnalogMenuActive = true;
	RecvEcdNotDgtMenu_Exit();
	apprecvSaveValue[apprecv_base_chan].demod_mode = apprecvSaveValue[apprecv_base_chan].demod_mode_analog;
	apprecvSaveValue[apprecv_base_chan].demodbw = apprecvSaveValue[apprecv_base_chan].demodbw_old;
	RecvEcdNotDgtMenu_Exit_onlyClearNum();
	pubNumKey_enter_exit();

	recvAnalogDemod_but();

	recvModuDemodDisInit();
	recvDEMODEcdEnterInit();
	recvModuChangeDemod_mode_refresh();
	recvRfreshDemodBWCul(apprecvSaveValue[apprecv_base_chan].demodbw,false);
	return 0;
}
void recvModuDemodChangeRefresh(void)
{
	apprecvSaveValue[apprecv_base_chan].demodbw = apprecvSaveValue[apprecv_base_chan].demodbw_old;
	recvRfreshDemodBWCul(apprecvSaveValue[apprecv_base_chan].demodbw,false);
	recvModuChangeDemod_mode_refresh();
}

static void recvDemodMenuColorRefresh(void)
{
	recvReturnButtonColor();

	if(apprecvSaveValue[apprecv_base_chan].demod_mode == DEMOD_OFF)
	{
		recvMainMenu.button1->background_color_index = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].demod_mode > DEMOD_OFF && apprecvSaveValue[apprecv_base_chan].demod_mode <= MAX_ANALOG_MODE)
	{
		recvMainMenu.button2->background_color_index = 4;
	}
}

static int recvModuMenuMore(void * param)
{
	recvReturnButtonColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],return_moduMenu);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_Unit[str_recv.en_lan][APP_RECEIVER_NAME],recvModuLevSetUnit);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_detector[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuLevDetSet);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore22[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenu);
	RecvEcdNotDgtMenu_Exit();
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdDemodSel);
	return 0;
}
static void recvModuMenu_but1(void)
{

	recvDemodMenuColorRefresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],return_moduMenu);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_OFF[str_recv.en_lan][APP_RECEIVER_NAME],recvModuDemodOff);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_AnalogDemod[str_recv.en_lan][APP_RECEIVER_NAME],recvAnalogDemodMenu);

		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);

//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore12[str_recv.en_lan][APP_RECEIVER_NAME],recvModuMenuMore);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
}
int recvModuMenu(void *param)
{
	recvAnalogMenuActive = false;
	recvInitButton_AddSub();
	shift_fun_exit_all();
	recvReturnMenuMore();
	pubNumKey_enter_exit();
	recvExitMsgWin();
	recvReturnButtonColor();
#ifdef USE_NEW_MODU
	recvModuMenuButton();
#else
	recvModuMenu_but1();
#endif
	if(appRecv_WinStyle < 4)
	{
		switch(appRecv_WinStyle)
		{
			case 0:appRecv_WinStyle = 4; break;
			case 1:appRecv_WinStyle = 5; break;
			case 2:appRecv_WinStyle = 6; break;
			case 3:appRecv_WinStyle = 7; break;
		}
		apprecv_change_dis_grap(appRecv_WinStyle);
		recv_refresh_apeak_mask_display(appRecv_WinStyle);
	}
	else
	{
		mode_hid_dis_style1(appRecv_WinStyle);
	}
	RecvEcdNotDgtMenu_Exit();
	strfunc_menuBar.changeHead((struct list_head *)&recvMainMenu.phead,MENU_LEV3);
	recvDEMODEcdEnterInit();

	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdDemodSel);
	recvModuDispClear();
	return 0;
}
/***********************************************************
 *检波器设置
 *
 *
 *
 * *********************************************************/
//#define USE_AUTO_PEAK_DET

static int recvDetMenuMore(void *param);
static void recvRefeshMenuDetButColor(void);
static int recvDetSetRms(void * param);
#ifdef USE_AUTO_PEAK_DAT
static int recvDetSetAutoPeak(void * param);
#endif
static int recvDetSetSample(void * param);
static int recvDetSetPeak(void * param);
static int recvDetSetAverage(void * param);
static int recvDetExit(void * param)
{
	recv_init_str->detMenuMore = 0;
//	recvMenuMore3();
//	recvHighMenuMore2(NULL);
	recvLevDetectorMenu(NULL);
	RecvEcdNotDgtMenu_Exit();
	return 0;
}

static void recvDetMenuMore2(void)
{
	recvReturnButtonColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvDetExit);
#ifdef USE_AUTO_PEAK_DET
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_average[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetAverage);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_rms[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetRms);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_AutoPEAK[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetAutoPeak);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_SampleDet[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetSample);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
#else
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_rms[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetRms);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_AutoPEAK[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetAutoPeak);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_SampleDet[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetSample);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
#endif
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore22[str_recv.en_lan][APP_RECEIVER_NAME],recvDetMenuMore);
	recvRefeshMenuDetButColor();
}


static void recvRefeshMenuDetButColor(void)
{

#ifdef USE_AUTO_PEAK_DET
	if(recv_init_str->detMenuMore == 0 && recvMainMenuVFO.key1.shortdownfun == recvDetSetAutoPeak)
#else
	if(recv_init_str->detMenuMore == 0 && recvMainMenuVFO.key1.shortdownfun == recvDetSetPeak)
#endif
	{
		recvReturnButtonColor();
		switch(apprecvSaveValue[apprecv_base_chan].det_mode)
			{
#ifdef USE_AUTO_PEAK_DET
				case 4:
					recvMainMenu.button1->background_color_index = 4;
					break;
				case 0:
					recvMainMenu.button2->background_color_index = 4;
					break;
				case 1:
					recvMainMenu.button3->background_color_index = 4;
					break;
#else
				case 0:
					recvMainMenu.button1->background_color_index = 4;
					break;
				case 1:
					recvMainMenu.button2->background_color_index = 4;
					break;
				case 2:
					recvMainMenu.button3->background_color_index = 4;
					break;
#endif
				default:
				break;
			}
	}
#ifdef USE_AUTO_PEAK_DET
	else if(recv_init_str->detMenuMore == 1 && recvMainMenuVFO.key1.shortdownfun == recvDetSetAverage)
#else
	else if(recv_init_str->detMenuMore == 1 && recvMainMenuVFO.key1.shortdownfun == recvDetSetRms)//recvDetSetRms
#endif
	{
		recvReturnButtonColor();
		switch(apprecvSaveValue[apprecv_base_chan].det_mode)
			{
#ifdef USE_AUTO_PEAK_DET
				case 2:
					recvMainMenu.button1->background_color_index = 4;
					break;
				case 3:
					recvMainMenu.button2->background_color_index = 4;
					break;
				case 5:
					recvMainMenu.button3->background_color_index = 4;
					break;
#else
				case 3:
					recvMainMenu.button1->background_color_index = 4;
					break;
				case 5:
					recvMainMenu.button2->background_color_index = 4;
					break;
#endif
				default:
				break;
			}
	}
}
static int recvDetMenuMore(void *param)
{
	recv_init_str->detMenuMore++;
	if(recv_init_str->detMenuMore == 2)
	{
		recv_init_str->detMenuMore = 0;
	}
	switch(recv_init_str->detMenuMore)
	{
		case 0:recvMenuDetSet(param);break;
		case 1:recvDetMenuMore2();break;
//		case 2:recvMenuMore3();break;
		default:break;
	}
	return 0;
}
static int recvDetSetPeak(void * param)
{
	apprecvSaveValue[apprecv_base_chan].det_mode = 0;
	recvRfreshDet();
	recvRefeshMenuDetButColor();
	extern void recvDETEcdEnterInit(void);
	recvDETEcdEnterInit();
//	itf_rec_det_set(PEAK);
	return 0;
}
static int recvDetSetNPeak(void * param)
{
	apprecvSaveValue[apprecv_base_chan].det_mode = 1;
	recvRfreshDet();
	recvRefeshMenuDetButColor();
	extern void recvDETEcdEnterInit(void);
	recvDETEcdEnterInit();
//	itf_rec_det_set(NPEAK);
	return 0;
}
static int recvDetSetAverage(void * param)
{
	apprecvSaveValue[apprecv_base_chan].det_mode = 2;
	recvRfreshDet();
	recvRefeshMenuDetButColor();
	extern void recvDETEcdEnterInit(void);
	recvDETEcdEnterInit();
//	itf_rec_det_set(AVERAGE);
	return 0;
}
static int recvDetSetRms(void * param)
{
	apprecvSaveValue[apprecv_base_chan].det_mode = 3;
	recvRfreshDet();
	recvRefeshMenuDetButColor();
	extern void recvDETEcdEnterInit(void);
	recvDETEcdEnterInit();
//	itf_rec_det_set(RMS);
	return 0;
}
#ifdef USE_AUTO_PEAK_DET
static int recvDetSetAutoPeak(void * param)
{
	apprecvSaveValue[apprecv_base_chan].det_mode = 4;
	recvRfreshDet();
	recvRefeshMenuDetButColor();
	extern void recvDETEcdEnterInit(void);
	recvDETEcdEnterInit();
//	itf_rec_det_set(RMS);
	return 0;
}
#endif
static int recvDetSetSample(void * param)
{
	apprecvSaveValue[apprecv_base_chan].det_mode = 5;
	recvRfreshDet();
	recvRefeshMenuDetButColor();
	extern void recvDETEcdEnterInit(void);
	recvDETEcdEnterInit();
//	itf_rec_det_set(RMS);
	return 0;
}

int  recvMenuDetSet(void * param)
{
//	recv_CP_LEN_Exit_Win();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvDetExit);
#ifdef USE_AUTO_PEAK_DET
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_AutoPEAK[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetAutoPeak);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_peak[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetPeak);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_npeak[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetNPeak);
#else
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_peak[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetPeak);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_npeak[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetNPeak);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_average[str_recv.en_lan][APP_RECEIVER_NAME],recvDetSetAverage);
#endif
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore12[str_recv.en_lan][APP_RECEIVER_NAME],recvDetMenuMore);
	recvRefeshMenuDetButColor();
	extern void recvDETEcdEnterInit(void);
	recvDETEcdEnterInit();
	int recvEcdDETSel(void * param);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdDETSel);
	return 0;
}
/***********************************************************
 *demod lev_检波器设置
 *
 *
 *
 * *********************************************************/

static int recvLevDetMenuMore(void *param);
static void recvRefeshMenuLevDetButColor(void);
static int recvLevDetSetRms(void * param);
static int recvLevDetSetPeak(void * param);
static int recvLevDetExit(void * param)
{
	recv_init_str->levDetMenuMore = 0;
//	recvModuMenuMore(param);
	recvLevDetectorMenu(NULL);
	recvReturnButtonColor();
	RecvEcdNotDgtMenu_Exit();
	return 0;
}

static void recvLevDetMenuMore2(void)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvLevDetExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_rms[str_recv.en_lan][APP_RECEIVER_NAME],recvLevDetSetRms);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore22[str_recv.en_lan][APP_RECEIVER_NAME],recvLevDetMenuMore);
	recvRefeshMenuLevDetButColor();
}
static int recvLevDetMenuMore(void *param)
{
	recv_init_str->levDetMenuMore++;
	if(recv_init_str->levDetMenuMore == 2)
	{
		recv_init_str->levDetMenuMore = 0;
	}
	switch(recv_init_str->levDetMenuMore)
	{
		case 0:recvMenuLevDetSet(param);break;
		case 1:recvLevDetMenuMore2();break;
//		case 2:recvMenuMore3();break;
		default:break;
	}
	return 0;
}
static void recvRefeshMenuLevDetButColor(void)
{
	if(recv_init_str->levDetMenuMore == 0 && recvMainMenuVFO.key1.shortdownfun == recvLevDetSetPeak)
	{
		recvReturnButtonColor();
		switch(apprecvSaveValue[apprecv_base_chan].lev_det_mode)
			{
				case 0:
					recvMainMenu.button1->background_color_index = 4;
					break;
				case 1:
					recvMainMenu.button2->background_color_index = 4;
					break;
				case 2:
					recvMainMenu.button3->background_color_index = 4;
					break;
				default:
				break;
			}
	}
	else if(recv_init_str->levDetMenuMore == 1 && recvMainMenuVFO.key1.shortdownfun == recvLevDetSetRms)
	{
		recvReturnButtonColor();
		switch(apprecvSaveValue[apprecv_base_chan].lev_det_mode)
			{
				case 3:
					recvMainMenu.button1->background_color_index = 4;
					break;
				case 4:
					recvMainMenu.button2->background_color_index = 4;
					break;
				case 5:
					recvMainMenu.button3->background_color_index = 4;
					break;
				default:
				break;
			}
	}
}
static int recvLevDetSetPeak(void * param)
{
	apprecvSaveValue[apprecv_base_chan].lev_det_mode = 0;
	recvRfreshLevDet();
	recvRefeshMenuLevDetButColor();
	recvLEVDETEcdEnterInit();
//	itf_rec_levdet_set(PEAK);
	return 0;
}
static int recvLevDetSetNPeak(void * param)
{
	apprecvSaveValue[apprecv_base_chan].lev_det_mode = 1;
	recvRfreshLevDet();
	recvRefeshMenuLevDetButColor();
	recvLEVDETEcdEnterInit();
//	itf_rec_levdet_set(NPEAK);
	return 0;
}
static int recvLevDetSetAverage(void * param)
{
	apprecvSaveValue[apprecv_base_chan].lev_det_mode = 2;
	recvRfreshLevDet();
	recvRefeshMenuLevDetButColor();
	recvLEVDETEcdEnterInit();
//	itf_rec_levdet_set(AVERAGE);
	return 0;
}
static int recvLevDetSetRms(void * param)
{
	apprecvSaveValue[apprecv_base_chan].lev_det_mode = 3;
	recvRfreshLevDet();
	recvRefeshMenuLevDetButColor();
	recvLEVDETEcdEnterInit();
//	itf_rec_levdet_set(RMS);
	return 0;
}
int  recvMenuLevDetSet(void * param)
{

	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvLevDetExit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_peak[str_recv.en_lan][APP_RECEIVER_NAME],recvLevDetSetPeak);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_npeak[str_recv.en_lan][APP_RECEIVER_NAME],recvLevDetSetNPeak);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_average[str_recv.en_lan][APP_RECEIVER_NAME],recvLevDetSetAverage);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore12[str_recv.en_lan][APP_RECEIVER_NAME],recvLevDetMenuMore);
	recvRefeshMenuLevDetButColor();
	recvLEVDETEcdEnterInit();
	int recvEcdLevDETSel(void * param);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdLevDETSel);
	return 0;
}
/***********************************************************
 *Port 设置
 *
 *
 *
 * *********************************************************/
int recvMenuSetPort(void * param)
{
	if(get_ct_ver_rf_status() == RB_V_4G  || get_ct_ver_rf_status() == RB_V_43G)
	{
		apprecvSaveValue[apprecv_base_chan].input_port = PORT2;
		recv_warning(cp_recv_not_support_it[str_recv.en_lan][APP_RECEIVER_NAME]);
		return 0;
	}
	if(apprecvSaveValue[apprecv_base_chan].input_port == PORT2)
	{
		apprecvSaveValue[apprecv_base_chan].input_port = PORT1;

		if(apprecvSaveValue[apprecv_base_chan].center > KC908FreqRange.RX_PORT1_MAXFREQ)
		{
			recv_warning(cp_recv_centerChanged[str_recv.en_lan][APP_RECEIVER_NAME]);
//			apprecvSaveValue[apprecv_base_chan].center = KC908FreqRange.RX_PORT1_MAXFREQ;

			if(apprecvSaveValue[apprecv_base_chan].levUnit_mode == 3 || apprecvSaveValue[apprecv_base_chan].levUnit_mode == 4)
			{
				float ref = recvRefToDBM(&apprecvSaveValue[apprecv_base_chan].RefLev,apprecvSaveValue[apprecv_base_chan].levUnit_mode);
				apprecvSaveValue[apprecv_base_chan].center = KC908FreqRange.RX_PORT1_MAXFREQ;
				apprecv_refresh_ref_dbdivForChgCenter(ref);
			}
			else
			{
				apprecvSaveValue[apprecv_base_chan].center = KC908FreqRange.RX_PORT1_MAXFREQ;
			}

			recvRefreshCenter(1);
			recvCalSpan(2);//计算cent
		}
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].input_port = PORT2;

	}
	recvFreqNumSetRefreshMaxMinValue();
	init_recv_port_status();
	apprecv_refresh_attRef();
	return 0;
}
/***********************************************************
 *trace
 *
 *
 *
 * *********************************************************/
//static void recvmrk_is_on_del_trace(recvplot_arrayStr * trace_array)
//{
////	uint8_t i;
////	for(i=0; i<4; i++)
////	{
////		if(apprecv_bsc->p_mrk_plot_array[i] == trace_array)
////		{
////			if(mrk_onoff[i] == ON)
////			{
////				apprecv_bsc->p_mrk_plot_array[i] = str_plot_array;
////				recvdis_hollow_marker(mrk_xy[i],i);
////				if(spec_edit_flag != 2)	//if freq is on editable,freq and amp is not refresh
////					spec_dis_mrk_freq_amp(i,p_mrk_plot_array[i]->freq[mrk_xy[i].x],p_mrk_plot_array[i]->amp[(mrk_xy[i].x)<<1]);
////			}
////		}
////	}
//}
/**
 * @brief	calculate maximum value and save to y_array
 * @param	x_array:source; y_array:target; dots:DB_CHART_WIDTH
 */
static void recvinit_maxhold_array(float * x_array, float * y_array,uint16_t dot)
{
	uint16_t i;

	for(i=0; i<dot; i++)	//DB_CHART_WIDTHdots
	{
		y_array[i] = x_array[i];
		i++;
		y_array[i] = x_array[i-1];
//		y_array->freq[i>>1] = x_array->freq[i>>1];
	}
}
/**
 * @brief	calculate maximum value and save to y_array
 * @param	x_array:source; y_array:target
 */
static void recvcal_maxhold_array(float *x_array,float * y_array,uint16_t dot)
{
	uint16_t i;
	for(i=0; i<dot; i++)
	{
//		if(x_array[i] > y_array[i])
//		{
//			printf_str("x_array[i] = %f;y_array[i] = %f\n",x_array[i],y_array[i]);
//			y_array[i] = x_array[i];
//			i++;
//			y_array[i] = x_array[i-1];
//		}

		if(x_array[i] > y_array[i])
		{
			y_array[i] = x_array[i];
		}
	}
}
/**
 * @brief	calculate maximum value and save to y_array
 * @param	x_array:source; y_array:target; dots:DB_CHART_WIDTH
 */
static void recvinit_minhold_array(float * x_array, float * y_array,uint16_t dot)
{
	uint16_t i;

	for(i=1; i<dot; i += 2)	//DB_CHART_WIDTH dots
	{
		y_array[i-1] = x_array[i];
		y_array[i] = x_array[i];
	}
}

/**
 * @brief	calculate maximum value and save to y_array
 * @param	x_array:source; y_array:target; dots:DB_CHART_WIDTH
 */
static void recvinit_hold_array(float * x_array, float * y_array,uint16_t dot)
{
	uint16_t i;

	for(i=1; i<dot; i += 2)	//DB_CHART_WIDTH dots
	{
		y_array[i-1] = x_array[i];
		y_array[i] = x_array[i];
	}
}
/**
 * @brief	calculate maximum value and save to y_array
 * @param	x_array:source; y_array:target
 */
static void recvcal_minhold_array(float * x_array,float * y_array,uint16_t dot)
{
	uint16_t i;

	for(i=1; i<dot; i+=2)
	{
		if(x_array[i] < y_array[i])
		{
			y_array[i-1] = x_array[i];
			y_array[i] = x_array[i];
		}
	}
}
static void refreshHold_Unit_return(uint8_t unit_shift)
{
	int i = 0;
	if(apprecv_bsc->maxhold_ser != NULL)
	{
		for(i = 0;i < RECVDISLEN; i++)
		{
			*(apprecv_bsc->fft_MaxHoldPtr + i) = *(apprecv_bsc->fft_MaxHoldPtr + i) - (float)unit_shift;
		}
	}

	if(apprecv_bsc->minhold_ser != NULL)
	{
		for(i = 0;i < RECVDISLEN; i++)
		{
			*(apprecv_bsc->fft_MinHoldPtr + i) = *(apprecv_bsc->fft_MinHoldPtr + i) - (float)unit_shift;
		}
	}

	if(apprecv_bsc->hold_ser != NULL)
	{
		for(i = 0;i < RECVDISLEN; i++)
		{
			*(apprecv_bsc->fft_HoldPtr + i) = *(apprecv_bsc->fft_HoldPtr + i) - (float)unit_shift;
		}
	}
}
static void refreshHold_unit(void)
{
//	recvRetrundBmToUnit()	;
	int i = 0;
	if(apprecv_bsc->maxhold_ser != NULL)
	{
		for(i = 0;i < RECVDISLEN; i++)
		{
			recvRetrundBmToUnit(apprecv_bsc->fft_MaxHoldPtr + i);
//			apprecv_bsc->fft_MaxHoldPtr = apprecv_bsc->fft_MaxHoldPtr - (float)unit_shift;
		}
		lv_chart_set_points(apprecv_bsc->bsc_chart_obj,apprecv_bsc->maxhold_ser,apprecv_bsc->fft_MaxHoldPtr);
	}

	if(apprecv_bsc->minhold_ser != NULL)
	{
		for(i = 0;i < RECVDISLEN; i++)
		{
			recvRetrundBmToUnit(apprecv_bsc->fft_MinHoldPtr + i);
//			apprecv_bsc->fft_MinHoldPtr = apprecv_bsc->fft_MinHoldPtr - (float)unit_shift;
		}
		lv_chart_set_points(apprecv_bsc->bsc_chart_obj,apprecv_bsc->minhold_ser,apprecv_bsc->fft_MinHoldPtr);
	}

	if(apprecv_bsc->hold_ser != NULL)
	{
		for(i = 0;i < RECVDISLEN; i++)
		{
			recvRetrundBmToUnit(apprecv_bsc->fft_HoldPtr + i);
//			apprecv_bsc->fft_HoldPtr = apprecv_bsc->fft_HoldPtr - (float)unit_shift;
		}
		lv_chart_set_points(apprecv_bsc->bsc_chart_obj,apprecv_bsc->hold_ser,apprecv_bsc->fft_HoldPtr);
	}
}

/*
 *	@brief	function: traceA or traceB maxhold
 *
 */
//static int recvMarkJumpTrace(void * param)
void recvTrace_maxhold_func(void)
{
	if(apprecvSaveValue[apprecv_base_chan].trace_onoff[0] == 1)
	{
		apprecvSaveValue[apprecv_base_chan].trace_onoff[0] = 0;
		for(int i = 0;i <= 3;i++)
		{
			if(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[i] == 1)
			{
				apprecvSaveValue[apprecv_base_chan].mrk_trace_type[i] = 0;
			}
		}

		if(apprecv_bsc->maxhold_ser != NULL)
		{
			apprecv_bsc->maxhold_ser = lv_chart_del_series(apprecv_bsc->bsc_chart_obj, apprecv_bsc->maxhold_ser);
		}
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].trace_onoff[0] = 1;
		recvinit_maxhold_array(apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->fft_MaxHoldPtr,RECVDISLEN);
		apprecv_bsc->maxhold_ser = lv_chart_add_series(apprecv_bsc->bsc_chart_obj, LV_COLOR_CYAN);
		lv_chart_set_points(apprecv_bsc->bsc_chart_obj,apprecv_bsc->maxhold_ser,apprecv_bsc->fft_MaxHoldPtr);
	}
//	printf_str("apprecvSaveValue[apprecv_base_chan].trace_onoff[0]= %d\n",apprecvSaveValue[apprecv_base_chan].trace_onoff[0]);
}
void recvTrace_minhold_func(void)
{
	if(apprecvSaveValue[apprecv_base_chan].trace_onoff[1] == 1)
	{
		apprecvSaveValue[apprecv_base_chan].trace_onoff[1] = 0;
		for(int i = 0;i <= 3;i++)
		{
			if(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[i] == 2)
			{
				apprecvSaveValue[apprecv_base_chan].mrk_trace_type[i] = 0;
			}
		}
		if(apprecv_bsc->minhold_ser != NULL)
		{
			apprecv_bsc->minhold_ser = lv_chart_del_series(apprecv_bsc->bsc_chart_obj, apprecv_bsc->minhold_ser);
		}
// mrk_is_on_del_trace(p_traceAminhold_plot_array);
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].trace_onoff[1] = 1;
		recvinit_minhold_array(apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->fft_MinHoldPtr,RECVDISLEN);
		apprecv_bsc->minhold_ser = lv_chart_add_series(apprecv_bsc->bsc_chart_obj, LV_COLOR_SILVER);
		lv_chart_set_points(apprecv_bsc->bsc_chart_obj,apprecv_bsc->minhold_ser,apprecv_bsc->fft_MinHoldPtr);
	}
}

void recvTrace_hold_func(void)
{
	if(apprecvSaveValue[apprecv_base_chan].trace_onoff[2] == 1)
	{
		apprecvSaveValue[apprecv_base_chan].trace_onoff[2] = 0;
		for(int i = 0;i <= 3;i++)
		{
			if(apprecvSaveValue[apprecv_base_chan].mrk_trace_type[i] == 3)
			{
				apprecvSaveValue[apprecv_base_chan].mrk_trace_type[i] = 0;
			}
		}
		if(apprecv_bsc->hold_ser != NULL)
		{
			apprecv_bsc->hold_ser = lv_chart_del_series(apprecv_bsc->bsc_chart_obj, apprecv_bsc->hold_ser);
		}
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].trace_onoff[2] = 1;
		recvinit_hold_array(apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->fft_HoldPtr,RECVDISLEN);
		apprecv_bsc->hold_ser = lv_chart_add_series(apprecv_bsc->bsc_chart_obj, LV_COLOR_LIME);
		lv_chart_set_points(apprecv_bsc->bsc_chart_obj,apprecv_bsc->hold_ser,apprecv_bsc->fft_HoldPtr);
	}
}
void recvTrace_init_func(void)
{
//	apprecvSaveValue[apprecv_base_chan].trace_onoff[0] = 0;
	apprecvSaveValue[apprecv_base_chan].trace_onoff[1] = 0;
	apprecvSaveValue[apprecv_base_chan].trace_onoff[2] = 0;

	if(apprecvSaveValue[apprecv_base_chan].trace_onoff[0] == 1)
	{
		recvinit_maxhold_array(apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->fft_MaxHoldPtr,RECVDISLEN);
		apprecv_bsc->maxhold_ser = lv_chart_add_series(apprecv_bsc->bsc_chart_obj, LV_COLOR_CYAN);
		lv_chart_set_points(apprecv_bsc->bsc_chart_obj,apprecv_bsc->maxhold_ser,apprecv_bsc->fft_MaxHoldPtr);
	}

	if(apprecvSaveValue[apprecv_base_chan].trace_onoff[1] == 1)
	{
		recvinit_minhold_array(apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->fft_MinHoldPtr,RECVDISLEN);
		apprecv_bsc->minhold_ser = lv_chart_add_series(apprecv_bsc->bsc_chart_obj, LV_COLOR_SILVER);
		lv_chart_set_points(apprecv_bsc->bsc_chart_obj,apprecv_bsc->minhold_ser,apprecv_bsc->fft_MinHoldPtr);
	}

	if(apprecvSaveValue[apprecv_base_chan].trace_onoff[2] == 1)
	{
		recvinit_hold_array(apprecv_bsc->fft_AbsdataTemp,apprecv_bsc->fft_HoldPtr,RECVDISLEN);
		apprecv_bsc->hold_ser = lv_chart_add_series(apprecv_bsc->bsc_chart_obj, LV_COLOR_LIME);
		lv_chart_set_points(apprecv_bsc->bsc_chart_obj,apprecv_bsc->hold_ser,apprecv_bsc->fft_HoldPtr);
	}
//	printf_str("trace_onoff[0] = %d;trace_onoff[1] = %d,trace_onoff[2] = %d\n",apprecvSaveValue[apprecv_base_chan].trace_onoff[0],
//			apprecvSaveValue[apprecv_base_chan].trace_onoff[1],apprecvSaveValue[apprecv_base_chan].trace_onoff[2]);
}
static void recvMenuTraceButColorRfresh(void)
{
	recvReturnButtonColor();
	if(apprecv_bsc->maxhold_ser != NULL)
	recvMainMenu.button1->background_color_index = 4;
	if(apprecv_bsc->minhold_ser != NULL)
	recvMainMenu.button2->background_color_index = 4;
	if(apprecv_bsc->hold_ser != NULL)
	recvMainMenu.button3->background_color_index = 4;

}
static int recvMenuTraceMaxHold(void * param)
{
	recvTrace_maxhold_func();
	recvMenuTraceButColorRfresh();
	return 0;
}
static int recvMenuTraceMinHold(void * param)
{
	recvTrace_minhold_func();
	recvMenuTraceButColorRfresh();
	return 0;
}
static int recvMenuTraceHold(void * param)
{
	recvTrace_hold_func();
	recvMenuTraceButColorRfresh();
	return 0;
}
//extern void recv_CP_LEN_Exit_Win(void);
static int recv_menumore2_exit(void * param)
{
	recvHighMenu(NULL);
//	recvMenuMore2();
	return 0;
}
int recvChartline_type (void * param);
int recvMenuTrace(void * param)
{
	recvMenuTraceButColorRfresh();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_menumore2_exit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_MaxHold[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuTraceMaxHold);
	if(dpx_onoff == 0)
	{
		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_MinHold[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuTraceMinHold);
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_Hold[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuTraceHold);
	//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	}
	else
	{
		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	}
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_trace_mode[str_recv.en_lan][APP_RECEIVER_NAME],recvChartline_type);
	return 0;
}
void apprecv_clear_trace(void)
{
	if(dpx_onoff == 1)
	{
		if(apprecv_bsc->maxhold_ser != NULL)
		{
			apprecv_bsc->maxhold_ser = lv_chart_del_series(apprecv_bsc->bsc_chart_obj, apprecv_bsc->maxhold_ser);
		}
		if(apprecv_bsc->minhold_ser != NULL)
		{
			apprecv_bsc->minhold_ser = lv_chart_del_series(apprecv_bsc->bsc_chart_obj, apprecv_bsc->minhold_ser);
		}
		if(apprecv_bsc->hold_ser != NULL)
		{
			apprecv_bsc->hold_ser = lv_chart_del_series(apprecv_bsc->bsc_chart_obj, apprecv_bsc->hold_ser);
		}
	}
}
static void recvChartline_type_refresh(uint8_t type)
{
	switch(type)
	{
		case 0:lv_chart_change_type(apprecv_bsc->bsc_chart_obj,LV_CHART_TYPE_LINE);break;
//		case 1:lv_chart_change_type(apprecv_bsc->bsc_chart_obj,LV_CHART_TYPE_COLUMN);break;
		case 1:lv_chart_change_type(apprecv_bsc->bsc_chart_obj,LV_CHART_TYPE_POINT);break;
//		case 2:lv_chart_change_type(apprecv_bsc->bsc_chart_obj,LV_CHART_TYPE_VERTICAL_LINE);break;
		case 2:lv_chart_change_type(apprecv_bsc->bsc_chart_obj,LV_CHART_TYPE_POINT_ONE);break;
		case 3:lv_chart_change_type(apprecv_bsc->bsc_chart_obj,LV_CHART_TYPE_AREA);break;
//		case 4:lv_chart_change_type(apprecv_bsc->bsc_chart_obj,LV_CHART_TYPE_DXP);break;
		case 4:break;
		default:lv_chart_change_type(apprecv_bsc->bsc_chart_obj,LV_CHART_TYPE_LINE);break;
	}
}
int recvChartline_type (void * param)
{
	uint8_t type = apprecvSaveValue[apprecv_base_chan].trace_type;
	if(dpx_onoff == 0)
	{
		type++;
		if(type > 3)type = 0;
	}
	else
	{
		dpx_onoff = 0;
		itf_recv_DPX_ONOFF(dpx_onoff);
	}
	apprecvSaveValue[apprecv_base_chan].trace_type = type;
//	printf_str("type = %d\n",type);
	recvChartline_type_refresh(type);
	recvMenuTrace(param);
	return 0;
}
/***********************
 *config
 */
//static int appRecv_config(void * param)
//{
//	pubNumKey_enter_exit();
//	recvReturnButtonColor();
//	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_menumore2_exit);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_detector[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuDetSet);
//	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_Unit[str_recv.en_lan][APP_RECEIVER_NAME],recvLevSetUnit);
////	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_trace_mode[str_recv.en_lan][APP_RECEIVER_NAME],recvChartline_type);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_trace[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuTrace);
//	return 0;
//}
/***********************************************************
 *最底下的菜单**主菜单第二页和第三页
 *
 *
 *
 * *********************************************************/
/********************************************/
void recvMenuMore2(void)
{
	pubNumKey_enter_exit();
	recvReturnButtonColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_menuMore23[str_recv.en_lan][APP_RECEIVER_NAME],recvInitButtonMore);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_Port[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuSetPort);
	if(get_ct_ver_rf_status() == RB_V_4G  || get_ct_ver_rf_status() == RB_V_43G)
	{
		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_Port[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuSetPort);
	}
	else
	{
		recvModifybutton(&recvMainMenuVFO.key1,cp_recv_marker[str_recv.en_lan][APP_RECEIVER_NAME],recvMarkerMenu3_spec);
	}

	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_waterfall[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMenu);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_dpx[str_recv.en_lan][APP_RECEIVER_NAME],recv_dpx);

	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_trace[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuTrace);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_config[str_recv.en_lan][APP_RECEIVER_NAME],appRecv_config);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_detector[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuDetSet);
}
void recvLeaveReturnWF(void)
{
	recvWfMenu(NULL);
}
void recvLeaveReturnDPX(void)
{
	recv_dpx(NULL);
}
//extern static int recvMarkJumpTrace(void * param);
extern int apprecv_setAntGain(void * param);

void recvMenuMore3(void)
{
	recvReturnButtonColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_menuMore33[str_recv.en_lan][APP_RECEIVER_NAME],recvInitButtonMore);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_graphMode[str_recv.en_lan][APP_RECEIVER_NAME],recvChange_dis);
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_detector[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuDetSet);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_detector[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuDetSet);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_Unit[str_recv.en_lan][APP_RECEIVER_NAME],recvLevSetUnit);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_AntGain[str_recv.en_lan][APP_RECEIVER_NAME],apprecv_setAntGain);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_PeakList[str_recv.en_lan][APP_RECEIVER_NAME],appRecvPeakList);
//	recvModifybutton(&recvMainMenuVFO.key3,"--",NULL);
	recvModifybutton(&recvMainMenuVFO.key4,"--",NULL);
}
void recvLeaveReturnAntGain(void)
{
	apprecv_setAntGain(NULL);
}
extern void recvRefreshAgc(void);
void appRecvReSend_itf(void)
{
	itf_recv_port(apprecvSaveValue[apprecv_base_chan].input_port);
	recvGainRefATTAMPIFGainRefresh(2);
	itf_recv_refresh_main_param();
	itf_refresh_detMode();
	itf_refresh_levdetMode();
	recvRfreshDemod();
	recvRfreshDemodBW();
	init_recv_port_status();
	recvRefreshAgc();
	itf_wf_speed_set(10);
	appRecvAfRefresh_itf();
	recv_data_refresh_is_first = 0;
}
extern void recvAFBWInitDis(void);
extern void recvSqlCTDTInitDis(void);
extern void recvWfInitDis(void);
extern void recvReturnDpxMaxMinColorDisWin(void);
extern void recvReturnAntGainWin(void);
extern void recvReturnLevOffsetWin(void);
extern void recvReturnDpxColorSelWin(void);
extern void recvReturnDpxAddSunNumWin(void);
extern void recvReturnGainLimitWin(void);
void appRecv_returnWindow(uint8_t win_mode)
{
	switch(win_mode)
	{
		case 1:
			recvModuDemodInitDis();
			break;
		case 2:
			recvModuBwInitDis();
			break;
		case 3:
			recvAFBWInitDis();
			break;
		case 4:
			recvWfInitDis();
			break;
		case 5:
			recvSqlCTDTInitDis();
			break;
		case 8:
			recvReturnDpxMaxMinColorDisWin();
			break;
		case 9:
			recvReturnAntGainWin();
			break;
		case 10:
			recvReturnLevOffsetWin();
			break;
		case 11:
			recvReturnDpxColorSelWin();
			break;
		case 12:
			recvReturnDpxAddSunNumWin();
			break;
		case 13:
			recvReturnGainLimitWin();
			break;
		default:break;
	}
}

int recv_shift_marker(void * param)
{
	recvMarkerMenu3_spec(param);
	return 0;
}
/*******************************
 * encode 调用  修改button
 *
 ********************************/
bool recvEnterEcdDet_flag = false;
bool recvEnterEcdAFSoundSql_flag = false;
////// FFT  det  /////////
static int recvEcdDetEnter_Exit(void * param)
{
	recvEnterEcdDet_flag = false;//这里不能删除，递归调用
	lv_obj_set_style(apprecv_bsc->det_obj,&apprecv_bsc->menu_num_style_18);
	lv_label_set_body_draw(apprecv_bsc->det_obj,false);
	recvInitButton();
	recvEnterEcdDet_flag = false;//这里不能删除，递归调用
	return 0;
}
static void recvEcdDetEnter_Exit_onlyClearNum(void)
{
	recvEnterEcdDet_flag = false;//这里不能删除，递归调用
	lv_obj_set_style(apprecv_bsc->det_obj,&apprecv_bsc->menu_num_style_18);
	lv_label_set_body_draw(apprecv_bsc->det_obj,false);
}
static void recvChangeEcdDet(bool is_add)
{
	switch(apprecvSaveValue[apprecv_base_chan].det_mode)
	{
#ifdef USE_AUTO_PEAK_DET
		case(0):{
			if(is_add == true)
			recvDetSetNPeak(NULL);
			else
				recvDetSetAutoPeak(NULL);
		}break;
		case(1):{
			if(is_add == true)
				recvDetSetAverage(NULL);
			else
				recvDetSetPeak(NULL);
		}break;
		case(2):{
			if(is_add == true)
				recvDetSetRms(NULL);
			else
				recvDetSetNPeak(NULL);
		}break;
		case(3):{
			if(is_add == true)
				recvDetSetSample(NULL);
			else
				recvDetSetAverage(NULL);
		}break;
		case(4):{
			if(is_add == true)
				recvDetSetPeak(NULL);
			else
				recvDetSetSample(NULL);
		}break;
		case(5):{
			if(is_add == true)
				recvDetSetAutoPeak(NULL);
			else
				recvDetSetRms(NULL);
		}break;
#else
		case(0):{
			if(is_add == true)
			recvDetSetNPeak(NULL);
			else
				recvDetSetSample(NULL);
		}break;
		case(1):{
			if(is_add == true)
				recvDetSetAverage(NULL);
			else
				recvDetSetPeak(NULL);
		}break;
		case(2):{
			if(is_add == true)
				recvDetSetRms(NULL);
			else
				recvDetSetNPeak(NULL);
		}break;
		case(3):{
			if(is_add == true)
				recvDetSetSample(NULL);
			else
				recvDetSetAverage(NULL);
		}break;
		case(5):{
			if(is_add == true)
				recvDetSetPeak(NULL);
			else
				recvDetSetRms(NULL);
		}break;
#endif
	}
}
static int recvEcdDetAdd(void * param)
{
	recvChangeEcdDet(true);
	return 0;
}
static int recvEcdDetSub(void * param)
{
	recvChangeEcdDet(false);
	return 0;
}
static int recvEcdDetEnterButton(void * param)
{
	recvEnterEcdDet_flag = true;
	lv_obj_set_style(apprecv_bsc->det_obj,&apprecv_bsc->menu_bck_style_ecdsel);
	lv_label_set_body_draw(apprecv_bsc->det_obj,true);
	recvAddSubEncodeFunSet(recvEcdDetAdd,recvEcdDetSub,recvEcdDetEnter_Exit);
	return 0;
}
bool recvEnterEcdLevDet_flag = false;
////// lev  det  /////////
static int recvEcdLevDetEnter_Exit(void * param)
{
	extern int recvEncodeUpAddCommon(void * param);
	extern int recvEncodeUpSubCommon(void * param);
	recvEnterEcdLevDet_flag = false;//这里不能删除，递归调用
	lv_obj_set_style(apprecv_bsc->lev_det_obj,&apprecv_bsc->menu_num_style_18);
	lv_label_set_body_draw(apprecv_bsc->lev_det_obj,false);
//	recvCenterMenu_fun(2);
//	recvExitCentSet(param);
//	recvLEVDETEcdEnterInit();

	int recvEcdLevDETSel(void * param);
	recvAddSubEncodeFunSet(recvEncodeUpAddCommon,recvEncodeUpSubCommon,recvEcdLevDETSel);

//	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdLevDETSel);

	recvEnterEcdLevDet_flag = false;//这里不能删除，递归调用
	return 0;
}
static void recvEcdLevDetEnter_Exit_onlyClearNum(void)
{
	recvEnterEcdLevDet_flag = false;//这里不能删除，递归调用
	lv_obj_set_style(apprecv_bsc->lev_det_obj,&apprecv_bsc->menu_num_style_18);
	lv_label_set_body_draw(apprecv_bsc->lev_det_obj,false);
}
static void recvChangeEcdLevDet(bool is_add)
{
	switch(apprecvSaveValue[apprecv_base_chan].lev_det_mode)
	{
		case(0):{
			if(is_add == true)
			recvLevDetSetNPeak(NULL);
			else
				recvLevDetSetRms(NULL);
		}break;
		case(1):{
			if(is_add == true)
				recvLevDetSetAverage(NULL);
			else
				recvLevDetSetPeak(NULL);
		}break;
		case(2):{
			if(is_add == true)
				recvLevDetSetRms(NULL);
			else
				recvLevDetSetNPeak(NULL);
		}break;
		case(3):{
			if(is_add == true)
				recvLevDetSetPeak(NULL);
			else
				recvLevDetSetAverage(NULL);
		}break;
	}
}
static int recvEcdLevDetAdd(void * param)
{
	recvChangeEcdLevDet(true);
	return 0;
}
static int recvEcdLevDetSub(void * param)
{
	recvChangeEcdLevDet(false);
	return 0;
}
static int recvEcdLevDetEnterButton(void * param)
{
	recvEnterEcdLevDet_flag = true;
	lv_obj_set_style(apprecv_bsc->lev_det_obj,&apprecv_bsc->menu_bck_style_ecdsel);
	lv_label_set_body_draw(apprecv_bsc->lev_det_obj,true);
	recvAddSubEncodeFunSet(recvEcdLevDetAdd,recvEcdLevDetSub,recvEcdLevDetEnter_Exit);
	return 0;
}

//AF TOne
void recvEcdAFToneButtonAddSubReturn(void)
{
	extern int recvEncodeUpAddCommon(void * param);
	extern int recvEncodeUpSubCommon(void * param);
	int recvEcdAFToneSel(void * param);
	recvAddSubEncodeFunSet(recvEncodeUpAddCommon,recvEncodeUpSubCommon,recvEcdAFToneSel);
}
//AF LevSql
void recvEcdAFLevSqlButtonAddSubReturn(void)
{
	extern int recvEncodeUpAddCommon(void * param);
	extern int recvEncodeUpSubCommon(void * param);
	int recvEcdAFLevSqlSel(void * param);
	recvAddSubEncodeFunSet(recvEncodeUpAddCommon,recvEncodeUpSubCommon,recvEcdAFLevSqlSel);
}
//AF SoundSql
void recvEcdAFSoundSqlButtonAddSubReturn(void)
{
	extern int recvEncodeUpAddCommon(void * param);
	extern int recvEncodeUpSubCommon(void * param);
	int recvEcdAFSoundSqlSel(void * param);
	recvAddSubEncodeFunSet(recvEncodeUpAddCommon,recvEncodeUpSubCommon,recvEcdAFSoundSqlSel);
}
//AF CTCSS
void recvEcdAFCTCSSButtonAddSubReturn(void)
{
	extern int recvEncodeUpAddCommon(void * param);
	extern int recvEncodeUpSubCommon(void * param);
	int recvEcdAFCTDTSel(void * param);
	recvAddSubEncodeFunSet(recvEncodeUpAddCommon,recvEncodeUpSubCommon,recvEcdAFCTDTSel);
}
//AF CWTone
void recvEcdAFCWToneSqlButtonAddSubReturn(void)
{
	extern int recvEncodeUpAddCommon(void * param);
	extern int recvEncodeUpSubCommon(void * param);
	int recvEcdAFCWToneSel(void * param);
	recvAddSubEncodeFunSet(recvEncodeUpAddCommon,recvEncodeUpSubCommon,recvEcdAFCWToneSel);
}
//AF AGC
bool recvEnterEcdAFAGC_flag = false;

int recvEcdAFAGCEnter_Exit(void * param)
{
	extern int recvEncodeUpAddCommon(void * param);
	extern int recvEncodeUpSubCommon(void * param);
	recvEnterEcdAFAGC_flag = false;//这里不能删除，递归调用
	lv_obj_set_style(apprecv_bsc->AFms_obj[7].num_txt,&apprecv_bsc->menu_num_style_18);
	lv_label_set_body_draw(apprecv_bsc->AFms_obj[7].num_txt,false);

	int recvEcdAFAGCSel(void * param);
	recvAddSubEncodeFunSet(recvEncodeUpAddCommon,recvEncodeUpSubCommon,recvEcdAFAGCSel);
	recvEnterEcdAFAGC_flag = false;//这里不能删除，递归调用
	return 0;
}
static void recvEcdAFAGCEnter_Exit_onlyClearNum(void)
{
	recvEnterEcdAFAGC_flag = false;//这里不能删除，递归调用
	lv_obj_set_style(apprecv_bsc->AFms_obj[7].num_txt,&apprecv_bsc->menu_num_style_18);
	lv_label_set_body_draw(apprecv_bsc->AFms_obj[7].num_txt,false);
}
//extern void setAFMenu2NumButReturn(void);
static int recvEcdAFAGCEnterButton(void * param)
{
	extern int recvModuMenuAGC_add(void * param);
	extern int recvModuMenuAGC_Sub(void * param);
	recvEnterEcdAFAGC_flag = true;
	lv_obj_set_style(apprecv_bsc->AFms_obj[7].num_txt,&apprecv_bsc->menu_bck_style_ecdsel);
	lv_label_set_body_draw(apprecv_bsc->AFms_obj[7].num_txt,true);
	recvAddSubEncodeFunSet(recvModuMenuAGC_add,recvModuMenuAGC_Sub,recvEcdAFAGCEnter_Exit);
//	setAFMenu2NumButReturn();
	return 0;
}
//AF Vad
bool recvEnterEcdAFVAD_flag = false;
int recvEcdAFVADEnter_Exit(void * param)
{
	extern int recvEncodeUpAddCommon(void * param);
	extern int recvEncodeUpSubCommon(void * param);
	recvEnterEcdAFVAD_flag = false;//这里不能删除，递归调用
	lv_obj_set_style(apprecv_bsc->AFms_obj[8].num_txt,&apprecv_bsc->menu_num_style_18);
	lv_label_set_body_draw(apprecv_bsc->AFms_obj[8].num_txt,false);

	int recvEcdAFVADSel(void * param);
	recvAddSubEncodeFunSet(recvEncodeUpAddCommon,recvEncodeUpSubCommon,recvEcdAFVADSel);
	recvEnterEcdAFVAD_flag = false;//这里不能删除，递归调用
	return 0;
}
static void recvEcdAFVADEnter_Exit_onlyClearNum(void)
{
	recvEnterEcdAFVAD_flag = false;//这里不能删除，递归调用
	lv_obj_set_style(apprecv_bsc->AFms_obj[8].num_txt,&apprecv_bsc->menu_num_style_18);
	lv_label_set_body_draw(apprecv_bsc->AFms_obj[8].num_txt,false);
}
//extern void setAFMenu3NumButReturn(void);
static int recvEcdAFVADEnterButton(void * param)
{
	extern int recvModuMenuVAD_addSub(void * param);
	recvEnterEcdAFVAD_flag = true;
	lv_obj_set_style(apprecv_bsc->AFms_obj[8].num_txt,&apprecv_bsc->menu_bck_style_ecdsel);
	lv_label_set_body_draw(apprecv_bsc->AFms_obj[8].num_txt,true);
	recvAddSubEncodeFunSet(recvModuMenuVAD_addSub,recvModuMenuVAD_addSub,recvEcdAFVADEnter_Exit);
//	setAFMenu3NumButReturn();
	return 0;
}

//AF HPF
bool recvEnterEcdAFHPF_flag = false;
int recvEcdAFHPFEnter_Exit(void * param)
{
	extern int recvEncodeUpAddCommon(void * param);
	extern int recvEncodeUpSubCommon(void * param);
	recvEnterEcdAFHPF_flag = false;//这里不能删除，递归调用
	lv_obj_set_style(apprecv_bsc->AFms_obj[9].num_txt,&apprecv_bsc->menu_num_style_18);
	lv_label_set_body_draw(apprecv_bsc->AFms_obj[9].num_txt,false);

	int recvEcdAFHPFSel(void * param);
	recvAddSubEncodeFunSet(recvEncodeUpAddCommon,recvEncodeUpSubCommon,recvEcdAFHPFSel);
	recvEnterEcdAFHPF_flag = false;//这里不能删除，递归调用
	return 0;
}

static void recvEcdAFHPFEnter_Exit_onlyClearNum(void)
{
	recvEnterEcdAFHPF_flag = false;//这里不能删除，递归调用
	lv_obj_set_style(apprecv_bsc->AFms_obj[9].num_txt,&apprecv_bsc->menu_num_style_18);
	lv_label_set_body_draw(apprecv_bsc->AFms_obj[9].num_txt,false);
}

//extern void setAFMenu3NumButReturn(void);
static int recvEcdAFHPFEnterButton(void * param)
{
	extern int recvModuMenuHPF_addSub(void * param);
	recvEnterEcdAFHPF_flag = true;
	lv_obj_set_style(apprecv_bsc->AFms_obj[9].num_txt,&apprecv_bsc->menu_bck_style_ecdsel);
	lv_label_set_body_draw(apprecv_bsc->AFms_obj[9].num_txt,true);
	recvAddSubEncodeFunSet(recvModuMenuHPF_addSub,recvModuMenuHPF_addSub,recvEcdAFHPFEnter_Exit);
	return 0;
}

/**
 *
 *
 */

static bool recvModuDemodEctEnter_flag;
void recvHighlightDemodMode(void)
{
    recvModuDemodEctEnter_flag = true;
    lv_obj_set_style(apprecv_bsc->ms_obj[0].num_txt, &apprecv_bsc->menu_bck_style_ecdsel);
    lv_label_set_body_draw(apprecv_bsc->ms_obj[0].num_txt, true);
    recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter, KEY_NOR_ENTER_DOWN, recvModuMenu);
}

static int recvEcdModuDemodEnter_Exit(void*param)
{
	recvModuDemodEctEnter_flag = false;
	lv_obj_set_style(apprecv_bsc->ms_obj[0].num_txt,&apprecv_bsc->menu_bck_style_notsel);
	lv_label_set_body_draw(apprecv_bsc->ms_obj[0].num_txt,false);
	apprecvSaveValue_t *channel = &apprecvSaveValue[apprecv_base_chan];
    if (channel->demod_mode <= DEMOD_IQ)
        channel->demod_mode_analog = channel->demod_mode;
	return 0;
}
void RecvEcdNotDgtMenu_Exit(void)
{
	if(recvEnterEcdDet_flag == true)
	{
		recvEcdDetEnter_Exit(NULL);
	}
	if(recvEnterEcdLevDet_flag == true)
	{
		recvEcdLevDetEnter_Exit(NULL);
	}
	if(recvEnterEcdAFAGC_flag == true)
	{
		recvEcdAFAGCEnter_Exit(NULL);
	}
	if(recvEnterEcdAFVAD_flag == true)
	{
		recvEcdAFVADEnter_Exit(NULL);
	}

	if(recvEnterEcdAFHPF_flag == true)
	{
		recvEcdAFHPFEnter_Exit(NULL);
	}

	if(recvModuDemodEctEnter_flag == true)
	{
		recvEcdModuDemodEnter_Exit(NULL);
	}
#ifdef USE_SET_SOUNDSQL

#else
	extern int recvEcdAFSoundSqlEnter_Exit(void * param);
	if(recvEnterEcdAFSoundSql_flag == true)
	{
		recvEcdAFSoundSqlEnter_Exit(NULL);
	}
#endif
}

static void recvEcdAFSoundSqlEnter_Exit_onlyClearNum(void);
void RecvEcdNotDgtMenu_Exit_onlyClearNum(void)
{
	if(recvEnterEcdDet_flag == true)
	{
		recvEcdDetEnter_Exit_onlyClearNum();
	}
	if(recvEnterEcdLevDet_flag == true)
	{
		recvEcdLevDetEnter_Exit_onlyClearNum();
	}
	if(recvEnterEcdAFAGC_flag == true)
	{
		recvEcdAFAGCEnter_Exit_onlyClearNum();
	}
	if(recvEnterEcdAFVAD_flag == true)
	{
		recvEcdAFVADEnter_Exit_onlyClearNum();
	}
	if(recvEnterEcdAFHPF_flag == true)
	{
		recvEcdAFHPFEnter_Exit_onlyClearNum();
	}
#ifdef USE_SET_SOUNDSQL

#else
	if(recvEnterEcdAFSoundSql_flag == true)
	{
		recvEcdAFSoundSqlEnter_Exit_onlyClearNum();
	}
#endif
}
/*******************************
 * encode 调用
 *
 ********************************/

int recvEcdATTSel(void * param)
{
#ifdef USE_OLD_GAIN
	recvLevMenu_spec(param);
	recv_levAttAmp(param);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdATTSel);
#endif
	return 0;
}

int recvEcdREFSel(void * param)
{
	recvLevMenu_spec(param);
	recv_RefLev(param);
	return 0;
}

int recvEcdAMPSel(void * param)
{
#ifdef USE_OLD_GAIN
	recvLevMenu_spec(param);
	recv_levAmpOnly(param);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAMPSel);
#endif
	return 0;
}

int recvEcdCENTERSel(void * param)
{
	recvCenterMenu_fun(0);
	recvCentSpec(param);
	return 0;
}
int recvEcdSPANSel(void * param)
{
	recvCenterMenu_fun(1);
	recvSpanSpec(param);
	return 0;
}

int recvEcdRBWSel(void * param)
{
	recvCenterMenu_fun(1);
	recvRBWMenu(param);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdRBWSel);
	return 0;
}

int recvEcdDETSel(void * param)
{
//	recvCenterMenu_fun(2);
//	recvExitCentSet(param);
//	recvMenuDetSet(param);
	recvEcdDetEnterButton(param);
	return 0;
}

int recvEcdLevDETSel(void * param)
{
	//扩展可添加该三行
//	extern int recvModuMenu_Enter(void * param);
//	recvModuMenu_Enter(param);
//	recvMenuLevDetSet(param);
	if((apprecv_bsc->EnterModu_flag == true) || (apprecv_bsc->DisModu_flag == true))
	{

	}
	else
	{
		recvCenterMenu_fun(2);
		recvExitCentSet(param);
		recvLEVDETEcdEnterInit();
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdLevDETSel);
	}
	recvEcdLevDetEnterButton(param);
	return 0;
}
/*
 * 单独为这个函数定制选择程序
 *还有shift_demod
 * recv_shift_demod
 */
int recvEcdDemodSel(void * param)
{
    recvModuDemodEctEnter();
    return 0;
}

int recvEcdDemodBwSel(void * param)
{
	recvModuDemodBWMenu(param);
	return 0;
}
//
/*
 * AF Ecd
 *
 */
int recvEcdAFBwSel(void * param)
{
	extern int recvAFAFBWMenu(void * param);
	recvAFAFBWMenu(param);
	return 0;
}

int recvEcdAFVolSel(void * param)
{
	extern int appRecvAFVol(void * param);
	appRecvAFVol(param);
	return 0;
}

int recvEcdAFToneSel(void * param)
{
	extern int recvAFTONE_select(void* param);
	recvAFTONE_select(param);
	return 0;
}
int recvEcdAFLevSqlSel(void * param)
{
	extern int recvLevSql_select(void* param);
	recvLevSql_select(param);
	return 0;
}

//int recvEcdAFCTCSSSel(void * param)
//{
//	extern int recvCTCSS_select(void* param);
//	recvCTCSS_select(param);
//	return 0;
//}
int recvEcdAFCTDTSel(void * param)
{
	extern int recvCTDT_select(void * param);
	recvCTDT_select(param);
	return 0;
}
#ifndef USE_SET_SOUNDSQL

int recvEcdAFSoundSqlEnter_Exit(void * param)
{
	extern int recvEncodeUpAddCommon(void * param);
	extern int recvEncodeUpSubCommon(void * param);
	recvEnterEcdAFSoundSql_flag = false;//这里不能删除，递归调用
	lv_obj_set_style(apprecv_bsc->AFms_obj[4].num_txt,&apprecv_bsc->menu_num_style_18);
	lv_label_set_body_draw(apprecv_bsc->AFms_obj[4].num_txt,false);

	int recvEcdAFSoundSqlSel(void * param);
	recvAddSubEncodeFunSet(recvEncodeUpAddCommon,recvEncodeUpSubCommon,recvEcdAFSoundSqlSel);
	recvEnterEcdAFSoundSql_flag = false;//这里不能删除，递归调用
	return 0;
}
static void recvEcdAFSoundSqlEnter_Exit_onlyClearNum(void)
{
	recvEnterEcdAFSoundSql_flag = false;//这里不能删除，递归调用
	lv_obj_set_style(apprecv_bsc->AFms_obj[4].num_txt,&apprecv_bsc->menu_num_style_18);
	lv_label_set_body_draw(apprecv_bsc->AFms_obj[4].num_txt,false);
}
static int recvEcdAFSoundSqlEnterButton(void * param)
{
	extern int intrecvMenuSoundSql_addSub(void * param);
//	extern int recvModuMenuSoundSql(void * param);
	recvEnterEcdAFSoundSql_flag = true;
	lv_obj_set_style(apprecv_bsc->AFms_obj[4].num_txt,&apprecv_bsc->menu_bck_style_ecdsel);
	lv_label_set_body_draw(apprecv_bsc->AFms_obj[4].num_txt,true);
	recvAddSubEncodeFunSet(intrecvMenuSoundSql_addSub,intrecvMenuSoundSql_addSub,recvEcdAFSoundSqlEnter_Exit);
	return 0;
}
#endif
int recvEcdAFSoundSqlSel(void * param)
{
#ifdef USE_SET_SOUNDSQL
	extern int recvSoundSql_select(void* param);
	recvSoundSql_select(param);
#else
	recvEcdAFSoundSqlEnterButton(param);
#endif
	return 0;
}

int recvEcdAFCWToneSel(void * param)
{
	extern int recvAFcwTONE(void* param);
	recvAFcwTONE(param);
	return 0;
}

int recvEcdAFAGCSel(void * param)
{
	recvEcdAFAGCEnterButton(param);
	return 0;
}
int recvEcdAFVADSel(void * param)
{
	recvEcdAFVADEnterButton(param);
	return 0;
}

int recvEcdAFHPFSel(void * param)
{
	recvEcdAFHPFEnterButton(param);
	return 0;
}


void recvEcdSetInitChange(uint8_t ID,bool isOld)
{
	if(isOld == false)
	{
		switch(ID)
		{
		case(1):{
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdATTSel);
				break;
			}
			case(2):{
					recvRefLevADgtKeyInit(1);
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdREFSel);
				break;
			}
			case(3):{
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAMPSel);
				break;
			}
			case(4):{
					recvCenterDgtKeyInit(1);
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdCENTERSel);
				break;
			}
			case(5):{
					recvSpanDgtKeyInit(1);
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdSPANSel);
				break;
			}
			case(6):{
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdRBWSel);
				break;
			}
			case(7):{
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdDETSel);
				break;
			}
			case(8):{
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdLevDETSel);
				break;
			}
			case(20):{
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdDemodSel);
				break;
			}
			case(21):{
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdDemodBwSel);
				break;
			}
			case(30):{
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFBwSel);
				break;
			}
			case(31):{
				extern void recvAFVolManualDgtKeyInit_ecdSet(void);
					recvAFVolManualDgtKeyInit_ecdSet();
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFVolSel);
				break;
			}
			case(32):{
					extern void recvAFToneManualDgtKeyInit_ecdSet(void);
					recvAFToneManualDgtKeyInit_ecdSet();
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFToneSel);
				break;
			}
			case(33):{
					extern void recvLevSqlManualDgtKeyInit_ecdSet(void);
					recvLevSqlManualDgtKeyInit_ecdSet();
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFLevSqlSel);
				break;
			}
			case(34):{
//					recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvEcdAFSoundSqlSel);
				break;
			}
			case(35):{
//				extern void recvCTCSSManualDgtKeyInit_ecdSet(void);
//				recvCTCSSManualDgtKeyInit_ecdSet();
				break;
			}
			case(36):{
				extern void recvAFcwToneManualDgtKeyInit_ecdSet(void);
				recvAFcwToneManualDgtKeyInit_ecdSet();
				break;
			}
			case(37):{

				break;
			}
			case(38):{

				break;
			}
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
