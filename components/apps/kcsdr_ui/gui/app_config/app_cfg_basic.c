#include "app_config.h"
#include "app_cfg_common.h"
#include "app_cfg_basic.h"
#include "app_cfg_sys_abt.h"
#include "app_cfg_update_basic.h"
#include "app_cfg_sysset_basic.h"
//#include "app_cfg_receiver_basic.h"
//#include "app_cfg_spec_basic.h"
#include "app_cfg_dcmt_basic.h"

cfg_lcd_test_struct * cfg_lcd_basic = NULL;//声明动态结构体指针
extern cfg_sys_list * cfg_sys_list_now_ptr;
extern dcmt_mag now_dcmt_str;
lv_obj_t * app_cfg_chart_lab = NULL;//外部会引用,在输入密码时改变其风格

typedef struct {
	lv_obj_t *app_cfg_pstr_bck[MENU_OTHER_SET];
	lv_obj_t *app_cfg_pstr_lab[MENU_OTHER_SET];
	lv_style_t appCfgsel_style;
	lv_style_t app_cfg_chart_style;
	lv_style_t appCfgNsel_style;
	lv_obj_t *txt_background;
}cfg_basic_struct; //基本设置的结构体

static cfg_basic_struct * cfg_basic = NULL;//声明动态结构体指针

static int app_cfg_abt_fun(void *param);
static int app_cfg_sysset_fun(void * param);//进入系统设置界面的入口函数
static int app_cfg_sysupdate_fun(void * param);

static int addfun(void *parm)//基本界面的加功能函数
{
	lv_obj_set_style(cfg_sys_list_now_ptr->obj, &cfg_basic->appCfgNsel_style);
	lv_obj_set_style(cfg_sys_list_now_ptr->obj_txt, &cfg_basic->appCfgNsel_style);
	cfg_sys_list_now_ptr = cfg_sys_list_now_ptr->next;
	lv_obj_set_style(cfg_sys_list_now_ptr->obj, &cfg_basic->appCfgsel_style);
	lv_obj_set_style(cfg_sys_list_now_ptr->obj_txt, &cfg_basic->appCfgsel_style);
	return 0;
}

static int subfun(void *parm)//基本界面的减功能函数
{
	lv_obj_set_style(cfg_sys_list_now_ptr->obj, &cfg_basic->appCfgNsel_style);
	lv_obj_set_style(cfg_sys_list_now_ptr->obj_txt, &cfg_basic->appCfgNsel_style);
	cfg_sys_list_now_ptr = cfg_sys_list_now_ptr->prev;
	lv_obj_set_style(cfg_sys_list_now_ptr->obj, &cfg_basic->appCfgsel_style);
	lv_obj_set_style(cfg_sys_list_now_ptr->obj_txt, &cfg_basic->appCfgsel_style);
	return 0;
}

static int enterfun(void *param)//基本界面的进入功能函数
{
	if(cfg_sys_list_now_ptr->funok== NULL) return 0;
	configdigitalbutton.Digital7.shiftfunc = NULL;//进入后需要将shift功能指空
	cfg_sys_list_now_ptr->funok(param);
	return 0;
}

