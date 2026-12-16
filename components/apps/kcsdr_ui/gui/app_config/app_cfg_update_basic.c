#include "app_cfg_update_basic.h"
#include "app_cfg_basic.h"

typedef struct {
	lv_obj_t * topBck_obj;
	lv_obj_t * topBck_obj1;
	lv_obj_t * toptxt_obj;
	lv_style_t topbck_style;
	lv_style_t butbck_style;

	lv_obj_t * pageBck_obj1;
	lv_obj_t * pageBck_obj2;
	lv_style_t pageBck_style;

	lv_obj_t * cv_toptxt_obj;
	lv_obj_t * uv_toptxt_obj;
	lv_style_t cv_uv_toptxt_style;

	lv_obj_t * cv_page_obj;
	lv_obj_t * cv_pagetxt_obj;
	lv_obj_t * uv_page_obj;
	lv_obj_t * uv_pagetxt_obj;

	bool update_status;
	lv_style_t update_txt_style_error;

	lv_style_t pagebck_style;
	lv_style_t pagecnt_style;
	lv_style_t pagesb_style;

	lv_style_t nspagebck_style;
	lv_style_t nspagecnt_style;
	lv_style_t nspagesb_style;

	lv_page_ext_t * update_ext;
	lv_page_ext_t * now_ext;

	bool cfg_update_switch_now_ver_flag;

	lv_obj_t* update_win_topBck_obj;
	lv_obj_t* update_win_toptxt_obj;
	lv_style_t update_winTop_style;
	lv_style_t update_confirm_style;

	lv_obj_t* update_win_cntBck_obj;
	lv_obj_t* update_win_cnttxt_obj;


	lv_task_t *cfg_update_create_task;
	lv_obj_t * cfg_update_progress_rate_bar;
	lv_obj_t * cfg_update_progress_rate_bar_label;

	lv_style_t update_window_style;
	lv_obj_t *  reboot_window_obj_lab;
	lv_obj_t *  reboot_window_txt_obj;

}cfg_update_struct;
static cfg_update_struct * cfg_update = NULL;


update_ct_ver_str update_ct_ver;

static void cfg_update_now_start(void);
static void cfg_update_window_now_success_bat(void);
static int cfg_update_window_massage(void *param);

static void cfg_update_dgt_bat_refrash(__strdigitalbatton* button);
static void cfg_update_menu_bat_refrash(void);
static int cfg_update_window_massage_exit(void*param);
static int cfg_update_now_init(void *param);

