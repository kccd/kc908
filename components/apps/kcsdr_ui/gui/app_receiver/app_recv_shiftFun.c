#include "app_recv_shiftFun.h"
#include "app_recv_encode_down.h"




int recv_shift_port_chg(void * param)
{
//	printf_str("shift port");
	recvMenuSetPort(param);
	return 0;
}

extern int recvModuDemodBWMenu(void * param);

int recv_shift_IF_BW_chg(void * param)
{
	recvModuDemodBWMenu(param);

	return 0;
}


extern void recvAFMenuFastShift(void * param);
extern int recv_shift_funAFTONE(void * param);
extern int recv_shift_funAFLevSql(void * param);
int recv_shift_Tone(void * param)
{
	recvAFMenuFastShift(param);
	recv_shift_funAFTONE(param);
	recvReturnButtonColor();
	return 0;
}
int recv_shift_levSql(void * param)
{
	recvAFMenuFastShift(param);
	recv_shift_funAFLevSql(param);
	recvReturnButtonColor();


	return 0;
}

int recv_shift_demod(void *param)
{
	recv_warning(cp_recv_not_support_it[str_recv.en_lan][APP_RECEIVER_NAME]);
	return 0;
}

extern int recvMarkerMenu3_spec(void * param);

int recv_shift_Marker(void * param)
{
	recvCenterMenu_fun(2);
	recvBackMainBtn(param);
	recvMarkerMenu3_spec(param);
	return 0;
}
extern void recvMarkerAutoPeak_otherSet(void);
int recvMarkerMenuAutoPeak_fast(void * param)
{
	recv_shift_Marker(param);
	recvMarkerAutoPeak_otherSet();
	return 0;
}
/*
 *
 */
static void recv_shift_delVirtual(void);
static void recv_shift_newVirtual(void);
static void set_step_addsub_encode_but(void);

uint8_t shift_step_num = 16;

struct list_head* recv_sft_pstr_head_dgt = NULL;
struct list_head* recv_sft_pstr_head_menu = NULL;

__configmenubar recv_sft_menubar;
configmenugroupnode recv_sft_MainMenuVFO;
__strdigitalbatton recv_sft_DgtBtn;
bool recv_enter_sft_step_flag = false;
extern struct list_head * change_str_menuBar(struct list_head  	*pstr_menuHead);
static void all_but_change(uint8_t menu)
{
		recv_sft_pstr_head_dgt = digital_head;
		recv_sft_pstr_head_menu = change_str_menuBar(recv_sft_pstr_head_menu);

}
static void all_but_change_return(uint8_t menu)
{
	digital_head = recv_sft_pstr_head_dgt;
	recv_sft_pstr_head_dgt = NULL;

	change_str_menuBar(recv_sft_pstr_head_menu);
	recv_sft_pstr_head_menu =  NULL;
}

static void recv_sft_ButFree(void)
{
	cfg_But_listFree(&recv_sft_menubar);
}
extern void appRecv_returnWindow(uint8_t win_mode);

static void recv_shift_step_exit(void)
{
	if(recv_enter_sft_step_flag == true)
	{
		if(apprecv_bsc->newMsgWinObj != NULL)
		{
			lv_obj_del(apprecv_bsc->newMsgWinObj);
			apprecv_bsc->newMsgWinObj = NULL;
			appRecv_win_mode_now_dis = 0;
		}

		all_but_change_return(0);
		recv_sft_ButFree();
		recv_shift_delVirtual();
		recv_enter_sft_step_flag = false;
		appRecv_returnWindow(appRecv_win_mode_now_dis);
		recvDgtBtn.enter_up.func = recvDgtBtn.Enter.func;
	}
}

static int recv_sft_step_exit(void * param)
{
	recv_shift_step_exit();
	extern void recvEncodeSetChgRefresh(void);
	recvEncodeSetChgRefresh();
	return 0;
}

static lv_obj_t * virTop_obj = NULL;
static lv_obj_t * virNum_obj = NULL;
static lv_obj_t * virUnit_obj = NULL;

static void recv_shift_delVirtual(void)
{
	if(virTop_obj != NULL)
	{
		lv_obj_del(virTop_obj);
		virTop_obj = NULL;
	}
	if(virNum_obj != NULL)
	{
		lv_obj_del(virNum_obj);
		virNum_obj = NULL;
	}
	if(virUnit_obj != NULL)
	{
		lv_obj_del(virUnit_obj);
		virUnit_obj = NULL;
	}
}
static void refresh_center_step(double data)
{
	apprecvSaveValue[apprecv_base_chan].center_step = data;
}
static void recvRfreshShift_step(void)
{
	switch(apprecvSaveValue[apprecv_base_chan].center_step_mode)
	{
		case 0:	refresh_center_step(0.00001);break;
		case 1:	refresh_center_step(0.000025);break;
		case 2:	refresh_center_step(0.0001);break;
		case 3:	refresh_center_step(0.0005);break;
		case 4:	refresh_center_step(0.001);break;
		case 5:	refresh_center_step(0.0025);break;
		case 6:	refresh_center_step(0.003125);break;
//		case 7:	refresh_center_step(0.005);break;
		case 7:	refresh_center_step(0.00625);break;
		case 8:	refresh_center_step(0.009);break;
		case 9:refresh_center_step(0.010);break;
		case 10:refresh_center_step(0.0125);break;
		case 11:refresh_center_step(0.025);break;
		case 12:refresh_center_step(0.05);break;
		case 13:refresh_center_step(0.1);break;
		case 14:refresh_center_step(0.5);break;
		case 15:refresh_center_step(1.0);break;
		case 16:refresh_center_step(apprecvSaveValue[apprecv_base_chan].center_custom);break;
		default:break;
	}
}
static void recvCenterStepDis_Custom(void)
{
	char buf[100];
	char buf_num[100],buf_unit[100];
	extern int calculate_str(double str_data,uint8_t default_dec_len,char* strNum,char*strUnit,bool use_s);
	calculate_str(apprecvSaveValue[apprecv_base_chan].center_custom,6,buf_num,buf_unit,false);
	snprintf(buf,100,"%s:%s%s",cp_recv_Custom[str_recv.en_lan][APP_RECEIVER_NAME],buf_num,buf_unit);
	lv_label_set_text(apprecv_bsc->labMsgWinObj[16],buf);
	lv_obj_align(apprecv_bsc->labMsgWinObj[16],apprecv_bsc->butMsgWinObj[16],LV_ALIGN_CENTER,4,0);
}
static void recv_shift_newVirtual(void)
{
	if(virTop_obj == NULL)
	virTop_obj = lv_label_create(recv_init_str->app_recv_father_obj,NULL);
//	lv_obj_set_style(virTop_obj,&lv_style_plain);
//	lv_label_set_body_draw(virTop_obj,true);
	if(virNum_obj == NULL)
	virNum_obj = lv_label_create(recv_init_str->app_recv_father_obj,NULL);
//	lv_obj_set_style(virNum_obj,&lv_style_plain);
	if(virUnit_obj == NULL)
	virUnit_obj = lv_label_create(recv_init_str->app_recv_father_obj,NULL);
//	lv_obj_set_style(virUnit_obj,&lv_style_plain);

	lv_obj_set_hidden(virTop_obj, true);
	lv_obj_set_hidden(virNum_obj, true);
	lv_obj_set_hidden(virUnit_obj, true);
}
static void set_step_but(void);
static void recvshift_stepVirtualExitNumKey(void)
{
	set_step_but();
}
static void recvshift_stepVirtualDgtKeyInit(uint8_t style);
static void set_step_addsub_encode_but(void);
static void recvSetStepVirtual(uint8_t style)
{
	apprecvSaveValue[apprecv_base_chan].center_step = pubNumKey->set_value;
	apprecvSaveValue[apprecv_base_chan].center_custom = pubNumKey->set_value;
	if(style == 1)return;
	recvshift_stepVirtualDgtKeyInit(1);
	set_step_addsub_encode_but();
	recvCenterStepDis_Custom();
//	set_step_but();
}
static void recvshift_stepVirtualDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 1;
	pubNumKey->data_accuracy.decimal_long = 6;
	pubNumKey->data_accuracy.bufsize_long = 8;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 1000;
	pubNumKey->set_min_value = 0.000001;
	pubNumKey->set_step =1.0/1000.0;
	pubNumKey->set_value =apprecvSaveValue[apprecv_base_chan].center_custom;
	pubNumKey->exit_refresh_button = recvshift_stepVirtualExitNumKey;
	pubNumKey->set_value_fun = recvSetStepVirtual;
	pubNumKey->topObjBck = virTop_obj;
	pubNumKey->numObj = virNum_obj;
	pubNumKey->unitObj = virUnit_obj;
	pubNumKey->font = LV_FONT_DEFAULT;
	pubNumKey->now_num_style = &lv_style_plain;
	pubNumKey->Str_pubMainMenuVFO = &recv_sft_MainMenuVFO;
	pubNumKey->pubdgtbtn = &recv_sft_DgtBtn;
	pubNumKey->pubMainMenu =&recv_sft_menubar;
	pubNumKey->align_style =13;
	pubNumKey->enableDisStr = true;
	snprintf(pubNumKey->unit,20,"%s","MHz");
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
static void add_sub_but(void);
static int recvsetStepinitDgtKey(void * param)
{
	recvshift_stepVirtualDgtKeyInit(0);
	add_sub_but();
	return 0;
}

