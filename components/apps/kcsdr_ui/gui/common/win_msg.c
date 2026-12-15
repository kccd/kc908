#include "win_msg.h"
extern __modebasicparamset modebasicparamset;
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


typedef struct{
lv_style_t win_top_style;
lv_style_t win_cnt_style;
lv_style_t win_cnt_style1;

lv_obj_t * win_topBck_obj;
lv_obj_t * win_topLab_obj;

lv_obj_t * win_cntBck_obj;
lv_obj_t * win_cntLab_obj;
}WinMsg_str_t;

WinMsg_t WinMsg;
static WinMsg_str_t * WinMsg_str = NULL;

void WinMsg_init(char *str_top,char * str_cnt)
{
	if(WinMsg_str == NULL)
	{
		WinMsg_str = (WinMsg_str_t*)malloc(sizeof(WinMsg_str_t));
		memset(WinMsg_str, 0, sizeof(WinMsg_str_t));
	}

	lv_style_copy(&WinMsg_str->win_top_style, &lv_style_pretty);
	WinMsg_str->win_top_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	WinMsg_str->win_top_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	WinMsg_str->win_top_style.text.letter_space = 2;
	WinMsg_str->win_top_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	WinMsg_str->win_top_style.body.border.width = 0;
	WinMsg_str->win_top_style.body.padding.hor = 0;
	WinMsg_str->win_top_style.body.padding.ver = 0;
	WinMsg_str->win_top_style.body.radius = 0;

	lv_style_copy(&WinMsg_str->win_cnt_style, &WinMsg_str->win_top_style);
	WinMsg_str->win_cnt_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);

	lv_style_copy(&WinMsg_str->win_cnt_style1, &WinMsg_str->win_cnt_style);
	WinMsg_str->win_cnt_style1.text.font = &kcfont40_genp;

	WinMsg_str->win_topBck_obj = lv_obj_create(WinMsg.now_father_obj,NULL);
	lv_obj_set_style(WinMsg_str->win_topBck_obj, &WinMsg_str->win_top_style);
	lv_obj_set_size(WinMsg_str->win_topBck_obj, 800, 30);
	lv_obj_set_pos(WinMsg_str->win_topBck_obj,0,WinMsg.y_pos);

	WinMsg_str->win_topLab_obj = lv_label_create(WinMsg_str->win_topBck_obj,NULL);
	lv_obj_set_style(WinMsg_str->win_topLab_obj, &WinMsg_str->win_top_style);
	lv_obj_set_pos(WinMsg_str->win_topLab_obj,10,3);
	lv_label_set_text(WinMsg_str->win_topLab_obj,str_top);

	WinMsg_str->win_cntBck_obj = lv_obj_create(WinMsg.now_father_obj,NULL);
	lv_obj_set_style(WinMsg_str->win_cntBck_obj, &lv_style_plain);
	lv_obj_set_size(WinMsg_str->win_cntBck_obj, 800, 420 - WinMsg.y_pos -30);
	lv_obj_set_pos(WinMsg_str->win_cntBck_obj,0,WinMsg.y_pos + 30);

	WinMsg_str->win_cntLab_obj = lv_label_create(WinMsg_str->win_cntBck_obj,NULL);
	lv_obj_set_style(WinMsg_str->win_cntLab_obj, &WinMsg_str->win_cnt_style);
	lv_label_set_text(WinMsg_str->win_cntLab_obj, str_cnt);
	lv_obj_set_pos(WinMsg_str->win_cntLab_obj,10,10);
	lv_label_set_recolor(WinMsg_str->win_cntLab_obj, true);

	WinMsg_str_button();
	return;
}
void WinMsg_refresh(char *str_cnt)
{
	lv_label_set_text(WinMsg_str->win_cntLab_obj, str_cnt);
	lv_obj_set_pos(WinMsg_str->win_cntLab_obj,10,10);
}

static void change_point(int(**oldfun)(void * param),int(*newfun)(void * param))
{
	*oldfun = newfun;
}
static int press_ok(void *param)
{
	if(WinMsg_str != NULL)
	{
	  lv_obj_del(WinMsg_str->win_topBck_obj);
	  lv_obj_del(WinMsg_str->win_cntBck_obj);
	  free(WinMsg_str);
	  WinMsg_str = NULL;
	}
	WinMsg.enter_fun();
	return 0;
}