//
void cfg_update_system_init(void)
{
	if(cfg_update == NULL)
	{
		cfg_update = (cfg_update_struct *)malloc(sizeof(cfg_update_struct));
		memset(cfg_update, 0, sizeof(cfg_update_struct));
	}

	cfg_update->cfg_update_switch_now_ver_flag = true;
	cfg_update->update_status = true;

	itf_get_update_path("/var/run/media/mmcblk0p1/");

	lv_style_copy(&cfg_update->topbck_style, &lv_style_plain);
	cfg_update->topbck_style.text.color= LV_COLOR_WHITE;
	cfg_update->topbck_style.body.main_color=LV_COLOR_MAKE(0x3A, 0x5F, 0xCD);
	cfg_update->topbck_style.body.grad_color=LV_COLOR_MAKE(0x3A, 0x5F, 0xCD);//
	cfg_update->topbck_style.body.border.width = 0;
	cfg_update->topbck_style.body.padding.hor = 0;
	cfg_update->topbck_style.body.padding.ver = 0;
	cfg_update->topbck_style.body.radius = 0;

	lv_style_copy(&cfg_update->butbck_style, &lv_style_btn_pr);
	cfg_update->butbck_style.body.border.width = 0;
	cfg_update->butbck_style.body.padding.hor = 0;
	cfg_update->butbck_style.body.padding.ver = 0;
	cfg_update->butbck_style.body.radius = 0;




	lv_style_copy(&cfg_update->pageBck_style, &lv_style_btn_ina);
	cfg_update->pageBck_style.text.color = LV_COLOR_WHITE;
	cfg_update->pageBck_style.body.main_color = LV_COLOR_WHITE_908;
	cfg_update->pageBck_style.body.grad_color = LV_COLOR_WHITE_908;
	cfg_update->pageBck_style.text.letter_space = 2;
	cfg_update->pageBck_style.text.line_space = 1;
	cfg_update->pageBck_style.line.width = 1;
	cfg_update->pageBck_style.body.empty = false;
	cfg_update->pageBck_style.body.border.width = 0;
	cfg_update->pageBck_style.body.padding.hor = 0;
	cfg_update->pageBck_style.body.padding.ver = 0;
	cfg_update->pageBck_style.body.radius = 0;
	cfg_update->pageBck_style.body.border.part = LV_BORDER_BOTTOM;


	lv_style_copy(&cfg_update->cv_uv_toptxt_style, &lv_style_plain);
	cfg_update->cv_uv_toptxt_style.body.main_color=LV_COLOR_MAKE(0x48, 0xD1, 0xCC);
	cfg_update->cv_uv_toptxt_style.body.grad_color=LV_COLOR_MAKE(0x48, 0xD1, 0xCC);
	cfg_update->cv_uv_toptxt_style.text.color=LV_COLOR_BLACK;
	cfg_update->cv_uv_toptxt_style.body.padding.hor = 4;
	cfg_update->cv_uv_toptxt_style.body.padding.ver = 2;



	lv_style_copy(&cfg_update->pagebck_style, &lv_style_pretty);
	cfg_update->pagebck_style.body.main_color = LV_COLOR_WHITE_908;
	cfg_update->pagebck_style.body.grad_color = LV_COLOR_WHITE_908;
	cfg_update->pagebck_style.body.padding.hor = 0;
	cfg_update->pagebck_style.body.padding.ver = 0;
	cfg_update->pagebck_style.body.radius = 0;

	lv_style_copy(&cfg_update->pagecnt_style, &lv_style_pretty);
	cfg_update->pagecnt_style.body.main_color = LV_COLOR_MAKE(0xD4, 0xD4, 0xD4);
	cfg_update->pagecnt_style.body.grad_color = LV_COLOR_MAKE(0xD4, 0xD4, 0xD4);
	cfg_update->pagecnt_style.body.padding.hor = 0;
	cfg_update->pagecnt_style.body.padding.ver = 10;
	cfg_update->pagecnt_style.body.radius = 0;

	lv_style_copy(&cfg_update->pagesb_style, &lv_style_btn_pr);
	cfg_update->pagesb_style.body.border.width = 0;
	cfg_update->pagesb_style.body.padding.hor = 3;
	cfg_update->pagesb_style.body.padding.ver = 0;
	cfg_update->pagesb_style.body.radius = 0;

	lv_style_copy(&cfg_update->nspagebck_style, &app_cfg_pstr_bck_style);
	cfg_update->nspagebck_style.body.border.width = 0;
	cfg_update->nspagebck_style.body.padding.hor = 0;
	cfg_update->nspagebck_style.body.padding.ver = 0;
	cfg_update->nspagebck_style.body.radius = 0;

	lv_style_copy(&cfg_update->nspagecnt_style, &app_cfg_pstr_bck_style);
	cfg_update->nspagecnt_style.body.padding.hor = 0;
	cfg_update->nspagecnt_style.body.padding.ver = 10;
	cfg_update->nspagecnt_style.body.radius = 0;

	lv_style_copy(&cfg_update->nspagesb_style, &app_cfg_pstr_bck_style);
	cfg_update->nspagesb_style.body.border.width = 0;
	cfg_update->nspagesb_style.body.padding.hor = 3;
	cfg_update->nspagesb_style.body.padding.ver = 0;
	cfg_update->nspagesb_style.body.radius = 0;


	cfg_update->topBck_obj = lv_obj_create(app_cfg_father_obj_lab, NULL);
	lv_obj_set_size(cfg_update->topBck_obj, 800, 30);
	lv_obj_set_pos(cfg_update->topBck_obj,0,0);
	lv_obj_set_style(cfg_update->topBck_obj, &cfg_update->topbck_style);


	cfg_update->topBck_obj1 = lv_obj_create(app_cfg_father_obj_lab, NULL);
	lv_obj_set_size(cfg_update->topBck_obj1, 800, 390);
	lv_obj_set_pos(cfg_update->topBck_obj1,0,30);
	lv_obj_set_style(cfg_update->topBck_obj1, &cfg_update->butbck_style);

	cfg_update->toptxt_obj =  lv_label_create(cfg_update->topBck_obj, NULL);
	lv_label_set_text(cfg_update->toptxt_obj, config_cp_lan_sys_update[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(cfg_update->toptxt_obj, &cfg_update->topbck_style);
	lv_obj_set_pos(cfg_update->toptxt_obj, 10 , 4);


	cfg_update->pageBck_obj1 = lv_obj_create(cfg_update->topBck_obj1, NULL);
	lv_obj_set_size(cfg_update->pageBck_obj1, 399, 358);
	lv_obj_set_pos(cfg_update->pageBck_obj1,0,31);
	lv_obj_set_style(cfg_update->pageBck_obj1, &cfg_update->pageBck_style);

	cfg_update->pageBck_obj2 = lv_obj_create(cfg_update->topBck_obj1, NULL);
	lv_obj_set_size(cfg_update->pageBck_obj2, 399, 358);
	lv_obj_set_pos(cfg_update->pageBck_obj2,401,31);
	lv_obj_set_style(cfg_update->pageBck_obj2, &cfg_update->pageBck_style);

	cfg_update->cv_toptxt_obj =  lv_label_create(cfg_update->topBck_obj1, NULL);
	lv_label_set_text(cfg_update->cv_toptxt_obj, config_cp_lan_sys_update_cv_top[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(cfg_update->cv_toptxt_obj, &cfg_update->cv_uv_toptxt_style);
	lv_obj_set_pos(cfg_update->cv_toptxt_obj, 110 , 4);
	lv_label_set_body_draw(cfg_update->cv_toptxt_obj,true);

	cfg_update->uv_toptxt_obj =  lv_label_create(cfg_update->topBck_obj1, NULL);
	lv_label_set_text(cfg_update->uv_toptxt_obj, config_cp_lan_sys_update_uv_top[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(cfg_update->uv_toptxt_obj, &cfg_update->cv_uv_toptxt_style);
	lv_obj_set_pos(cfg_update->uv_toptxt_obj, 550 , 4);
	lv_label_set_body_draw(cfg_update->uv_toptxt_obj,true);

	char ct_ver_buf[1000];

	cfg_update->cv_page_obj = lv_page_create(cfg_update->pageBck_obj1, NULL);
	lv_obj_set_size(cfg_update->cv_page_obj, 399, 358);
	lv_page_set_sb_mode(cfg_update->cv_page_obj, LV_SB_MODE_AUTO);
	lv_page_set_style(cfg_update->cv_page_obj, LV_PAGE_STYLE_BG, &cfg_update->pagebck_style);
	lv_page_set_style(cfg_update->cv_page_obj, LV_PAGE_STYLE_SCRL, &cfg_update->pagecnt_style);
	lv_page_set_style(cfg_update->cv_page_obj, LV_PAGE_STYLE_SB, &cfg_update->pagesb_style);
	lv_obj_set_pos(cfg_update->cv_page_obj,0,0);

	cfg_update->cv_pagetxt_obj = lv_label_create(cfg_update->cv_page_obj, NULL);
	lv_label_set_long_mode(cfg_update->cv_pagetxt_obj, LV_LABEL_LONG_BREAK);             /*Automatically break long lines*/
	lv_obj_set_width(cfg_update->cv_pagetxt_obj, lv_page_get_scrl_width(cfg_update->cv_page_obj) - 20);          /*Set the width. Lines will break here*/
	if(str_config.en_lan == ENGLISH)
		snprintf(ct_ver_buf,1000,"%s:\n#0000FF %s#,\n%s:\n#0000FF %s#,\n%s:\n#0000FF %s#,\n",
				"Hard ver MB",update_ct_ver.ct_hard_mb_ver,
				"Hard ver RB",update_ct_ver.ct_hard_rb_ver,
				"Soft ver system",update_ct_ver.ct_soft_linux_ver);
	else if(str_config.en_lan == CHINESE_SIMPLIFIED)
		snprintf(ct_ver_buf,1000,"%s:\n#0000FF %s#,\n%s:\n#0000FF %s#,\n%s:\n#0000FF %s#,\n",
				"控制组件硬件版本",update_ct_ver.ct_hard_mb_ver,
				"射频组件硬件版本",update_ct_ver.ct_hard_rb_ver,
				"系统软件版本",update_ct_ver.ct_soft_linux_ver);
	lv_label_set_text(cfg_update->cv_pagetxt_obj,ct_ver_buf);
	lv_obj_set_pos(cfg_update->cv_pagetxt_obj, 10, 20);
	lv_label_set_recolor(cfg_update->cv_pagetxt_obj, true);


    char  *update_sys_ifm_string = NULL;
	uint32_t addr = 0 ;
	cfg_update->update_status=itf_get_update_ver_ifm(&addr,str_config.en_lan);
	update_sys_ifm_string = (char *)addr;

	/*Create a page*/
	cfg_update->uv_page_obj = lv_page_create(cfg_update->pageBck_obj2, NULL);
	lv_obj_set_size(cfg_update->uv_page_obj, 399, 358);
	lv_page_set_sb_mode(cfg_update->uv_page_obj, LV_SB_MODE_AUTO);
	lv_page_set_style(cfg_update->uv_page_obj, LV_PAGE_STYLE_BG, &cfg_update->nspagebck_style);
	lv_page_set_style(cfg_update->uv_page_obj, LV_PAGE_STYLE_SCRL, &cfg_update->nspagecnt_style);
	lv_page_set_style(cfg_update->uv_page_obj, LV_PAGE_STYLE_SB, &cfg_update->nspagesb_style);
	lv_obj_set_pos(cfg_update->uv_page_obj, 0 , 0);
	/*Create a label on the page*/
	lv_style_copy(&cfg_update->update_txt_style_error,&app_cfg_pstr_bck_style);
	cfg_update->update_txt_style_error.text.color = LV_COLOR_MAKE(0xFF,0x00,0x00);

	cfg_update->uv_pagetxt_obj = lv_label_create(cfg_update->uv_page_obj, NULL);
	lv_obj_set_pos(cfg_update->uv_pagetxt_obj, 10 , 0);

	lv_label_set_long_mode(cfg_update->uv_pagetxt_obj, LV_LABEL_LONG_BREAK);
	lv_obj_set_width(cfg_update->uv_pagetxt_obj, lv_page_get_scrl_width(cfg_update->uv_page_obj) - 20);

	if(cfg_update->update_status == true)
	{
		lv_label_set_text(cfg_update->uv_pagetxt_obj, update_sys_ifm_string);
	}
	else
	{
		lv_obj_set_style(cfg_update->uv_pagetxt_obj,&cfg_update->update_txt_style_error);
		lv_label_set_text(cfg_update->uv_pagetxt_obj, update_file_not_find[str_config.en_lan][APP_CONFIG_NAME]);
	}
	cfg_update_menu_bat_refrash();
	cfg_update_dgt_bat_refrash(&configdigitalbutton);
}

//////////////////////////////////////
static int cfg_update_ifm_add(void*param)
{
	if(cfg_update->cfg_update_switch_now_ver_flag == true)
	{
		cfg_update->now_ext = lv_obj_get_ext_attr(cfg_update->cv_page_obj);
		lv_coord_t scrlable_y = lv_obj_get_y(cfg_update->now_ext->scrl);
		lv_obj_set_y(cfg_update->now_ext->scrl, scrlable_y-100);
	}
	else
	{
		cfg_update->update_ext = lv_obj_get_ext_attr(cfg_update->uv_page_obj);
		lv_coord_t scrlable_y = lv_obj_get_y(cfg_update->update_ext->scrl);
		lv_obj_set_y(cfg_update->update_ext->scrl, scrlable_y-100);
	}
	return 0;
}
//////////////////////////////////////
static int cfg_update_ifm_sub(void*param)
{
	if(cfg_update->cfg_update_switch_now_ver_flag == true)
	{
		cfg_update->now_ext = lv_obj_get_ext_attr(cfg_update->cv_page_obj);
		lv_coord_t scrlable_y = lv_obj_get_y(cfg_update->now_ext->scrl);
		lv_obj_set_y(cfg_update->now_ext->scrl, scrlable_y+100);
	}
	else
	{
		cfg_update->update_ext = lv_obj_get_ext_attr(cfg_update->uv_page_obj);
		lv_coord_t scrlable_y = lv_obj_get_y(cfg_update->update_ext->scrl);
		lv_obj_set_y(cfg_update->update_ext->scrl, scrlable_y+100);
	}
	return 0;
}

static int cfg_update_switch_now_ver(void * param)
{
	cfg_update->cfg_update_switch_now_ver_flag = true;
	lv_page_set_style(cfg_update->uv_page_obj, LV_PAGE_STYLE_BG, &cfg_update->nspagebck_style);
	lv_page_set_style(cfg_update->uv_page_obj, LV_PAGE_STYLE_SCRL, &cfg_update->nspagecnt_style);
	lv_page_set_style(cfg_update->uv_page_obj, LV_PAGE_STYLE_SB, &cfg_update->nspagesb_style);

	lv_page_set_style(cfg_update->cv_page_obj, LV_PAGE_STYLE_BG, &cfg_update->pagebck_style);
	lv_page_set_style(cfg_update->cv_page_obj, LV_PAGE_STYLE_SCRL, &cfg_update->pagecnt_style);
	lv_page_set_style(cfg_update->cv_page_obj, LV_PAGE_STYLE_SB, &cfg_update->pagesb_style);

	return 0;
}

static int cfg_update_switch_update_ver(void * param)
{
	cfg_update->cfg_update_switch_now_ver_flag = false;
	lv_page_set_style(cfg_update->cv_page_obj, LV_PAGE_STYLE_BG, &cfg_update->nspagebck_style);
	lv_page_set_style(cfg_update->cv_page_obj, LV_PAGE_STYLE_SCRL, &cfg_update->nspagecnt_style);
	lv_page_set_style(cfg_update->cv_page_obj, LV_PAGE_STYLE_SB, &cfg_update->nspagesb_style);

	lv_page_set_style(cfg_update->uv_page_obj, LV_PAGE_STYLE_BG, &cfg_update->pagebck_style);
	lv_page_set_style(cfg_update->uv_page_obj, LV_PAGE_STYLE_SCRL, &cfg_update->pagecnt_style);
	lv_page_set_style(cfg_update->uv_page_obj, LV_PAGE_STYLE_SB, &cfg_update->pagesb_style);
	return 0;
}

static void cfg_sys_update_delect(void)
{
	lv_obj_del(cfg_update->topBck_obj);
	lv_obj_del(cfg_update->topBck_obj1);
}

//////////////////////////////////////
int cfg_update_menu_exit(void*param)
{
	cfg_flag.sysupdate_flag = false;
	congifMainMenuVFO();
	cfg_DigitalbuttonInit(&configdigitalbutton);
	cfg_sys_update_delect();
	free(cfg_update);
	cfg_update = NULL;
	return 0;
}
//button
static void cfg_update_dgt_bat_refrash(__strdigitalbatton* button)
{
	if(cfg_update->update_status==true)
	{

		cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
				cfg_update_ifm_add,cfg_update_ifm_add,cfg_update_ifm_add,cfg_update_ifm_add);
		cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
				cfg_update_ifm_sub,cfg_update_ifm_sub,cfg_update_ifm_sub,cfg_update_ifm_sub);
	}
	else
	{
//		config_menustrinit(&button->Add,KEY_NOR_ADD_DOWN,NULL);
//		config_menustrinit(&button->Sub,KEY_NOR_SUB_DOWN,NULL);
		cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
				NULL,NULL,NULL,NULL);
		cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
				NULL,NULL,NULL,NULL);
	}
	config_menustrinit(&button->Enter,KEY_NOR_ENTER_DOWN,NULL);
}

static void cfg_update_menu_bat_refrash(void)
{

	config_Modifybutton(&Str_configMainMenuVFO.key1,
			config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_update_menu_exit,NULL);

	if(cfg_update->update_status==true)
	{
		config_Modifybutton(&Str_configMainMenuVFO.key2,
				config_cp_lan_sys_update_up[str_config.en_lan][APP_CONFIG_NAME],cfg_update_window_massage,NULL);
		config_Modifybutton(&Str_configMainMenuVFO.key3,config_cp_lan_sys_update_cv_but[str_config.en_lan][APP_CONFIG_NAME],\
				cfg_update_switch_now_ver,NULL);
		config_Modifybutton(&Str_configMainMenuVFO.key4,config_cp_lan_sys_update_uv_but[str_config.en_lan][APP_CONFIG_NAME],\
				cfg_update_switch_update_ver,NULL);
	}
	else
	{
		config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
		config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
		config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	}

	config_Modifybutton(&Str_configMainMenuVFO.key5,
			config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_update_menu_exit,NULL);

}


///////////////////////////////////////

static void cfg_sys_update_window_delect(void)
{
	lv_obj_del(cfg_update->update_win_topBck_obj);
	lv_obj_del(cfg_update->update_win_cntBck_obj);
}
static int cfg_update_window_massage_exit(void*param)
{
	cfg_update_menu_bat_refrash();
	cfg_update_dgt_bat_refrash(&configdigitalbutton);
	cfg_sys_update_window_delect();
	return 0;
}

static void cfg_update_window_massage_bat(void)
{
	config_Modifybutton(&Str_configMainMenuVFO.key1,
			config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_update_now_init,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],
			cfg_update_window_massage_exit,NULL);
}

static int cfg_update_window_massage(void *param)
{
	lv_style_copy(&cfg_update->update_winTop_style, &lv_style_btn_pr);
	cfg_update->update_winTop_style.text.color = LV_COLOR_WHITE;
	cfg_update->update_winTop_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	cfg_update->update_winTop_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	cfg_update->update_winTop_style.body.border.width = 0;
	cfg_update->update_winTop_style.body.padding.hor = 0;
	cfg_update->update_winTop_style.body.padding.ver = 0;
	cfg_update->update_winTop_style.body.radius = 0;


	cfg_update->update_win_topBck_obj = lv_obj_create(cfg_update->topBck_obj1,NULL);
	lv_obj_set_size(cfg_update->update_win_topBck_obj, 800, 30);
	lv_obj_set_pos(cfg_update->update_win_topBck_obj,0,0);
	lv_obj_set_style(cfg_update->update_win_topBck_obj, &cfg_update->update_winTop_style);

	cfg_update->update_win_toptxt_obj = lv_label_create(cfg_update->update_win_topBck_obj, NULL);
	lv_label_set_text(cfg_update->update_win_toptxt_obj, config_cp_lan_sys_massage_top[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(cfg_update->update_win_toptxt_obj, &cfg_update->update_winTop_style);
	lv_obj_set_pos(cfg_update->update_win_toptxt_obj,10,5);

	cfg_update->update_win_cntBck_obj = lv_obj_create(cfg_update->topBck_obj1,NULL);
	lv_obj_set_size(cfg_update->update_win_cntBck_obj, 800, 360);
	lv_obj_set_pos(cfg_update->update_win_cntBck_obj,0,30);
	lv_obj_set_style(cfg_update->update_win_cntBck_obj, &app_cfg_pstr_bck_style);

	cfg_update->update_win_cnttxt_obj = lv_label_create(cfg_update->update_win_cntBck_obj, NULL);
	lv_label_set_text(cfg_update->update_win_cnttxt_obj,
			config_cp_lan_sys_update_up_massage_top[str_config.en_lan][APP_CONFIG_NAME]);
	lv_style_copy(&cfg_update->update_confirm_style, &app_cfg_pstr_bck_style);
	cfg_update->update_confirm_style.text.color = LV_COLOR_WHITE;
	lv_obj_set_style(cfg_update->update_win_cnttxt_obj, &cfg_update->update_confirm_style);
	lv_label_set_recolor(cfg_update->update_win_cnttxt_obj, true);
	lv_obj_set_pos(cfg_update->update_win_cnttxt_obj,10,5);
	cfg_update_window_massage_bat();
	return 0;
}

static void menubarcommonbuttonrefresh(void)
{
	modebatton.batton.func = NULL;
	funcbatton.batton.func = NULL;
	runstopbatton.batton.func = NULL;
}

extern int modefun(void *parm);
extern int runstopfun(void *parm);
static void menubarcommonbuttonrefresh_error(void)
{
	modebatton.batton.func = modefun;
	funcbatton.batton.func = configinit;
	runstopbatton.batton.func = NULL;
}

static void cfg_update_window_now_bat(void)
{
	config_Modifybutton(&Str_configMainMenuVFO.key1,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,"--",NULL,NULL);
}

static void cfg_update_window_now_error_bat(void)
{
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],
			cfg_update_window_massage_exit,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],
			cfg_update_window_massage_exit,NULL);
	itf_get_update_flag(false);
#ifdef use_pc_linux
	itf_get_update_progress_rate();
#endif
	menubarcommonbuttonrefresh_error();
}
static bool reboot_flag = false;
static uint8_t reboot_cnt = 0;
void reboot_delay_fun(void)
{
	if(reboot_flag == true)
	{
		if(reboot_cnt < 40)
		{
			reboot_cnt++;
		}
		else
		{
			itf_reboot_system(true);
		}
	}
}
extern lv_font_t kcfont30_genp;
static int cfg_update_success_now_reboot(void *param)
{
	/*Create a scroll bar style*/
	lv_style_copy(&cfg_update->update_window_style, &lv_style_plain);
	cfg_update->update_window_style.body.main_color = LV_COLOR_BLACK;
	cfg_update->update_window_style.body.grad_color = LV_COLOR_BLACK;
	cfg_update->update_window_style.body.border.color = LV_COLOR_MAKE(0x78,0x78,0x78);
	cfg_update->update_window_style.body.border.width = 1;
	cfg_update->update_window_style.body.border.opa = LV_OPA_80;
	cfg_update->update_window_style.body.radius = 10;//;LV_RADIUS_CIRCLE;
	cfg_update->update_window_style.body.opa = LV_OPA_80;
	cfg_update->update_window_style.text.color = LV_COLOR_MAKE(0xEE,0x2C,0x2C);
	cfg_update->update_window_style.text.font = &kcfont30_genp;

	/*Create a window*/
	cfg_update->reboot_window_obj_lab = lv_obj_create(app_cfg_father_obj_lab, NULL);
	lv_obj_set_size(cfg_update->reboot_window_obj_lab, 300,200);
	lv_obj_set_pos(cfg_update->reboot_window_obj_lab, 200 , 150);
	lv_obj_set_style(cfg_update->reboot_window_obj_lab,&cfg_update->update_window_style);

	cfg_update->reboot_window_txt_obj = lv_label_create(cfg_update->reboot_window_obj_lab, NULL);
	lv_obj_set_style(cfg_update->reboot_window_txt_obj,&cfg_update->update_window_style);


	lv_label_set_text(cfg_update->reboot_window_txt_obj, config_cp_lan_sys_nowReboot[str_config.en_lan][APP_CONFIG_NAME]);

	lv_obj_align(cfg_update->reboot_window_txt_obj,cfg_update->reboot_window_obj_lab,LV_ALIGN_CENTER,0,0);

	cfg_update_window_now_bat();
	menubarcommonbuttonrefresh();
	init_poweroff(false);
	reboot_flag = true;

	return 0;
}
static int cfg_update_success_exit(void * param)
{
	cfg_update_window_massage_exit(param);
	itf_get_update_flag(false);
	#ifdef use_pc_linux
		itf_get_update_progress_rate();
	#endif
		menubarcommonbuttonrefresh_error();
	return 0;
}
static void cfg_update_window_now_success_bat(void)
{
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],
			cfg_update_success_now_reboot,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],
			cfg_update_success_exit,NULL);
}
static int cfg_update_now_init(void *param)
{
	int enum_data=0;
	runstopfun(&enum_data);

	/* User package version labels do not specify a settings migration. */
	cfg_update_window_now_bat();
	menubarcommonbuttonrefresh();
	cfg_update_now_start();
	return 0;
}