void but_shift_step_refresh(void)
{
	static double temp_step = 0.0;
	if(apprecvSaveValue[apprecv_base_chan].center_step != temp_step)
	{
		if(apprecvSaveValue[apprecv_base_chan].center_step > 1000.0)
		{
			apprecvSaveValue[apprecv_base_chan].center_step = temp_step;
		}
		else if( apprecvSaveValue[apprecv_base_chan].center_step < 0.000001)
		{
			apprecvSaveValue[apprecv_base_chan].center_step = temp_step;
		}
//		printf_str("apprecvSaveValue[apprecv_base_chan].center_step = %f;",apprecvSaveValue[apprecv_base_chan].center_step);
	}
	temp_step = apprecvSaveValue[apprecv_base_chan].center_step;
	UdpatedconfigMenuBar(&recv_sft_menubar,&recv_sft_MainMenuVFO);
}
static int recv_shift_step_add(void * param);
static int recv_shift_step_sub(void * param);
static void add_sub_but(void)
{
	recv_menustrinitOnlyChgfun(&recv_sft_DgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recv_shift_step_add,recv_shift_step_add,recv_shift_step_add,recv_shift_step_add);
	recv_menustrinitOnlyChgfun(&recv_sft_DgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recv_shift_step_sub,recv_shift_step_sub,recv_shift_step_sub,recv_shift_step_sub);

	recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recv_shift_step_sub);
	recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recv_shift_step_add);

	recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Add_front,KEY_ENCODER_USER_FORWARD,recv_shift_step_sub);
	recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Sub_front,KEY_ENCODER_USER_BACKWARD,  recv_shift_step_add);
}
static void set_step_addsub_encode_but(void)
{

	add_sub_but();

	if(apprecvSaveValue[apprecv_base_chan].center_step_mode == shift_step_num)
	{
//		recvshift_stepVirtualDgtKeyInit(1);
		recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvsetStepinitDgtKey);
		recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.enter_up,KEY_NOR_ENCODER_UP_DOWN,recvsetStepinitDgtKey);
		recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.enter_front,KEY_NOR_ENCODER_USER_DOWN,  recvsetStepinitDgtKey);
	}
	else
	{
		recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Enter,KEY_NOR_ENTER_DOWN,recv_sft_step_exit);
		recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.enter_up,KEY_NOR_ENCODER_UP_DOWN,recv_sft_step_exit);
		recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.enter_front,KEY_NOR_ENCODER_USER_DOWN,  recv_sft_step_exit);
	}


}


static int recvset_step_Custom(void * param)
{
	recvshift_stepVirtualDgtKeyInit(0);
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].center_step_mode = shift_step_num;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->selMsgWinstyle);
	add_sub_but();
	return 0;
}

static int recvset_step1kHz(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->notselMsgWinstyle);

	apprecvSaveValue[apprecv_base_chan].center_step_mode = 4;//6kHz

	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->selMsgWinstyle);
	pubNumKey_enter_exit();

	set_step_but();
	recvRfreshShift_step();
	return 0;
}

static int recvset_step10kHz(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->notselMsgWinstyle);

	apprecvSaveValue[apprecv_base_chan].center_step_mode = 9;//6kHz

	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->selMsgWinstyle);
	pubNumKey_enter_exit();

	set_step_but();
	recvRfreshShift_step();
	return 0;
}

static int recvset_step100kHz(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->notselMsgWinstyle);

	apprecvSaveValue[apprecv_base_chan].center_step_mode = 13;//6kHz

	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->selMsgWinstyle);
	pubNumKey_enter_exit();

	set_step_but();
	recvRfreshShift_step();
	return 0;
}

static void dgt_but(uint8_t style)
{
	recv_sft_DgtBtn.Digital2.u16_shiftkeyBind = KEY_MUX_TWO_DOWN;
	recv_sft_DgtBtn.Digital2.shiftfunc = Record_Start_IQ;//重定义shift 功能

	recv_sft_DgtBtn.Digital3.u16_shiftkeyBind = KEY_MUX_THREE_DOWN;
	recv_sft_DgtBtn.Digital3.shiftfunc = Record_Start_AF;//重定义shift 功能

	recv_sft_DgtBtn.Digital5.u16_shiftkeyBind = KEY_MUX_FIVE_DOWN;
	recv_sft_DgtBtn.Digital5.shiftfunc = recvMarkerShiftToMax;//重定义shift 功能

	recv_sft_DgtBtn.Digital6.u16_shiftkeyBind = KEY_MUX_SIX_DOWN;
	recv_sft_DgtBtn.Digital6.shiftfunc = recv_shift_mute;//重定义shift 功能
	if(style == 0)
	{
		recv_sft_DgtBtn.Digital7.u16_shiftkeyBind = KEY_MUX_SEVEN_DOWN;
		recv_sft_DgtBtn.Digital7.shiftfunc = recv_shift_step;//重定义shift 功能
	}
	else
	{
		recv_sft_DgtBtn.Digital7.u16_shiftkeyBind = KEY_MUX_SEVEN_DOWN;
		recv_sft_DgtBtn.Digital7.shiftfunc = NULL;//重定义shift 功能
	}
	recv_sft_DgtBtn.Digital8.u16_shiftkeyBind = KEY_MUX_EIGHT_DOWN;
	recv_sft_DgtBtn.Digital8.shiftfunc = recv_shift_Att;//重定义shift 功能

	recv_sft_DgtBtn.DigitalDot.u16_shiftkeyBind = KEY_MUX_DOT_DOWN;
	recv_sft_DgtBtn.DigitalDot.shiftfunc = recv_shift_dot_vfo_segmentation_chg;

}
static void set_step_but(void)
{
	recvModifybutton(&recv_sft_MainMenuVFO.key1,"1kHz",recvset_step1kHz);
	recvModifybutton(&recv_sft_MainMenuVFO.key2,"10kHz",recvset_step10kHz);
	recvModifybutton(&recv_sft_MainMenuVFO.key3,"100kHz",recvset_step100kHz);
	recvModifybutton(&recv_sft_MainMenuVFO.key4,cp_recv_Custom[str_recv.en_lan][APP_RECEIVER_NAME],recvset_step_Custom);
	recvModifybutton(&recv_sft_MainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recv_sft_step_exit);

	dgt_but(0);
	set_step_addsub_encode_but();
//	UdpatedconfigMenuBar(&recv_sft_menubar,&recv_sft_MainMenuVFO);
}