void cfg_DigitalbuttonInit_fri(__strdigitalbatton* button)//第一次进入.或者恢复重定义按钮
{
	strfunc_list.head_init(&button->head);


	config_menustrinit_fri(&button->Digital0,KEY_NOR_ZERO_DOWN,NULL);
	config_menustrinit_fri(&button->Digital1,KEY_NOR_ONE_DOWN,NULL);
	config_menustrinit_fri(&button->Digital2,KEY_NOR_TWO_DOWN,NULL);
	config_menustrinit_fri(&button->Digital3,KEY_NOR_THREE_DOWN,NULL);
	config_menustrinit_fri(&button->Digital4,KEY_NOR_FOUR_DOWN,NULL);
	config_menustrinit_fri(&button->Digital5,KEY_NOR_FIVE_DOWN,NULL);
	config_menustrinit_fri(&button->Digital6,KEY_NOR_SIX_DOWN,NULL);
	config_menustrinit_fri(&button->Digital7,KEY_NOR_SEVEN_DOWN,NULL);
	config_menustrinit_fri(&button->Digital8,KEY_NOR_EIGHT_DOWN,NULL);
	config_menustrinit_fri(&button->Digital9,KEY_NOR_NINE_DOWN,NULL);
	config_menustrinit_fri(&button->DigitalDot,KEY_NOR_DOT_DOWN,NULL);

	button->Digital7.u16_shiftkeyBind = KEY_MUX_SEVEN_DOWN;
	button->Digital7.shiftfunc = NULL;//重定义shift 功能


	cfg_menustrinit_fri(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			addfun,addfun,addfun,addfun);
	cfg_menustrinit_fri(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			subfun,subfun,subfun,subfun);
	config_menustrinit_fri(&button->Enter,KEY_NOR_ENTER_DOWN,enterfun);


	config_menustrinit_fri(&configdigitalbutton.Add_up,KEY_ENCODER_UP_FORWARD,subfun);
	config_menustrinit_fri(&configdigitalbutton.Sub_up,KEY_ENCODER_UP_BACKWARD,addfun);
	config_menustrinit_fri(&configdigitalbutton.enter_up,KEY_NOR_ENCODER_UP_DOWN,enterfun);

	config_menustrinit_fri(&configdigitalbutton.Add_front,KEY_ENCODER_USER_FORWARD,subfun);
	config_menustrinit_fri(&configdigitalbutton.Sub_front,KEY_ENCODER_USER_BACKWARD,addfun);
	config_menustrinit_fri(&configdigitalbutton.enter_front,KEY_NOR_ENCODER_USER_DOWN,enterfun);

	button->temphead = button->head.next;
	digital_head = button->temphead;
}
void cfg_return_NumKey(__strdigitalbatton* button)
{
	config_menustrinit(&button->Digital0,KEY_NOR_ZERO_DOWN,NULL);
	config_menustrinit(&button->Digital1,KEY_NOR_ONE_DOWN,NULL);
	config_menustrinit(&button->Digital2,KEY_NOR_TWO_DOWN,NULL);
	config_menustrinit(&button->Digital3,KEY_NOR_THREE_DOWN,NULL);
	config_menustrinit(&button->Digital4,KEY_NOR_FOUR_DOWN,NULL);
	config_menustrinit(&button->Digital5,KEY_NOR_FIVE_DOWN,NULL);
	config_menustrinit(&button->Digital6,KEY_NOR_SIX_DOWN,NULL);
	config_menustrinit(&button->Digital7,KEY_NOR_SEVEN_DOWN,NULL);
	config_menustrinit(&button->Digital8,KEY_NOR_EIGHT_DOWN,NULL);
	config_menustrinit(&button->Digital9,KEY_NOR_NINE_DOWN,NULL);
	config_menustrinit(&button->DigitalDot,KEY_NOR_DOT_DOWN,NULL);

}
void cfg_return_shift_fun(void)
{
	configdigitalbutton.Digital7.u16_shiftkeyBind = KEY_MUX_SEVEN_DOWN;
	configdigitalbutton.Digital7.shiftfunc = NULL;//重定义shift 功能
}
void cfg_DigitalbuttonInit(__strdigitalbatton* button)//第一次进入.或者恢复重定义按钮
{
	button->Digital7.shiftfunc = NULL;//重定义shift 功能
	cfg_return_NumKey(button);
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			addfun,addfun,addfun,addfun);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			subfun,subfun,subfun,subfun);
	config_menustrinit(&button->Enter,KEY_NOR_ENTER_DOWN,enterfun);
}
void congifMainMenuVFO(void)//功能按键重定义
{
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_enter[str_config.en_lan][APP_CONFIG_NAME],enterfun,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,config_cp_lan_device[str_config.en_lan][APP_CONFIG_NAME],app_cfg_abt_fun,NULL);
//	config_Modifybutton(&Str_configMainMenuVFO.key3,config_cp_lan_previous[str_config.en_lan][APP_CONFIG_NAME],subfun,subfun);
	config_Modifybutton(&Str_configMainMenuVFO.key3,config_cp_lan_status_set[str_config.en_lan][APP_CONFIG_NAME],app_cfg_sysset_fun,app_cfg_sysset_fun);
