#include "app_recv_dpx.h"

/* Only DPX panels hide the trace text directly behind the color controls. */
static lv_style_t dpx_panel_style;

uint16_t dpx_color_dislen = 1824;
uint16_t dpx_color_dislenSel = 1100;
lv_color_int_t dpx_colordis[2000];
lv_color_int_t dpx_colordisSel[2000];
uint16_t dpx_color_index = 51;
uint16_t dpx_color_width = 1600;
uint16_t dpx_min_color = 200;
uint16_t dpx_diff = 1;
uint8_t dpx_colorline_onoff = 0;
uint8_t dpx_peakline_onoff = 0;
uint8_t dpx_onoff = 0;
bool dpx_clear_enable = false;

static uint8_t dpx_set_now = 0;

#define DPX_MINDIFF_COLOR 20
#define DPX_MAX_ATT_COLOR 150
#define DPX_MIN_ATT_COLOR 2
#define DPX_MAX_ATT_NUM 150


#define COLOR_DIS_X1  200
#define COLOR_DIS_Y1  10
static uint8_t color_img_map1[3][COLOR_DIS_X1 * COLOR_DIS_Y1 * 4]; //色卡选择的颜色展示
static lv_img_dsc_t color_img[2];
static lv_obj_t * color_dpx_obj[4];
static lv_style_t color_dpx_dis_t1[1];
static lv_obj_t * dpx_dis_marker_obj[4];



static void recvdpx_basic_but(void);
static void recvdpx_basic_but_menu2(void);
static void recvdpx_More3(void);
static void recvDpxInitDis(void);
static void recvDpxInitDis1(void);
static void exitWin(void);
void dpx_all_reset(void)
{
	dpx_color_dislen = 1824;
	dpx_color_dislenSel = 1100;
	dpx_color_index = 51;
	dpx_color_width = 1600;
	dpx_min_color = 200;
	dpx_diff = 1;
	dpx_colorline_onoff = 0;
	dpx_peakline_onoff = 0;
	dpx_onoff = 0;
	dpx_clear_enable = false;
}


static void return_addsubbutton(void)
{
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvEncodeUpAddCommon,recvEncodeUpAddCommon,recvEncodeUpAddCommon,recvEncodeUpAddCommon);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvEncodeUpSubCommon,recvEncodeUpSubCommon,recvEncodeUpSubCommon,recvEncodeUpSubCommon);

	if(apprecv_base_chan == 2)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,AppRecvCHSub);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  AppRecvCHAdd);

	}
	else if(apprecv_base_chan == 3)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,AppRecvPeakListSub);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  AppRecvPeakListAdd);
	}
	else
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvEncodeUpSubCommon);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvEncodeUpAddCommon);
	}

	if(apprecv_base_chan > 1)
	{
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_front,KEY_ENCODER_USER_FORWARD,recvEncodeUpSubCommon);
		recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_front,KEY_ENCODER_USER_BACKWARD,  recvEncodeUpAddCommon);
	}
}
static int recvdpxMenu_Exit(void * param)
{
	exitWin();
//	recvMenuMore2();
	recvHighMenuMore2(NULL);
	dpx_set_now = 0;
	recv_init_str->dpxMore = 0;
	return 0;
}
extern int recvChartline_type (void * param);
extern void apprecv_clear_trace(void);

static void recvdpx_ColorButRefresh(void)
{
	recvReturnButtonColor();
	if(recv_init_str->dpxMore == 0)
	{

		if(dpx_peakline_onoff == 1)
		{
			recvMainMenu.button2->background_color_index = 4;
		}
		if(dpx_onoff == 1)
		{
			recvMainMenu.button1->background_color_index = 4;
		}
	}
	else if(recv_init_str->dpxMore == 1)
	{
		lv_obj_set_style(apprecv_bsc->butMsgWinObj[0],&apprecv_bsc->notselMsgWinstyle);
		lv_obj_set_style(apprecv_bsc->butMsgWinObj[1],&apprecv_bsc->notselMsgWinstyle);
//		lv_obj_set_style(apprecv_bsc->butMsgWinObj[2],&apprecv_bsc->notselMsgWinstyle);
//		lv_obj_set_style(apprecv_bsc->butMsgWinObj[3],&apprecv_bsc->notselMsgWinstyle);

		if(dpx_set_now == 1)
		{
			recvMainMenu.button1->background_color_index = 4;
			lv_obj_set_style(apprecv_bsc->butMsgWinObj[0],&apprecv_bsc->selMsgWinstyle);
		}
		else if(dpx_set_now == 4)
		{
			recvMainMenu.button2->background_color_index = 4;
			lv_obj_set_style(apprecv_bsc->butMsgWinObj[1],&apprecv_bsc->selMsgWinstyle);
		}
		if(dpx_colorline_onoff == 1)
		{
			recvMainMenu.button3->background_color_index = 4;
		}
	}
	else if(recv_init_str->dpxMore == 2)
	{
		lv_obj_set_style(apprecv_bsc->butMsgWinObj[0],&apprecv_bsc->notselMsgWinstyle);
		lv_obj_set_style(apprecv_bsc->butMsgWinObj[1],&apprecv_bsc->notselMsgWinstyle);
//		lv_obj_set_style(apprecv_bsc->butMsgWinObj[2],&apprecv_bsc->notselMsgWinstyle);
//		lv_obj_set_style(apprecv_bsc->butMsgWinObj[3],&apprecv_bsc->notselMsgWinstyle);
		if(dpx_set_now == 2)
		{
			recvMainMenu.button1->background_color_index = 4;
			lv_obj_set_style(apprecv_bsc->butMsgWinObj[0],&apprecv_bsc->selMsgWinstyle);
		}
		else if(dpx_set_now == 3)
		{
			recvMainMenu.button2->background_color_index = 4;
			lv_obj_set_style(apprecv_bsc->butMsgWinObj[1],&apprecv_bsc->selMsgWinstyle);
		}
	}
}
/*
 * mrk 1 -》
 *
 */