static int recv_shift_step_add(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->notselMsgWinstyle);
	if(apprecvSaveValue[apprecv_base_chan].center_step_mode < shift_step_num)
	{
		apprecvSaveValue[apprecv_base_chan].center_step_mode++;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].center_step_mode=0;
	}
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->selMsgWinstyle);

	if(apprecvSaveValue[apprecv_base_chan].center_step_mode == shift_step_num)
	{
		recvshift_stepVirtualDgtKeyInit(1);
		set_step_addsub_encode_but();
//		recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvsetStepinitDgtKey);
	}
	else
	{
		pubNumKey_enter_exit();
//		recvInitButton();
		set_step_but();
//		recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Enter,KEY_NOR_ENTER_DOWN,recv_sft_step_exit);
	}
	recvRfreshShift_step();
	return 0;
}
static int recv_shift_step_sub(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->notselMsgWinstyle);
	if(apprecvSaveValue[apprecv_base_chan].center_step_mode > 0)
	{
		apprecvSaveValue[apprecv_base_chan].center_step_mode--;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].center_step_mode=shift_step_num;
	}
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->selMsgWinstyle);


	if(apprecvSaveValue[apprecv_base_chan].center_step_mode == shift_step_num)
	{
		recvshift_stepVirtualDgtKeyInit(1);
		set_step_addsub_encode_but();
//		recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvsetStepinitDgtKey);
	}
	else
	{
		pubNumKey_enter_exit();
//		recvInitButton();
		set_step_but();
//		recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Enter,KEY_NOR_ENTER_DOWN,recv_sft_step_exit);
	}
	recvRfreshShift_step();
	return 0;
}
static void recv_sft_but_init(void)
{

	recv_enter_sft_step_flag = true;
	recv_shift_newVirtual();
	all_but_change(0);
	cfgBut_listInit(&recv_sft_menubar,&recv_sft_MainMenuVFO,&recv_sft_DgtBtn);

	set_step_but();

//	recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Add_down,KEY_ENCODER_DOWN_FORWARD,recv_encode_down_sub);
//	recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Sub_down,KEY_ENCODER_DOWN_BACKWARD,  recv_encode_down_add);
//	recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.enter_down,KEY_NOR_ENCODER_DOWN_DOWN,recv_encode_down_down);

	recv_sft_DgtBtn.temphead = recv_sft_DgtBtn.head.next;
	digital_head = recv_sft_DgtBtn.temphead;
	UdpatedconfigMenuBar(&recv_sft_menubar,&recv_sft_MainMenuVFO);

	if(apprecvSaveValue[apprecv_base_chan].center_step_mode == shift_step_num)
	{
		recvshift_stepVirtualDgtKeyInit(1);
		set_step_addsub_encode_but();
//		recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvsetStepinitDgtKey);
	}
	else
	{
		recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Enter,KEY_NOR_ENTER_DOWN,recv_sft_step_exit);
	}

}

static void recv_shift_step_DisInit(void)
{
	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		lv_obj_del(apprecv_bsc->newMsgWinObj);
		apprecv_bsc->newMsgWinObj = NULL;
	}
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&apprecv_bsc->newMsgWinstyle);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,380, 260);
	if(appRecv_WinStyle < 3)
		lv_obj_set_pos(apprecv_bsc->newMsgWinObj,210,90);
	else
		lv_obj_set_pos(apprecv_bsc->newMsgWinObj,110,90);
////	lv_obj_align(apprecv_bsc->newMsgWinObj,apprecv_bsc->bsc_chart_obj,LV_ALIGN_CENTER,4,0);
	int i = 0;
	int num_menu = 17;
	for(i = 0; i < num_menu; i ++)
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
		else if(i < 15)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i - 12)*120,170);
		}
		else if(i < 18)
		{
			lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20 + (i - 15)*120,210);
		}
		if(i == 16)
		{
			lv_obj_set_size(apprecv_bsc->butMsgWinObj[16] ,220, 30);
		}
		lv_obj_set_style(apprecv_bsc->butMsgWinObj[i],&apprecv_bsc->notselMsgWinstyle);
		apprecv_bsc->labMsgWinObj[i] = lv_label_create(apprecv_bsc->butMsgWinObj[i],NULL);
	}
	i = 0;
	if(apprecvSaveValue[apprecv_base_chan].center_step_mode > shift_step_num) apprecvSaveValue[apprecv_base_chan].center_step_mode = shift_step_num;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].center_step_mode],&apprecv_bsc->selMsgWinstyle);

	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"10Hz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"25Hz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"100Hz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"500Hz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"1kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"2.5kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"3.125kHz");i++;
//	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"5kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"6.25kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"9kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"10kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"12.5kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"25kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"50kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"100kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"500kHz");i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],"1MHz");i++;
//	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_Custom[str_recv.en_lan][APP_RECEIVER_NAME]);
	recvCenterStepDis_Custom();
	for(i = 0;i < num_menu; i ++)
	{
		lv_obj_align(apprecv_bsc->labMsgWinObj[i],apprecv_bsc->butMsgWinObj[i],LV_ALIGN_CENTER,4,0);
	}
}
uint8_t recv_shitfStepMakPos(double centerStep)
{
	uint64_t centerStep_Uint = (uint64_t)(centerStep*1e6+0.5);
	switch(centerStep_Uint)
	{
		case 10:
		{
			return 0;
		}
		case 25:
		{
			return 1;
		}
		case 100:
		{
			return 2;
		}
		case 500:
		{
			return 3;
		}
		case 1000:
		{
			return 4;
		}
		case 2500:
		{
			return 5;
		}
		case 3125:
		{
			return 6;
		}
		case 6250:
		{
			return 7;
		}
		case 9000:
		{
			return 8;
		}
		case 10000:
		{
			return 9;
		}
		case 12500:
		{
			return 10;
		}
		case 25000:
		{
			return 11;
		}
		case 50000:
		{
			return 12;
		}
		case 100000:
		{
			return 13;
		}
		case 500000:
		{
			return 14;
		}
		case 1000000:
		{
			return 15;
		}
	}
	return 16;
}
int recv_shift_step(void * param)
{
	if(recv_enter_sft_step_flag == true)
	{
		recv_shift_step_exit();
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].center_step_mode = recv_shitfStepMakPos(apprecvSaveValue[apprecv_base_chan].center_step);
		apprecvSaveValue[apprecv_base_chan].center_custom = apprecvSaveValue[apprecv_base_chan].center_step;
//		printf_str("apprecvSaveValue[apprecv_base_chan].center_step_mode = %d\n",apprecvSaveValue[apprecv_base_chan].center_step_mode);
		pubNumKey_enter_exit();
		recv_shift_step_DisInit();
		recv_sft_but_init();
	}

	return 0;
}

/****
 *
 *
 *
 */
//extern itf_recv_Mute
bool recvMute_Mode = false;
bool recvMute_Mode_status_temp = false;
extern void refresh_mute_status(bool flag);
void recv_shift_mute_refresh(void)
{
	refresh_mute_status(recvMute_Mode);
	itf_recv_Mute(recvMute_Mode);
}
bool recv_getRecvMute_Mode(void)
{
	return recvMute_Mode;
}
void recv_shift_mute_refresh_init(void)
{
	recvMute_Mode = recvMute_Mode_status_temp;
	recv_shift_mute_refresh();
}
void recv_shift_mute_cancal(void)
{
	recvMute_Mode_status_temp = recvMute_Mode;
	recvMute_Mode = false;
	recv_shift_mute_refresh();
}
int recv_shift_mute(void * param)
{
	if(recvMute_Mode == false)
	{
		recvMute_Mode = true;
		recvMute_Mode_status_temp = recvMute_Mode;
		if(recv_init_str != NULL)
		{
			if(recv_init_str->AFMenuMore == 2)
			{
				recvMainMenu.button2->background_color_index = 4;
			}
		}

	}
	else
	{
		recvMute_Mode = false;
		recvMute_Mode_status_temp = recvMute_Mode;
		if(recv_init_str != NULL)
		{
			if(recv_init_str->AFMenuMore == 2)
			{
				recvMainMenu.button2->background_color_index = 0;
			}
		}
	}

//	printf_str("mute_enter = %d \r\n",recvMute_Mode);
	recv_shift_mute_refresh();
	return 0;
}