//	config_Modifybutton(&Str_configMainMenuVFO.key4,config_cp_lan_next[str_config.en_lan][APP_CONFIG_NAME],addfun,addfun);
	config_Modifybutton(&Str_configMainMenuVFO.key4,config_cp_lan_sys_update1[str_config.en_lan][APP_CONFIG_NAME],app_cfg_sysupdate_fun,app_cfg_sysupdate_fun);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_other_exit,NULL);
}

void congifMainMenuVFO_fri(void)//功能按键重定义
{
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_enter[str_config.en_lan][APP_CONFIG_NAME],enterfun,NULL);
	strfunc_list.head_init(&Str_configMainMenuVFO.key1.str_node);
	config_Modifybutton(&Str_configMainMenuVFO.key2,config_cp_lan_device[str_config.en_lan][APP_CONFIG_NAME],app_cfg_abt_fun,NULL);
	strfunc_list.add_tail(&Str_configMainMenuVFO.key2.str_node,&Str_configMainMenuVFO.key1.str_node);
//	config_Modifybutton(&Str_configMainMenuVFO.key3,config_cp_lan_previous[str_config.en_lan][APP_CONFIG_NAME],subfun,subfun);//app_cfg_sysset_fun
	config_Modifybutton(&Str_configMainMenuVFO.key3,config_cp_lan_status_set[str_config.en_lan][APP_CONFIG_NAME],app_cfg_sysset_fun,app_cfg_sysset_fun);//app_cfg_sysset_fun
	strfunc_list.add_tail(&Str_configMainMenuVFO.key3.str_node,&Str_configMainMenuVFO.key1.str_node);
//	config_Modifybutton(&Str_configMainMenuVFO.key4,config_cp_lan_next[str_config.en_lan][APP_CONFIG_NAME],addfun,addfun);//app_cfg_sysupdate_fun
	config_Modifybutton(&Str_configMainMenuVFO.key4,config_cp_lan_sys_update1[str_config.en_lan][APP_CONFIG_NAME],app_cfg_sysupdate_fun,app_cfg_sysupdate_fun);//app_cfg_sysupdate_fun
	strfunc_list.add_tail(&Str_configMainMenuVFO.key4.str_node,&Str_configMainMenuVFO.key1.str_node);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_other_exit,NULL);
	strfunc_list.add_tail(&Str_configMainMenuVFO.key5.str_node,&Str_configMainMenuVFO.key1.str_node);
}
extern lv_font_t kcfont30_genp;
void app_cfg_menu_bar_init_style(void)//深青色..暂时不知为何要定义阴影宽度.
{
	lv_style_copy(&cfg_basic->appCfgsel_style, &lv_style_plain);
	cfg_basic->appCfgsel_style.text.color = LV_COLOR_BLACK;
	cfg_basic->appCfgsel_style.body.grad_color = LV_COLOR_WHITE;//LV_COLOR_TEAL;
	cfg_basic->appCfgsel_style.body.main_color = LV_COLOR_WHITE;
	cfg_basic->appCfgsel_style.text.font = &kcfont30_genp;

	lv_style_copy(&cfg_basic->appCfgNsel_style, &cfg_basic->appCfgsel_style);
	cfg_basic->appCfgNsel_style.text.color = LV_COLOR_WHITE;
	cfg_basic->appCfgNsel_style.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	cfg_basic->appCfgNsel_style.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
}
static int app_cfg_abt_fun(void *param)//进入abt界面的入口函数
{
	cfg_flag.sysabt_flag = true;
	cfg_sys_abt_init();
	return 0;
}