static void recvDpx_Param_Refresh(uint16_t maxC,uint16_t minC,uint16_t addN,uint16_t attN)
{
	dpx_color_width = (uint16_t)((maxC + 1) * ((float)dpx_color_dislen / 200));
	dpx_min_color = (uint16_t)((minC + 1) * ((float)dpx_color_dislen / 200));
//	dpx_color_index = (uint16_t)((addN + 1) * ((float)DPX_MAX_ATT_NUM / 200));
//	dpx_diff = (uint16_t)((attN + 1) * ((float)DPX_MAX_ATT_NUM / 200));
}
static void recvDpx_Mark_Refresh(uint16_t maxC,uint16_t minC,uint16_t addN,uint16_t attN)
{
    #define RECVDPX_MRK_Y 15
//	printf_str("maxC = %d,minC = %d,addN = %d,attN = %d\n",maxC,minC,addN,attN);

	lv_obj_set_pos(dpx_dis_marker_obj[0],150+(int)maxC - 8,RECVDPX_MRK_Y);
	lv_obj_set_pos(dpx_dis_marker_obj[1],150+(int)minC - 7,RECVDPX_MRK_Y + 60);
//	lv_obj_set_pos(dpx_dis_marker_obj[2],150+(int)addN - 8,RECVDPX_MRK_Y+60*2);
//	lv_obj_set_pos(dpx_dis_marker_obj[3],150+(int)attN - 8,RECVDPX_MRK_Y+60*3);
	recvDpx_Param_Refresh( maxC, minC, addN, attN);
}

static void recvDpx_Param_Refresh1(uint16_t maxC,uint16_t minC,uint16_t addN,uint16_t attN)
{
//	dpx_color_width = (uint16_t)((maxC + 1) * ((float)dpx_color_dislen / 200));
//	dpx_min_color = (uint16_t)((minC + 1) * ((float)dpx_color_dislen / 200));
	dpx_color_index = (uint16_t)((addN + 1) * ((float)DPX_MAX_ATT_NUM / 200));
	dpx_diff = (uint16_t)((attN + 1) * ((float)DPX_MAX_ATT_NUM / 200));
}
static void recvDpx_Mark_Refresh1(uint16_t maxC,uint16_t minC,uint16_t addN,uint16_t attN)
{
    #define RECVDPX_MRK_Y 15
//	printf_str("maxC = %d,minC = %d,addN = %d,attN = %d\n",maxC,minC,addN,attN);

//	lv_obj_set_pos(dpx_dis_marker_obj[0],150+(int)maxC - 8,RECVDPX_MRK_Y);
//	lv_obj_set_pos(dpx_dis_marker_obj[1],150+(int)minC - 7,RECVDPX_MRK_Y + 60);
	lv_obj_set_pos(dpx_dis_marker_obj[0],150+(int)addN - 8,RECVDPX_MRK_Y+60*0);
	lv_obj_set_pos(dpx_dis_marker_obj[1],150+(int)attN - 8,RECVDPX_MRK_Y+60*1);
	recvDpx_Param_Refresh1( maxC, minC, addN, attN);
}
static int recvdpx_onoff(void * param)
{
	if(dpx_onoff == 1)
	{
		recvChartline_type(param);
		apprecv_clear_trace();

	}
	else
	{
		dpx_onoff = 1;
		apprecv_clear_trace();
		lv_chart_change_type(apprecv_bsc->bsc_chart_obj,LV_CHART_TYPE_DXP);
		itf_recv_DPX_ONOFF(dpx_onoff);
	}
	recvdpx_basic_but();

	return 0;
}

//static int recvdpx_colorline(void * param)
//{
//	if(dpx_colorline_onoff == 0)
//	{
//		dpx_colorline_onoff = 1;
////		dpx_color_line = true;
//	}
//	else
//	{
//		dpx_colorline_onoff = 0;
////		dpx_color_line = false;
//	}
//	recvdpx_ColorButRefresh();
//	return 0;
//}
static int recvdpx_peakline(void * param)
{
	if(dpx_peakline_onoff == 0)
	{
		dpx_peakline_onoff = 1;
//		dpx_max_line = true;
	}
	else
	{
		dpx_peakline_onoff = 0;
//		dpx_max_line = false;
	}
	recvdpx_ColorButRefresh();
	return 0;
}

static int recvdpxMenuMore(void *param)
{
	recv_init_str->dpxMore++;
	if(recv_init_str->dpxMore == 3)
	{
		recv_init_str->dpxMore = 0;
	}
	switch(recv_init_str->dpxMore)
	{
		case 0:recvdpx_basic_but();break;
		case 1:recvdpx_basic_but_menu2();break;
		case 2:recvdpx_More3();break;
		default:break;
	}
	return 0;
}
static uint8_t addkey_speed_value(void)
{
//		static uint8_t data = 0;
//		data++;
//		float  step = ((float)data *1.6) - 0.4512;

	float  step = ((float)common_addkey_speed_value() *1.6) - 0.4514;
	uint8_t step_fin = (uint8_t)(logf(step)/logf(4)*10 + 0.5);
//	printf_str("************step = %f,add_step == %d\n",step,step_fin);
	return step_fin;
}
static uint8_t subkey_speed_value(void)
{
//	static uint8_t data = 0;
//	data++;
//	float  step = ((float)data *1.6) - 0.4512;

	float  step = ((float)common_subkey_speed_value() *1.6) - 0.4514;
	uint8_t step_fin = (uint8_t)(logf(step)/logf(4)*10 + 0.5);
//	printf_str("************step = %f,add_step == %d\n",step,step_fin);
	return step_fin;
}
static uint8_t addSubEncode_speed_value(void)
{
	uint8_t encode_value = pow(2,common_encoder_up_value()) - 1;
	return encode_value;
}
static uint16_t recvDpxMaxC,recvDpxMinC,recvDpxAddN,recvDpxAttN;
static void recvDpxKeyValueInit(void)
{
	recvDpxMaxC = (uint16_t)((float)dpx_color_width / (float)dpx_color_dislen * 200);
	recvDpxMinC = (uint16_t)((float)dpx_min_color / (float)dpx_color_dislen * 200);
	recvDpxAddN = (uint16_t)((float)dpx_color_index / (float)DPX_MAX_ATT_NUM * 200);
	recvDpxAttN = (uint16_t)((float)dpx_diff / (float)DPX_MAX_ATT_NUM * 200);
}

