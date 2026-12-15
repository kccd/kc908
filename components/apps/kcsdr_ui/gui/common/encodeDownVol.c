#include "encodeDownVol.h"

static encodeDown_t encodeDown;
extern lv_font_t kcfont30_genp;
//创建对象
static void createVolObj(void)
{
	if(encodeDown.EncodeTop_obj == NULL)
	{
		lv_style_copy(&encodeDown.bck_style, &lv_style_plain);
		encodeDown.bck_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
		encodeDown.bck_style.body.grad_color = LV_COLOR_MAKE(0x00, 0x86, 0x8B);
		encodeDown.bck_style.body.main_color = LV_COLOR_MAKE(0x00, 0x86, 0x8B);
		encodeDown.bck_style.text.font = &kcfont30_genp;

		encodeDown.EncodeTop_obj = lv_label_create(lv_scr_act(),NULL);
		lv_obj_set_style(encodeDown.EncodeTop_obj,&encodeDown.bck_style);
		lv_label_set_body_draw(encodeDown.EncodeTop_obj,true);
		lv_obj_set_pos(encodeDown.EncodeTop_obj,40,100);
	}
}
//获取ui处于哪个界面
//static UI_STATUS GetUI_status(void)
//{
//	return CUR_UI_STATUS;
//}

static bool exiting_flag = false;//互斥量
//创建显示，传递的是显示的内容
void encodeDownCrtBck_obj(char * str)
{
	while(exiting_flag == true);//互斥量
	createVolObj();
	snprintf(encodeDown.buf,100,"%s",str);
	if(encodeDown.EncodeTop_obj != NULL)
	lv_label_set_text(encodeDown.EncodeTop_obj,encodeDown.buf);
}
//回收内存
int encode_down_exit(void * param)
{
	if(encodeDown.EncodeTop_obj != NULL)
	{
		exiting_flag = true;//互斥量
		lv_obj_del(encodeDown.EncodeTop_obj);
		encodeDown.EncodeTop_obj = NULL;
		exiting_flag = false;//互斥量
	}
	return 0;
}
//自动回收内存
static uint16_t ClearVolCnt = 0;//状态计数器
void clear_vol_obj(void)
{
    if(ClearVolCnt < 100)//2秒
    {
    	ClearVolCnt++;
    }
    else
    {
    	encode_down_exit(NULL);
    }
}

//自动回收内存
static uint16_t ClearVolStatusCnt = 0;//状态计数器
extern void clear_encode_status(void);
void clear_volStatus_obj(void)
{
    if(ClearVolStatusCnt < 100)//2秒
    {
    	ClearVolStatusCnt++;
    }
    else
    {
    	clear_encode_status();
    }
}
//void clear_volStatus_cnt(void)
//{
//	ClearVolStatusCnt = 0;
//}
//按下波轮，
int encode_down_down(void * param)
{
//	UI_STATUS UI_status = GetUI_status();
//	if(UI_status !=SPECTRUM)
//	{
		ClearVolCnt = 0;//清空状态计数器
		ClearVolStatusCnt = 0;
		recv_encode_down_down(param);
//	}
	return 0;
}
//下波轮加，
int encode_down_add(void * param)
{
	uint8_t encode_index = common_encoder_down_value();//获取步进
//	UI_STATUS UI_status = GetUI_status();
//	if(UI_status !=SPECTRUM)
//	{
		ClearVolCnt = 0;//清空状态计数器
		ClearVolStatusCnt = 0;
		recv_encode_down_add_en(encode_index);
//	}
	return 0;
}
////下波轮减，
int encode_down_sub(void * param)
{
	uint8_t encode_index = common_encoder_down_value();//获取步进
//	UI_STATUS UI_status = GetUI_status();
//	if(UI_status !=SPECTRUM)
//	{
		ClearVolCnt = 0;//清空状态计数器
		ClearVolStatusCnt = 0;
		recv_encode_down_sub_en(encode_index);
//	}
	return 0;
}