void recv_set_mute_on(void)
{
	recvMute_Mode = true;
	recvMute_Mode_status_temp = recvMute_Mode;
	if(recv_init_str != NULL)
	{
		if(recv_init_str->AFMenuMore == 2)
		{
			recvMainMenu.button2->background_color_index = 4;
		}
	}
	recv_shift_mute_refresh();
}

void recv_set_mute_off(void)
{
	recvMute_Mode = false;
	recvMute_Mode_status_temp = recvMute_Mode;
	if(recv_init_str != NULL)
	{
		if(recv_init_str->AFMenuMore == 2)
		{
			recvMainMenu.button2->background_color_index = 0;
		}
	}
	recv_shift_mute_refresh();
}


static bool use_mute_only_flag = false;
void recv_set_mute_on_only(void)
{
	if(recvMute_Mode == false)
	{
		use_mute_only_flag = true;
		recvMute_Mode = true;
		recvMute_Mode_status_temp = recvMute_Mode;
		if(recv_init_str != NULL)
		{
			if(recv_init_str->AFMenuMore == 2)
			{
				recvMainMenu.button2->background_color_index = 4;
			}
		}
		recv_shift_mute_refresh();
	}
}
void recv_set_mute_off_only(void)
{
	if(use_mute_only_flag == true)
	{
		use_mute_only_flag = false;
		recvMute_Mode = false;
		recvMute_Mode_status_temp = recvMute_Mode;
		if(recv_init_str != NULL)
		{
			if(recv_init_str->AFMenuMore == 2)
			{
				recvMainMenu.button2->background_color_index = 0;
			}
		}
		recv_shift_mute_refresh();
	}

}

extern void refresh_Speaker_status(bool flag);

static bool recvLevSqlIconFirstFlag = false;
static bool recvLevSqlIcon_flag = false;
void recvSetLevSqlSoundIconFirstFlag(bool flag)
{
	recvLevSqlIconFirstFlag = flag;
}
static void refreshLevSqlsoundIcon(bool needDisplay)
{
	if(recvLevSqlIconFirstFlag == true)
	{
		recvLevSqlIcon_flag = needDisplay;
		refresh_Speaker_status(needDisplay);
	}
	else
	{
		recvLevSqlIcon_flag = false;
		refresh_Speaker_status(false);
	}
}

static void recvCheckSoundIconNeedDisplayApply(void)
{
	if(apprecvSaveValue[apprecv_base_chan].levsql_flag == true)
	{
		float peak_lev_temp = apprecv_bsc->peak_lev;
		float levsql_temp = apprecvSaveValue[apprecv_base_chan].levsql;

		switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
		{
			case 0:
				break;
			case 1:
				levsql_temp = levsql_temp - 107.0;
				break;
			case 2:
				levsql_temp = levsql_temp - 73.0;
				break;
			case 3:
				levsql_temp = levsql_temp - UNIT_ADD_DBUV_M1();
				break;
			case 4:
				levsql_temp = levsql_temp - UNIT_ADD_DBW_M2();
				break;
			default:break;
		}

		switch(apprecvSaveValue[apprecv_base_chan].modulevUnit_mode)
		{
			case 0:
				break;
			case 1:
				peak_lev_temp = peak_lev_temp - 107.0;
				break;
			case 2:
				peak_lev_temp = peak_lev_temp - 73.0;
				break;
			case 3:
				peak_lev_temp = peak_lev_temp - UNIT_ADD_DBUV_M1();
				break;
			case 4:
				peak_lev_temp = peak_lev_temp - UNIT_ADD_DBW_M2();
				break;
			default:break;
		}

		if((peak_lev_temp > levsql_temp) && apprecvSaveValue[apprecv_base_chan].demod_mode > 0)
		{
			refreshLevSqlsoundIcon(true);
		}
		else
		{
			refresh_Speaker_status(false);
		}
	}
	else
	{
		if(apprecvSaveValue[apprecv_base_chan].demod_mode > 0)
		{
			refreshLevSqlsoundIcon(true);
		}
		else
		{
			refresh_Speaker_status(false);
		}
	}
}
void recvCheckSoundIconNeedDisplay(bool is_run)
{

	static uint8_t cnt = 0;
	if(cnt < 5)
	{
		cnt++;return;
	}
	else
	{
		cnt = 0;
		if(is_run == true)
		{
			if(itf_recv_get_speaker_icon_display_flag() == true)
			{
				refreshLevSqlsoundIcon(true);
			}
			else
			{
				refresh_Speaker_status(false);
			}
		}
		else
		{
			refresh_Speaker_status(false);
		}

	}
}
void recvClearSoundIcon(void)
{
	refresh_Speaker_status(false);
}
/****
 *
 *
 *
 */
//chg Att_byRef
static uint8_t recvShiftAtt_mode_byRef = 0;
static uint8_t recvShiftAtt_mode_byAlc = 0;
extern void recv_att_refresh(float att,bool manual);
void recv_shift_att_changed(void)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		switch(recvShiftAtt_mode_byRef)
		{
			case 0:
			{
				recv_att_refresh(20.0,true);
				recvShiftAtt_mode_byRef = 1;break;
			}
			case 1:
			{
				recv_att_refresh(10.0,true);
				recvShiftAtt_mode_byRef = 2;break;
			}
			case 2:
			{
				recv_att_refresh(0.0,true);
				recvShiftAtt_mode_byRef = 3;break;
			}
			case 3:
			{
				recv_att_refresh(30.0,true);
				recvShiftAtt_mode_byRef = 0;break;
			}
			case 4:
			{
				recv_att_refresh(30.0,true);
				recvShiftAtt_mode_byRef = 0;break;
			}
			default:break;
		}
	}
	else if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 1)
	{
//		switch(recvShiftAtt_mode_byAlc)
//		{
//			case 0:
//			{
//				recv_att_refresh(20.0,true);
//				recvShiftAtt_mode_byAlc = 1;break;
//			}
//			case 1:
//			{
//				recv_att_refresh(10.0,true);
//				recvShiftAtt_mode_byAlc = 2;break;
//			}
//			case 2:
//			{
//				recv_att_refresh(0.0,true);
//				recvShiftAtt_mode_byAlc = 3;break;
//			}
//			case 3:
//			{
//				recv_att_refresh(30.0,true);
//				recvShiftAtt_mode_byAlc = 0;break;
//			}
//			case 4:
//			{
//				recv_att_refresh(30.0,true);
//				recvShiftAtt_mode_byAlc = 0;break;
//			}
//			default:break;
//		}
		if(apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc == false)
		{
			recv_att_refresh(0.0,true);
		}
		else if(apprecvSaveValue[apprecv_base_chan].Att_byAlc == 0)
		{
			recv_att_refresh(10,true);
		}
		else if(apprecvSaveValue[apprecv_base_chan].Att_byAlc == 10)
		{
			recv_att_refresh(20,true);
		}
		else if(apprecvSaveValue[apprecv_base_chan].Att_byAlc == 20)
		{
			recv_att_refresh(30,true);
		}
		else if(apprecvSaveValue[apprecv_base_chan].Att_byAlc == 30)
		{
			recv_att_refresh(20,false);
		}
	}
}
extern void recv_shift_att_chg_port_but(void);
int recv_shift_Att(void * param)
{
	recv_shift_att_changed();
	recv_shift_att_chg_port_but();
	return 0;
}
void recv_shift_att_init(void)
{
	if(apprecvSaveValue[apprecv_base_chan].Att_manual_byRef == false)
	{
		recvShiftAtt_mode_byRef = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].Att_byRef == 30)
	{
		recvShiftAtt_mode_byRef = 0;
	}
	else if(apprecvSaveValue[apprecv_base_chan].Att_byRef == 20)
	{
		recvShiftAtt_mode_byRef = 1;
	}
	else if(apprecvSaveValue[apprecv_base_chan].Att_byRef == 10)
	{
		recvShiftAtt_mode_byRef = 2;
	}
	else if(apprecvSaveValue[apprecv_base_chan].Att_byRef == 0)
	{
		recvShiftAtt_mode_byRef = 3;
	}
	else
	{
		recvShiftAtt_mode_byRef = 4;
	}


	if(apprecvSaveValue[apprecv_base_chan].Att_manual_byAlc == false)
	{
		recvShiftAtt_mode_byAlc = 4;
	}
	else if(apprecvSaveValue[apprecv_base_chan].Att_byAlc == 30)
	{
		recvShiftAtt_mode_byAlc = 0;
	}
	else if(apprecvSaveValue[apprecv_base_chan].Att_byAlc == 20)
	{
		recvShiftAtt_mode_byAlc = 1;
	}
	else if(apprecvSaveValue[apprecv_base_chan].Att_byAlc == 10)
	{
		recvShiftAtt_mode_byAlc = 2;
	}
	else if(apprecvSaveValue[apprecv_base_chan].Att_byAlc == 0)
	{
		recvShiftAtt_mode_byAlc = 3;
	}
	else
	{
		recvShiftAtt_mode_byAlc = 4;
	}
}
/****
 *
 *
 *
 */