static void update_progress_task(void *paramter)
{
	static int cnt = 0;
	int update_progress;
	char buf[120];
	update_progress = itf_get_update_progress_rate();
	if(update_progress<0 || update_progress >100)
	{
		snprintf(buf,120,config_cp_lan_sys_updataError[str_config.en_lan][APP_CONFIG_NAME],update_progress);
		lv_label_set_text(cfg_update->update_win_cnttxt_obj, buf);
		cfg_update_window_now_error_bat();
		lv_task_del(cfg_update->cfg_update_create_task);
	}
	else if(update_progress == 100)
	{
		lv_bar_set_value(cfg_update->cfg_update_progress_rate_bar, 100);
		snprintf(buf,120,"%s: " "100" "%%",config_cp_lan_sys_updataRate[str_config.en_lan][APP_CONFIG_NAME]);
		lv_label_set_text(cfg_update->cfg_update_progress_rate_bar_label, buf);
		lv_label_set_text(cfg_update->update_win_cnttxt_obj,
				config_cp_lan_sys_updataSuccess[str_config.en_lan][APP_CONFIG_NAME]);
		cfg_update_window_now_success_bat();
		lv_task_del(cfg_update->cfg_update_create_task);
	}
	else
	{
		lv_bar_set_value(cfg_update->cfg_update_progress_rate_bar, update_progress);
		snprintf(buf,120, "%s: %d%%",config_cp_lan_sys_updataRate[str_config.en_lan][APP_CONFIG_NAME], update_progress);
		lv_label_set_text(cfg_update->cfg_update_progress_rate_bar_label, buf);



		if(cnt < 3)cnt++;
		else cnt = 0;
		lv_label_set_text(cfg_update->update_win_toptxt_obj, config_cp_lan_sys_NowUpdata[str_config.en_lan][APP_CONFIG_NAME]);
		if(cnt == 0)
		{
			snprintf(buf,120,"%s.",config_cp_lan_sys_NowUpdata[str_config.en_lan][APP_CONFIG_NAME]);
		}
		else if(cnt == 1)
		{
			snprintf(buf,120,"%s..",config_cp_lan_sys_NowUpdata[str_config.en_lan][APP_CONFIG_NAME]);
		}
		else
		{
			snprintf(buf,120,"%s...",config_cp_lan_sys_NowUpdata[str_config.en_lan][APP_CONFIG_NAME]);
		}
		lv_label_set_text(cfg_update->update_win_cnttxt_obj,buf);
	}

}
/////////////////////////////////////////////////
static void cfg_update_now_start(void)
{
	char buf[120];
	/*Create a default bar*/
	cfg_update->cfg_update_progress_rate_bar = lv_bar_create(cfg_update->update_win_cntBck_obj, NULL);
	lv_obj_set_size(cfg_update->cfg_update_progress_rate_bar, 700, 30);
	lv_bar_set_value(cfg_update->cfg_update_progress_rate_bar, 0);
	lv_obj_set_pos(cfg_update->cfg_update_progress_rate_bar, 40 , 200);
	itf_get_update_flag(true);
//	/*Create a label right to the bar*/
	cfg_update->cfg_update_progress_rate_bar_label = lv_label_create(cfg_update->update_win_cntBck_obj, NULL);
	snprintf(buf,120,"%s: " "0" "%%",config_cp_lan_sys_updataRate[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_update->cfg_update_progress_rate_bar_label,buf);

	lv_obj_set_pos(cfg_update->cfg_update_progress_rate_bar_label, 40 , 170);


	lv_label_set_text(cfg_update->update_win_toptxt_obj, config_cp_lan_sys_NowUpdata[str_config.en_lan][APP_CONFIG_NAME]);

	snprintf(buf,120,"%s.",config_cp_lan_sys_NowUpdata[str_config.en_lan][APP_CONFIG_NAME]);

	lv_label_set_text(cfg_update->update_win_cnttxt_obj,buf);

	cfg_update->cfg_update_create_task=lv_task_create(update_progress_task, 10, LV_TASK_PRIO_HIGH, NULL);

}