static void recvDpxAddSubKeyFun(uint8_t type,bool isAdd,bool is_Encode)
{
	uint8_t add_key_value = 0;
	uint8_t sub_key_value = 0;
	if(is_Encode == false)
	{
		if(isAdd == true)add_key_value = addkey_speed_value();
		else             sub_key_value = subkey_speed_value();
	}
	else
	{
		add_key_value = addSubEncode_speed_value();
		sub_key_value = add_key_value;
	}
	if(isAdd == true)
	{
		if(type == 1)
		{
			if(recvDpxMaxC < 200 - add_key_value)
			{
				recvDpxMaxC += add_key_value;
			}
			else
			{
				recvDpxMaxC = 199;
			}
		}
		else if(type == 2)
		{
			if(recvDpxMinC < recvDpxMaxC - add_key_value - DPX_MINDIFF_COLOR)
			{
				recvDpxMinC += add_key_value;
			}
			else
			{
				recvDpxMinC = recvDpxMaxC - DPX_MINDIFF_COLOR - 1;
			}
		}
		else if(type == 3)
		{
			if(recvDpxAddN < 200 - add_key_value)
			{
				recvDpxAddN += add_key_value;
			}
			else
			{
				recvDpxAddN = 200;
			}
		}
		else if(type == 4)
		{
			if(recvDpxAttN < 200 - add_key_value)
			{
				recvDpxAttN += add_key_value;
			}
			else
			{
				recvDpxAttN = 200;
			}
		}
	}
	else
	{
		if(type == 1)
		{
			if(recvDpxMaxC > sub_key_value + recvDpxMinC + DPX_MINDIFF_COLOR)
			{
				recvDpxMaxC -= sub_key_value;
			}
			else
			{
				recvDpxMaxC = recvDpxMinC + 1 + DPX_MINDIFF_COLOR;
			}
		}
		else if(type == 2)
		{
			if(recvDpxMinC >= sub_key_value)
			{
				recvDpxMinC -= sub_key_value;
			}
			else
			{
				recvDpxMinC = 0;
			}
		}
		else if(type == 3)
		{
			if(recvDpxAddN > DPX_MIN_ATT_COLOR + sub_key_value)
			{
				recvDpxAddN -= sub_key_value;
			}
			else
			{
				recvDpxAddN = DPX_MIN_ATT_COLOR;
			}
		}
		else if(type == 4)
		{
			if(recvDpxAttN > sub_key_value)
			{
				recvDpxAttN -= sub_key_value;
			}
			else
			{
				recvDpxAttN = 0;
			}
		}
	}
	if(type == 1 || type == 2)
		recvDpx_Mark_Refresh(recvDpxMaxC,recvDpxMinC,recvDpxAddN,recvDpxAttN);
	else
		recvDpx_Mark_Refresh1(recvDpxMaxC,recvDpxMinC,recvDpxAddN,recvDpxAttN);
}

static int recvDpx_MaxColor_add(void * param)
{
	recvDpxAddSubKeyFun(1,true,false);
	return 0;
}
static int recvDpx_MaxColor_sub(void * param)
{
	recvDpxAddSubKeyFun(1,false,false);
	return 0;
}
static int recvDpx_MaxColor_add_encode(void * param)
{
	recvDpxAddSubKeyFun(1,true,true);
	return 0;
}
static int recvDpx_MaxColor_sub_encode(void * param)
{
	recvDpxAddSubKeyFun(1,false,true);
	return 0;
}
static int recvDpx_MaxColor_adj(void * param)
{
	dpx_set_now = 1;
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvDpx_MaxColor_add,recvDpx_MaxColor_add,recvDpx_MaxColor_add,recvDpx_MaxColor_add);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvDpx_MaxColor_sub,recvDpx_MaxColor_sub,recvDpx_MaxColor_sub,recvDpx_MaxColor_sub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvDpx_MaxColor_sub_encode);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvDpx_MaxColor_add_encode);
	recvdpx_ColorButRefresh();
	return 0;
}



static int recvDpx_MinColor_add(void * param)
{
	recvDpxAddSubKeyFun(2,true,false);
	return 0;
}
static int recvDpx_MinColor_sub(void * param)
{
	recvDpxAddSubKeyFun(2,false,false);
	return 0;
}
static int recvDpx_MinColor_add_encode(void * param)
{
	recvDpxAddSubKeyFun(2,true,true);
	return 0;
}
static int recvDpx_MinColor_sub_encode(void * param)
{
	recvDpxAddSubKeyFun(2,false,true);
	return 0;
}
static int recvDpx_MinColor_adj(void * param)
{
	dpx_set_now = 4;
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvDpx_MinColor_add,recvDpx_MinColor_add,recvDpx_MinColor_add,recvDpx_MinColor_add);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvDpx_MinColor_sub,recvDpx_MinColor_sub,recvDpx_MinColor_sub,recvDpx_MinColor_sub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvDpx_MinColor_sub_encode);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvDpx_MinColor_add_encode);
	recvdpx_ColorButRefresh();
	return 0;
}


static int recvDpx_AttColor_add(void * param)
{
	recvDpxAddSubKeyFun(3,true,false);
	return 0;
}
static int recvDpx_AttColor_sub(void * param)
{
	recvDpxAddSubKeyFun(3,false,false);
	return 0;
}

static int recvDpx_AttColor_add_encode(void * param)
{
	recvDpxAddSubKeyFun(3,true,true);
	return 0;
}
static int recvDpx_AttColor_sub_encode(void * param)
{
	recvDpxAddSubKeyFun(3,false,true);
	return 0;
}
static int recvDpx_AttColor_adj(void * param)
{
	dpx_set_now = 2;
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvDpx_AttColor_add,recvDpx_AttColor_add,recvDpx_AttColor_add,recvDpx_AttColor_add);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvDpx_AttColor_sub,recvDpx_AttColor_sub,recvDpx_AttColor_sub,recvDpx_AttColor_sub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvDpx_AttColor_sub_encode);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvDpx_AttColor_add_encode);
	recvdpx_ColorButRefresh();
	return 0;
}

static int recvDpx_AttNum_add(void * param)
{
	recvDpxAddSubKeyFun(4,true,false);
	return 0;
}
static int recvDpx_AttNum_sub(void * param)
{
	recvDpxAddSubKeyFun(4,false,false);
	return 0;
}

static int recvDpx_AttNum_add_encode(void * param)
{
	recvDpxAddSubKeyFun(4,true,true);
	return 0;
}
static int recvDpx_AttNum_sub_encode(void * param)
{
	recvDpxAddSubKeyFun(4,false,true);
	return 0;
}
static int recvDpx_AttNum_adj(void * param)
{
	dpx_set_now = 3;
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvDpx_AttNum_add,recvDpx_AttNum_add,recvDpx_AttNum_add,recvDpx_AttNum_add);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvDpx_AttNum_sub,recvDpx_AttNum_sub,recvDpx_AttNum_sub,recvDpx_AttNum_sub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvDpx_AttNum_sub_encode);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvDpx_AttNum_add_encode);

	recvdpx_ColorButRefresh();
	return 0;
}
extern void lv_dpx_clear(void);
static int recvdpx_clear(void * param)
{
	dpx_clear_enable = true;
	lv_dpx_clear();
	return 0;
}
static int recvDpx_selColorWinInit(void * param);
static void recvdpx_basic_but_menu2(void)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvdpxMenu_Exit);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore23[str_recv.en_lan][APP_RECEIVER_NAME],recvdpxMenuMore);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_maxColor[str_recv.en_lan][APP_RECEIVER_NAME],recvDpx_MaxColor_adj);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_minColor[str_recv.en_lan][APP_RECEIVER_NAME],recvDpx_MinColor_adj);
//	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_dpx_colorLine[str_recv.en_lan][APP_RECEIVER_NAME],recvdpx_colorline);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_Toning[str_recv.en_lan][APP_RECEIVER_NAME],recvDpx_selColorWinInit);

	recvDpxInitDis();
	recvDpx_MaxColor_adj(NULL);

	recvdpx_ColorButRefresh();
	recvDpx_Mark_Refresh(recvDpxMaxC,recvDpxMinC,recvDpxAddN,recvDpxAttN);
}
void recvLeaveReturnDPXMoreSelColor(void)
{
	recvDpx_selColorWinInit(NULL);
}