extern void recvLevAmpRefresh();

static void recv_chgAmp_ref_wr(void)
{
	apprecvSaveValue[apprecv_base_chan].amp_auto_value_ref = apprecvSaveValue[apprecv_base_chan].Amp_byRef;
	apprecvSaveValue[apprecv_base_chan].amp_manual_value_ref = apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual;
	apprecvSaveValue[apprecv_base_chan].amp_manual_flag_ref = apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef;

	apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef = true;
	apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual = 40;
	apprecvSaveValue[apprecv_base_chan].Amp_chg_status_ref = 1;
}

static void recv_chgAmp_ref_rd(void)
{
	apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef = apprecvSaveValue[apprecv_base_chan].amp_manual_flag_ref;
	apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual = apprecvSaveValue[apprecv_base_chan].amp_manual_value_ref;
	apprecvSaveValue[apprecv_base_chan].Amp_byRef = apprecvSaveValue[apprecv_base_chan].amp_auto_value_ref;
	apprecvSaveValue[apprecv_base_chan].Amp_chg_status_ref = 0;
}

static void recv_chgAmp_alc_wr(void)
{
	apprecvSaveValue[apprecv_base_chan].amp_auto_value_alc = apprecvSaveValue[apprecv_base_chan].Amp_byAlc;
	apprecvSaveValue[apprecv_base_chan].amp_manual_value_alc = apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual;
	apprecvSaveValue[apprecv_base_chan].amp_manual_flag_alc = apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc;

	apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc = true;
	apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual = 40;
	apprecvSaveValue[apprecv_base_chan].Amp_chg_status_alc = 1;
}

static void recv_chgAmp_alc_rd(void)
{
	apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc = apprecvSaveValue[apprecv_base_chan].amp_manual_flag_alc;
	apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual = apprecvSaveValue[apprecv_base_chan].amp_manual_value_alc;
	apprecvSaveValue[apprecv_base_chan].Amp_byAlc = apprecvSaveValue[apprecv_base_chan].amp_auto_value_alc;
	apprecvSaveValue[apprecv_base_chan].Amp_chg_status_alc = 0;
}

void recv_shift_amp_changed(void)
{
	if(apprecvSaveValue[apprecv_base_chan].use_ref_or_alc == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].Amp_chg_status_ref == 0
				|| apprecvSaveValue[apprecv_base_chan].Amp_manual_byRef == false
				|| (apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual != 40))
		{
			recv_chgAmp_ref_wr();
		}
		else
		{
			recv_chgAmp_ref_rd();
		}
	}
	else
	{
		if(apprecvSaveValue[apprecv_base_chan].Amp_chg_status_alc == 0
				|| apprecvSaveValue[apprecv_base_chan].Amp_manual_byAlc == false
				|| (apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual != 40))
		{
			recv_chgAmp_alc_wr();
		}
		else
		{
			recv_chgAmp_alc_rd();
		}
	}
	recvLevAmpRefresh();
}
extern void recv_shift_amp_chg_port_but(void);
int recv_shift_Amp(void * param)
{
	recv_shift_amp_changed();
	recv_shift_amp_chg_port_but();
	return 0;
}
void recv_shift_amp_init(void)
{
//	if(apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual == 40)
//	{
//		recvShiftAmp_mode_byRef = 1;
//	}
//	else if(apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual == 20)
//	{
//		recvShiftAmp_mode_byRef = 2;
//	}
//	else if(apprecvSaveValue[apprecv_base_chan].Amp_byRef_manual == 0)
//	{
//		recvShiftAmp_mode_byRef = 0;
//	}
//
//
//
//	if(apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual == 40)
//	{
//		recvShiftAmp_mode_byAlc = 1;
//	}
//	else if(apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual == 20)
//	{
//		recvShiftAmp_mode_byAlc = 2;
//	}
//	else if(apprecvSaveValue[apprecv_base_chan].Amp_byAlc_manual == 0)
//	{
//		recvShiftAmp_mode_byAlc = 0;
//	}
}
/*
 *
 *
 *
 */
/***************************
 * IQ  AF .-> REC
 *****************************/
#include "../app_config/app_cfg_common.h"
#include "time.h"
#include "../common/enter_str.h"
extern int find_sd_card(void);
static uint8_t Recoding_mode = 0;
extern bool recvRecordingFlag;
#include "../common/statusBar.h"
#include"stdlib.h"
//#define USE_RECORD_RENAME
static warnStr warn_REC =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 10,
	.str_dis.str_disBase.u16_offCount = 5,
};

static void cfg_out_put(char * txt)
{
	warn_REC.str_dis.str_disBase.b_isDis = true,
	warn_REC.str_dis.str_disBase.u16_onCount = 10,
	warn_REC.str_dis.str_disBase.u16_offCount = 5,
	warn_REC.str_dis.str_disBase.i8_loopCount = LOOP_FOREVER;
	strfunc_statusBar.warn_on(&warn_REC, txt);
	itf_beep_sound(1);
}

static void cfg_out_put_off_beep(char * txt)
{
	warn_REC.str_dis.str_disBase.b_isDis = true,
	warn_REC.str_dis.str_disBase.u16_onCount = 10,
	warn_REC.str_dis.str_disBase.u16_offCount = 5,
	warn_REC.str_dis.str_disBase.i8_loopCount = LOOP_FOREVER;
	strfunc_statusBar.warn_on(&warn_REC, txt);
}

static warnStr warn_recvRecordStatus =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};
static void recvOutMessage(char * txt,int beep_type)
{
	strfunc_statusBar.warn_on(&warn_recvRecordStatus, txt);
	itf_beep_sound(beep_type);
}


