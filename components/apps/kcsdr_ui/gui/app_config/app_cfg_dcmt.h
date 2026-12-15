#ifndef APP_CFG_DCMT_H
#define APP_CFG_DCMT_H
#include "app_cfg_dcmt_basic.h"
#include "../common/wave.h"
typedef struct {
	int i;
	int i_file;
	cfg_dcmt_list *dcmt_list_now_ptr;
	cfg_dcmt_list *dcmt_list_head_ptr;
	cfg_dcmt_list *dcmt_list_end_ptr;
	lv_obj_t *app_cfg_chart_dcmt_top;
	lv_obj_t *app_cfg_chart_dcmt_top_txt;
	lv_obj_t *app_cfg_dcmt_topic;
	lv_obj_t *app_cfg_dcmt_topic_txt;
	lv_obj_t * dcmt_page_bkrd;
	lv_obj_t *app_cfg_father_obj;
//	lv_obj_t *app_cfg_delect_win;
	lv_obj_t *delect_win_topbck_obj;
	lv_obj_t *delect_win_topcnt_obj;
	lv_obj_t *delect_win_cntbck_obj;
	lv_obj_t *delect_win_cntcnt_obj;
//	lv_obj_t *txt_head;
	lv_page_ext_t * now_page_ext;
	char buf_prev_path[PATH_SIZE];
	char buf_prev_relapath[PATH_SIZE];
	char buf_rename_path_top[PATH_SIZE];
	lv_style_t app_cfg_background_style;//灰色

	lv_style_t app_cfg_txtbkrd_style_onlyTopic;//深青色
	lv_style_t app_cfg_txtbkrd_style;//深青色
	lv_style_t txtkrd_style;
	lv_style_t app_cfg_filebkrd_style;//淡青色
//	lv_style_t style_sb;//删除窗口风格
	lv_style_t delete_top_style;//删除窗口风格
	lv_style_t delete_cnt_style;//删除窗口风格
	lv_style_t app_cfg_chart_style_bar;//蓝色
	lv_style_t page_sg_style;
	lv_style_t page_sb_style;
	lv_style_t page_scrl_style;

	lv_obj_t *app_cfg_rename_win;
	lv_obj_t * rename_txt_head ;
	lv_obj_t * rename_name;
	lv_obj_t * rename_txt_content;
	lv_obj_t * rename_txt_content_name;
	lv_style_t style_txt_key;

	char txt_key_select[5];
	char txt_save_key[14];
	char dcmt_list_key_txt[100];
	int dcmt_symbol_num;

	int dcmt_now_key_ptr;
	int dcmt_now_save_key_ptr;

	int page_index;//当前根目录的第几页（也就是第几级）
	int now_index[100];//当前目录指针的索引

	FILE *fp;
    Wav wav;
    RIFF_t riff;
    FMT_t fmt;
    Data_t data;


    lv_style_t wavWinTop_style;
    lv_style_t wavWinCnt_style;
    lv_style_t wavName_style;

    lv_obj_t *wavWinTop_obj;
    lv_obj_t *wavWinCnt_obj;

    lv_obj_t *wavName_obj;
    lv_obj_t *wavPlay_obj;
    lv_obj_t *wavRateBck_obj;
    lv_obj_t *wavRateCnt_obj;
    lv_obj_t *wavStartBar_obj;
    lv_obj_t *wavStopBar_obj;


}cfg_dcmt_struct;
#endif