static void recvdpx_More3(void)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvdpxMenu_Exit);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore33[str_recv.en_lan][APP_RECEIVER_NAME],recvdpxMenuMore);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_attColor[str_recv.en_lan][APP_RECEIVER_NAME],recvDpx_AttColor_adj);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_attNumber[str_recv.en_lan][APP_RECEIVER_NAME],recvDpx_AttNum_adj);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);

	recvDpxInitDis1();
	recvDpx_AttColor_adj(NULL);

	recvdpx_ColorButRefresh();
	recvDpx_Mark_Refresh1(recvDpxMaxC,recvDpxMinC,recvDpxAddN,recvDpxAttN);
}

static void recvdpx_basic_but(void)
{


	exitWin();

	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvdpxMenu_Exit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_dpxOnOff[str_recv.en_lan][APP_RECEIVER_NAME],recvdpx_onoff);

	if(dpx_onoff ==1)
	{
//		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_MaxHold[str_recv.en_lan][APP_RECEIVER_NAME],recvdpx_colorline);
		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_dpx_peakLine[str_recv.en_lan][APP_RECEIVER_NAME],recvdpx_peakline);
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_Clear[str_recv.en_lan][APP_RECEIVER_NAME],recvdpx_clear);
		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore13[str_recv.en_lan][APP_RECEIVER_NAME],recvdpxMenuMore);
		recvdpx_ColorButRefresh();


	}
	else
	{
		recvReturnButtonColor();
		recvModifybutton(&recvMainMenuVFO.key2,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
		recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
		recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	}
}
void recvLeaveReturnDPXMore(void)
{
	recvdpxMenuMore(NULL);
}
static void app_recvDpxToningColorRefresh(uint8_t num,uint8_t type);
int recv_dpx(void * param)
{
	recvdpx_basic_but();
//	static void recvDpxKeyValueInit(void);
	recvDpxKeyValueInit();
	return 0;
}
void recvdpx_init(void)
{
	app_recvDpxToningColorRefresh(apprecvSaveValue[apprecv_base_chan].dpx_default_color,0);
	itf_recv_DPX_ONOFF(dpx_onoff);
	if(dpx_onoff == 1)
	{
		apprecv_clear_trace();
		lv_chart_change_type(apprecv_bsc->bsc_chart_obj,LV_CHART_TYPE_DXP);
	}
}
#define USE_WHITE_COLOR
#ifdef USE_WHITE_COLOR
/**
 * 描述  ： 初始化渲染的色卡
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void multicolor_w_dis_w(uint8_t style)
{
	uint8_t r,g,b;
	uint32_t temp = 0;
	uint16_t color_len = 0;
	if(style == 0)
	{
		dpx_color_dislen = 1824;//1305+200;
		color_len = dpx_color_dislen;
	}
	else if(style == 1)
	{
		dpx_color_dislenSel = 1824;//1305+200;
		color_len = dpx_color_dislenSel;
	}
	for(uint32_t num = 0;num < color_len;num++)
	{
		if(num < 128)
		{
			r = 0;
			g = 0;
			b = 0;
		}
		else if(num < 384)
		{
			if(num == 128)temp = 0;
			r = 0;
			g = 0;
			b = temp;
			temp++;
		}
		else if(num >= 384 && num < 896)
		{
			if(num == 384) temp = 0;
			r = 0;
			g = temp/2;
			b = 255;
			if(temp < 511)
			temp++;
		}
		else if(num >= 896 && num < 1152)
		{
			if(num == 896) temp = 0;
			r = 0;
			g = 255;
			b = 255 - temp;
			temp++;
		}
		else if(num >= 1152 && num < 1408)
		{
			if(num == 1152) temp = 0;
			r = temp;
			g = 255;
			b = 0;
			temp++;
		}
		else if(num >= 1408  && num < 1664)
		{
			if(num == 1408) temp = 0;
			r = 255;
			g = 255 - temp;
			b = 0;
			temp++;
		}
		else if(num >= 1664 && num < 1792)
		{
			if(num == 1164) temp = 0;
			r = 255 - temp;
			g = 0;
			b = 0;
			temp++;
		}
		else if(num >= 1792)
		{
			if(num == 1792) temp = 0;
			r = 223 + temp;
			g = 31 + temp * 7;
			b = 31 + temp * 7;
			temp++;
		}
		if(style == 0)
			*(dpx_colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		else if(style == 1)
			*(dpx_colordisSel + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
	}
}
#else
/*
 * 描述  ： 初始化渲染的色卡
 * 参数  ： 空参数
 * 返回值： 无返回值
 */


