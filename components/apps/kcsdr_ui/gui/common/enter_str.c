#include "enter_str.h"

//#define USE_ALL_STR
//#define PUB_STR_NUM  18   //PUB_STR_NUM < 20
#define MAX_DGT_STR_LEN 10
typedef struct{
int symbol_num;
char list_key_txt[100];
char txt_key_select[5+8];
char txt_save_key[30];
char dgt_button_str_buf[MAX_DGT_STR_LEN];//根据键盘设计,最长只有9个字符+1个结束符
uint16_t dgt_button_str_offset[MAX_DGT_STR_LEN];
uint8_t dgt_button_offset_ptr;
bool enter_dgt_button_str_flag;

lv_style_t win_top_style;
lv_style_t win_cnt_style;
lv_style_t win_cnt_style1;

lv_obj_t * win_topBck_obj;
lv_obj_t * win_topLab_obj;

lv_obj_t * win_cntBck_obj;
lv_obj_t * win_cntLab_obj;

lv_obj_t * win_cntMenu_obj;
lv_obj_t * win_cntTxt_obj;

lv_obj_t * Underscore_obj;//下划线对象

uint8_t now_key_ptr;
uint8_t now_save_key_ptr;
}pubStrKey_t;

PubEnterStr_t * PubEnterStr = NULL;
static pubStrKey_t * pubStrKey = NULL;
static uint8_t PUB_STR_NUM = 19;
static char *pub_lan_symbol[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
{
	/// English
	{"Symbol"},
	/// Chinese simplified
	{"符号"},
	/// Chinese traditional
	{""},
};
static char *pub_lan_letter[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
{
	/// English
	{"Letter"},
	/// Chinese simplified
	{"字母"},
	/// Chinese traditional
	{""},
};
static char *pub_lan_delete[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
{
	/// English
	{"Delete"},
	/// Chinese simplified
	{"删除"},
	/// Chinese traditional
	{""},
};

static  char *pub_lan_save[LANGUAGE_COUNT][APP_CONFIG_LAN_COUNT] =
 {
 	/// English
 	{"Save"},
 	/// Chinese simplified
 	{"保存"},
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
static void dgt_str_dispRefresh(void);
static void pubStrKey_button(uint8_t style);
static int pubTo_exit_dgt_str(void *param);
static void change_point(int(**oldfun)(void * param),int(*newfun)(void * param))
{
	*oldfun = newfun;
}

static int pubTo_enter(void *param)
 {
	 if(pubStrKey->now_save_key_ptr < PUB_STR_NUM)
	{
		pubStrKey->now_save_key_ptr = pubStrKey->now_save_key_ptr + 1;
	}
	pubStrKey->txt_save_key[pubStrKey->now_save_key_ptr] = pubStrKey->list_key_txt[pubStrKey->now_key_ptr];
	lv_label_set_text(pubStrKey->win_cntTxt_obj, pubStrKey->txt_save_key);
 	return 0;
 }

 static int pubTo_symbol(void *param)
 {
	 if(pubStrKey->enter_dgt_button_str_flag == true)
	 {
		 pubTo_exit_dgt_str(param);
	 }
	 pubStrKey->now_key_ptr=62;
	 pubStrKey->txt_key_select[1]=pubStrKey->list_key_txt[pubStrKey->now_key_ptr];
	 lv_label_set_text(pubStrKey->win_cntMenu_obj, pubStrKey->txt_key_select);
 	 return 0;
 }

  static int pubTo_letter(void *param)
  {
	 if(pubStrKey->enter_dgt_button_str_flag == true)
	 {
		 pubTo_exit_dgt_str(param);
	 }
 	 pubStrKey->now_key_ptr=0;
 	 pubStrKey->txt_key_select[1]=pubStrKey->list_key_txt[pubStrKey->now_key_ptr];
 	 lv_label_set_text(pubStrKey->win_cntMenu_obj, pubStrKey->txt_key_select);
  	 return 0;
  }
  static int pubTo_delete(void *param)
  {
  	 if(pubStrKey->now_save_key_ptr > 0)
  	 {
  		 pubStrKey->txt_save_key[pubStrKey->now_save_key_ptr]= ' ';
  		 pubStrKey->now_save_key_ptr = pubStrKey->now_save_key_ptr - 1;
  	 }
  	 lv_label_set_text(pubStrKey->win_cntTxt_obj, pubStrKey->txt_save_key);
  	return 0;
  }

  static void pubGetStr(char * Save_buf,char * now_buf)
  {
	char temp[PUB_STR_NUM+1];
	uint8_t flag = 0;
	memset(temp, 0, sizeof(char)*(PUB_STR_NUM+1));
	temp[11] = '\0';
	for(int i = PUB_STR_NUM - 1;i >= 0; i--)
	{
		if((now_buf[i+1] == ' ') && (flag == 0))
		{
			temp[i] =  '\0';
			flag = 0;
		}
		else
		{
			temp[i] = now_buf[i+1];
			flag = 1;
		}
	}
	snprintf(Save_buf,30,"%s",temp);
  }
  static void pubExitEnterStr(void)
  {
	  if(pubStrKey != NULL)
	  {
		  lv_obj_del(pubStrKey->win_topBck_obj);
		  lv_obj_del(pubStrKey->win_cntBck_obj);
		  free(pubStrKey);
		  pubStrKey = NULL;
	  }
  }
   static int PubTo_save(void *param)
    {
	    pubGetStr(PubEnterStr->enter_buf,pubStrKey->txt_save_key);
	    PubEnterStr->set_value_fun(0);
	    pubExitEnterStr();
	    PubEnterStr->exit_refresh_button();
    	return 0;
    }
 static int pubTo_add(void *param)
 {
	 if(pubStrKey->now_key_ptr < pubStrKey->symbol_num -1)
	 {
		 pubStrKey->now_key_ptr = pubStrKey->now_key_ptr + 1;
	 }
	 else
	 {
		 pubStrKey->now_key_ptr = 0;
	 }
	 pubStrKey->txt_key_select[1]=pubStrKey->list_key_txt[pubStrKey->now_key_ptr];
	 lv_label_set_text(pubStrKey->win_cntMenu_obj, pubStrKey->txt_key_select);
 	return 0;
 }
 static int pubTo_sub(void *param)
 {
	 if(pubStrKey->now_key_ptr > 0)
	 {
		 pubStrKey->now_key_ptr = pubStrKey->now_key_ptr - 1;
	 }
	 else
	 {
		 pubStrKey->now_key_ptr = pubStrKey->symbol_num -1;
	 }
	 pubStrKey->txt_key_select[1]=pubStrKey->list_key_txt[pubStrKey->now_key_ptr];
	 lv_label_set_text(pubStrKey->win_cntMenu_obj, pubStrKey->txt_key_select);
 	return 0;
 }

 static int pubTo_add_encode(void *param)
 {
	 uint8_t encode_index = common_encoder_up_value();
	 if(pubStrKey->now_key_ptr +  encode_index - 1< pubStrKey->symbol_num -1)
	 {
		 pubStrKey->now_key_ptr = pubStrKey->now_key_ptr + encode_index;
	 }
	 else
	 {
		 pubStrKey->now_key_ptr = 0;
	 }
	 pubStrKey->txt_key_select[1]=pubStrKey->list_key_txt[pubStrKey->now_key_ptr];
	 lv_label_set_text(pubStrKey->win_cntMenu_obj, pubStrKey->txt_key_select);
 	return 0;
 }
 static int pubTo_sub_encode(void *param)
 {
	 uint8_t encode_index = common_encoder_up_value();
	 if(pubStrKey->now_key_ptr -  encode_index + 1 > 0)
	 {
		 pubStrKey->now_key_ptr = pubStrKey->now_key_ptr - encode_index;
	 }
	 else
	 {
		 pubStrKey->now_key_ptr = pubStrKey->symbol_num -1;
	 }
	 pubStrKey->txt_key_select[1]=pubStrKey->list_key_txt[pubStrKey->now_key_ptr];
	 lv_label_set_text(pubStrKey->win_cntMenu_obj, pubStrKey->txt_key_select);
 	return 0;
 }
//

 static int pubTo_add_dgt_str(void *param)
 {
	 uint8_t len = strlen(pubStrKey->dgt_button_str_buf);
	 if(pubStrKey->dgt_button_offset_ptr < len - 1)
	 {
		 pubStrKey->dgt_button_offset_ptr = pubStrKey->dgt_button_offset_ptr + 1;
	 }
	 else
	 {
		 pubStrKey->dgt_button_offset_ptr = 0;
	 }
	 dgt_str_dispRefresh();
 	return 0;
 }
 static int pubTo_sub_dgt_str(void *param)
 {
	 uint8_t len = strlen(pubStrKey->dgt_button_str_buf);
	 if(pubStrKey->dgt_button_offset_ptr > 0)
	 {
		 pubStrKey->dgt_button_offset_ptr = pubStrKey->dgt_button_offset_ptr - 1;
	 }
	 else
	 {
		 pubStrKey->dgt_button_offset_ptr = len -1;
	 }
	 dgt_str_dispRefresh();
 	return 0;
 }
 static int pubTo_exit(void *param)
  {
	 pubExitEnterStr();
	 if(PubEnterStr != NULL)
	 {
		 PubEnterStr->exit_refresh_button();
	 }
  	 return 0;
  }
static int pubTo_exit_dgt_str(void *param)
{
	snprintf( pubStrKey->txt_key_select,5+8,"[%c]:", pubStrKey->list_key_txt[pubStrKey->now_key_ptr]);
	lv_label_set_text(pubStrKey->win_cntMenu_obj, pubStrKey->txt_key_select);
	pubStrKey->enter_dgt_button_str_flag = false;
	pubStrKey->dgt_button_offset_ptr = 0;
	lv_obj_set_hidden(pubStrKey->Underscore_obj,true);
	pubStrKey_button(0);
	return 0;
}
 static void pubTo_GetStrForAllDgt(char str)
 {
	 uint8_t str_len = 10;
	 switch(str)
	 {
		 case '0':
		 {
			 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s","0_");
			 break;
		 }
		 case '1':
		 {
			 if(PubEnterStr->use_all_str == true)
			 {
				 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s","1");//μ
			 }
			 else
			 {
				 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s","1");
			 }
			 break;
		 }
		 case '2':
		 {
			 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s","2ABCabc");
			 break;
		 }
		 case '3':
		 {
			 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s","3DEFdef");
			 break;
		 }
		 case '4':
		 {
			 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s","4GHIghi");
			 break;
		 }
		 case '5':
		 {
			 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s","5JKLjkl");
			 break;
		 }
		 case '6':
		 {
			 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s","6MNOmno");
			 break;
		 }
		 case '7':
		 {
			 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s","7PQRSpqrs");
			 break;
		 }
		 case '8':
		 {
			 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s","8TUVtuv");
			 break;
		 }
		 case '9':
		 {
			 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s","9WXYZwxyz");
			 break;
		 }
		 case '.':
		 {
			 if(PubEnterStr->use_all_str == true)
				 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s",".-");
			 else
				 snprintf(pubStrKey->dgt_button_str_buf,str_len,"%s",".");
			 break;
		 }
		 default:
		 {
			 snprintf(pubStrKey->dgt_button_str_buf,8,"%s"," ");
			 break;
		 }
	 }
 }

 static void pubTo_GetStrForAllDgt_offset(char str,uint16_t base)
 {
	 uint16_t offset[MAX_DGT_STR_LEN] = {base};
	 switch(str)
	 {
		 case '0'://2个字符
		 {
			 offset[0] = base;offset[1] = base + 21;
			 break;
		 }
		 case '1':
		 {
			 if(PubEnterStr->use_all_str == true)
			 {
				 offset[0] = base;offset[1] = base + 20;
			 }
			 else
			 {
				 offset[0] = base;
			 }
			 break;
		 }
		 case '2':
		 {
			 offset[0] = base;offset[1] = base+21;offset[2] = base+41;offset[3] = base+61;offset[4] = base+80;offset[5] = base+99;offset[6] = base+119;
			 break;
		 }
		 case '3':
		 {
			 offset[0] = base;offset[1] = base+19;offset[2] = base+38;offset[3] = base+58;offset[4] = base+77;offset[5] = base+94;offset[6] = base+114;
			 break;
		 }
		 case '4':
		 {
			 offset[0] = base;offset[1] = base+20;offset[2] = base+39;offset[3] = base+51;offset[4] = base+65;offset[5] = base+84;offset[6] = base+98;
			 break;
		 }
		 case '5':
		 {
			 offset[0] = base;offset[1] = base+20;offset[2] = base+39;offset[3] = base+59;offset[4] = base+77;offset[5] = base+91;offset[6] = base+104;
			 break;
		 }
		 case '6':
		 {
			 offset[0] = base;offset[1] = base+20;offset[2] = base+39;offset[3] = base+58;offset[4] = base+78;offset[5] = base+97;offset[6] = base+116;
			 break;
		 }
		 case '7':
		 {
			 offset[0] = base;offset[1] = base+20;offset[2] = base+39;offset[3] = base+59;offset[4] = base+78;offset[5] = base+97;offset[6] = base+117;
			 offset[7] = base+133;offset[8] = base+149;
			 break;
		 }
		 case '8':
		 {
			 offset[0] = base;offset[1] = base+20;offset[2] = base+39;offset[3] = base+59;offset[4] = base+79;offset[5] = base+97;offset[6] = base+116;
			 break;
		 }
		 case '9':
		 {
			 offset[0] = base;offset[1] = base+20;offset[2] = base+42;offset[3] = base+63;offset[4] = base+83;offset[5] = base+103;offset[6] = base+123;
			 offset[7] = base+141;offset[8] = base+160;
			 break;
		 }
		 case '.':
		 {
			 if(PubEnterStr->use_all_str == true)
			 {
				 offset[0] = base-8;offset[1] = base+8;
			 }
			 else
			 {
				 offset[0] = base-8;
			 }
			 break;
		 }
		 default:
		 {
			 offset[0] = base;
			 break;
		 }
	 }
	 for(int i = 0;i < MAX_DGT_STR_LEN - 1;i++)
	 {
		 pubStrKey->dgt_button_str_offset[i] = offset[i];
	 }
 }
 static void pubTo_GetStr(char str)
 {
	pubTo_GetStrForAllDgt(str);
	pubTo_GetStrForAllDgt_offset(str,27);//base == 27

	pubStrKey->enter_dgt_button_str_flag = true;
	pubStrKey->dgt_button_offset_ptr = 0;

	if(pubStrKey->now_save_key_ptr < PUB_STR_NUM)
	{
		pubStrKey->now_save_key_ptr = pubStrKey->now_save_key_ptr + 1;
	}
	dgt_str_dispRefresh();
	pubStrKey_button(1);


}
 static void dgt_str_dispRefresh(void)
 {
	char str;
	snprintf(pubStrKey->txt_key_select,5+8,"[%s]:",pubStrKey->dgt_button_str_buf);
	lv_label_set_text(pubStrKey->win_cntMenu_obj, pubStrKey->txt_key_select);
	lv_obj_set_hidden(pubStrKey->Underscore_obj,false);
	lv_obj_set_pos(pubStrKey->Underscore_obj,pubStrKey->dgt_button_str_offset[pubStrKey->dgt_button_offset_ptr],43);

	str = pubStrKey->dgt_button_str_buf[pubStrKey->dgt_button_offset_ptr];
//	printf_str("str = μ%c;%d\n",str,str);
	pubStrKey->txt_save_key[pubStrKey->now_save_key_ptr] = str;
	lv_label_set_text(pubStrKey->win_cntTxt_obj, pubStrKey->txt_save_key);
 }


 static int dgt_0(void * param)
 {
 	pubTo_GetStr('0');
// 	printf_str("000->");
 	return 0;
 }

 static int dgt_1(void * param)
 {
 	pubTo_GetStr('1');
 	return 0;
 }
 static int dgt_2(void * param)
 {
 	pubTo_GetStr('2');
 	return 0;
 }
 static int dgt_3(void * param)
 {
 	pubTo_GetStr('3');
 	return 0;
 }
 static int dgt_4(void * param)
 {
 	pubTo_GetStr('4');
 	return 0;
 }
 static int dgt_5(void * param)
 {
 	pubTo_GetStr('5');
 	return 0;
 }
 static int dgt_6(void * param)
 {
 	pubTo_GetStr('6');
 	return 0;
 }
 static int dgt_7(void * param)
 {
 	pubTo_GetStr('7');
 	return 0;
 }
 static int dgt_8(void * param)
 {
 	pubTo_GetStr('8');
 	return 0;
 }
 static int dgt_9(void * param)
 {
 	pubTo_GetStr('9');
 	return 0;
 }
 static int dgt_dot(void * param)
 {
 	pubTo_GetStr('.');
 	return 0;
 }
static void pubStrKey_button(uint8_t style)
{
	printf_str("style == %d\n",style);
//#ifdef USE_ALL_STR
	config_Modifybutton(&PubEnterStr->Str_pubMainMenuVFO->key1,pub_lan_symbol[str_config.en_lan][APP_CONFIG_NAME],pubTo_symbol,NULL);
//#else
//	config_Modifybutton(&PubEnterStr->Str_pubMainMenuVFO->key1,pub_lan_digit[str_config.en_lan][APP_CONFIG_NAME],pubTo_digit,NULL);
//#endif
	config_Modifybutton(&PubEnterStr->Str_pubMainMenuVFO->key2,pub_lan_letter[str_config.en_lan][APP_CONFIG_NAME],pubTo_letter,NULL);
	config_Modifybutton(&PubEnterStr->Str_pubMainMenuVFO->key3,pub_lan_delete[str_config.en_lan][APP_CONFIG_NAME],pubTo_delete,NULL);
	config_Modifybutton(&PubEnterStr->Str_pubMainMenuVFO->key4,pub_lan_save[str_config.en_lan][APP_CONFIG_NAME],PubTo_save,NULL);


	if(style == 0)
	{
		config_Modifybutton(&PubEnterStr->Str_pubMainMenuVFO->key5,pub_lan_back[str_config.en_lan][APP_CONFIG_NAME],pubTo_exit,NULL);
	}
	else
	{
		config_Modifybutton(&PubEnterStr->Str_pubMainMenuVFO->key5,pub_lan_back[str_config.en_lan][APP_CONFIG_NAME],pubTo_exit_dgt_str,NULL);
	}

	UdpatedconfigMenuBar(PubEnterStr->pubMainMenu,PubEnterStr->Str_pubMainMenuVFO);

	change_point(&PubEnterStr->pubdgtbtn->Digital0.func,dgt_0);
	change_point(&PubEnterStr->pubdgtbtn->Digital1.func,dgt_1);
	change_point(&PubEnterStr->pubdgtbtn->Digital2.func,dgt_2);
	change_point(&PubEnterStr->pubdgtbtn->Digital3.func,dgt_3);
	change_point(&PubEnterStr->pubdgtbtn->Digital4.func,dgt_4);
	change_point(&PubEnterStr->pubdgtbtn->Digital5.func,dgt_5);
	change_point(&PubEnterStr->pubdgtbtn->Digital6.func,dgt_6);
	change_point(&PubEnterStr->pubdgtbtn->Digital7.func,dgt_7);
	change_point(&PubEnterStr->pubdgtbtn->Digital8.func,dgt_8);
	change_point(&PubEnterStr->pubdgtbtn->Digital9.func,dgt_9);

	config_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->DigitalDot,KEY_NOR_DOT_DOWN,dgt_dot);
	if(style == 0)
	{
		cfg_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Add,
				KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
				pubTo_add,pubTo_add,pubTo_add,pubTo_add);
		cfg_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Sub,
				KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
				pubTo_sub,pubTo_sub,pubTo_sub,pubTo_sub);
		config_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Enter,KEY_NOR_ENTER_DOWN,pubTo_enter);

		config_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Add_up,KEY_ENCODER_UP_FORWARD,pubTo_sub_encode);
		config_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Sub_up,KEY_ENCODER_UP_BACKWARD,  pubTo_add_encode);

		config_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Add_front,KEY_ENCODER_USER_FORWARD,pubTo_sub_encode);
		config_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Sub_front,KEY_ENCODER_USER_BACKWARD,pubTo_add_encode);
	}
	else
	{
		cfg_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Add,
				KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
				pubTo_add_dgt_str,pubTo_add_dgt_str,pubTo_add_dgt_str,pubTo_add_dgt_str);
		cfg_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Sub,
				KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
				pubTo_sub_dgt_str,pubTo_sub_dgt_str,pubTo_sub_dgt_str,pubTo_sub_dgt_str);

		config_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Enter,KEY_NOR_ENTER_DOWN,pubTo_exit_dgt_str);

		config_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Add_up,KEY_ENCODER_UP_FORWARD,pubTo_sub_dgt_str);
		config_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Sub_up,KEY_ENCODER_UP_BACKWARD,  pubTo_add_dgt_str);

		config_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Add_front,KEY_ENCODER_USER_FORWARD,pubTo_sub_dgt_str);
		config_menustrinit_any(PubEnterStr->pubdgtbtn,&PubEnterStr->pubdgtbtn->Sub_front,KEY_ENCODER_USER_BACKWARD,pubTo_add_dgt_str);
	}


}
int pubEnterStr_init(void * param)
{
	if(pubStrKey == NULL)
	{
		pubStrKey = (pubStrKey_t*)malloc(sizeof(pubStrKey_t));
		memset(pubStrKey, 0, sizeof(pubStrKey_t));
	}
	PUB_STR_NUM = PubEnterStr->str_len;
	if(PubEnterStr->use_all_str == true)
	{
		pubStrKey->symbol_num = 95; //now 93 symbol letter=62
		snprintf(pubStrKey->list_key_txt,100,"%s","ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789- _.[]()/\\{}<>|:;',*`+@=^!\"#$%&?~");
	}
	else
	{
		pubStrKey->symbol_num = 65; //now 93 symbol letter=62
		snprintf(pubStrKey->list_key_txt,100,"%s","ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_ .");
	}
//#ifdef USE_ALL_STR
//	pubStrKey->symbol_num = 95; //now 93 symbol letter=62
//	snprintf(pubStrKey->list_key_txt,100,"%s","ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789- _.[]()/\\{}<>|:;',*`+@=^!\"#$%&?~");
//#else
//	pubStrKey->symbol_num = 65; //now 93 symbol letter=62
//	snprintf(pubStrKey->list_key_txt,100,"%s","ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_ .");
//#endif

	snprintf(pubStrKey->txt_key_select,5+8,"%s","[A]:");
	for(int i = 1;i <= PUB_STR_NUM;i++)
	{
		pubStrKey->txt_save_key[i] = ' ';
	}
	pubStrKey->txt_save_key[0]='[';
	pubStrKey->txt_save_key[PUB_STR_NUM+1]=']';
	pubStrKey->now_key_ptr = 0;
	pubStrKey->now_save_key_ptr = 0;



	lv_style_copy(&pubStrKey->win_top_style, &lv_style_pretty);
	pubStrKey->win_top_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	pubStrKey->win_top_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	pubStrKey->win_top_style.text.letter_space = 2;
	pubStrKey->win_top_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	pubStrKey->win_top_style.body.border.width = 0;
	pubStrKey->win_top_style.body.padding.hor = 0;
	pubStrKey->win_top_style.body.padding.ver = 0;
	pubStrKey->win_top_style.body.radius = 0;

	lv_style_copy(&pubStrKey->win_cnt_style, &pubStrKey->win_top_style);
	pubStrKey->win_cnt_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);

	lv_style_copy(&pubStrKey->win_cnt_style1, &pubStrKey->win_cnt_style);
	pubStrKey->win_cnt_style1.text.font = &kcfont40_genp;

	pubStrKey->win_topBck_obj = lv_obj_create(PubEnterStr->now_father_obj,NULL);
	lv_obj_set_style(pubStrKey->win_topBck_obj, &pubStrKey->win_top_style);
	lv_obj_set_size(pubStrKey->win_topBck_obj, 800, 30);
	lv_obj_set_pos(pubStrKey->win_topBck_obj,0,PubEnterStr->y_pos);

	pubStrKey->win_topLab_obj = lv_label_create(pubStrKey->win_topBck_obj,NULL);
	lv_obj_set_style(pubStrKey->win_topLab_obj, &pubStrKey->win_top_style);
	lv_obj_set_pos(pubStrKey->win_topLab_obj,10,3);
	lv_label_set_text(pubStrKey->win_topLab_obj,PubEnterStr->name);

	pubStrKey->win_cntBck_obj = lv_obj_create(PubEnterStr->now_father_obj,NULL);
	lv_obj_set_style(pubStrKey->win_cntBck_obj, &lv_style_plain);
	lv_obj_set_size(pubStrKey->win_cntBck_obj, 800, 420 - PubEnterStr->y_pos -30);
	lv_obj_set_pos(pubStrKey->win_cntBck_obj,0,PubEnterStr->y_pos + 30);

	pubStrKey->win_cntLab_obj = lv_label_create(pubStrKey->win_cntBck_obj,NULL);
	lv_obj_set_style(pubStrKey->win_cntLab_obj, &pubStrKey->win_cnt_style);
	lv_label_set_text(pubStrKey->win_cntLab_obj, config_cp_lan_sys_KeyMsgChar[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_pos(pubStrKey->win_cntLab_obj,10,10);

	pubStrKey->win_cntMenu_obj = lv_label_create(pubStrKey->win_cntBck_obj, NULL);
	lv_obj_set_style(pubStrKey->win_cntMenu_obj,&pubStrKey->win_cnt_style1);
	lv_label_set_text(pubStrKey->win_cntMenu_obj,pubStrKey->txt_key_select);
	lv_obj_set_pos(pubStrKey->win_cntMenu_obj,15,40);

	pubStrKey->win_cntTxt_obj = lv_label_create(pubStrKey->win_cntBck_obj, NULL);
	lv_obj_set_style(pubStrKey->win_cntTxt_obj,&pubStrKey->win_cnt_style1);
//	snprintf(pubStrKey->txt_save_key,PUB_STR_NUM+3,"%s","[            ]");
	lv_label_set_text(pubStrKey->win_cntTxt_obj, pubStrKey->txt_save_key);
	lv_obj_set_pos(pubStrKey->win_cntTxt_obj,225,40);

	pubStrKey->Underscore_obj = lv_label_create(pubStrKey->win_cntBck_obj, NULL);
	lv_obj_set_style(pubStrKey->Underscore_obj,&pubStrKey->win_cnt_style1);
	lv_label_set_recolor(pubStrKey->Underscore_obj, true);
	lv_label_set_text(pubStrKey->Underscore_obj, "#00BFFF _#");
	lv_obj_set_pos(pubStrKey->Underscore_obj,27,43);
	lv_obj_set_hidden(pubStrKey->Underscore_obj,true);

	pubStrKey_button(0);
	return 0;
}