static void recv_record_msg_status(uint8_t style)
{
	if(style == 0 || style == 10)
	{
		if(Recoding_mode == 2)
		{
			if(style == 10)
			{
				static int GetCnt = 0;
			    if(GetCnt < 5)//0.5秒
			    {
			    	GetCnt++;
			    }
			    else
			    {
			    	GetCnt = 0;
			    }
				if(GetCnt == 1 && ((uint64_t)(apprecvSaveValue[apprecv_base_chan].demodbw* 1e3 + 0.5) > 30000))
				{
					cfg_out_put_off_beep(cp_recv_IQrecording_len_limite[str_config.en_lan][APP_CONFIG_NAME]);
				}
				else if(GetCnt == 4)
				{
					cfg_out_put_off_beep(cp_recv_IQrecording[str_config.en_lan][APP_CONFIG_NAME]);
				}
			}
			else
			{
				cfg_out_put(cp_recv_IQrecording[str_config.en_lan][APP_CONFIG_NAME]);
			}

		}
		else if(Recoding_mode == 4)
		{
			if(style != 10)
			{
				cfg_out_put(cp_recv_AFrecording[str_config.en_lan][APP_CONFIG_NAME]);
			}
		}
		else
		{
			strfunc_statusBar.warn_off(&warn_REC);
		}
	}
	else if(style == 1)
	{
		if(Recoding_mode == 1 || Recoding_mode == 2)
		{
			cfg_out_put(cp_recv_recordingSave[str_config.en_lan][APP_CONFIG_NAME]);
		}
		else if(Recoding_mode == 3 || Recoding_mode == 4)
		{
			cfg_out_put(cp_recv_recordingSave[str_config.en_lan][APP_CONFIG_NAME]);
		}
		else
		{
			strfunc_statusBar.warn_off(&warn_REC);
		}
	}
	else
	{
		strfunc_statusBar.warn_off(&warn_REC);
	}
}

#ifdef USE_RECORD_RENAME
typedef struct{
lv_style_t win_top_style;
lv_style_t win_cnt_style;

lv_style_t CutScr_style;

lv_obj_t * win_topBck_obj;
lv_obj_t * win_topLab_obj;

lv_obj_t * win_cntBck_obj;
lv_obj_t * win_cntLab_obj;

lv_obj_t * REC_window_obj;
lv_obj_t * REC_window_txt_obj;
}Record_t;
static Record_t  *Record = NULL;
//
static void Record_exit(void)
{
	if(Record != NULL)
	{
		lv_obj_del(Record->win_topBck_obj);
		lv_obj_del(Record->win_cntBck_obj);
		free(Record);
		Record = NULL;
	}
}
#endif
static char * record_get_demodAndBw_mode(void)
{
	static char buf[40];
	switch(apprecvSaveValue[apprecv_base_chan].demod_mode)////0->OFF 2->AM 1->FM 3->USB 4->LSB 5 ->CW 6->IQ
	{
	case DEMOD_AM:{snprintf(buf,40,"AM%.3fkHz",apprecvSaveValue[apprecv_base_chan].demodbw);break;}
	case DEMOD_FM:{snprintf(buf,40,"FM%.3fkHz",apprecvSaveValue[apprecv_base_chan].demodbw);break;}
	case DEMOD_USB:{snprintf(buf,40,"USB%.3fkHz",apprecvSaveValue[apprecv_base_chan].demodbw);break;}
	case DEMOD_LSB:{snprintf(buf,40,"LSB%.3fkHz",apprecvSaveValue[apprecv_base_chan].demodbw);break;}
	case DEMOD_CW:{snprintf(buf,40,"CW%.3fkHz",apprecvSaveValue[apprecv_base_chan].demodbw);break;}
	case DEMOD_IQ:{snprintf(buf,40,"IQ%.3fkHz",apprecvSaveValue[apprecv_base_chan].demodbw);break;}
	default:{snprintf(buf,40,"NULL");break;}
	}
	return buf;
}

static char * record_get_FREQ_mode(void)
{
	static char buf[40];
	snprintf(buf,40,"F%.6fM",apprecvSaveValue[apprecv_base_chan].center);
	return buf;
}
static char * Record_CulName(uint8_t style)

{
//	printf("Recoding_mode = %d",Recoding_mode);
	static char buf[100];
	time_t t_t = time(NULL);
	struct tm *str_tm = localtime(&t_t);
	int tim_year=str_tm->tm_year+1900;
	int tim_mon=str_tm->tm_mon+1;

	int tim_mday=str_tm->tm_mday;
	int tim_hour=str_tm->tm_hour;

	int tim_min=str_tm->tm_min;
	int tim_sec=str_tm->tm_sec;
	if(style == 0)

	{
		if(Recoding_mode == 1)
		{
			snprintf(buf,100,"%s%02d%02d_%02d%02d%02d%s%02d","IQ",
									tim_mon,tim_mday,
									tim_hour,tim_min,tim_sec,record_get_FREQ_mode(),rand()%100);
		}
		else if(Recoding_mode == 3)
		{
			snprintf(buf,100,"%s%02d%02d_%02d%02d%02d%s%02d","AF",
									tim_mon,tim_mday,
									tim_hour,tim_min,tim_sec,record_get_FREQ_mode(),rand()%100);
		}
	}
	else if(style == 1)
	{
		if(Recoding_mode == 2)
		{
			snprintf(buf,100,"%s%02d%02d_%02d%02d%02d%s%02d","IQ",
									tim_mon,tim_mday,
									tim_hour,tim_min,tim_sec,record_get_FREQ_mode(),rand()%100);
		}
		else if(Recoding_mode == 4)
		{
			snprintf(buf,100,"%s%02d%02d_%02d%02d%02d%s%02d","AF",
									tim_mon,tim_mday,
									tim_hour,tim_min,tim_sec,record_get_FREQ_mode(),rand()%100);
		}
	}


	return buf;
}

#ifdef USE_RECORD_RENAME
static void RecordKC908(lv_obj_t *father_obj,char * file_name, uint8_t style)
{
	if(Record == NULL)
	{
		Record = (Record_t*)malloc(sizeof(Record_t));
		memset(Record, 0, sizeof(Record_t));
	}
	lv_style_copy(&Record->win_top_style, &lv_style_pretty);
	Record->win_top_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	Record->win_top_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	Record->win_top_style.text.letter_space = 2;
	Record->win_top_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	Record->win_top_style.body.border.width = 0;
	Record->win_top_style.body.padding.hor = 0;
	Record->win_top_style.body.padding.ver = 0;
	Record->win_top_style.body.radius = 0;

	lv_style_copy(&Record->win_cnt_style, &Record->win_top_style);
	Record->win_cnt_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);

	Record->win_topBck_obj = lv_obj_create(father_obj,NULL);
	lv_obj_set_style(Record->win_topBck_obj, &Record->win_top_style);
	lv_obj_set_size(Record->win_topBck_obj, 800, 30);
	lv_obj_set_pos(Record->win_topBck_obj,0,290);

	Record->win_cntBck_obj = lv_obj_create(father_obj,NULL);
	lv_obj_set_style(Record->win_cntBck_obj, &lv_style_plain);
	lv_obj_set_size(Record->win_cntBck_obj, 800, 420 - 260 -30);
	lv_obj_set_pos(Record->win_cntBck_obj,0,320);

	Record->win_topLab_obj = lv_label_create(Record->win_topBck_obj,NULL);
	lv_obj_set_style(Record->win_topLab_obj, &Record->win_top_style);

	Record->win_cntLab_obj = lv_label_create(Record->win_cntBck_obj,NULL);
	lv_obj_set_style(Record->win_cntLab_obj, &Record->win_cnt_style);

	char buf[200];
	if(Recoding_mode == 1)
	{
		lv_label_set_text(Record->win_topLab_obj,config_cp_lan_iqrecord[str_config.en_lan][APP_CONFIG_NAME]);
		snprintf(buf,200,"%s:%s.wav",config_cp_lan_screenShot_msg[str_config.en_lan][APP_CONFIG_NAME],file_name);
	}
	else if(Recoding_mode == 3)
	{
		lv_label_set_text(Record->win_topLab_obj,config_cp_lan_afrecord[str_config.en_lan][APP_CONFIG_NAME]);
		snprintf(buf,200,"%s:%s.mp3",config_cp_lan_screenShot_msg[str_config.en_lan][APP_CONFIG_NAME],file_name);
	}
	lv_label_set_text(Record->win_cntLab_obj,buf);
	lv_obj_set_pos(Record->win_topLab_obj,10,3);
	lv_obj_set_pos(Record->win_cntLab_obj,10,10);
}
#endif
#ifdef USE_RECORD_RENAME
static void RecordRefresh_CntTxt(char * file_name)
{
	char buf[200];
	if(Recoding_mode == 1)
	snprintf(buf,200,"%s:%s.wav",config_cp_lan_screenShot_msg[str_config.en_lan][APP_CONFIG_NAME],file_name);
	else
	snprintf(buf,200,"%s:%s.mp3",config_cp_lan_screenShot_msg[str_config.en_lan][APP_CONFIG_NAME],file_name);
	lv_label_set_text(Record->win_cntLab_obj,buf);
	lv_obj_set_pos(Record->win_cntLab_obj,10,10);
}
#endif