static void multicolor_w_dis(uint8_t style)
{
	uint8_t r,g,b;
	uint32_t temp = 0;
	uint16_t color_len = 0;
	if(style == 0)
	{
		dpx_color_dislen = 1480;
		color_len = dpx_color_dislen;
	}
	else if(style == 1)
	{
		dpx_color_dislenSel = 1480;
		color_len = dpx_color_dislenSel;
	}
	for(uint32_t num = 0;num < color_len;num++)
	{
		if(num < 200)
		{
			temp++;
			r = 0;
			g = 0;
			b = temp + 54;
		}
		else if(num >= 200 && num < 512 + 200)
		{
			if(num == 200) temp = 0;
			if(temp < 511)
			temp++;
			r = 0;
			g = temp/2;
			b = 255;
		}
		else if(num >= 512+200 && num < 768+200)
		{
			if(num == 512+200) temp = 0;
			temp++;
			r = 0;
			g = 255;
			b = 255 - temp;
		}
		else if(num >= 768+200 && num < 1024+200)
		{
			if(num == 768+200) temp = 0;
			if(temp < 255)
			temp++;
			r = temp;
			g = 255;
			b = 0;
		}
		else if(num >= 1024+200  && num < 1280+200)
		{
			if(num == 1024+200) temp = 0;
			temp++;
			r = 255;
			g = 255 - temp;
			b = 0;
		}
//		else if(num >= 1280+200)
//		{
//			if(num == 1280+200) temp = 0;
//			temp++;
//			r = 230 + temp;
//			g = 5 + temp * 10;
//			b = 5 + temp * 10;
//		}
		if(style == 0)
			*(dpx_colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		else if(style == 1)
			*(dpx_colordisSel + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
	}
}
#endif
static void multicolor_defualt(uint8_t style)
{
	uint8_t r,g,b;
	uint16_t color_len = 0;
	uint16_t temp = 0;
	if(style == 0)
	{
		dpx_color_dislen = 1773+143;
		color_len = dpx_color_dislen;
	}
	else if(style == 1)
	{
		dpx_color_dislenSel = 1773+143;
		color_len = dpx_color_dislenSel;
	}
	for(uint32_t num = 0;num < color_len;num++)
	{
		if(num < 112+143)
		{
			r = 0;
			g = 0;
			b = num;
		}
		else if(num < 622+143)
		{
			if(num == 112+143)temp = 0;
			r = 0;
			g = temp/2;
			b = 255;
			temp++;
		}
		else if(num < 1134+143)
		{
			if(num == 622+143)temp = 0;
			r = temp/2;
			g = 255;
			b = 255 - temp/2;
			temp++;
		}
		else if(num < 1645+143)
		{
			if(num == 1134+143)temp = 0;
			r = 255;
			g = 255 - temp/2;
			b = 0;
			temp++;
		}
		else if(num < 1773+143)
		{
			if(num == 1645+143)temp = 0;
			r = 255 - temp;
			g = 0;
			b = 0;
			temp++;
		}
		if(style == 0)
			*(dpx_colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		else if(style == 1)
			*(dpx_colordisSel + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
	}
}

/**
 * 函数名: MonochromecardInit
 * 描述  ： 初始化单色色卡
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void MonochromecardInit(uint8_t style)
{
	uint8_t r,g,b;
	uint16_t color_len = 0;
	if(style == 0)
	{
		dpx_color_dislen = 511;
		color_len = dpx_color_dislen;
	}
	else if(style == 1)
	{
		dpx_color_dislenSel = 511;
		color_len = dpx_color_dislenSel;
	}
	for(uint16_t num = 0;num < color_len;num++)
	{
		if(num < 256)
		{
			r = 0;
			g = num;
			b = num;
		}
		else
		{
			r = num - 256 + 1;
			g = 255;
			b = 255;
		}
		if(style == 0)
			*(dpx_colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		else if(style == 1)
			*(dpx_colordisSel + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
	}
}


/**
 * 函数名： GraycardwhiteHot
 * 描述  ： 初始化灰度色卡
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void GraycardwhiteHot(uint8_t style)
{
	uint8_t r,g,b;
	uint16_t color_len = 0;
	if(style == 0)
	{
		dpx_color_dislen = 256;
		color_len = dpx_color_dislen;
	}
	else if(style == 1)
	{
		dpx_color_dislenSel = 256;
		color_len = dpx_color_dislenSel;
	}
	for(uint32_t num = 0;num < color_len;num++)
	{
		r = num;
		g = num;
		b = num;
		if(style == 0)
			*(dpx_colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		else if(style == 1)
			*(dpx_colordisSel + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
	}
}

/**
 * 函数名： GraycardBlackHot
 * 描述  ： 初始化灰度色卡
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void GraycardBlackHot(uint8_t style)
{
	uint8_t r,g,b;
	uint16_t color_len = 0;
	if(style == 0)
	{
		dpx_color_dislen = 256;
		color_len = dpx_color_dislen;
	}
	else if(style == 1)
	{
		dpx_color_dislenSel = 256;
		color_len = dpx_color_dislenSel;
	}
	for(uint32_t num = 0;num < color_len;num++)
	{
		r = 255 - num;
		g = 255 - num;
		b = 255 - num;
		if(style == 0)
			*(dpx_colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		else if(style == 1)
			*(dpx_colordisSel + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
	}
}

/**
 * 函数名: CoolColor_dis
 * 描述  ： 初始化单色色卡
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void CoolColor(uint8_t style)
{
	uint8_t r,g,b;
	uint16_t color_len = 0;
	uint16_t temp = 0;
	if(style == 0)
	{
		dpx_color_dislen = 511;
		color_len = dpx_color_dislen;
	}
	else if(style == 1)
	{
		dpx_color_dislenSel = 511;
		color_len = dpx_color_dislenSel;
	}
	for(uint32_t num = 0;num < color_len;num++)
	{
		if(num < 128)
		{
			r = 0;
			g = temp * 2;
			b = 255;
			temp++;
		}
		else if(num < 384)
		{
			if(num == 128)temp = 0;
			r = temp;
			g = 255 - temp;
			b = 255;
			temp++;
		}
		else
//			if(num < 512)
		{
			if(num == 384)temp = 0;
			r = 255;
			g = 0;
			b = 255 - temp;
			temp++;
		}
		if(style == 0)
			*(dpx_colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
//			*(dpx_colordis + (color_len - 1 - num)) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		else if(style == 1)
			*(dpx_colordisSel + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
//			*(dpx_colordisSel + (color_len - 1 - num)) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
	}
}
static void exitWinOnly(void)
{
	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		lv_obj_del(apprecv_bsc->newMsgWinObj);
		apprecv_bsc->newMsgWinObj = NULL;
		appRecv_win_mode_now_dis = 0;
	}
}
static void exitWin(void)
{
	exitWinOnly();
	return_addsubbutton();
}


static void DPXColor24ToRGB(uint8_t* addr,lv_color_int_t color)
{
    uint8_t r,g,b;
    b = (uint8_t)(color);
    g = (uint8_t)(color>>8);
    r = (uint8_t)(color>>16);
    *(addr + 0) = b;
    *(addr + 1) = g;
    *(addr + 2) = r;
    *(addr + 3) = 0x00;
}


static void appRecvColorModeDisInit1(void)
{
	int i = 0;
	int x =0,y = 0;
	lv_color_int_t tempcolor = 0;
	double doubletemp = 0.0;
	for(i = 0;i< 2;i++)
	{
	   color_img[i].data = color_img_map1[i];
	   color_img[i].header.w = 200;    /*Image width in pixel count*/
	   color_img[i].header.h = 10;    /*Image height in pixel count*/
	   color_img[i].header.always_zero = 0;
	   color_img[i].data_size = COLOR_DIS_X1 * COLOR_DIS_Y1 * LV_COLOR_SIZE / 8;
	   color_img[i].header.cf = LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED;

	   color_dpx_obj[i] = lv_img_create(apprecv_bsc->newMsgWinObj,NULL);
	   lv_obj_set_size(color_dpx_obj[i],COLOR_DIS_X1,COLOR_DIS_Y1);
//	   app_recvToningColorRefreshDis1(i);
	   for(y = 0;y<COLOR_DIS_Y1;y++)
	   {
		   for(x = 0; x<COLOR_DIS_X1; x++)
		   {
			   doubletemp = (double)x/COLOR_DIS_X1;
			   tempcolor = *(dpx_colordis + (uint32_t)((doubletemp) * (dpx_color_dislen- 1)+0.5));
			   DPXColor24ToRGB((color_img_map1[i] + (x * 4) + (y) * (COLOR_DIS_X1) * 4),tempcolor);
		   }
	   }
	   lv_img_set_src(color_dpx_obj[i],&color_img[i]);
	   lv_obj_set_pos(color_dpx_obj[i],150,20 + RECVDPX_MRK_Y + 60*i);
	}

	lv_style_copy(&color_dpx_dis_t1[0],&lv_style_plain);//菜单标题的风格
	color_dpx_dis_t1[0].body.main_color = LV_COLOR_SILVER;
	color_dpx_dis_t1[0].body.grad_color = LV_COLOR_SILVER;
	color_dpx_dis_t1[0].text.font = &lv_font_dejavu_30;
	color_dpx_dis_t1[0].text.color = LV_COLOR_RED;

//	i = 1;
//	color_dpx_obj[i] = lv_obj_create(apprecv_bsc->newMsgWinObj,NULL);
//	lv_obj_set_style(color_dpx_obj[i],&color_dpx_dis_t1[0]);
//	lv_obj_set_size(color_dpx_obj[i],COLOR_DIS_X1,COLOR_DIS_Y1);
//	lv_obj_set_pos(color_dpx_obj[i],150,RECVDPX_MRK_Y + 80 + 60*i);
//
//	i = 2;
//	color_dpx_obj[i] = lv_obj_create(apprecv_bsc->newMsgWinObj,NULL);
//	lv_obj_set_style(color_dpx_obj[i],&color_dpx_dis_t1[0]);
//	lv_obj_set_size(color_dpx_obj[i],COLOR_DIS_X1,COLOR_DIS_Y1);
//	lv_obj_set_pos(color_dpx_obj[i],150,RECVDPX_MRK_Y + 80 + 60*i);

	for(i = 0; i < 2;i++)
	{
		dpx_dis_marker_obj[i] = lv_label_create(apprecv_bsc->newMsgWinObj, NULL);
		lv_label_set_style(dpx_dis_marker_obj[i], &color_dpx_dis_t1[0]);
		lv_label_set_text(dpx_dis_marker_obj[i], SYMBOL_MARKER);
		lv_obj_set_pos(dpx_dis_marker_obj[i],160,RECVDPX_MRK_Y + 60*i);
	}
}
static void recvDpxInitDis(void)
{
	exitWinOnly();
	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		return ;
	}
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_style_copy(&dpx_panel_style, &apprecv_bsc->newMsgWinstyle);
    dpx_panel_style.body.opa = LV_OPA_COVER;
    lv_obj_set_style(apprecv_bsc->newMsgWinObj, &dpx_panel_style);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,380, 130);
	lv_obj_align(apprecv_bsc->newMsgWinObj,recv_init_str->app_recv_father_obj,LV_ALIGN_CENTER,4,0);

	appRecv_win_mode_now_dis = 8;
	int i = 0;
	for(i = 0; i < 2; i ++)
	{
		apprecv_bsc->butMsgWinObj[i] = lv_obj_create(apprecv_bsc->newMsgWinObj,NULL);
		lv_obj_set_size(apprecv_bsc->butMsgWinObj[i] ,100, 30);
		lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20,25 + 60*i);
		lv_obj_set_style(apprecv_bsc->butMsgWinObj[i],&apprecv_bsc->notselMsgWinstyle);
		apprecv_bsc->labMsgWinObj[i] = lv_label_create(apprecv_bsc->butMsgWinObj[i],NULL);
	}