static int app_cfg_sysset_fun(void * param)//进入系统设置界面的入口函数
{
	cfg_flag.sysset_flag = true;
	cfg_sys_set_init();
	cfg_set_menu_bat_refrash();
	cfg_set_dgt_bat_refrash(&configdigitalbutton);
	return 0;
}
static int app_cfg_sysupdate_fun(void * param)//进入更新界面的入口函数
{
	cfg_flag.sysupdate_flag = true;
	cfg_update_system_init();
    return 0;
}

//extern void app_cfg_compass(void);
//static int app_cfg_Compass_fun(void* param)
//{
//	cfg_flag.syscompass_flag = true;
//	app_cfg_compass();
//	return 0;
//}



extern void app_cfg_TxCal(void);
static int app_cfg_sys_TxCal_fun(void* param)
{
	cfg_flag.systxcal_flag = true;
	app_cfg_TxCal();
	extern void  itf_recv_runStop(int menu);
	itf_recv_runStop(0);
	extern bool recv_not_stop_flag;
	recv_not_stop_flag = false;
	return 0;
}



extern void cfg_sys_remote(void);
static int app_cfg_sys_remote_fun(void * param)
{
	cfg_flag.sysremote_flag = true;
	cfg_sys_remote();
	extern void  itf_recv_runStop(int menu);
	itf_recv_runStop(0);
	extern bool recv_not_stop_flag;
	recv_not_stop_flag = false;
	return 0;
}
#ifdef USE_RECV_CFG
extern bool recv_enable_shift;
static int app_cfg_recv_fun(void * param)//进入接收机界面的入口函数
{
	cfg_flag.sysrecv_flag = true;
	cfg_recv_init();
    return 0;
}
#endif
#ifdef USE_SPEC_CFG
extern bool spec_enable_shift;
static int app_cfg_spec_fun(void * param)//进入接收机界面的入口函数
{
	cfg_flag.sysspec_flag = true;
	cfg_spec_init();
    return 0;
}
#endif
static int app_cfg_dcmt_fun(void * param)//进入文件管理界面的入口函数
{
	 cfg_flag.sysdcmt_flag = true;
	 itf_get_now_dcmt_path(&now_dcmt_str);
	 cfg_dcmt_ini(now_dcmt_str.now_path);
	 return 0;
}
void app_dcmt_extern_use(void)
{
	app_cfg_dcmt_fun(NULL);
}

static void app_cfg_menu_delect_list(void)
{
    if (!cfg_sys_list_now_ptr) return;
    cfg_sys_list_now_ptr->prev->next = NULL;
    while (cfg_sys_list_now_ptr) {
        cfg_sys_list *next = cfg_sys_list_now_ptr->next;
        free(cfg_sys_list_now_ptr);
        cfg_sys_list_now_ptr = next;
    }
}
//MENU_ABT_SET -> size(265,40)-->pos(2,2)
//MENU_SYS_SET -> size(266,40)-->pos(268,2)
//MENU_SEP_SET -> size(265,40)-->pos(535,2)
//MENU_RECV_SET -> size(265,41)-->pos(2,43)
//MENU_SOURCE_SET -> size(266,41)-->pos(268,43)
//MENU_DMT -> size(265,41) -->pos(2,85)

