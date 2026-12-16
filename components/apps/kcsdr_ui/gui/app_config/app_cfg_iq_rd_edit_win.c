#include "../common/ui_text_fit.h"
#include "app_cfg_iq_rd_edit_win.h"
#include "math.h"
static  char *pub_lan_ok[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
 {
 	/// English
 	{"Ok"},
 	/// Chinese simplified
 	{"确定"},
 	/// Chinese traditional
 	{""},
 };
static  char *pub_lan_back[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
 {
 	/// English
 	{"Back"},
 	/// Chinese simplified
 	{"返回"},
 	/// Chinese traditional
 	{""},
 };

static  char *pub_lan_start[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
 {
 	/// English
 	{"Start"},
 	/// Chinese simplified
 	{"起始"},
 	/// Chinese traditional
 	{""},
 };

static  char *pub_lan_start1[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
 {
 	/// English
 	{"Play"},
 	/// Chinese simplified
 	{"播放"},
 	/// Chinese traditional
 	{""},
 };

static  char *pub_lan_pause[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
 {
 	/// English
 	{"Pause"},
 	/// Chinese simplified
 	{"暂停"},
 	/// Chinese traditional
 	{""},
 };


static  char *pub_lan_stop[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
 {
 	/// English
 	{"Stop"},
 	/// Chinese simplified
 	{"结束"},
 	/// Chinese traditional
 	{""},
 };

static  char *pub_lan_stop1[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
 {
 	/// English
 	{"Stop"},
 	/// Chinese simplified
 	{"停止"},
 	/// Chinese traditional
 	{""},
 };

static  char *pub_lan_step[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
 {
 	/// English
 	{"Step"},
 	/// Chinese simplified
 	{"步进"},
 	/// Chinese traditional
 	{""},
 };

static  char *pub_lan_step_change[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
 {
 	/// English
 	{"Step"},
 	/// Chinese simplified
 	{"步进切换"},
 	/// Chinese traditional
 	{""},
 };

static  char *pub_lan_step_changed[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
 {
 	/// English
 	{"Step Changed"},
 	/// Chinese simplified
 	{"步进已改变"},
 	/// Chinese traditional
 	{""},
 };
static uint8_t step_change_flag = 0;
static uint8_t enter_style = 0;
static void cfg_out_point(char * txt);

typedef struct{
lv_style_t win_top_style;
lv_style_t win_cnt_style;
lv_style_t win_cnt_style1;

lv_obj_t * win_topBck_obj;
lv_obj_t * win_topLab_obj;



lv_obj_t * win_cntBck_obj;
lv_obj_t * win_cntLab_obj;
lv_obj_t * win_cntLab2_obj;

lv_obj_t * win_base_time_bar_obj;
lv_style_t win_base_time_bar_style;
lv_style_t win_base_time_move_style;
lv_style_t win_base_time_move_style_nsel;

lv_style_t win_base_marker_move_style;
lv_style_t win_base_marker_move_style_nsel;

lv_obj_t * win_start_time_down_obj;
lv_obj_t * win_stop_time_down_obj;

lv_obj_t * win_start_time_move_obj;
lv_obj_t * win_stop_time_move_obj;

lv_obj_t * win_start_marker_move_obj;
lv_obj_t * win_stop_marker_move_obj;

lv_obj_t * win_start_line_move_obj;
lv_obj_t * win_stop_line_move_obj;

lv_obj_t * win_step_obj;
bool is_start;

lv_obj_t * icon_play;
lv_obj_t * icon_stop;
char filePath[200];

}WinMsg_iqrd_str_t;

WinMsg_iqrd_t WinMsg_iqrd;
static WinMsg_iqrd_str_t * WinMsg_iqrd_str = NULL;
static lv_point_t bck_line_points_start[2] = {{40,60},{40,120}};
static lv_point_t bck_line_points_stop[2] = {{760,60},{760,120}};
static float edit_step = 0.01;
static void WinMsg_iqrd_move_barMarkerTime_refresh(int start_pos,int stop_pos,bool sel_is_start,uint8_t style);
static void WinMag_iqrd_intercept_refresh(void);
#ifdef USE_LARGE_ICON
LV_IMG_DECLARE(img_lv_demo_music_btn_play1);
LV_IMG_DECLARE(img_lv_demo_music_btn_pause1);
#else
LV_IMG_DECLARE(img_lv_demo_music_btn_play);
LV_IMG_DECLARE(img_lv_demo_music_btn_pause);
#endif

static void refresh_playback_icon(bool is_stop)
{
	if(is_stop)
	{

		WinMsg_iqrd_str->win_base_time_bar_style.body.grad_color = LV_COLOR_MAKE(0x80, 0x80, 0x80);
		WinMsg_iqrd_str->win_base_time_bar_style.body.main_color = LV_COLOR_MAKE(0x80, 0x80, 0x80);
		lv_obj_set_style(WinMsg_iqrd_str->win_base_time_bar_obj, &WinMsg_iqrd_str->win_base_time_bar_style);

		lv_obj_set_hidden(WinMsg_iqrd_str->icon_play,true);
		lv_obj_set_hidden(WinMsg_iqrd_str->icon_stop,true);
	}
	else
	{
		WinMsg_iqrd_str->win_base_time_bar_style.body.grad_color = LV_COLOR_MAKE(45, 173, 105);
		WinMsg_iqrd_str->win_base_time_bar_style.body.main_color = LV_COLOR_MAKE(45, 173, 105);
		lv_obj_set_style(WinMsg_iqrd_str->win_base_time_bar_obj, &WinMsg_iqrd_str->win_base_time_bar_style);

		lv_obj_set_hidden(WinMsg_iqrd_str->icon_play,true);
		lv_obj_set_hidden(WinMsg_iqrd_str->icon_stop,true);
	}
}
void WinMsg_iqrd_init(char *str_top,char * str_cnt,uint8_t style,cfg_dcmt_struct *cfg_dcmt)
{
	if(WinMsg_iqrd_str == NULL)
	{
		WinMsg_iqrd_str = (WinMsg_iqrd_str_t*)malloc(sizeof(WinMsg_iqrd_str_t));
		memset(WinMsg_iqrd_str, 0, sizeof(WinMsg_iqrd_str_t));
	}
	snprintf(WinMsg_iqrd_str->filePath,200,"%s",cfg_dcmt->dcmt_list_now_ptr->file_path);
	printf_str("filepath :%s\n",WinMsg_iqrd_str->filePath);
	enter_style = style;
	lv_style_copy(&WinMsg_iqrd_str->win_top_style, &lv_style_pretty);
	WinMsg_iqrd_str->win_top_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	WinMsg_iqrd_str->win_top_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	WinMsg_iqrd_str->win_top_style.text.letter_space = 2;
	WinMsg_iqrd_str->win_top_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	WinMsg_iqrd_str->win_top_style.body.border.width = 0;
	WinMsg_iqrd_str->win_top_style.body.padding.hor = 0;
	WinMsg_iqrd_str->win_top_style.body.padding.ver = 0;
	WinMsg_iqrd_str->win_top_style.body.radius = 0;

	lv_style_copy(&WinMsg_iqrd_str->win_cnt_style, &WinMsg_iqrd_str->win_top_style);
	WinMsg_iqrd_str->win_cnt_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	WinMsg_iqrd_str->win_cnt_style.text.font = &kcfont30_genp;

	lv_style_copy(&WinMsg_iqrd_str->win_cnt_style1, &WinMsg_iqrd_str->win_cnt_style);
	WinMsg_iqrd_str->win_cnt_style1.text.font = &kcfont40_genp;


	lv_style_copy(&WinMsg_iqrd_str->win_base_time_bar_style, &WinMsg_iqrd_str->win_cnt_style);
	WinMsg_iqrd_str->win_base_time_bar_style.body.grad_color = LV_COLOR_MAKE(0x80, 0x80, 0x80);
	WinMsg_iqrd_str->win_base_time_bar_style.body.main_color = LV_COLOR_MAKE(0x80, 0x80, 0x80);
	WinMsg_iqrd_str->win_base_time_bar_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);

	lv_style_copy(&WinMsg_iqrd_str->win_base_time_move_style, &WinMsg_iqrd_str->win_base_time_bar_style);
	WinMsg_iqrd_str->win_base_time_move_style.body.grad_color = LV_COLOR_BLUE;
	WinMsg_iqrd_str->win_base_time_move_style.body.main_color = LV_COLOR_BLUE;
	WinMsg_iqrd_str->win_base_time_move_style.text.color = LV_COLOR_BLUE;
	WinMsg_iqrd_str->win_base_time_move_style.line.color = LV_COLOR_BLUE;
	WinMsg_iqrd_str->win_base_time_move_style.text.font = &kcfont30_genp;

	lv_style_copy(&WinMsg_iqrd_str->win_base_time_move_style_nsel, &WinMsg_iqrd_str->win_base_time_move_style);
	WinMsg_iqrd_str->win_base_time_move_style_nsel.text.color = LV_COLOR_BLACK;
	WinMsg_iqrd_str->win_base_time_move_style_nsel.line.color = LV_COLOR_BLACK;


	lv_style_copy(&WinMsg_iqrd_str->win_base_marker_move_style, &WinMsg_iqrd_str->win_base_time_move_style);
	WinMsg_iqrd_str->win_base_marker_move_style.text.font = &lv_font_dejavu_30;

	lv_style_copy(&WinMsg_iqrd_str->win_base_marker_move_style_nsel, &WinMsg_iqrd_str->win_base_marker_move_style);
	WinMsg_iqrd_str->win_base_marker_move_style_nsel.text.color = LV_COLOR_BLACK;
	WinMsg_iqrd_str->win_base_marker_move_style_nsel.line.color = LV_COLOR_BLACK;

	WinMsg_iqrd_str->win_topBck_obj = lv_obj_create(WinMsg_iqrd.now_father_obj,NULL);
	lv_obj_set_style(WinMsg_iqrd_str->win_topBck_obj, &WinMsg_iqrd_str->win_top_style);
	lv_obj_set_size(WinMsg_iqrd_str->win_topBck_obj, 800, 30);
	lv_obj_set_pos(WinMsg_iqrd_str->win_topBck_obj,0,WinMsg_iqrd.y_pos);


	WinMsg_iqrd_str->win_topLab_obj = lv_label_create(WinMsg_iqrd_str->win_topBck_obj,NULL);
	lv_obj_set_style(WinMsg_iqrd_str->win_topLab_obj, &WinMsg_iqrd_str->win_top_style);
	lv_obj_set_pos(WinMsg_iqrd_str->win_topLab_obj,10,3);
	ui_file_label(WinMsg_iqrd_str->win_topLab_obj, str_top, 780);


	WinMsg_iqrd_str->win_cntBck_obj = lv_obj_create(WinMsg_iqrd.now_father_obj,NULL);
	lv_obj_set_style(WinMsg_iqrd_str->win_cntBck_obj, &lv_style_plain);
	lv_obj_set_size(WinMsg_iqrd_str->win_cntBck_obj, 800, 420 - WinMsg_iqrd.y_pos -30);
	lv_obj_set_pos(WinMsg_iqrd_str->win_cntBck_obj,0,WinMsg_iqrd.y_pos + 30);


	WinMsg_iqrd_str->win_cntLab_obj = lv_label_create(WinMsg_iqrd_str->win_cntBck_obj,NULL);
	lv_obj_set_style(WinMsg_iqrd_str->win_cntLab_obj, &WinMsg_iqrd_str->win_cnt_style);
	lv_obj_set_pos(WinMsg_iqrd_str->win_cntLab_obj,10,10);
	lv_label_set_recolor(WinMsg_iqrd_str->win_cntLab_obj, true);

	if(style == 1)
	{
		lv_obj_set_hidden(WinMsg_iqrd_str->win_cntLab_obj,true);
	}


	char top_buf[50];
	WinMsg_iqrd_str->win_cntLab2_obj = lv_label_create(WinMsg_iqrd_str->win_cntBck_obj,NULL);
	lv_obj_set_style(WinMsg_iqrd_str->win_cntLab2_obj, &WinMsg_iqrd_str->win_cnt_style);
	snprintf(top_buf,50,"%s:%.2fs",config_cp_lan_max_time[str_config.en_lan][APP_CONFIG_NAME],WinMsg_iqrd.max_time);
	lv_label_set_text(WinMsg_iqrd_str->win_cntLab2_obj, top_buf);
	lv_obj_set_pos(WinMsg_iqrd_str->win_cntLab2_obj,410,10);
	lv_label_set_recolor(WinMsg_iqrd_str->win_cntLab2_obj, true);

	if(style == 1)
	{
		lv_obj_set_hidden(WinMsg_iqrd_str->win_cntLab2_obj,true);
	}

	WinMsg_iqrd_str->win_base_time_bar_obj = lv_obj_create(WinMsg_iqrd_str->win_cntBck_obj,NULL);
	lv_obj_set_style(WinMsg_iqrd_str->win_base_time_bar_obj, &WinMsg_iqrd_str->win_base_time_bar_style);
	lv_obj_set_size(WinMsg_iqrd_str->win_base_time_bar_obj, 720, 25);


//	if(style == 0)
//	{
//		lv_obj_set_pos(WinMsg_iqrd_str->win_base_time_bar_obj,40,80);
//	}
//	else if(style == 1)
//	{
		lv_obj_set_pos(WinMsg_iqrd_str->win_base_time_bar_obj,40,320-WinMsg_iqrd.y_pos);
//	}


	WinMsg_iqrd_str->win_start_time_down_obj = lv_label_create(WinMsg_iqrd_str->win_cntBck_obj,NULL);
	lv_obj_set_style(WinMsg_iqrd_str->win_start_time_down_obj, &WinMsg_iqrd_str->win_base_time_bar_style);
	lv_label_set_text(WinMsg_iqrd_str->win_start_time_down_obj,"0.00s");
	lv_obj_align(WinMsg_iqrd_str->win_start_time_down_obj,WinMsg_iqrd_str->win_cntBck_obj,LV_ALIGN_IN_BOTTOM_LEFT,20,0);

	if(style == 1)
	{
		lv_obj_set_hidden(WinMsg_iqrd_str->win_start_time_down_obj,true);
	}

	WinMsg_iqrd_str->win_stop_time_down_obj = lv_label_create(WinMsg_iqrd_str->win_cntBck_obj,NULL);
	lv_obj_set_style(WinMsg_iqrd_str->win_stop_time_down_obj, &WinMsg_iqrd_str->win_base_time_bar_style);
	snprintf(top_buf,50,"%.2fs",WinMsg_iqrd.file_time);
	lv_label_set_text(WinMsg_iqrd_str->win_stop_time_down_obj,top_buf);
	lv_obj_align(WinMsg_iqrd_str->win_stop_time_down_obj,WinMsg_iqrd_str->win_cntBck_obj,LV_ALIGN_IN_BOTTOM_RIGHT,-20,0);

	WinMsg_iqrd_str->win_step_obj = lv_label_create(WinMsg_iqrd_str->win_cntBck_obj,NULL);
	lv_obj_set_style(WinMsg_iqrd_str->win_step_obj, &WinMsg_iqrd_str->win_base_time_bar_style);


	WinMsg_iqrd_str->win_start_marker_move_obj = lv_label_create(WinMsg_iqrd_str->win_cntBck_obj, NULL);
	lv_label_set_text(WinMsg_iqrd_str->win_start_marker_move_obj, SYMBOL_MARKER);

	WinMsg_iqrd_str->win_stop_marker_move_obj = lv_label_create(WinMsg_iqrd_str->win_cntBck_obj, NULL);
	lv_label_set_text(WinMsg_iqrd_str->win_stop_marker_move_obj, SYMBOL_MARKER);

	WinMsg_iqrd_str->win_start_line_move_obj = lv_line_create(WinMsg_iqrd_str->win_cntBck_obj, NULL);//创建
	lv_obj_set_top(WinMsg_iqrd_str->win_start_line_move_obj,true);

	WinMsg_iqrd_str->win_stop_line_move_obj = lv_line_create(WinMsg_iqrd_str->win_cntBck_obj, NULL);//创建
	lv_obj_set_top(WinMsg_iqrd_str->win_stop_line_move_obj,true);

	WinMsg_iqrd_str->win_start_time_move_obj = lv_label_create(WinMsg_iqrd_str->win_cntBck_obj,NULL);
	WinMsg_iqrd_str->win_stop_time_move_obj = lv_label_create(WinMsg_iqrd_str->win_cntBck_obj,NULL);

	if(style == 1)
	{
		lv_obj_set_hidden(WinMsg_iqrd_str->win_stop_marker_move_obj,true);
		lv_obj_set_hidden(WinMsg_iqrd_str->win_stop_line_move_obj,true);
		lv_obj_set_hidden(WinMsg_iqrd_str->win_stop_time_move_obj,true);
		edit_step = 1;
	}

	WinMsg_iqrd_str->is_start = true;

	WinMag_iqrd_intercept_refresh();
	WinMsg_iqrd_move_barMarkerTime_refresh(0,720,WinMsg_iqrd_str->is_start,style);
	WinMsg_iqrd_str_button(style);

	WinMsg_iqrd_str->icon_play = lv_img_create(WinMsg_iqrd_str->win_cntBck_obj,NULL);
#ifdef USE_LARGE_ICON
	lv_img_set_src(WinMsg_iqrd_str->icon_play, &img_lv_demo_music_btn_play1);
	lv_obj_set_pos(WinMsg_iqrd_str->icon_play,320,300 - WinMsg_iqrd.y_pos - 120);
#else

	lv_img_set_src(WinMsg_iqrd_str->icon_play, &img_lv_demo_music_btn_play);
	lv_obj_set_pos(WinMsg_iqrd_str->icon_play,370,300 - WinMsg_iqrd.y_pos - 80);
#endif

	step_change_flag = 0;

	WinMsg_iqrd_str->icon_stop = lv_img_create(WinMsg_iqrd_str->win_cntBck_obj,NULL);
#ifdef USE_LARGE_ICON
	lv_img_set_src(WinMsg_iqrd_str->icon_stop, &img_lv_demo_music_btn_pause1);
	lv_obj_set_pos(WinMsg_iqrd_str->icon_stop,320,300 - WinMsg_iqrd.y_pos - 120);
#else
	lv_img_set_src(WinMsg_iqrd_str->icon_stop, &img_lv_demo_music_btn_pause);
	lv_obj_set_pos(WinMsg_iqrd_str->icon_stop,370,300 - WinMsg_iqrd.y_pos - 80);
#endif

	refresh_playback_icon(true);

	if(style == 1)
	{
		return_runstop_func_baseFunction();
	}
	return;
}
static void WinMsg_iqrd_move_barMarkerTime_refresh(int start_pos,int stop_pos,bool sel_is_start,uint8_t style)
{
		bck_line_points_start[0].x = 40+start_pos;//{{40,60},{40,120}};
		bck_line_points_start[0].y = 300 - WinMsg_iqrd.y_pos;
		bck_line_points_start[1].x = 40+start_pos;
		bck_line_points_start[1].y = 300 - WinMsg_iqrd.y_pos + 60 ;
		lv_line_set_points(WinMsg_iqrd_str->win_start_line_move_obj ,bck_line_points_start,2);
		lv_obj_set_pos(WinMsg_iqrd_str->win_start_marker_move_obj,40-7+start_pos,300 - WinMsg_iqrd.y_pos);

		bck_line_points_stop[0].x = 40+stop_pos;//{{760,60},{760,120}};
		bck_line_points_stop[0].y = 300 - WinMsg_iqrd.y_pos;
		bck_line_points_stop[1].x = 40+stop_pos;
		bck_line_points_stop[1].y = 300 - WinMsg_iqrd.y_pos + 60;
		lv_line_set_points(WinMsg_iqrd_str->win_stop_line_move_obj ,bck_line_points_stop,2);
		lv_obj_set_pos(WinMsg_iqrd_str->win_stop_marker_move_obj,40+stop_pos-7,300 - WinMsg_iqrd.y_pos);

		if(sel_is_start == true)
		{
			lv_label_set_style(WinMsg_iqrd_str->win_start_marker_move_obj, &WinMsg_iqrd_str->win_base_marker_move_style);
			lv_label_set_style(WinMsg_iqrd_str->win_stop_marker_move_obj, &WinMsg_iqrd_str->win_base_marker_move_style_nsel);
			lv_line_set_style(WinMsg_iqrd_str->win_start_line_move_obj , &WinMsg_iqrd_str->win_base_time_move_style);
			lv_line_set_style(WinMsg_iqrd_str->win_stop_line_move_obj , &WinMsg_iqrd_str->win_base_time_move_style_nsel);
			lv_obj_set_style(WinMsg_iqrd_str->win_start_time_move_obj, &WinMsg_iqrd_str->win_base_time_move_style);
			lv_obj_set_style(WinMsg_iqrd_str->win_stop_time_move_obj, &WinMsg_iqrd_str->win_base_time_move_style_nsel);
		}
		else
		{
			lv_label_set_style(WinMsg_iqrd_str->win_start_marker_move_obj, &WinMsg_iqrd_str->win_base_marker_move_style_nsel);
			lv_label_set_style(WinMsg_iqrd_str->win_stop_marker_move_obj, &WinMsg_iqrd_str->win_base_marker_move_style);
			lv_line_set_style(WinMsg_iqrd_str->win_start_line_move_obj , &WinMsg_iqrd_str->win_base_time_move_style_nsel);
			lv_line_set_style(WinMsg_iqrd_str->win_stop_line_move_obj , &WinMsg_iqrd_str->win_base_time_move_style);
			lv_obj_set_style(WinMsg_iqrd_str->win_start_time_move_obj, &WinMsg_iqrd_str->win_base_time_move_style_nsel);
			lv_obj_set_style(WinMsg_iqrd_str->win_stop_time_move_obj, &WinMsg_iqrd_str->win_base_time_move_style);
		}


	if(stop_pos - start_pos > 180)
	{
		lv_obj_align(WinMsg_iqrd_str->win_stop_time_move_obj,WinMsg_iqrd_str->win_stop_marker_move_obj,LV_ALIGN_OUT_LEFT_TOP,-4,-15);
		lv_obj_align(WinMsg_iqrd_str->win_start_time_move_obj,WinMsg_iqrd_str->win_start_marker_move_obj,LV_ALIGN_OUT_RIGHT_TOP,4,-15);
	}
	else if(stop_pos > 650)
	{
		lv_obj_align(WinMsg_iqrd_str->win_stop_time_move_obj,WinMsg_iqrd_str->win_stop_marker_move_obj,LV_ALIGN_OUT_RIGHT_TOP,-45,-35);
		lv_obj_align(WinMsg_iqrd_str->win_start_time_move_obj,WinMsg_iqrd_str->win_start_marker_move_obj,LV_ALIGN_OUT_LEFT_TOP,-4,-15);
	}
	else if(start_pos < 70)
	{
		lv_obj_align(WinMsg_iqrd_str->win_stop_time_move_obj,WinMsg_iqrd_str->win_stop_marker_move_obj,LV_ALIGN_OUT_RIGHT_TOP,4,-15);
		lv_obj_align(WinMsg_iqrd_str->win_start_time_move_obj,WinMsg_iqrd_str->win_start_marker_move_obj,LV_ALIGN_OUT_LEFT_TOP,45,-25);
	}
	else
	{
		lv_obj_align(WinMsg_iqrd_str->win_stop_time_move_obj,WinMsg_iqrd_str->win_stop_marker_move_obj,LV_ALIGN_OUT_RIGHT_TOP,4,-15);
		lv_obj_align(WinMsg_iqrd_str->win_start_time_move_obj,WinMsg_iqrd_str->win_start_marker_move_obj,LV_ALIGN_OUT_LEFT_TOP,-4,-15);
	}
	if(enter_style == 1)
	{
		lv_obj_align(WinMsg_iqrd_str->win_start_time_move_obj,WinMsg_iqrd_str->win_cntBck_obj,LV_ALIGN_IN_BOTTOM_LEFT,20,0);
	}
}

static void WinMag_iqrd_intercept_refresh(void)
{
	char top_buf[100];
	if(WinMsg_iqrd.stop_time - WinMsg_iqrd.start_time < WinMsg_iqrd.max_time)
	{
		snprintf(top_buf,100,"%s:%.2fs",config_cp_lan_addedit[str_config.en_lan][APP_CONFIG_NAME],WinMsg_iqrd.stop_time - WinMsg_iqrd.start_time);
	}
	else
	{
		snprintf(top_buf,100,"%s:#FF0000 %.2fs(%s)#",config_cp_lan_addedit[str_config.en_lan][APP_CONFIG_NAME],WinMsg_iqrd.stop_time - WinMsg_iqrd.start_time
				,config_cp_lan_sys_Error[str_config.en_lan][APP_CONFIG_NAME]);
	}
	lv_label_set_text(WinMsg_iqrd_str->win_cntLab_obj,top_buf);

	snprintf(top_buf,100,"%.2fs",WinMsg_iqrd.start_time);
	lv_label_set_text(WinMsg_iqrd_str->win_start_time_move_obj,top_buf);

	snprintf(top_buf,50,"%.2fs",WinMsg_iqrd.stop_time);
	lv_label_set_text(WinMsg_iqrd_str->win_stop_time_move_obj,top_buf);

	snprintf(top_buf,50,"%s:%.2fs",pub_lan_step[str_config.en_lan][APP_CONFIG_NAME],edit_step);
	lv_label_set_text(WinMsg_iqrd_str->win_step_obj,top_buf);
	lv_obj_align(WinMsg_iqrd_str->win_step_obj,WinMsg_iqrd_str->win_cntBck_obj,LV_ALIGN_IN_BOTTOM_MID,0,0);
}
void WinMsg_iqrd_refresh(char *str_cnt)
{
	lv_label_set_text(WinMsg_iqrd_str->win_cntLab_obj, str_cnt);
	lv_obj_set_pos(WinMsg_iqrd_str->win_cntLab_obj,10,10);
}

static void change_point(int(**oldfun)(void * param),int(*newfun)(void * param))
{
	*oldfun = newfun;
}
static int press_ok(void *param)
{
	if(WinMsg_iqrd.stop_time - WinMsg_iqrd.start_time > WinMsg_iqrd.max_time)
	{
		return 0;
	}
	if(WinMsg_iqrd_str != NULL)
	{
	  lv_obj_del(WinMsg_iqrd_str->win_topBck_obj);
	  lv_obj_del(WinMsg_iqrd_str->win_cntBck_obj);
	  free(WinMsg_iqrd_str);
	  WinMsg_iqrd_str = NULL;
	}
	if(WinMsg_iqrd.enter_fun != NULL)
	WinMsg_iqrd.enter_fun();
	return 0;
}

static int press_back(void *param)
{
	if(enter_style == 1)
	{
		int enum_data=0;
		runstopfun(&enum_data);
	}

	if(WinMsg_iqrd_str != NULL)
	{
	  lv_obj_del(WinMsg_iqrd_str->win_topBck_obj);
	  lv_obj_del(WinMsg_iqrd_str->win_cntBck_obj);
	  free(WinMsg_iqrd_str);
	  WinMsg_iqrd_str = NULL;
	}

	if(enter_style == 1)
	{
		clear_runstop_func_baseFunction();
		enter_style = 0;
	}



	WinMsg_iqrd.back_fun();
	return 0;
}

static uint8_t WinMsg_iqrdStepEncode(void)
{
	uint8_t encode_value = 0;
	encode_value = pow(2,common_encoder_up_value()) - 1;
	return encode_value;
}
static void WinMsg_iqrd_dispMarkerRefresh(void)
{
	int start_pos = (int)(WinMsg_iqrd.start_time / WinMsg_iqrd.file_time * 720 + 0.5);
	int stop_pos = (int)(WinMsg_iqrd.stop_time / WinMsg_iqrd.file_time * 720 + 0.5);
	WinMsg_iqrd_move_barMarkerTime_refresh(start_pos,stop_pos,WinMsg_iqrd_str->is_start,0);
	WinMag_iqrd_intercept_refresh();
}
static int WinMsg_iqrd_add(float step)
{
//	float step = 0.01;
	if(WinMsg_iqrd_str->is_start == true)
	{
		if(WinMsg_iqrd.start_time + step <= WinMsg_iqrd.stop_time - 0.25)
		WinMsg_iqrd.start_time = WinMsg_iqrd.start_time + step;
	}
	else
	{
		if(WinMsg_iqrd.stop_time + step <= WinMsg_iqrd.file_time)
		{
			WinMsg_iqrd.stop_time = WinMsg_iqrd.stop_time + step;
		}
		else
		{
			WinMsg_iqrd.stop_time = WinMsg_iqrd.file_time;
		}
	}
	if(enter_style == 1)
	{
		itf_WAV_setStartTime(WinMsg_iqrd.start_time);
	}
	WinMsg_iqrd_dispMarkerRefresh();
	return 0;
}

static int WinMsg_iqrd_sub(float step)
{
//	float step = 0.01;
	if(WinMsg_iqrd_str->is_start == true)
	{
		if(WinMsg_iqrd.start_time - step >= 0)
		{
			WinMsg_iqrd.start_time = WinMsg_iqrd.start_time - step;
		}
		else
		{
			WinMsg_iqrd.start_time = 0;
		}
	}
	else
	{
		if(WinMsg_iqrd.stop_time - step >=  WinMsg_iqrd.start_time + 0.25)
		WinMsg_iqrd.stop_time = WinMsg_iqrd.stop_time - step;
	}
	if(enter_style == 1)
	{
		itf_WAV_setStartTime(WinMsg_iqrd.start_time);
	}
	WinMsg_iqrd_dispMarkerRefresh();
//	int start_pos = (int)(WinMsg_iqrd.start_time / WinMsg_iqrd.file_time * 720);
//	int stop_pos = (int)(WinMsg_iqrd.stop_time / WinMsg_iqrd.file_time * 720);
//	WinMsg_iqrd_move_barMarkerTime_refresh(start_pos,stop_pos,WinMsg_iqrd_str->is_start,0);
//	WinMag_iqrd_intercept_refresh();
	return 0;
}
static int WinMsg_iqrd_play(void * param);
static int WinMsg_iqrd_Begin(void * param)
{
	if(enter_style == 1)
	{
		int enum_data=0;
		runstopfun(&enum_data);

		WinMsg_iqrd.start_time = 0;
		itf_WAV_setStartTime(WinMsg_iqrd.start_time);
	}
	config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key1,pub_lan_start1[str_config.en_lan][APP_CONFIG_NAME],WinMsg_iqrd_play,NULL);
	WinMsg_iqrd_dispMarkerRefresh();
	return 0;
}

static int WinMsg_iqrd_pause(void * param)
{
	int enum_data=0;
	runstopfun(&enum_data);
	itf_WAV_setStartTime(WinMsg_iqrd.start_time);
	WinMsg_iqrd_dispMarkerRefresh();
	config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key1,pub_lan_start1[str_config.en_lan][APP_CONFIG_NAME],WinMsg_iqrd_play,NULL);
	return 0;
}

static int WinMsg_iqrd_play(void * param)
{
	itf_WAV_setStartTime(WinMsg_iqrd.start_time);
	int enum_data=1;
	runstopfun(&enum_data);
	WinMsg_iqrd_dispMarkerRefresh();
	config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key1,pub_lan_pause[str_config.en_lan][APP_CONFIG_NAME],WinMsg_iqrd_pause,NULL);
	return 0;
}


static int WinMsg_iqrd_add_encode(void * param)
{
	WinMsg_iqrd_add(WinMsg_iqrdStepEncode() * edit_step);
	return 0;
}

static int WinMsg_iqrd_sub_encode(void * param)
{
	WinMsg_iqrd_sub(WinMsg_iqrdStepEncode() * edit_step);
	return 0;
}


static uint8_t WinMsg_iqrdStepAdd(void)
{
	uint8_t step_fin = 0;
	float  step = ((float)common_addkey_speed_value() / 15.2588) + 1.0593;
	step_fin = (uint8_t)(logf(step)/logf(1.6)*4.0);
	return step_fin;
}

static uint8_t WinMsg_iqrdStepSub(void)
{
	uint8_t step_fin = 0;
	float  step = ((float)common_subkey_speed_value() / 15.2588) + 1.0593;
	step_fin = (uint8_t)(logf(step)/logf(1.6)*4.0);
	return step_fin;
}

static int WinMsg_iqrd_add_ctu(void * param)
{
	WinMsg_iqrd_add(WinMsg_iqrdStepAdd() * edit_step);
	return 0;
}

static int WinMsg_iqrd_sub_ctu(void * param)
{
	WinMsg_iqrd_sub(WinMsg_iqrdStepSub() * edit_step);
	return 0;
}

static int WinMsg_iqrd_start_sel(void * param)
{
	WinMsg_iqrd_str->is_start = true;
	int start_pos = (int)(WinMsg_iqrd.start_time / WinMsg_iqrd.file_time * 720);
	int stop_pos = (int)(WinMsg_iqrd.stop_time / WinMsg_iqrd.file_time * 720);
	WinMsg_iqrd_move_barMarkerTime_refresh(start_pos,stop_pos,WinMsg_iqrd_str->is_start,0);
	WinMag_iqrd_intercept_refresh();
	return 0;
}
static int WinMsg_iqrd_stop_sel(void * param)
{
	WinMsg_iqrd_str->is_start = false;
	int start_pos = (int)(WinMsg_iqrd.start_time / WinMsg_iqrd.file_time * 720);
	int stop_pos = (int)(WinMsg_iqrd.stop_time / WinMsg_iqrd.file_time * 720);
	WinMsg_iqrd_move_barMarkerTime_refresh(start_pos,stop_pos,WinMsg_iqrd_str->is_start,0);
	WinMag_iqrd_intercept_refresh();
	return 0;
}
static int WinMsg_iqrd_stepChange(void * param)
{
	static char buf[20];
	if(enter_style == 1)
	{
		if(step_change_flag == 0)
		{
			edit_step = 5;
			step_change_flag = 1;
			snprintf(buf,20,"%s 5s",pub_lan_step_changed[str_config.en_lan][APP_CONFIG_NAME]);
		}
		else if(step_change_flag == 1)
		{
			edit_step = 15;
			step_change_flag = 2;
			snprintf(buf,20,"%s 15s",pub_lan_step_changed[str_config.en_lan][APP_CONFIG_NAME]);
		}
		else
		{
			edit_step = 1;
			step_change_flag = 0;
			snprintf(buf,20,"%s 1s",pub_lan_step_changed[str_config.en_lan][APP_CONFIG_NAME]);
		}
	}
	else
	{
		if(step_change_flag == 0)
		{
			edit_step = 0.1;
			step_change_flag = 1;
			snprintf(buf,20,"%s 0.1s",pub_lan_step_changed[str_config.en_lan][APP_CONFIG_NAME]);
		}
		else if(step_change_flag == 1)
		{
			edit_step = 1.0;
			step_change_flag = 2;
			snprintf(buf,20,"%s 1s",pub_lan_step_changed[str_config.en_lan][APP_CONFIG_NAME]);
		}
		else
		{
			edit_step = 0.01;
			step_change_flag = 0;
			snprintf(buf,20,"%s 0.01s",pub_lan_step_changed[str_config.en_lan][APP_CONFIG_NAME]);
		}
	}

	cfg_out_point(buf);
	WinMag_iqrd_intercept_refresh();
	return 0;
}
void WinMsg_iqrd_str_button(uint8_t style)
{
	if(WinMsg_iqrd.not_disp_but == false)
	{
		if(style == 0)
		{
			config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key1,pub_lan_ok[str_config.en_lan][APP_CONFIG_NAME],press_ok,NULL);
			config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key2,pub_lan_start[str_config.en_lan][APP_CONFIG_NAME],WinMsg_iqrd_start_sel,NULL);
			config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key3,pub_lan_stop[str_config.en_lan][APP_CONFIG_NAME],WinMsg_iqrd_stop_sel,NULL);
		}
		else
		{
			config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key1,pub_lan_start1[str_config.en_lan][APP_CONFIG_NAME],WinMsg_iqrd_play,NULL);
			config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key2,pub_lan_stop1[str_config.en_lan][APP_CONFIG_NAME],WinMsg_iqrd_Begin,NULL);
			config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key3,"--",NULL,NULL);
		}

		config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key4,pub_lan_step_change[str_config.en_lan][APP_CONFIG_NAME],WinMsg_iqrd_stepChange,NULL);
		config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key5,pub_lan_back[str_config.en_lan][APP_CONFIG_NAME],press_back,NULL);
	}
	else
	{
		config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key1,"--",NULL,NULL);
		config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key2,"--",NULL,NULL);
		config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key3,"--",NULL,NULL);
		config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key4,"--",NULL,NULL);
		config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key5,"--",NULL,NULL);
	}

	change_point(&WinMsg_iqrd.pubdgtbtn->Digital0.func,NULL);
	change_point(&WinMsg_iqrd.pubdgtbtn->Digital1.func,NULL);
	change_point(&WinMsg_iqrd.pubdgtbtn->Digital2.func,NULL);
	change_point(&WinMsg_iqrd.pubdgtbtn->Digital3.func,NULL);
	change_point(&WinMsg_iqrd.pubdgtbtn->Digital4.func,NULL);
	change_point(&WinMsg_iqrd.pubdgtbtn->Digital5.func,NULL);
	change_point(&WinMsg_iqrd.pubdgtbtn->Digital6.func,NULL);
	change_point(&WinMsg_iqrd.pubdgtbtn->Digital7.func,NULL);
	change_point(&WinMsg_iqrd.pubdgtbtn->Digital8.func,NULL);
	change_point(&WinMsg_iqrd.pubdgtbtn->Digital9.func,NULL);


	config_menustrinit_any(WinMsg_iqrd.pubdgtbtn,&WinMsg_iqrd.pubdgtbtn->DigitalDot,KEY_NOR_DOT_DOWN,NULL);

	cfg_menustrinit_any(WinMsg_iqrd.pubdgtbtn,&WinMsg_iqrd.pubdgtbtn->Add,
			KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			WinMsg_iqrd_add_ctu,WinMsg_iqrd_add_ctu,WinMsg_iqrd_add_ctu,WinMsg_iqrd_add_ctu);
	cfg_menustrinit_any(WinMsg_iqrd.pubdgtbtn,&WinMsg_iqrd.pubdgtbtn->Sub,
			KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			WinMsg_iqrd_sub_ctu,WinMsg_iqrd_sub_ctu,WinMsg_iqrd_sub_ctu,WinMsg_iqrd_sub_ctu);
	if(WinMsg_iqrd.not_disp_but == false)
	{
		if(style == 1)
		{
			config_menustrinit_any(WinMsg_iqrd.pubdgtbtn,&WinMsg_iqrd.pubdgtbtn->Enter,KEY_NOR_ENTER_DOWN,NULL);
		}
		else
		{
			config_menustrinit_any(WinMsg_iqrd.pubdgtbtn,&WinMsg_iqrd.pubdgtbtn->Enter,KEY_NOR_ENTER_DOWN,press_ok);
		}
	}
	else
	{
		config_menustrinit_any(WinMsg_iqrd.pubdgtbtn,&WinMsg_iqrd.pubdgtbtn->Enter,KEY_NOR_ENTER_DOWN,NULL);
	}

	config_menustrinit_any(WinMsg_iqrd.pubdgtbtn,&WinMsg_iqrd.pubdgtbtn->Add_up,KEY_ENCODER_UP_FORWARD,WinMsg_iqrd_add_encode);
	config_menustrinit_any(WinMsg_iqrd.pubdgtbtn,&WinMsg_iqrd.pubdgtbtn->Sub_up,KEY_ENCODER_UP_BACKWARD,  WinMsg_iqrd_sub_encode);

	config_menustrinit_any(WinMsg_iqrd.pubdgtbtn,&WinMsg_iqrd.pubdgtbtn->Add_front,KEY_ENCODER_USER_FORWARD,WinMsg_iqrd_sub_encode);
	config_menustrinit_any(WinMsg_iqrd.pubdgtbtn,&WinMsg_iqrd.pubdgtbtn->Sub_front,KEY_ENCODER_USER_BACKWARD,WinMsg_iqrd_add_encode);
	cfgMenuBasicSet();
}
//static uint8_t WavReplay_GetEnterStyleFlag(void)
//{
//	uint8_t flag = 0;
//	if(enter_style == 1)
//	{
//		flag = 1;
//	}
//	return flag;
//}
void WavReplay_ClearEnterStyleFlag(void)
{
	enter_style = 0;
}
void WavReplay_RunStopSet(bool runStop)
{
	if(enter_style == 1)
	{
		if(runStop == true)
		{
			itf_WAV_setStartTime(WinMsg_iqrd.start_time);
			itf_WAV_playBack_runStop(runStop,WinMsg_iqrd_str->filePath);
			refresh_playback_icon(false);
		}
		else if(runStop == false)
		{
			itf_WAV_playBack_runStop(runStop,WinMsg_iqrd_str->filePath);
			refresh_playback_icon(true);
			if(WinMsg_iqrd.Str_pubMainMenuVFO->key1.shortdownfun == WinMsg_iqrd_pause)
			{
				config_Modifybutton(&WinMsg_iqrd.Str_pubMainMenuVFO->key1,pub_lan_start1[str_config.en_lan][APP_CONFIG_NAME],WinMsg_iqrd_play,NULL);
			}
		}
	}
}
void WavReplay_RunRefresh(void)
{
	if(enter_style == 1)
	{
//		printf_str("WAV PLAY\n");
		WinMsg_iqrd.start_time = itf_WAV_getPlayBack_time();
		if(isnan(WinMsg_iqrd.start_time)){WinMsg_iqrd.start_time = 0;}
		if(WinMsg_iqrd.start_time  >  WinMsg_iqrd.file_time)
		{
			WinMsg_iqrd.start_time = WinMsg_iqrd.file_time;
		}
		WinMsg_iqrd_dispMarkerRefresh();
	}
}
#include "../common/statusBar.h"
static warnStr warn_dcmt1 =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};
static void cfg_out_point(char * txt)
{
	strfunc_statusBar.warn_on(&warn_dcmt1, txt);
	itf_beep_sound(1);
}