//	if(apprecvSaveValue[apprecv_base_chan].dpx_default_color > 6) apprecvSaveValue[apprecv_base_chan].dpx_default_color = 0;
//	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].dpx_default_color],&apprecv_bsc->selMsgWinstyle);
	i = 0;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_maxColor[str_recv.en_lan][APP_RECEIVER_NAME]);i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_minColor[str_recv.en_lan][APP_RECEIVER_NAME]);i++;
//	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_attColor[str_recv.en_lan][APP_RECEIVER_NAME]);i++;
//	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_attNumber[str_recv.en_lan][APP_RECEIVER_NAME]);i++;

	i = 0;
	for(i = 0;i < 2; i ++)
	{
		lv_obj_align(apprecv_bsc->labMsgWinObj[i],apprecv_bsc->butMsgWinObj[i],LV_ALIGN_CENTER,0,0);
	}
	appRecvColorModeDisInit1();
}

void recvReturnDpxMaxMinColorDisWin(void)
{
	recvDpxInitDis();
	recvDpx_Mark_Refresh(recvDpxMaxC,recvDpxMinC,recvDpxAddN,recvDpxAttN);
}


static void appRecvColorModeDisInit2(void)
{
	int i = 0;
//	int x =0,y = 0;
//	lv_color_int_t tempcolor = 0;
//	double doubletemp = 0.0;
//	for(i = 0;i< 2;i++)
//	{
//	   color_img[i].data = color_img_map1[i];
//	   color_img[i].header.w = 200;    /*Image width in pixel count*/
//	   color_img[i].header.h = 10;    /*Image height in pixel count*/
//	   color_img[i].header.always_zero = 0;
//	   color_img[i].data_size = COLOR_DIS_X1 * COLOR_DIS_Y1 * LV_COLOR_SIZE / 8;
//	   color_img[i].header.cf = LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED;
//
//	   color_dpx_obj[i] = lv_img_create(apprecv_bsc->newMsgWinObj,NULL);
//	   lv_obj_set_size(color_dpx_obj[i],COLOR_DIS_X1,COLOR_DIS_Y1);
////	   app_recvToningColorRefreshDis1(i);
//	   for(y = 0;y<COLOR_DIS_Y1;y++)
//	   {
//		   for(x = 0; x<COLOR_DIS_X1; x++)
//		   {
//			   doubletemp = (double)x/COLOR_DIS_X1;
//			   tempcolor = *(dpx_colordis + (uint32_t)((doubletemp) * (dpx_color_dislen- 1)+0.5));
//			   DPXColor24ToRGB((color_img_map1[i] + (x * 4) + (y) * (COLOR_DIS_X1) * 4),tempcolor);
//		   }
//	   }
//	   lv_img_set_src(color_dpx_obj[i],&color_img[i]);
//	   lv_obj_set_pos(color_dpx_obj[i],150,20 + RECVDPX_MRK_Y + 60*i);
//	}

	lv_style_copy(&color_dpx_dis_t1[0],&lv_style_plain);//菜单标题的风格
	color_dpx_dis_t1[0].body.main_color = LV_COLOR_SILVER;
	color_dpx_dis_t1[0].body.grad_color = LV_COLOR_SILVER;
	color_dpx_dis_t1[0].text.font = &lv_font_dejavu_30;
	color_dpx_dis_t1[0].text.color = LV_COLOR_RED;

	i = 0;
	color_dpx_obj[i] = lv_obj_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(color_dpx_obj[i],&color_dpx_dis_t1[0]);
	lv_obj_set_size(color_dpx_obj[i],COLOR_DIS_X1,COLOR_DIS_Y1);
	lv_obj_set_pos(color_dpx_obj[i],150,20 + RECVDPX_MRK_Y + 60*i);

	i = 1;
	color_dpx_obj[i] = lv_obj_create(apprecv_bsc->newMsgWinObj,NULL);
	lv_obj_set_style(color_dpx_obj[i],&color_dpx_dis_t1[0]);
	lv_obj_set_size(color_dpx_obj[i],COLOR_DIS_X1,COLOR_DIS_Y1);
	lv_obj_set_pos(color_dpx_obj[i],150,20 + RECVDPX_MRK_Y + 60*i);
	i=0;
	for(i = 0; i < 2;i++)
	{
		dpx_dis_marker_obj[i] = lv_label_create(apprecv_bsc->newMsgWinObj, NULL);
		lv_label_set_style(dpx_dis_marker_obj[i], &color_dpx_dis_t1[0]);
		lv_label_set_text(dpx_dis_marker_obj[i], SYMBOL_MARKER);
		lv_obj_set_pos(dpx_dis_marker_obj[i],160,RECVDPX_MRK_Y + 60*i);
	}
}
static void recvDpxInitDis1(void)
{
	exitWinOnly();
	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		return ;
	}
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_style_copy(&dpx_panel_style, &apprecv_bsc->newMsgWinstyle);
    dpx_panel_style.body.opa = LV_OPA_COVER;
    lv_obj_set_style(apprecv_bsc->newMsgWinObj, &dpx_panel_style);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,380, 130);
	lv_obj_align(apprecv_bsc->newMsgWinObj,recv_init_str->app_recv_father_obj,LV_ALIGN_CENTER,4,0);

	appRecv_win_mode_now_dis = 12;
	int i = 0;
	for(i = 0; i < 2; i ++)
	{
		apprecv_bsc->butMsgWinObj[i] = lv_obj_create(apprecv_bsc->newMsgWinObj,NULL);
		lv_obj_set_size(apprecv_bsc->butMsgWinObj[i] ,100, 30);
		lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20,25 + 60*i);
		lv_obj_set_style(apprecv_bsc->butMsgWinObj[i],&apprecv_bsc->notselMsgWinstyle);
		apprecv_bsc->labMsgWinObj[i] = lv_label_create(apprecv_bsc->butMsgWinObj[i],NULL);
	}