void app_cfg_menu_bar_init_lab(void)//创建链表及对象
{
	cfg_basic->app_cfg_pstr_bck[MENU_ABT_SET] = lv_obj_create(app_cfg_chart_lab, NULL);//创建对象的背景
	lv_obj_set_style(cfg_basic->app_cfg_pstr_bck[MENU_ABT_SET], &cfg_basic->appCfgsel_style);

	cfg_basic->app_cfg_pstr_lab[MENU_ABT_SET] =  lv_label_create(cfg_basic->app_cfg_pstr_bck[MENU_ABT_SET], NULL);   /*Create a Label on the current screen*/
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_ABT_SET], config_cp_lan_device_about[str_config.en_lan][APP_CONFIG_NAME]);                  /*Modify the Label's text*/
	lv_obj_set_style(cfg_basic->app_cfg_pstr_lab[MENU_ABT_SET], &cfg_basic->appCfgsel_style);
	lv_obj_set_pos(cfg_basic->app_cfg_pstr_lab[MENU_ABT_SET], 10 , 6);

	cfg_sys_list *p,*t;
	cfg_sys_list *head;
	head=(cfg_sys_list *)malloc(sizeof(cfg_sys_list));
	memset(head, 0, sizeof(cfg_sys_list));
	p = head;

	p->obj = cfg_basic->app_cfg_pstr_bck[MENU_ABT_SET];
	p->obj_txt = cfg_basic->app_cfg_pstr_lab[MENU_ABT_SET];
	p->funok = app_cfg_abt_fun;


	cfg_basic->app_cfg_pstr_bck[MENU_SYS_SET] = lv_obj_create(app_cfg_chart_lab, NULL);//创建对象的背景

	lv_obj_set_style(cfg_basic->app_cfg_pstr_bck[MENU_SYS_SET], &cfg_basic->appCfgNsel_style);

	cfg_basic->app_cfg_pstr_lab[MENU_SYS_SET] =  lv_label_create(cfg_basic->app_cfg_pstr_bck[MENU_SYS_SET], NULL);
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_SYS_SET], config_cp_lan_system_set[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(cfg_basic->app_cfg_pstr_lab[MENU_SYS_SET], &cfg_basic->appCfgNsel_style);
	lv_obj_set_pos(cfg_basic->app_cfg_pstr_lab[MENU_SYS_SET], 10 , 6);

	p=(cfg_sys_list *)malloc(sizeof(cfg_sys_list));
	memset(p, 0, sizeof(cfg_sys_list));
	head->next = p;
	p->prev = head;
	t = p;

	p->obj = cfg_basic->app_cfg_pstr_bck[MENU_SYS_SET];
	p->obj_txt = cfg_basic->app_cfg_pstr_lab[MENU_SYS_SET];
	p->funok = app_cfg_sysset_fun;

	////Document management
	cfg_basic->app_cfg_pstr_bck[MENU_DMT] = lv_obj_create(app_cfg_chart_lab, NULL);//创建对象的背景
	lv_obj_set_style(cfg_basic->app_cfg_pstr_bck[MENU_DMT], &cfg_basic->appCfgNsel_style);

	cfg_basic->app_cfg_pstr_lab[MENU_DMT] =  lv_label_create(cfg_basic->app_cfg_pstr_bck[MENU_DMT], NULL);
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_DMT],config_cp_lan_sys_dmt[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(cfg_basic->app_cfg_pstr_lab[MENU_DMT], &cfg_basic->appCfgNsel_style);
	lv_obj_set_pos(cfg_basic->app_cfg_pstr_lab[MENU_DMT], 10 , 6);

	p=(cfg_sys_list *)malloc(sizeof(cfg_sys_list));
	memset(p, 0, sizeof(cfg_sys_list));
	t->next = p;
	p->prev = t;
	t = p;

	p->obj = cfg_basic->app_cfg_pstr_bck[MENU_DMT];
	p->obj_txt = cfg_basic->app_cfg_pstr_lab[MENU_DMT];
	p->funok = app_cfg_dcmt_fun;

	/*********************************/
	cfg_basic->app_cfg_pstr_bck[MENU_UPDATE_SYS] = lv_obj_create(app_cfg_chart_lab, NULL);//创建对象的背景
	lv_obj_set_style(cfg_basic->app_cfg_pstr_bck[MENU_UPDATE_SYS], &cfg_basic->appCfgNsel_style);

	cfg_basic->app_cfg_pstr_lab[MENU_UPDATE_SYS] =  lv_label_create(cfg_basic->app_cfg_pstr_bck[MENU_UPDATE_SYS], NULL);
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_UPDATE_SYS],config_cp_lan_sys_update[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(cfg_basic->app_cfg_pstr_lab[MENU_UPDATE_SYS], &cfg_basic->appCfgNsel_style);
	lv_obj_set_pos(cfg_basic->app_cfg_pstr_lab[MENU_UPDATE_SYS], 10 , 6);


	p=(cfg_sys_list *)malloc(sizeof(cfg_sys_list));
	memset(p, 0, sizeof(cfg_sys_list));
	t->next = p;
	p->prev = t;
	t = p;

	p->obj = cfg_basic->app_cfg_pstr_bck[MENU_UPDATE_SYS];
	p->obj_txt = cfg_basic->app_cfg_pstr_lab[MENU_UPDATE_SYS];
	p->funok = app_cfg_sysupdate_fun;


//	/*********************************/
//	cfg_basic->app_cfg_pstr_bck[MENU_COMPASS] = lv_obj_create(app_cfg_chart_lab, NULL);//创建对象的背景
//	lv_obj_set_style(cfg_basic->app_cfg_pstr_bck[MENU_COMPASS], &cfg_basic->appCfgNsel_style);
//
//	cfg_basic->app_cfg_pstr_lab[MENU_COMPASS] =  lv_label_create(cfg_basic->app_cfg_pstr_bck[MENU_COMPASS], NULL);
//	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_COMPASS],config_cp_lan_sys_Compass[str_config.en_lan][APP_CONFIG_NAME]);
//	lv_obj_set_style(cfg_basic->app_cfg_pstr_lab[MENU_COMPASS], &cfg_basic->appCfgNsel_style);
//	lv_obj_set_pos(cfg_basic->app_cfg_pstr_lab[MENU_COMPASS], 10 , 6);
//
//
//	p=(cfg_sys_list *)malloc(sizeof(cfg_sys_list));
//	memset(p, 0, sizeof(cfg_sys_list));
//	t->next = p;
//	p->prev = t;
//	t = p;
//
//	p->obj = cfg_basic->app_cfg_pstr_bck[MENU_COMPASS];
//	p->obj_txt = cfg_basic->app_cfg_pstr_lab[MENU_COMPASS];
//	p->funok = app_cfg_Compass_fun;

	/*********************************/
	cfg_basic->app_cfg_pstr_bck[MENU_REMOTE] = lv_obj_create(app_cfg_chart_lab, NULL);//创建对象的背景
	lv_obj_set_style(cfg_basic->app_cfg_pstr_bck[MENU_REMOTE], &cfg_basic->appCfgNsel_style);

	cfg_basic->app_cfg_pstr_lab[MENU_REMOTE] =  lv_label_create(cfg_basic->app_cfg_pstr_bck[MENU_REMOTE], NULL);
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_REMOTE],config_cp_lan_sys_remote[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(cfg_basic->app_cfg_pstr_lab[MENU_REMOTE], &cfg_basic->appCfgNsel_style);
	lv_obj_set_pos(cfg_basic->app_cfg_pstr_lab[MENU_REMOTE], 10 , 6);


	p=(cfg_sys_list *)malloc(sizeof(cfg_sys_list));
	memset(p, 0, sizeof(cfg_sys_list));
	t->next = p;
	p->prev = t;
	t = p;

	p->obj = cfg_basic->app_cfg_pstr_bck[MENU_REMOTE];
	p->obj_txt = cfg_basic->app_cfg_pstr_lab[MENU_REMOTE];
	p->funok = app_cfg_sys_remote_fun;

//	/************************************/
//	/*********************************/
//
//
//	p=(cfg_sys_list *)malloc(sizeof(cfg_sys_list));
//	memset(p, 0, sizeof(cfg_sys_list));
//	t->next = p;
//	p->prev = t;
//	t = p;
//


	/*********************************/
	cfg_basic->app_cfg_pstr_bck[MENU_TXCAL] = lv_obj_create(app_cfg_chart_lab, NULL);//创建对象的背景
	lv_obj_set_style(cfg_basic->app_cfg_pstr_bck[MENU_TXCAL], &cfg_basic->appCfgNsel_style);

	cfg_basic->app_cfg_pstr_lab[MENU_TXCAL] =  lv_label_create(cfg_basic->app_cfg_pstr_bck[MENU_TXCAL], NULL);
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_TXCAL],config_cp_lan_sys_TxCal[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(cfg_basic->app_cfg_pstr_lab[MENU_TXCAL], &cfg_basic->appCfgNsel_style);
	lv_obj_set_pos(cfg_basic->app_cfg_pstr_lab[MENU_TXCAL], 10 , 6);

	p=(cfg_sys_list *)malloc(sizeof(cfg_sys_list));
	memset(p, 0, sizeof(cfg_sys_list));
	t->next = p;
	p->prev = t;
	t = p;

	p->obj = cfg_basic->app_cfg_pstr_bck[MENU_TXCAL];
	p->obj_txt = cfg_basic->app_cfg_pstr_lab[MENU_TXCAL];
	p->funok = app_cfg_sys_TxCal_fun;


	/*********************************/
	head->prev = t;
	t->next = head;
	/*************/
	cfg_sys_list_now_ptr = head;
	/********************************/
	lv_obj_set_pos(cfg_sys_list_now_ptr->obj,0,2);
	lv_obj_set_size(cfg_sys_list_now_ptr->obj,802,40);
	cfg_sys_list_now_ptr = cfg_sys_list_now_ptr->next;

	lv_obj_set_pos(cfg_sys_list_now_ptr->obj,0,43);
	lv_obj_set_size(cfg_sys_list_now_ptr->obj,802,41);
	cfg_sys_list_now_ptr = cfg_sys_list_now_ptr->next;

	int i = 0;
	for(i = 2; cfg_sys_list_now_ptr != head; i++)
	{
		lv_obj_set_pos(cfg_sys_list_now_ptr->obj,0,43+(i - 1) * 42);
		lv_obj_set_size(cfg_sys_list_now_ptr->obj,802,41);
		cfg_sys_list_now_ptr = cfg_sys_list_now_ptr->next;
	}
	cfg_sys_list_now_ptr = head;
}
extern __modebasicparamset modebasicparamset;
void cfgMenuBasicSet(void)
{
	modebasicparamset.AF.func = NULL;
	modebasicparamset.AF.longfunc = NULL;
	modebasicparamset.RFCF.func = NULL;
	modebasicparamset.RFCF.longfunc = NULL;
	modebasicparamset.Modu.func = NULL;
	modebasicparamset.Modu.longfunc = NULL;
	modebasicparamset.Modu.shiftfunc = NULL;
	modebasicparamset.LEV.func = NULL;
	modebasicparamset.LEV.longfunc = NULL;
	modebasicparamset.Span.func = NULL;
	modebasicparamset.Span.longfunc = NULL;
	modebasicparamset.Span.shiftfunc = NULL;

	modebasicparamset.Marker.func = NULL;
	modebasicparamset.Marker.longfunc = NULL;
	modebasicparamset.Marker.shiftfunc = NULL;

	modebasicparamset.User1.func = NULL;
	modebasicparamset.User1.cfun = NULL;
	modebasicparamset.User1.shiftfunc = NULL;

	modebasicparamset.User2.func = NULL;
	modebasicparamset.User2.cfun = NULL;
	modebasicparamset.User2.shiftfunc = NULL;
}
void app_cfg_basic(void)//进入系统设置初始化的入口函数
{
	if(cfg_basic == NULL)
	{
		cfg_basic = (cfg_basic_struct *)malloc(sizeof(cfg_basic_struct));
		memset(cfg_basic, 0, sizeof(cfg_basic_struct));
	}

	if(cfg_lcd_basic == NULL)
	{
		cfg_lcd_basic = (cfg_lcd_test_struct *)malloc(sizeof(cfg_lcd_test_struct));
		memset(cfg_lcd_basic, 0, sizeof(cfg_lcd_test_struct));
	}
	cfg_DigitalbuttonInit_fri(&configdigitalbutton);
	configbuttonRamInit(&configmainmenu);
	congifMainMenuVFO_fri();
	strfunc_appBar.app_func_set(&configMenuBar);
	cfgMenuBasicSet();
//	congifMainMenuVFO();

	lv_style_copy(&cfg_basic->app_cfg_chart_style, &lv_style_plain);
	cfg_basic->app_cfg_chart_style.line.width = 1;
	cfg_basic->app_cfg_chart_style.body.grad_color = LV_COLOR_MAKE(0x00,0x00,0x00);
	cfg_basic->app_cfg_chart_style.body.main_color = LV_COLOR_MAKE(0x00,0x00,0x00);
	cfg_basic->app_cfg_chart_style.line.color = LV_COLOR_MAKE(0x50,0x50,0x50);
	/*Create a chart*/
	app_cfg_chart_lab = lv_chart_create(app_cfg_father_obj_lab, NULL);
	lv_obj_set_size(app_cfg_chart_lab, 801, 421);
	lv_obj_set_style(app_cfg_chart_lab, &cfg_basic->app_cfg_chart_style);
	lv_obj_align(app_cfg_chart_lab, NULL, LV_ALIGN_CENTER, -1, -1);
//	lv_chart_set_type(app_cfg_chart_lab, LV_CHART_TYPE_POINT | LV_CHART_TYPE_LINE);   /*Show lines and points too*/
//	lv_chart_set_series_opa(app_cfg_chart_lab, LV_OPA_70);                            /*Opacity of the data series*/
	lv_chart_set_series_width(app_cfg_chart_lab, 11);
	lv_chart_set_div_line_count(app_cfg_chart_lab, 9, 0);
	/*Line width and point radious*/
	app_cfg_menu_bar_init_style();//初始化风格
	app_cfg_menu_bar_init_lab();//创建链表及对象
}