static int press_back(void *param)
{
	if(WinMsg_str != NULL)
	{
	  lv_obj_del(WinMsg_str->win_topBck_obj);
	  lv_obj_del(WinMsg_str->win_cntBck_obj);
	  free(WinMsg_str);
	  WinMsg_str = NULL;
	}
	WinMsg.back_fun();
	return 0;
}



void WinMsg_str_button(void)
{
	if(WinMsg.not_disp_but == false)
	{
		config_Modifybutton(&WinMsg.Str_pubMainMenuVFO->key1,pub_lan_ok[str_config.en_lan][APP_CONFIG_NAME],press_ok,NULL);
		config_Modifybutton(&WinMsg.Str_pubMainMenuVFO->key2,"--",NULL,NULL);
		config_Modifybutton(&WinMsg.Str_pubMainMenuVFO->key3,"--",NULL,NULL);
		config_Modifybutton(&WinMsg.Str_pubMainMenuVFO->key4,"--",NULL,NULL);
		config_Modifybutton(&WinMsg.Str_pubMainMenuVFO->key5,pub_lan_back[str_config.en_lan][APP_CONFIG_NAME],press_back,NULL);
	}
	else
	{
		config_Modifybutton(&WinMsg.Str_pubMainMenuVFO->key1,"--",NULL,NULL);
		config_Modifybutton(&WinMsg.Str_pubMainMenuVFO->key2,"--",NULL,NULL);
		config_Modifybutton(&WinMsg.Str_pubMainMenuVFO->key3,"--",NULL,NULL);
		config_Modifybutton(&WinMsg.Str_pubMainMenuVFO->key4,"--",NULL,NULL);
		config_Modifybutton(&WinMsg.Str_pubMainMenuVFO->key5,"--",NULL,NULL);
	}

	change_point(&WinMsg.pubdgtbtn->Digital0.func,NULL);
	change_point(&WinMsg.pubdgtbtn->Digital1.func,NULL);
	change_point(&WinMsg.pubdgtbtn->Digital2.func,NULL);
	change_point(&WinMsg.pubdgtbtn->Digital3.func,NULL);
	change_point(&WinMsg.pubdgtbtn->Digital4.func,NULL);
	change_point(&WinMsg.pubdgtbtn->Digital5.func,NULL);
	change_point(&WinMsg.pubdgtbtn->Digital6.func,NULL);
	change_point(&WinMsg.pubdgtbtn->Digital7.func,NULL);
	change_point(&WinMsg.pubdgtbtn->Digital8.func,NULL);
	change_point(&WinMsg.pubdgtbtn->Digital9.func,NULL);


	config_menustrinit_any(WinMsg.pubdgtbtn,&WinMsg.pubdgtbtn->DigitalDot,KEY_NOR_DOT_DOWN,NULL);

	cfg_menustrinit_any(WinMsg.pubdgtbtn,&WinMsg.pubdgtbtn->Add,
			KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			NULL,NULL,NULL,NULL);
	cfg_menustrinit_any(WinMsg.pubdgtbtn,&WinMsg.pubdgtbtn->Sub,
			KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			NULL,NULL,NULL,NULL);
	if(WinMsg.not_disp_but == false)
		config_menustrinit_any(WinMsg.pubdgtbtn,&WinMsg.pubdgtbtn->Enter,KEY_NOR_ENTER_DOWN,press_ok);
	else
		config_menustrinit_any(WinMsg.pubdgtbtn,&WinMsg.pubdgtbtn->Enter,KEY_NOR_ENTER_DOWN,NULL);
	config_menustrinit_any(WinMsg.pubdgtbtn,&WinMsg.pubdgtbtn->Add_up,KEY_ENCODER_UP_FORWARD,NULL);
	config_menustrinit_any(WinMsg.pubdgtbtn,&WinMsg.pubdgtbtn->Sub_up,KEY_ENCODER_UP_BACKWARD,  NULL);

	config_menustrinit_any(WinMsg.pubdgtbtn,&WinMsg.pubdgtbtn->Add_front,KEY_ENCODER_USER_FORWARD,NULL);
	config_menustrinit_any(WinMsg.pubdgtbtn,&WinMsg.pubdgtbtn->Sub_front,KEY_ENCODER_USER_BACKWARD,NULL);
	cfgMenuBasicSet();
}