//	if(apprecvSaveValue[apprecv_base_chan].dpx_default_color > 6) apprecvSaveValue[apprecv_base_chan].dpx_default_color = 0;
//	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].dpx_default_color],&apprecv_bsc->selMsgWinstyle);
	i = 0;
//	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_maxColor[str_recv.en_lan][APP_RECEIVER_NAME]);i++;
//	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_minColor[str_recv.en_lan][APP_RECEIVER_NAME]);i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_attColor[str_recv.en_lan][APP_RECEIVER_NAME]);i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_attNumber[str_recv.en_lan][APP_RECEIVER_NAME]);i++;

	i = 0;
	for(i = 0;i < 2; i ++)
	{
		lv_obj_align(apprecv_bsc->labMsgWinObj[i],apprecv_bsc->butMsgWinObj[i],LV_ALIGN_CENTER,0,0);
	}
	appRecvColorModeDisInit2();
}
void recvReturnDpxAddSunNumWin(void)
{
	recvDpxInitDis1();
	recvDpx_Mark_Refresh1(recvDpxMaxC,recvDpxMinC,recvDpxAddN,recvDpxAttN);
}
/*
 *更新荧光的色卡
 */
static void app_recvDpxToningColorRefresh(uint8_t num,uint8_t type)
{
	switch(num)
	{
		case 0://1:1
			multicolor_defualt(type);
			break;
#ifdef USE_WHITE_COLOR
		case 1:
			multicolor_w_dis_w(type);
			break;
#else
		case 1:
			multicolor_w_dis(type);
			break;
#endif
		case 2:
			MonochromecardInit(type);
			break;
		case 3:
			GraycardwhiteHot(type);break;
		case 4:
			GraycardBlackHot(type);break;
		case 5:
			CoolColor(type);break;
		default:break;
	}
}
#define DPX_COLOR_NUM 6
#define DPX_COLOR_DIS_X  200
#define DPX_COLOR_DIS_Y  10
static uint8_t dpx_color_img_map[DPX_COLOR_NUM][DPX_COLOR_DIS_X * DPX_COLOR_DIS_Y * 4]; //色卡选择的颜色展示
static lv_img_dsc_t dpx_color_img[DPX_COLOR_NUM];
static lv_obj_t * dpx_color_wf_obj[DPX_COLOR_NUM];
static void appRecvDpxColorModeDisInit(void)
{
	int i = 0;
	int x =0,y = 0;
	lv_color_int_t tempcolor = 0;
	float doubletemp = 0.0;
	for(i = 0;i< DPX_COLOR_NUM;i++)
	{
	   dpx_color_img[i].data = dpx_color_img_map[i];
	   dpx_color_img[i].header.w = DPX_COLOR_DIS_X;    /*Image width in pixel count*/
	   dpx_color_img[i].header.h = DPX_COLOR_DIS_Y;    /*Image height in pixel count*/
	   dpx_color_img[i].header.always_zero = 0;
	   dpx_color_img[i].data_size = DPX_COLOR_DIS_X * DPX_COLOR_DIS_Y * LV_COLOR_SIZE / 8;
	   dpx_color_img[i].header.cf = LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED;

	   dpx_color_wf_obj[i] = lv_img_create(apprecv_bsc->newMsgWinObj,NULL);
	   lv_obj_set_size(dpx_color_wf_obj[i],DPX_COLOR_DIS_X,DPX_COLOR_DIS_Y);
	   app_recvDpxToningColorRefresh(i,1);
	   for(y = 0;y<DPX_COLOR_DIS_Y;y++)
	   {
		   for(x = 0; x<DPX_COLOR_DIS_X; x++)
		   {
			   doubletemp = (float)x/DPX_COLOR_DIS_X;
			   tempcolor = *(dpx_colordisSel + (uint32_t)((doubletemp) * (dpx_color_dislenSel - 1)+0.5));
//			   printf_str("c : %d-> %x\n", x, tempcolor);
			   DPXColor24ToRGB((dpx_color_img_map[i] + (x * 4) + (y) * (DPX_COLOR_DIS_X) * 4),tempcolor);
		   }
	   }
	   lv_img_set_src(dpx_color_wf_obj[i],&dpx_color_img[i]);
	   lv_obj_set_pos(dpx_color_wf_obj[i],150,20 + 40*i);
	}
}
static void recvDpxInitDis_other(void)
{
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_style_copy(&dpx_panel_style, &apprecv_bsc->newMsgWinstyle);
    dpx_panel_style.body.opa = LV_OPA_COVER;
    lv_obj_set_style(apprecv_bsc->newMsgWinObj, &dpx_panel_style);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,380, 260);
	lv_obj_align(apprecv_bsc->newMsgWinObj,recv_init_str->app_recv_father_obj,LV_ALIGN_CENTER,4,0);

	appRecv_win_mode_now_dis = 11;
	int i = 0;
	for(i = 0; i < 6; i ++)
	{
		apprecv_bsc->butMsgWinObj[i] = lv_obj_create(apprecv_bsc->newMsgWinObj,NULL);
		lv_obj_set_size(apprecv_bsc->butMsgWinObj[i] ,120, 30);
		lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20,10 + 40*i);
		lv_obj_set_style(apprecv_bsc->butMsgWinObj[i],&apprecv_bsc->notselMsgWinstyle);
		apprecv_bsc->labMsgWinObj[i] = lv_label_create(apprecv_bsc->butMsgWinObj[i],NULL);
	}
	if(apprecvSaveValue[apprecv_base_chan].dpx_default_color > 5) apprecvSaveValue[apprecv_base_chan].dpx_default_color = 0;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].dpx_default_color],&apprecv_bsc->selMsgWinstyle);
	i = 0;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_default[str_recv.en_lan][APP_RECEIVER_NAME]);i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_default_w[str_recv.en_lan][APP_RECEIVER_NAME]);i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_monochrome[str_recv.en_lan][APP_RECEIVER_NAME]);i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_white_hot[str_recv.en_lan][APP_RECEIVER_NAME]);i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_black_hot[str_recv.en_lan][APP_RECEIVER_NAME]);i++;
	lv_label_set_text(apprecv_bsc->labMsgWinObj[i],cp_recv_Cool[str_recv.en_lan][APP_RECEIVER_NAME]);i++;
	i = 0;
	for(i = 0;i < 6; i ++)
	{
		lv_obj_align(apprecv_bsc->labMsgWinObj[i],apprecv_bsc->butMsgWinObj[i],LV_ALIGN_CENTER,0,0);
	}
	appRecvDpxColorModeDisInit();
}