void cfg_basic_refresh_language(void)//设置语言后的恢复入口.当语言被改变后,则调用该函数
{
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_ABT_SET], config_cp_lan_device_about[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_SYS_SET], config_cp_lan_system_set[str_config.en_lan][APP_CONFIG_NAME]);
#ifdef USE_SPEC_CFG
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_SEP_SET], config_cp_lan_spec_set[str_config.en_lan][APP_CONFIG_NAME]);
#endif
#ifdef USE_RECV_CFG
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_RECV_SET], config_cp_lan_recv_set[str_config.en_lan][APP_CONFIG_NAME]);
#endif
#ifdef USE_SOURCE_CFG
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_SOURCE_SET], config_cp_lan_source_set[str_config.en_lan][APP_CONFIG_NAME]);
#endif
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_UPDATE_SYS], config_cp_lan_sys_update[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_DMT], config_cp_lan_sys_dmt[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_TXCAL],config_cp_lan_sys_TxCal[str_config.en_lan][APP_CONFIG_NAME]);
	lv_label_set_text(cfg_basic->app_cfg_pstr_lab[MENU_REMOTE],config_cp_lan_sys_remote[str_config.en_lan][APP_CONFIG_NAME]);
}


void cfg_basic_delect(void)//删除父对象,及链表,并释放该界面的结构体申请的动态内存
{
	lv_obj_del(app_cfg_father_obj_lab);
	app_cfg_father_obj_lab = NULL;
	app_cfg_menu_delect_list();
	free(cfg_basic);
	cfg_basic = NULL;
}


#ifdef USE_SPEC_CFG
	static void shift_fun_spec(void)
	{
		spec_enable_shift = true;
		void * param = NULL;
		configinit(param);
		addfun(param);
		addfun(param);
		enterfun(param);
	}
#endif

#ifdef USE_RECV_CFG
static void shift_fun_recv(void)
{
	recv_enable_shift = true;
	void * param = NULL;
	configinit(param);
	addfun(param);
	addfun(param);
	addfun(param);
	enterfun(param);
}
#endif
int shift_fun_init(void* par)
{
	extern UI_STATUS CUR_UI_STATUS;
	switch(CUR_UI_STATUS)
	{
#ifdef USE_SPEC_CFG
		case SPECTRUM:	shift_fun_spec(); break;
#endif
#ifdef USE_RECV_CFG
		case RECEIVER:	shift_fun_recv(); break;
#endif
		default:break;
	}
	return 0;
}