static char  *RecordName_ptr = NULL;
static char RecordName_buf[40];
#ifdef USE_RECORD_RENAME
static int Record_End(void * param)
{
//	printf_str("start get name\n");
	RecordName_ptr = Record_CulName(0);
	snprintf(RecordName_buf,40,"%s",RecordName_ptr);
	RecordKC908(lv_scr_act(),RecordName_ptr,0);
	return 0;
}

int Record_Win_exit(void * param)
{
	Record_exit();
	all_but_change_return(0);
	recv_sft_ButFree();
	Recoding_mode = 0;
//	recv_record_msg_status(0);
	return 0;
}
static void Recv_record_Win_other_exit(void)
{
	if(Recoding_mode == 1 || Recoding_mode == 3)
	{
		pubTo_exit(NULL);
		Record_exit();
		all_but_change_return(0);
		recv_sft_ButFree();
		Recoding_mode = 0;
//		recv_record_msg_status(0);
	}
}
#endif
int RecordWinIQ_OK(void * param)
{
	/*
	 * 发送开始录制命令
	 */
	if(Recoding_mode == 1)
	{
#ifdef USE_RECORD_RENAME
		Record_Win_exit(param);
#endif
		itf_recv_Record_start(0,RecordName_buf);
		Recoding_mode = 2;
		recvRecordingFlag = true;
	}
	else if(Recoding_mode == 3)
	{
#ifdef USE_RECORD_RENAME
		Record_Win_exit(param);
#endif
		itf_recv_Record_start(1,RecordName_buf);
		Recoding_mode = 4;
		recvRecordingFlag = true;
	}
//	recv_record_msg_status(0);
	return 0;
}
#ifdef USE_RECORD_RENAME
int RecordWinIQ_Exit(void * param)
{
	Record_Win_exit(param);
	return 0;
}
static int cfg_RecordName(void * param);
void Record_But_dgt_init(uint8_t style)
{
	recvModifybutton(&recv_sft_MainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recv_sft_MainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recv_sft_MainMenuVFO.key2,config_cp_lan_sys_rename[str_config.en_lan][APP_CONFIG_NAME],cfg_RecordName);
	recvModifybutton(&recv_sft_MainMenuVFO.key1,cp_recv_OK[str_recv.en_lan][APP_RECEIVER_NAME],RecordWinIQ_OK);
	recvModifybutton(&recv_sft_MainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],RecordWinIQ_Exit);
}
void Record_But_init(uint8_t style)
{

	all_but_change(0);
	cfgBut_listInit(&recv_sft_menubar,&recv_sft_MainMenuVFO,&recv_sft_DgtBtn);

	Record_But_dgt_init(style);

	dgt_but(1);

	recv_sft_DgtBtn.temphead = recv_sft_DgtBtn.head.next;
	digital_head = recv_sft_DgtBtn.temphead;
	UdpatedconfigMenuBar(&recv_sft_menubar,&recv_sft_MainMenuVFO);

}
static bool enter_save_flag = false;
/**************************************CutScr*rename********************************************************************/

 static void appRecordRenameExit(void)
 {
	Record_But_dgt_init(0);
	dgt_but(1);

//	recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Add_down,KEY_ENCODER_DOWN_FORWARD,NULL);
//	recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Sub_down,KEY_ENCODER_DOWN_BACKWARD,NULL);
//
//	recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.enter_down,KEY_NOR_ENCODER_DOWN_DOWN,NULL);
	recvMenStrInitOnlyChgFun(&recv_sft_DgtBtn.Enter,KEY_NOR_ENTER_DOWN,NULL);
	UdpatedconfigMenuBar(&recv_sft_menubar,&recv_sft_MainMenuVFO);

	if(PubEnterStr != NULL)
	{
		free(PubEnterStr);
		PubEnterStr = NULL;
	}
	if(enter_save_flag == true)
	{
//		shiftRecordButSave(NULL);
		enter_save_flag = false;
	}
 }

 static void appRecordRenameEnter(uint8_t style)
 {
	if(PubEnterStr->enter_buf[0] != '\0')
	snprintf(RecordName_ptr,100,"%s",PubEnterStr->enter_buf);
	snprintf(RecordName_buf,40,"%s",RecordName_ptr);
	RecordRefresh_CntTxt(RecordName_ptr);
	enter_save_flag = true;
 }
static int cfg_RecordName(void * param)
{
	enter_save_flag = false;
	char name[100];
	if(Recoding_mode == 1)
	{
		if(str_config.en_lan == ENGLISH)
			snprintf(name,100,"%s%s%s.wav",config_cp_lan_iqrecord[str_config.en_lan][APP_CONFIG_NAME],
					" rename:",RecordName_ptr);
		else if(str_config.en_lan == CHINESE_SIMPLIFIED)
			snprintf(name,100,"%s%s%s.wav", config_cp_lan_iqrecord[str_config.en_lan][APP_CONFIG_NAME],
					"重命名",RecordName_ptr);
	}
	else if(Recoding_mode == 3)
	{
		if(str_config.en_lan == ENGLISH)
			snprintf(name,100,"%s%s%s.mp3",config_cp_lan_afrecord[str_config.en_lan][APP_CONFIG_NAME],
					" rename:",RecordName_ptr);
		else if(str_config.en_lan == CHINESE_SIMPLIFIED)
			snprintf(name,100,"%s%s%s.mp3", config_cp_lan_afrecord[str_config.en_lan][APP_CONFIG_NAME],
					"重命名",RecordName_ptr);
	}

	if(PubEnterStr == NULL)
	PubEnterStr = (PubEnterStr_t*)malloc(sizeof(PubEnterStr_t));
	memset(PubEnterStr, 0, sizeof(PubEnterStr_t));
	PubEnterStr->name = name;
	PubEnterStr->y_pos = 290;
	PubEnterStr->str_len = 19;
	PubEnterStr->exit_refresh_button = appRecordRenameExit;
	PubEnterStr->set_value_fun = appRecordRenameEnter;
	PubEnterStr->now_father_obj = lv_scr_act();
	PubEnterStr->Str_pubMainMenuVFO = &recv_sft_MainMenuVFO;
	PubEnterStr->pubdgtbtn = &recv_sft_DgtBtn;
	PubEnterStr->pubMainMenu =&recv_sft_menubar;
	pubEnterStr_init(param);
	UdpatedconfigMenuBar(&recv_sft_menubar,&recv_sft_MainMenuVFO);
	return 0;
}
#endif
static void recv_Record_end_ptr_fun(void)
{
	itf_recv_Record_end(0);
}
void Record_Start_init(uint8_t style)
{
	void * param = NULL;
	if(Recoding_mode == 0)
	{
		if(find_sd_card() == 1)
		{
			return;
		}

		if(recv_enter_sft_step_flag == true)
		{
			recv_shift_step_exit();
		}
		if(style == 0)
		{
			Recoding_mode = 1;
#ifdef USE_RECORD_RENAME
			Record_End(param);
			Record_But_init(0);
#else
			RecordName_ptr = Record_CulName(0);
			snprintf(RecordName_buf,40,"%s",RecordName_ptr);
			RecordWinIQ_OK(param);
#endif
		}
		else//AF
		{
			if(apprecvSaveValue[apprecv_base_chan].demod_mode == 0)
			{
				recvOutMessage(cp_recv_recordfailednoDemod[str_recv.en_lan][APP_RECEIVER_NAME],1);
				return;
			}
			if(recv_demod_is_sound_flag == false)
			{
				recvOutMessage(cp_recv_recordfailednoDemod[str_recv.en_lan][APP_RECEIVER_NAME],1);
				return;
			}
			Recoding_mode = 3;
#ifdef USE_RECORD_RENAME
			Record_End(param);
			Record_But_init(1);
#else
			RecordName_ptr = Record_CulName(0);
			snprintf(RecordName_buf,40,"%s",RecordName_ptr);
			RecordWinIQ_OK(param);
#endif

		}
	}
#ifdef USE_RECORD_RENAME
	else if(Recoding_mode == 1)
	{
		RecordWinIQ_Exit(param);
	}
#endif
	else if(Recoding_mode == 2)//正在录制iq af
	{
		recv_PlaseWaitMsg_init();
//		itf_recv_Record_end(0);

		strfunc_common.delay_do_fun = recv_Record_end_ptr_fun;
	}
#ifdef USE_RECORD_RENAME
	else if(Recoding_mode == 3)
	{
		RecordWinIQ_Exit(param);
	}
#endif
	else if(Recoding_mode == 4)//正在录制iq af
	{
		itf_recv_Record_end(1);
	}
}