void recvReturnDpxColorSelWin(void)
{
	recvDpxInitDis_other();
}
static void appRecvDpxToningButColor(uint8_t num)
{
	recvReturnButtonColor();
	switch(num)
	{
		case 0://1:1
			recvMainMenu.button1->background_color_index =4;
			break;
		case 1:
			recvMainMenu.button2->background_color_index = 4;
			break;
		case 2:
			recvMainMenu.button3->background_color_index = 4;
			break;
		case 3:
			recvMainMenu.button4->background_color_index = 4;
			break;
		default:break;
	}
}
static void recvToingRefreshCtr(void)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].dpx_default_color],&apprecv_bsc->selMsgWinstyle);
	app_recvDpxToningColorRefresh(apprecvSaveValue[apprecv_base_chan].dpx_default_color,0);
	recvDpx_Param_Refresh(recvDpxMaxC,recvDpxMinC,recvDpxAddN,recvDpxAttN);
	recvdpx_clear(NULL);
}
static int recvtoningwhite(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].dpx_default_color],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].dpx_default_color = 3;
	recvToingRefreshCtr();
	appRecvDpxToningButColor(3);
	return 0;
}
static int recvtoningDefault(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].dpx_default_color],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].dpx_default_color = 0;
	recvToingRefreshCtr();
	appRecvDpxToningButColor(0);
	return 0;
}
static int recvtoningDefault_w(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].dpx_default_color],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].dpx_default_color = 1;
	recvToingRefreshCtr();
	appRecvDpxToningButColor(1);
	return 0;
}
static int recvtoningMono(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].dpx_default_color],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].dpx_default_color = 2;
	recvToingRefreshCtr();
	appRecvDpxToningButColor(2);
	return 0;
}

static int recvDpxMenuToningExit(void * param)
{
	exitWin();
	recvdpx_basic_but_menu2();
	return 0;
}
static int recvDpxMenuToningAdd(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].dpx_default_color],&apprecv_bsc->notselMsgWinstyle);
	if(apprecvSaveValue[apprecv_base_chan].dpx_default_color < 5)
	{
		apprecvSaveValue[apprecv_base_chan].dpx_default_color++;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].dpx_default_color=0;
	}
	recvToingRefreshCtr();
	appRecvDpxToningButColor(apprecvSaveValue[apprecv_base_chan].dpx_default_color);
	return 0;
}
static int recvDpxMenuToningSub(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].dpx_default_color],&apprecv_bsc->notselMsgWinstyle);
	if(apprecvSaveValue[apprecv_base_chan].dpx_default_color > 0)
	{
		apprecvSaveValue[apprecv_base_chan].dpx_default_color--;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].dpx_default_color=5;
	}
	recvToingRefreshCtr();
	appRecvDpxToningButColor(apprecvSaveValue[apprecv_base_chan].dpx_default_color);
	return 0;
}
static void recvDpxCHGColorMenuBut(void)
{
	recvReturnButtonColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvDpxMenuToningExit);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_white_hot[str_recv.en_lan][APP_RECEIVER_NAME],recvtoningwhite);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_default[str_recv.en_lan][APP_RECEIVER_NAME],recvtoningDefault);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_default_w[str_recv.en_lan][APP_RECEIVER_NAME],recvtoningDefault_w);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_monochrome[str_recv.en_lan][APP_RECEIVER_NAME],recvtoningMono);

	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvDpxMenuToningAdd,recvDpxMenuToningAdd,recvDpxMenuToningAdd,recvDpxMenuToningAdd);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvDpxMenuToningSub,recvDpxMenuToningSub,recvDpxMenuToningSub,recvDpxMenuToningSub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvDpxMenuToningExit);

	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvDpxMenuToningSub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,recvDpxMenuToningAdd);
}
static int recvDpx_selColorWinInit(void * param)
{
	exitWin();
	recvDpxInitDis_other();
	recvDpxCHGColorMenuBut();
	appRecvDpxToningButColor(apprecvSaveValue[apprecv_base_chan].dpx_default_color);
	return 0;
}