/*
 * Recoding_mode
 * 0->无录制，无弹窗
 *e
 */

int Record_Start_IQ(void * param)
{
	Record_Start_init(0);
	return 0;
}

int Record_Start_AF(void * param)
{
	Record_Start_init(1);
	return 0;
}
void recvDealRecordStopMsg(void)
{
	if(recvRecordingFlag == true)
	{
		recv_PlaseWaitMsg_init();
	}
}
/*
-1   录制失败
0    正在录制
1    录制完成正在保存
2    录制完成且保存成功
3    大于 200k 带宽的超时，录制完成且保存成功
4    sd卡空间写满，录制完成且保存成功
*/
void recvDealRecordStatus(void)
{
	if(recvRecordingFlag == false)return;
	int8_t status = itf_recvRecord_message();
	if(itf_sdCard_status() == 0)
	{
		status = -1;
	}

	if(status == 0)
	{
		recv_record_msg_status(10);
	}
//	printf_str("status = %d\n",status);
	static uint8_t oldStatus = 2;
	if(status == oldStatus)return;
//	printf_str("status1 = %d\n",status);
	oldStatus = status;
	if(status == 2)//录制完成且保存成功
	{
		Recoding_mode = 0;
		recvRecordingFlag = false;
		recv_record_msg_status(2);
		recvOutMessage(cp_recv_recordfinish[str_recv.en_lan][APP_RECEIVER_NAME],1);
		recv_PlaseWaitMsg_exit();
	}
	else if(status == -1)//录制失败
	{
		Recoding_mode = 0;
		recvRecordingFlag = false;
		recv_record_msg_status(2);
		recvOutMessage(cp_recv_recordfailed[str_recv.en_lan][APP_RECEIVER_NAME],1);
		recv_PlaseWaitMsg_exit();
	}
	else if(status == 1)//录制完成正在保存
	{
		recv_PlaseWaitMsg_init();
		recv_record_msg_status(1);
	}
	else if(status == 0)
	{
		recv_record_msg_status(0);
	}
	else if(status == 3)//大于 200k 带宽的超时，录制完成且保存成功
	{
		Recoding_mode = 0;
		recvRecordingFlag = false;
		recv_record_msg_status(2);
		recvOutMessage(cp_recv_recordfinish[str_recv.en_lan][APP_RECEIVER_NAME],1);
		recv_PlaseWaitMsg_exit();
	}
	else if(status == 4)//sd卡空间写满，录制完成且保存成功
	{
		Recoding_mode = 0;
		recvRecordingFlag = false;
		recv_record_msg_status(2);
		recvOutMessage(cp_recv_recordSDFull[str_recv.en_lan][APP_RECEIVER_NAME],1);
		recv_PlaseWaitMsg_exit();
	}
}
void recv_recording_exit(void)
{
	if(Recoding_mode == 2)//正在录制iq af
	{
		recv_PlaseWaitMsg_init();
//		itf_recv_Record_end(0);
		strfunc_common.delay_do_fun = recv_Record_end_ptr_fun;
	}
}
uint8_t recvReturnRecoding_mode(void)
{
	return Recoding_mode;
}
void recvChgBwRecordingStart(uint8_t mode)
{
	if(mode == 2)//iq
	{
		RecordName_ptr = Record_CulName(1);
		snprintf(RecordName_buf,40,"%s",RecordName_ptr);
		itf_recv_Record_start(0,RecordName_buf);
	}
	else if(mode == 4)//af
	{
		RecordName_ptr = Record_CulName(1);
		snprintf(RecordName_buf,40,"%s",RecordName_ptr);
		itf_recv_Record_start(1,RecordName_buf);
	}
}
void recvChgBwRecordingEnd(uint8_t mode)
{
	if(mode == 2)//iq
	{
		recv_PlaseWaitMsg_init();
//		itf_recv_Record_end(0);
		strfunc_common.delay_do_fun = recv_Record_end_ptr_fun;
	}
	else if(mode == 4)//af
	{
		itf_recv_Record_end(1);
	}
}
void shift_fun_exit_all(void)
{
#ifdef USE_RECORD_RENAME
	Recv_record_Win_other_exit();
#endif
	recv_shift_step_exit();
}

extern void recvMarkerShiftMax(void);

int recvMarkerShiftToMax(void * param)
{
	recvMarkerShiftMax();
	return 0;
}

int recvChgDispStyle(void * param)
{
	recvChange_dis(param);
	return 0;
}




/*
 * ys add start
 * 自动设置的弹窗;
 */

static const char *cp_wait[LANGUAGE_COUNT][APP_RECEIVER_LAN_COUNT] =
{
	{"Please wait ..."},
	{"请稍等..."},
	{""},
};

static lv_obj_t * newMsgWinObj;
static lv_obj_t * MsgWinCnt;
void recv_PlaseWaitMsg_exit(void);
void recv_PlaseWaitMsg_init(void)
{
	if(newMsgWinObj != NULL)
	{
		recv_PlaseWaitMsg_exit();
	}
	newMsgWinObj = lv_obj_create(lv_scr_act(), NULL);//创建背景
	static lv_style_t newMsgWinStyle;

	lv_style_copy(&newMsgWinStyle, &lv_style_btn_ina);
	newMsgWinStyle.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	newMsgWinStyle.body.grad_color = LV_COLOR_MAKE(0x2F, 0x4F, 0x4F);
	newMsgWinStyle.body.main_color = LV_COLOR_MAKE(0x2F, 0x4F, 0x4F);

	newMsgWinStyle.text.letter_space = 2;
	newMsgWinStyle.text.line_space = 1;
	newMsgWinStyle.line.width = 1;
	newMsgWinStyle.line.color = LV_COLOR_WHITE;
	newMsgWinStyle.body.empty = false;
	newMsgWinStyle.body.border.opa = LV_OPA_70;
	newMsgWinStyle.body.opa = LV_OPA_90;
	newMsgWinStyle.body.border.width = 1;
	newMsgWinStyle.body.padding.hor = 3;
	newMsgWinStyle.body.padding.ver = 2;
	newMsgWinStyle.body.radius = 1;


	lv_obj_set_style(newMsgWinObj, &newMsgWinStyle);
	lv_obj_set_size(newMsgWinObj ,200, 40);
	lv_obj_set_pos(newMsgWinObj,300,220);

	MsgWinCnt = lv_label_create(newMsgWinObj,NULL);
	lv_label_set_text(MsgWinCnt,cp_wait[str_recv.en_lan][APP_RECEIVER_NAME]);
	lv_obj_align(MsgWinCnt,newMsgWinObj,LV_ALIGN_CENTER,4,0);

	clear_mode_func_baseFunction_notRunStop();
}

void recv_PlaseWaitMsg_exit(void)
{
	if(newMsgWinObj != NULL)
	{
		lv_obj_del(newMsgWinObj);
		newMsgWinObj = NULL;
		return_mode_func_baseFunction_notRunStop();
	}
}
//ys add end


