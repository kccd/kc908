#include "app_itfomt_basic.h"
//#include "app_itfomt_num_key.h"
#include "app_itfomt_common.h"
#include "math.h"

extern const uint8_t img_map[];
#define base_img_x 280
#define base_img_y 135
#define base_img_size_x 288
#define base_img_size_y 282
#define base_img_r 122
#define base_zero_x base_img_x+base_img_size_x/2+1
#define base_zero_y base_img_y+base_img_r + 19


itfomt_basic_t * itfomt_basic = NULL;
itfomtSaveValue_t itfomtSaveValue = {
		0,//itfmot_mode
		2000,//		freq_value = 25,
		1,//		freq_step =1,
		0.0,//		level_shift = 0.0,
		0.1,//		level_shift_step = 0.1,
		0.0,//		phase_shift = 0.0,
		0.1,//		phase_shift_step= 0.1,
		20,//		ps_bw = 10,
		1,//		ps_bw_step = 1,
		-40.0,//		ps_gain1 = 0.0,
		10.0,//		ps_gain1_step = 0.1,
		10,//dbDivA
		-40.0,//		ps_gain2 = 0.0,
		10.0,//		ps_gain2_step = 0.1,
		10,//dbDivB
		-40.0,//	triggerLev = -40.0,
		1.0,//		triggerLev_step = 0.1,
		2.0,//AverTimes
		1.0,//AverTimes_step
		0.0,//		level = 0.0,
		0.0,//		phase = 0.0,
		0.0,//		levelA = 0.0,
		0.0,//		levelB = 0.0,
		0,//		graph_mode = 0,
		PORT1,//		base_port
		false,//	triSwi_flag
		true,//bool SwitchLevelShift_flag = true;
		true,//bool SwitchPhaseShift_flag = true;
		true,//phase_dir_enable
		1.0,//ablen
		0.1,//ablen_step

		2000.0,//center_spec
		1.0,//center_step_spec
		0.02,//span_spec
		0.01,//span_step_spec
		-60.0,//RefLevA_spec
		10.0,//RefLevA_step_spec
		10.0,//RefA_scale
		-60.0,//RefLevB_spec
		10.0,//RefLevB_step_spec
		10.0,//RefB_scale
		1.0,//rbw_spec
		1.0,//rbw_step_spec
		-40.0,//TrigA_spec
		10.0,//TrigA_step_spec
		false,//TrigA_flag

		-40.0,//TrigB_spec
		10.0,//TrigB_step_spec
		false,//TrigB_flag
		0.10,//ABlen_spec
		0.01,//ABlen_step_spec
		0,//mrk_delta_ref


		{1,0,0,0},//uint8_t mrk_OnOff_flag[4];
		{400,400,400,400},	//int16_t mrk_x[4];

};
static void itfomt_refresh_value(void *paramter);
static void itfomtSetLevelEnterFun(void );
static void itfomtSetPhaseEnterFun(void );
static void itfomtSetLevTrigEnterFun(void );
//static void itfomtSetAverTimesEnterFun(void);
static void creat_ablen_obj(void);
static void delete_ablen_obj(void);
static void itfomtPortSet(uint8_t style);

//static bool SwitchShift_flags = true;
#define lev1_base_barx 580
#define lev1_base_bary 407
static void itfomt_crt_bar1(void)
{

	int value = 0;
	int base_barx = lev1_base_barx;
	int base_bary = lev1_base_bary;
	itfomt_basic->itfomtlevel1_bar=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建频率标题背景
	lv_obj_set_size(itfomt_basic->itfomtlevel1_bar, 30, 207 - value);
	lv_obj_set_pos(itfomt_basic->itfomtlevel1_bar,base_barx,base_bary + value);
	lv_obj_set_style(itfomt_basic->itfomtlevel1_bar, &itfomt_basic->itfomtFreqObjOutStyle);
}
#define lev2_base_barx 750
#define lev2_base_bary 407
static void itfomt_crt_bar2(void)
{
	int value = 0;
	int base_barx = lev2_base_barx;
	int base_bary = lev2_base_bary;
	itfomt_basic->itfomtlevel2_bar=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建频率标题背景
	lv_obj_set_size(itfomt_basic->itfomtlevel2_bar, 30, 207 - value);
	lv_obj_set_pos(itfomt_basic->itfomtlevel2_bar,base_barx,base_bary + value);
	lv_obj_set_style(itfomt_basic->itfomtlevel2_bar, &itfomt_basic->itfomtFreqObjOutStyle);
}

static void itfomtSetBarValue(float value,uint8_t chan)
{
	float val = value;
	if(val > itfomt_basic->scaleMax[chan])
	{
		val = itfomt_basic->scaleMax[chan];
	}
	else if(val < itfomt_basic->scaleMin[chan])
	{
		val = itfomt_basic->scaleMin[chan];
	}
	float dif = itfomt_basic->scaleMax[chan] - itfomt_basic->scaleMin[chan];
	uint8_t dif_unit = (uint8_t)((val - itfomt_basic->scaleMin[chan]) * 207 / dif);

	if(chan == 0)
	{
		lv_obj_set_size(itfomt_basic->itfomtlevel1_bar, 30, dif_unit+1);
//		lv_obj_set_style(itfomt_basic->itfomtlevel1_bar, &itfomt_basic->itfomtFreqObjOutStyle);
		lv_obj_set_pos(itfomt_basic->itfomtlevel1_bar,lev1_base_barx,lev1_base_bary - dif_unit);
	}
	else
	{
		lv_obj_set_size(itfomt_basic->itfomtlevel2_bar, 30, dif_unit+1);
//		lv_obj_set_style(itfomt_basic->itfomtlevel2_bar, &itfomt_basic->itfomtFreqObjOutStyle);
		lv_obj_set_pos(itfomt_basic->itfomtlevel2_bar,lev2_base_barx,lev2_base_bary - dif_unit);
	}

}

static lv_point_t phase_line_points[5] = {{base_zero_x,base_zero_y},
								   {base_zero_x,base_zero_y},
								   {base_zero_x,base_zero_y},
								   {base_zero_x,base_zero_y},
								   {base_zero_x,base_zero_y},};
static lv_point_t phase_line_points1[5] = {{base_zero_x,base_zero_y},
								   {base_zero_x,base_zero_y},
								   {base_zero_x,base_zero_y},
								   {base_zero_x,base_zero_y},
								   {base_zero_x,base_zero_y},};
static void dis_pic(void)
{
	itfomt_basic->img_style.header.w = base_img_size_x,			/*Image width in pixel count*/
	itfomt_basic->img_style.header.h = base_img_size_y,			/*Image height in pixel count*/

	itfomt_basic->img_style.data = img_map;	/*Pointer the array of image pixels.*/
	itfomt_basic->img_style.header.always_zero = 0;
	itfomt_basic->img_style.data_size = base_img_size_x * base_img_size_y * LV_COLOR_SIZE / 8;
	itfomt_basic->img_style.header.cf = LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED;

	itfomt_basic->img_sym = lv_img_create(itfomt_init_str->app_itfomt_father_obj,NULL);
	lv_img_set_src(itfomt_basic->img_sym,&itfomt_basic->img_style);
	lv_obj_set_pos(itfomt_basic->img_sym,base_img_x,base_img_y);
	lv_obj_set_size(itfomt_basic->img_sym,base_img_size_x,base_img_size_y);
}

static void creat_drawing_phase(void)
{
	itfomt_basic->itfomtphase_line = lv_line_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建
	lv_line_set_style(itfomt_basic->itfomtphase_line , &itfomt_basic->itfomtObjBckNumStyle);
}


static void delete_drawing_phase(void)
{
	lv_obj_del(itfomt_basic->itfomtphase_line);
}

/*drawing_phase_spec 根据相位画箭头
 *phase ,当前的相位偏差，
 *line_obj，当前的对象，
 *style 选择风格，是显示相位还是显示方向，显示方向的话，方向刚好取反，0-》正常相位。1-》去反，
 */
static void drawing_phase1(float phase,lv_obj_t * line_obj ,uint8_t style)
{
	if(phase > 360  || phase < -360)
	{
		phase = -90;
	}
//	printf_str("Phase = %f \n",phase);
	float new_phase = phase;
	if(style == 1)
	{
		new_phase = -phase;
	}
	uint16_t x0 = base_zero_x,x1 = base_zero_x;
	uint16_t y0 = base_zero_y,y1 = base_zero_y;

	uint16_t x2 = base_zero_x,x3 = base_zero_x;
	uint16_t y2 = base_zero_y,y3 = base_zero_y;
	uint16_t r = base_img_r,r1 = base_img_r - 7;
	x1 = (uint16_t)(x0 + r * cos(new_phase * 3.14159265 /180));
	y1 = (uint16_t)(y0 + r * sin(new_phase * 3.14159265 /180));

	x2 = (uint16_t)(x0 + r1 * cos((new_phase+6) * 3.14159265 /180));
	y2 = (uint16_t)(y0 + r1 * sin((new_phase+6) * 3.14159265 /180));

	x3 = (uint16_t)(x0 + r1 * cos((new_phase-6) * 3.14159265 /180));
	y3 = (uint16_t)(y0 + r1 * sin((new_phase-6) * 3.14159265 /180));
	if(style == 0)
	{
		phase_line_points[0].x = x0;phase_line_points[0].y = y0;
		phase_line_points[1].x = x1;phase_line_points[1].y = y1;
		phase_line_points[2].x = x2;phase_line_points[2].y = y2;
		phase_line_points[3].x = x1;phase_line_points[3].y = y1;
		phase_line_points[4].x = x3;phase_line_points[4].y = y3;
		lv_line_set_points(line_obj , phase_line_points, 5);
	}
	else
	{
		phase_line_points1[0].x = x0;phase_line_points1[0].y = y0;
		phase_line_points1[1].x = x1;phase_line_points1[1].y = y1;
		phase_line_points1[2].x = x2;phase_line_points1[2].y = y2;
		phase_line_points1[3].x = x1;phase_line_points1[3].y = y1;
		phase_line_points1[4].x = x3;phase_line_points1[4].y = y3;
		lv_line_set_points(line_obj , phase_line_points1, 5);
	}


}
static void drawing_phase(float phase)
{
	float new_phase = phase - 90;
	drawing_phase1(new_phase,itfomt_basic->itfomtphase_line,0);
}

static void creat_drawing_dir(void)
{
	itfomt_basic->itfomtdir_line1 = lv_line_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建
	lv_line_set_style(itfomt_basic->itfomtdir_line1 , &itfomt_basic->itfomtFreqObjOutStyle);

	itfomt_basic->itfomtdir_line2 = lv_line_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建
	lv_line_set_style(itfomt_basic->itfomtdir_line2 , &itfomt_basic->itfomtFreqObjOutStyle);
}
static void delete_drawing_dir(void)
{
	lv_obj_del(itfomt_basic->itfomtdir_line1);
	lv_obj_del(itfomt_basic->itfomtdir_line2);
}

static void drawing_dir(double freq,float diff_phase,uint8_t base_port,float ablen)
{
	bool sign = true;//这里根据相位的符号判断指向的方向
	if(diff_phase >= 0)
	{
		if(base_port == 1)//1-2 A-B
		sign = true;
		else//2-1
		sign = false;
	}
	else
	{
		if(base_port == 1)//1-2
		sign = false;
		else//2-1
		sign = true;
	}
	double temp = abs(diff_phase) / freq / ablen  * 83.333333;//
	if(temp >= 0.999999999)
	{
//		printf_str("temp = %f -->\n",temp);
		temp = 0.999999999;
	}
	float phase = asin(temp) * 57.29577951;// 3.1415926 * 180;
	if(phase > 180 || phase < -180)
	{
		phase = 180;
//		printf_str("phase Error !!!!!!!!!!!!!!!!!!!\n");
	}
	float new_phase = 0.0;
	if(sign == true)
	{
		new_phase = phase - 90;//这里需要减去90度作为相交偏移
	}
	else
	{
		new_phase = -phase - 90;
	}
	drawing_phase1(new_phase,itfomt_basic->itfomtdir_line1,0);
	drawing_phase1(new_phase,itfomt_basic->itfomtdir_line2,1);
}
void itfomtGraphicBuColorRefresh(void)
{

	if(itfomtSaveValue.graph_mode == 0)
	{
		itfomtMainMenu.button1->background_color_index = 4;
		itfomtMainMenu.button2->background_color_index = 0;
	}
	else if(itfomtSaveValue.graph_mode == 1)
	{
		itfomtMainMenu.button1->background_color_index = 0;
		itfomtMainMenu.button2->background_color_index = 4;
	}
}
int  menuPhase_init(void * param)
{
	if(itfomtSaveValue.graph_mode == 1)
	{
		delete_drawing_dir();
		creat_drawing_phase();
		itfomtSaveValue.graph_mode = 0;
		delete_ablen_obj();
		itfomt_delete_list(itfomt_ablen,param);
		itfomtGraphicBuColorRefresh();
	}
	return 0;
}
extern void itfomtReturnButtonColor(void);
int  menudir_init(void * param)
{
	if(itfomtSaveValue.graph_mode == 0)
	{
		creat_drawing_dir();
		delete_drawing_phase();
		itfomtSaveValue.graph_mode = 1;
		creat_ablen_obj();
		itfomtSaveValue.phase_dir_enable = false;
		itfomt_add_list(itfomt_AverTimes,itfomt_basic->itfomtablenObjBck,itfomt_basic->itfomtablenObjBcklab,
				itfomt_basic->itfomtablenObjBcknum,itfomt_basic->itfomtablenObjnum,
				&itfomt_basic->itfomtObjBckNumStyle1,
				itfomt_ablen,
				NULL,
				itfomtablenDgtKeyInit,
				param);
		itfomtFind(itfomt_ablen,param);
		itfomtReturnButtonColor();
	}
return 0;
}


#define base_scalex 665
#define base_scaley 200

#define xl_offset (35 + 20)
#define xr_offset (64 + 20)

#define dbdiv_len 23
static lv_point_t scale_line_points[] = {
		{base_scalex - xl_offset, base_scaley}, {base_scalex + xr_offset, base_scaley}, {base_scalex+15, base_scaley}, {base_scalex+15, base_scaley+dbdiv_len},
		{base_scalex - xl_offset, base_scaley+dbdiv_len}, {base_scalex + xr_offset, base_scaley+dbdiv_len}, {base_scalex+15, base_scaley+dbdiv_len}, {base_scalex+15, base_scaley+dbdiv_len*2},
		{base_scalex - xl_offset, base_scaley+dbdiv_len*2}, {base_scalex + xr_offset, base_scaley+dbdiv_len*2}, {base_scalex+15, base_scaley+dbdiv_len*2}, {base_scalex+15, base_scaley+dbdiv_len*3},
		{base_scalex - xl_offset, base_scaley+dbdiv_len*3}, {base_scalex + xr_offset, base_scaley+dbdiv_len*3}, {base_scalex+15, base_scaley+dbdiv_len*3}, {base_scalex+15, base_scaley+dbdiv_len*4},
		{base_scalex - xl_offset, base_scaley+dbdiv_len*4}, {base_scalex + xr_offset, base_scaley+dbdiv_len*4}, {base_scalex+15, base_scaley+dbdiv_len*4}, {base_scalex+15, base_scaley+dbdiv_len*5},
		{base_scalex - xl_offset, base_scaley+dbdiv_len*5}, {base_scalex + xr_offset, base_scaley+dbdiv_len*5}, {base_scalex+15, base_scaley+dbdiv_len*5}, {base_scalex+15, base_scaley+dbdiv_len*6},
		{base_scalex - xl_offset, base_scaley+dbdiv_len*6}, {base_scalex + xr_offset, base_scaley+dbdiv_len*6}, {base_scalex+15, base_scaley+dbdiv_len*6}, {base_scalex+15, base_scaley+dbdiv_len*7},
		{base_scalex - xl_offset, base_scaley+dbdiv_len*7}, {base_scalex + xr_offset, base_scaley+dbdiv_len*7}, {base_scalex+15, base_scaley+dbdiv_len*7}, {base_scalex+15, base_scaley+dbdiv_len*8},
		{base_scalex - xl_offset, base_scaley+dbdiv_len*8}, {base_scalex + xr_offset, base_scaley+dbdiv_len*8}, {base_scalex+15, base_scaley+dbdiv_len*8}, {base_scalex+15, base_scaley+dbdiv_len*9},
		{base_scalex - xl_offset, base_scaley+dbdiv_len*9}, {base_scalex + xr_offset, base_scaley+dbdiv_len*9}, {base_scalex+15, base_scaley+dbdiv_len*9}
};
static void itfomt_initScaleLine(void)
{
	lv_style_copy(&itfomt_basic->itfomtScaleLineStyle, &lv_style_plain);//当前标题背景
	itfomt_basic->itfomtScaleLineStyle.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	itfomt_basic->itfomtScaleLineStyle.line.color = LV_COLOR_MAKE(0xA5, 0xA5, 0xA5);
	itfomt_basic->itfomtScaleLineStyle.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	itfomt_basic->itfomtScaleLineStyle.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	itfomt_basic->itfomtScaleLineStyle.text.font = &kcfont16_genp;

	itfomt_basic->itfomtscale_line = lv_line_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建
	lv_line_set_style(itfomt_basic->itfomtscale_line , &itfomt_basic->itfomtScaleLineStyle);
	lv_line_set_points(itfomt_basic->itfomtscale_line , scale_line_points, 39);
}

static void itfomtInitScale(float refA,float refB,uint8_t dbdivA,uint8_t dbdivB)
{
	int i = 0;
	char buf[10];
	itfomt_initScaleLine();
	for(i = 0; i < 10;i ++)
	{
		itfomt_basic->itfomtScaleBck[0][i] = lv_obj_create(itfomt_init_str->app_itfomt_father_obj,NULL);
		lv_obj_set_size(itfomt_basic->itfomtScaleBck[0][i], 57, 15);
		lv_obj_set_pos(itfomt_basic->itfomtScaleBck[0][i],base_scalex-52,base_scaley-7 + i * 23);
		lv_obj_set_style(itfomt_basic->itfomtScaleBck[0][i],&itfomt_basic->itfomtScaleLineStyle);

		itfomt_basic->itfomtScale[0][i] = lv_label_create(itfomt_basic->itfomtScaleBck[0][i],NULL);//创建模式
		lv_obj_set_style(itfomt_basic->itfomtScale[0][i],&itfomt_basic->itfomtScaleLineStyle);
		snprintf(buf,10,"%.1f",refA - i * dbdivA);
		lv_label_set_text(itfomt_basic->itfomtScale[0][i],buf);
//		lv_obj_align(itfomt_basic->itfomtScale[0][i],itfomt_basic->itfomtScaleBck[0][i],LV_ALIGN_IN_RIGHT_MID,0,0);
		lv_obj_align(itfomt_basic->itfomtScale[0][i],itfomt_basic->itfomtScaleBck[0][i],LV_ALIGN_CENTER,0,0);

		itfomt_basic->itfomtScaleBck[1][i] = lv_obj_create(itfomt_init_str->app_itfomt_father_obj,NULL);
		lv_obj_set_size(itfomt_basic->itfomtScaleBck[1][i], 55, 15);
		lv_obj_set_pos(itfomt_basic->itfomtScaleBck[1][i],base_scalex+27,base_scaley-7 + i * 23);
		lv_obj_set_style(itfomt_basic->itfomtScaleBck[1][i],&itfomt_basic->itfomtScaleLineStyle);

		itfomt_basic->itfomtScale[1][i] = lv_label_create(itfomt_basic->itfomtScaleBck[1][i],NULL);//创建模式
		lv_obj_set_style(itfomt_basic->itfomtScale[1][i],&itfomt_basic->itfomtScaleLineStyle);
		snprintf(buf,10,"%.1f",refB - i * dbdivB);
		lv_label_set_text(itfomt_basic->itfomtScale[1][i],buf);
//		lv_obj_align(itfomt_basic->itfomtScale[1][i],itfomt_basic->itfomtScaleBck[1][i],LV_ALIGN_IN_LEFT_MID,1,0);
		lv_obj_align(itfomt_basic->itfomtScale[1][i],itfomt_basic->itfomtScaleBck[1][i],LV_ALIGN_CENTER,0,0);
	}
	itfomt_basic->scaleMax[0] = refA;
	itfomt_basic->scaleMax[1] = refB;
	itfomt_basic->scaleMin[0] = refA - dbdivA * 9;
	itfomt_basic->scaleMin[1] = refB - dbdivB * 9;
}

void refreshScaleLine(float refA,float refB,uint8_t dbdivA,uint8_t dbdivB)
{
	int i = 0;
	char buf[10];
	for(i = 0; i < 10;i++)
	{
		snprintf(buf,10,"%.1f",refA - i * dbdivA);
		lv_label_set_text(itfomt_basic->itfomtScale[0][i],buf);
		lv_obj_align(itfomt_basic->itfomtScale[0][i],itfomt_basic->itfomtScaleBck[0][i],LV_ALIGN_CENTER,0,0);
		snprintf(buf,10,"%.1f",refB - i * dbdivB);
		lv_label_set_text(itfomt_basic->itfomtScale[1][i],buf);
		lv_obj_align(itfomt_basic->itfomtScale[1][i],itfomt_basic->itfomtScaleBck[1][i],LV_ALIGN_CENTER,0,0);
	}
	itfomt_basic->scaleMax[0] = refA;
	itfomt_basic->scaleMax[1] = refB;
	itfomt_basic->scaleMin[0] = refA - dbdivA * 9;
	itfomt_basic->scaleMin[1] = refB - dbdivB * 9;
}
static void creat_ablen_obj(void)
{
	#define base_ablen_pos_x 15
	#define base_ablen_pos_y itfomt_basic->last_y_pos
	itfomt_basic->last_y_pos = itfomt_basic->last_y_pos + 30;//add=30
	itfomt_basic->itfomtablenObjBck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建ablen背景
	lv_obj_set_size(itfomt_basic->itfomtablenObjBck, 120, 28);
	lv_obj_set_pos(itfomt_basic->itfomtablenObjBck,base_ablen_pos_x,base_ablen_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtablenObjBck, &itfomt_basic->itfomtObjBckTopStyle);

	itfomt_basic->itfomtablenObjBcklab = lv_label_create(itfomt_basic->itfomtablenObjBck,NULL);//创建ablen文本
	lv_obj_set_style(itfomt_basic->itfomtablenObjBcklab,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtablenObjBcklab,itfomt_lang_ablen[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_obj_align(itfomt_basic->itfomtablenObjBcklab,itfomt_basic->itfomtablenObjBck,LV_ALIGN_IN_LEFT_MID,3,0);


	itfomt_basic->itfomtablenObjBcknum=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建ablen背景
	lv_obj_set_size(itfomt_basic->itfomtablenObjBcknum, 80, 28);
	lv_obj_set_pos(itfomt_basic->itfomtablenObjBcknum,base_ablen_pos_x+130,base_ablen_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtablenObjBcknum, &itfomt_basic->itfomtObjBckNumStyle1);

	itfomt_basic->itfomtablenObjnum = lv_label_create(itfomt_basic->itfomtablenObjBcknum,NULL);//创建ablen
	lv_obj_set_pos(itfomt_basic->itfomtablenObjnum,5,0);
	lv_obj_set_style(itfomt_basic->itfomtablenObjnum,&itfomt_basic->itfomtObjBckNumStyle1);
	snprintf(itfomt_basic->basic_buf,100,"% 4.2f",itfomtSaveValue.ablen);
	lv_label_set_text(itfomt_basic->itfomtablenObjnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtablenObjnum,itfomt_basic->itfomtablenObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);

	itfomt_basic->itfomtablenObjunit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建ablen的单位
	lv_obj_set_pos(itfomt_basic->itfomtablenObjunit,base_ablen_pos_x+214,base_ablen_pos_y+4);
	lv_obj_set_style(itfomt_basic->itfomtablenObjunit,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtablenObjunit,"cm");
}


static void delete_ablen_obj(void)
{
	itfomt_basic->last_y_pos = itfomt_basic->last_y_pos - 30;//add=srcSwitchPort30
	lv_obj_del(itfomt_basic->itfomtablenObjunit);
}

void itfomt_basic_init(void)
{
	if(itfomt_basic == NULL)
	{
		itfomt_basic = (itfomt_basic_t *)malloc(sizeof(itfomt_basic_t));
		memset(itfomt_basic, 0, sizeof(itfomt_basic_t));
	}

	itfomt_basic->scaleMax[0] = itfomtSaveValue.ps_gain1;
	itfomt_basic->scaleMax[1] = itfomtSaveValue.ps_gain2;
	itfomt_basic->scaleMin[0] = itfomtSaveValue.ps_gain1 - itfomtSaveValue.dbDivA * 10;
	itfomt_basic->scaleMin[1] = itfomtSaveValue.ps_gain2 - itfomtSaveValue.dbDivB * 10;
	itfomt_basic->enableManualEnterMenu = false;
//	if(com_dgt_key == NULL)
//	com_dgt_key = (com_dgt_key_t*)malloc(sizeof(com_dgt_key_t));
//	memset(com_dgt_key, 0, sizeof(com_dgt_key_t));

	if(pubNumKey == NULL)
	{
		pubNumKey = (PubNumkey_t*)realloc(pubNumKey,sizeof(PubNumkey_t));
		memset(pubNumKey,0,sizeof(PubNumkey_t));
	}

	itfomtEnter_flagFalse();

	lv_style_copy(&itfomt_basic->itfomtNowObjBckTopStyle, &lv_style_plain);//当前标题背景
	itfomt_basic->itfomtNowObjBckTopStyle.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	itfomt_basic->itfomtNowObjBckTopStyle.body.grad_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	itfomt_basic->itfomtNowObjBckTopStyle.body.main_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);

	lv_style_copy(&itfomt_basic->itfomtObjBckTopStyle, &lv_style_plain);//非当前标题背景
	itfomt_basic->itfomtObjBckTopStyle.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
//	itfomt_basic->itfomtObjBckTopStyle.body.grad_color = LV_COLOR_MAKE(0x20, 0xB2, 0xAA);
//	itfomt_basic->itfomtObjBckTopStyle.body.main_color = LV_COLOR_MAKE(0x20, 0xB2, 0xAA);
	itfomt_basic->itfomtObjBckTopStyle.body.grad_color = LV_COLOR_TEAL;
	itfomt_basic->itfomtObjBckTopStyle.body.main_color = LV_COLOR_TEAL;
	itfomt_basic->itfomtObjBckTopStyle.line.color = LV_COLOR_TEAL;

	lv_style_copy(&itfomt_basic->itfomtFreqObjBckStyle, &lv_style_plain);//背景字体专用
	itfomt_basic->itfomtFreqObjBckStyle.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);//白色
	itfomt_basic->itfomtFreqObjBckStyle.text.font = &kcfont40_genp;
	itfomt_basic->itfomtFreqObjBckStyle.line.color = LV_COLOR_MAKE(0xff, 0xff, 0xff);
	itfomt_basic->itfomtFreqObjBckStyle.body.grad_color = LV_COLOR_MAKE(0x3F, 0x3F, 0x3F);
	itfomt_basic->itfomtFreqObjBckStyle.body.main_color = LV_COLOR_MAKE(0x3F, 0x3F, 0x3F);

	lv_style_copy(&itfomt_basic->itfomtFreqObjOutStyle, &lv_style_plain);//端口字体专用
	itfomt_basic->itfomtFreqObjOutStyle.text.color = LV_COLOR_MAKE(0xEE, 0xEE, 0x00);//黄色
	itfomt_basic->itfomtFreqObjOutStyle.line.color = LV_COLOR_MAKE(0xEE, 0xEE, 0x00);
	itfomt_basic->itfomtFreqObjOutStyle.body.grad_color = LV_COLOR_WHITE;
	itfomt_basic->itfomtFreqObjOutStyle.body.main_color = LV_COLOR_WHITE;

	lv_style_copy(&itfomt_basic->itfomtObjBckNumStyle, &lv_style_plain);//频率显示部分的位置
	itfomt_basic->itfomtObjBckNumStyle.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	itfomt_basic->itfomtObjBckNumStyle.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	itfomt_basic->itfomtObjBckNumStyle.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	itfomt_basic->itfomtObjBckNumStyle.line.color = LV_COLOR_CYAN;
	itfomt_basic->itfomtObjBckNumStyle.text.font = &kcfont40_genp;

	lv_style_copy(&itfomt_basic->itfomtObjBckNumStyleN, &lv_style_plain);//频率显示部分的位置 颜色取反
	itfomt_basic->itfomtObjBckNumStyleN.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	itfomt_basic->itfomtObjBckNumStyleN.body.grad_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	itfomt_basic->itfomtObjBckNumStyleN.body.main_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	itfomt_basic->itfomtObjBckNumStyleN.text.font = &kcfont40_genp;

	lv_style_copy(&itfomt_basic->itfomtObjBckNumStyle1, &lv_style_plain);//频率显示部分的位置
	itfomt_basic->itfomtObjBckNumStyle1.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	itfomt_basic->itfomtObjBckNumStyle1.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	itfomt_basic->itfomtObjBckNumStyle1.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
//	itfomt_basic->itfomtObjBckNumStyle.text.font = &kcfont40_genp;

	lv_style_copy(&itfomt_basic->itfomtObjBckNumStyleN1, &lv_style_plain);//频率显示部分的位置 颜色取反
	itfomt_basic->itfomtObjBckNumStyleN1.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	itfomt_basic->itfomtObjBckNumStyleN1.body.grad_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	itfomt_basic->itfomtObjBckNumStyleN1.body.main_color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
//	itfomt_basic->itfomtObjBckNumStyleN.text.font = &kcfont40_genp;

	/******************************************/
	#define base_freq_pos_x   15
	#define base_freq_pos_y   20
	itfomt_basic->itfomtFreqObjBckTop=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建频率标题背景
	lv_obj_set_size(itfomt_basic->itfomtFreqObjBckTop, 120, 28);
	lv_obj_set_pos(itfomt_basic->itfomtFreqObjBckTop,base_freq_pos_x,base_freq_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtFreqObjBckTop, &itfomt_basic->itfomtNowObjBckTopStyle);

	itfomt_basic->itfomtFreqObjBckToplab = lv_label_create(itfomt_basic->itfomtFreqObjBckTop,NULL);//创建频率标题
	lv_obj_set_style(itfomt_basic->itfomtFreqObjBckToplab,&itfomt_basic->itfomtNowObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtFreqObjBckToplab,itfomt_lang_frequency[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);

	lv_obj_align(itfomt_basic->itfomtFreqObjBckToplab,itfomt_basic->itfomtFreqObjBckTop,LV_ALIGN_IN_LEFT_MID,3,0);

	itfomt_basic->itfomtFreqObjBckTopSym = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建频率的单位
	lv_obj_set_pos(itfomt_basic->itfomtFreqObjBckTopSym,base_freq_pos_x+240,base_freq_pos_y-5);
	lv_obj_set_style(itfomt_basic->itfomtFreqObjBckTopSym,&itfomt_basic->itfomtFreqObjBckStyle);
	lv_label_set_text(itfomt_basic->itfomtFreqObjBckTopSym,"MHz");

	itfomt_basic->itfomtFreqObjBck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建频率数字端背景
	lv_obj_set_size(itfomt_basic->itfomtFreqObjBck, 300, 40);
	lv_obj_set_pos(itfomt_basic->itfomtFreqObjBck,base_freq_pos_x,base_freq_pos_y+40);
	lv_obj_set_style(itfomt_basic->itfomtFreqObjBck, &itfomt_basic->itfomtObjBckNumStyle);

	itfomt_basic->itfomtFreqObjNum = lv_label_create(itfomt_basic->itfomtFreqObjBck,NULL);//创建频率数字
	lv_obj_set_style(itfomt_basic->itfomtFreqObjNum,&itfomt_basic->itfomtObjBckNumStyle);
	snprintf(itfomt_basic->basic_buf,100,"%5.7f",itfomtSaveValue.freq_value);
	lv_label_set_text(itfomt_basic->itfomtFreqObjNum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtFreqObjNum,itfomt_basic->itfomtFreqObjBck,LV_ALIGN_IN_RIGHT_MID,-2,2);

	static lv_point_t line_points2[] = {{base_freq_pos_x+210+6, base_freq_pos_y+82}, {base_freq_pos_x+210+6, base_freq_pos_y+90}};
	itfomt_basic->itfomtunitline2 = lv_line_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建标签单位kHz 的定标线
	lv_line_set_style(itfomt_basic->itfomtunitline2 , &itfomt_basic->itfomtFreqObjBckStyle);
	lv_line_set_points(itfomt_basic->itfomtunitline2 , line_points2, 2);     /*Set the points*/

	itfomt_basic->itfomtunitkhz = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建标签单位KHz
	lv_obj_set_pos(itfomt_basic->itfomtunitkhz,base_freq_pos_x+205+6,base_freq_pos_y+95);
	lv_obj_set_style(itfomt_basic->itfomtunitkhz,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtunitkhz,"kHz");

	static lv_point_t line_points1[] = {{base_freq_pos_x+270+6, base_freq_pos_y+82}, {base_freq_pos_x+270+6, base_freq_pos_y+90}};
	itfomt_basic->itfomtunitline1 = lv_line_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建标签单位Hz 的定标线
	lv_line_set_style(itfomt_basic->itfomtunitline1 , &itfomt_basic->itfomtFreqObjBckStyle);
	lv_line_set_points(itfomt_basic->itfomtunitline1 , line_points1, 2);     /*Set the points*/

	itfomt_basic->itfomtunithz = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建标签单位Hz
	lv_obj_set_pos(itfomt_basic->itfomtunithz,base_freq_pos_x+265+6,base_freq_pos_y+95);
	lv_obj_set_style(itfomt_basic->itfomtunithz,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtunithz,"Hz");

	/******************************************/
	#define base_levelCpst_pos_x 330
	#define base_levelCpst_pos_y 20
	itfomt_basic->itfomtAmpCpstObjBck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建幅度补偿背景
	lv_obj_set_size(itfomt_basic->itfomtAmpCpstObjBck, 127, 28);
	lv_obj_set_pos(itfomt_basic->itfomtAmpCpstObjBck,base_levelCpst_pos_x,base_levelCpst_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtAmpCpstObjBck, &itfomt_basic->itfomtObjBckTopStyle);

	itfomt_basic->itfomtAmpCpstObjBcklab = lv_label_create(itfomt_basic->itfomtAmpCpstObjBck,NULL);//创建幅度补偿文本
	lv_obj_set_style(itfomt_basic->itfomtAmpCpstObjBcklab,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtAmpCpstObjBcklab,itfomt_lang_ampCpst[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_obj_align(itfomt_basic->itfomtAmpCpstObjBcklab,itfomt_basic->itfomtAmpCpstObjBck,LV_ALIGN_CENTER,0,0);
//
	itfomt_basic->itfomtAmpCpstObjBcknum=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建幅度补偿背景
	lv_obj_set_size(itfomt_basic->itfomtAmpCpstObjBcknum, 80, 28);
	lv_obj_set_pos(itfomt_basic->itfomtAmpCpstObjBcknum,base_levelCpst_pos_x+130,base_levelCpst_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtAmpCpstObjBcknum, &itfomt_basic->itfomtObjBckNumStyle1);

	itfomt_basic->itfomtAmpCpstObjnum = lv_label_create(itfomt_basic->itfomtAmpCpstObjBcknum,NULL);//创建幅度补偿
//	lv_obj_set_pos(itfomt_basic->itfomtAmpCpstObjnum,5,0);
	lv_obj_set_style(itfomt_basic->itfomtAmpCpstObjnum,&itfomt_basic->itfomtObjBckNumStyle1);
	snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.level_shift);
	lv_label_set_text(itfomt_basic->itfomtAmpCpstObjnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtAmpCpstObjnum,itfomt_basic->itfomtAmpCpstObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);

	itfomt_basic->itfomtAmpCpstObjunit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建幅度补偿的单位
	lv_obj_set_pos(itfomt_basic->itfomtAmpCpstObjunit,base_levelCpst_pos_x+214,base_levelCpst_pos_y+4);
	lv_obj_set_style(itfomt_basic->itfomtAmpCpstObjunit,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtAmpCpstObjunit,"dB");
	/******************************************/
	#define base_phaseCpst_pos_x 570
	#define base_phaseCpst_pos_y 20
	itfomt_basic->itfomtPhaseCpstObjBck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建相位补偿背景
	lv_obj_set_size(itfomt_basic->itfomtPhaseCpstObjBck, 127, 28);
	lv_obj_set_pos(itfomt_basic->itfomtPhaseCpstObjBck,base_phaseCpst_pos_x,base_phaseCpst_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtPhaseCpstObjBck, &itfomt_basic->itfomtObjBckTopStyle);

	itfomt_basic->itfomtPhaseCpstObjBcklab = lv_label_create(itfomt_basic->itfomtPhaseCpstObjBck,NULL);//创建相位补偿文本
	lv_obj_set_style(itfomt_basic->itfomtPhaseCpstObjBcklab,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtPhaseCpstObjBcklab,itfomt_lang_phaseCpst[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_obj_align(itfomt_basic->itfomtPhaseCpstObjBcklab,itfomt_basic->itfomtPhaseCpstObjBck,LV_ALIGN_CENTER,0,0);


	itfomt_basic->itfomtPhaseCpstObjBcknum=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建相位补偿背景
	lv_obj_set_size(itfomt_basic->itfomtPhaseCpstObjBcknum, 80, 28);
	lv_obj_set_pos(itfomt_basic->itfomtPhaseCpstObjBcknum,base_phaseCpst_pos_x+130,base_phaseCpst_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtPhaseCpstObjBcknum, &itfomt_basic->itfomtObjBckNumStyle1);

	itfomt_basic->itfomtPhaseCpstObjnum = lv_label_create(itfomt_basic->itfomtPhaseCpstObjBcknum,NULL);//创建相位补偿
//	lv_obj_set_pos(itfomt_basic->itfomtPhaseCpstObjnum,5,0);
	lv_obj_set_style(itfomt_basic->itfomtPhaseCpstObjnum,&itfomt_basic->itfomtObjBckNumStyle1);
	snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.phase_shift);
	lv_label_set_text(itfomt_basic->itfomtPhaseCpstObjnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtPhaseCpstObjnum,itfomt_basic->itfomtPhaseCpstObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);

	itfomt_basic->itfomtPhaseCpstObjunit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建幅度补偿的单位
	lv_obj_set_pos(itfomt_basic->itfomtPhaseCpstObjunit,base_phaseCpst_pos_x+214,base_phaseCpst_pos_y+2);
	lv_obj_set_style(itfomt_basic->itfomtPhaseCpstObjunit,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtPhaseCpstObjunit,"°");

	/******************************************/
	#define base_levelDiff_pos_x 380
	#define base_levelDiff_pos_y 63
	itfomt_basic->itfomtLevelDifftxt = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建幅度偏差的文本
	lv_obj_set_pos(itfomt_basic->itfomtLevelDifftxt,base_levelDiff_pos_x-45,base_levelDiff_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtLevelDifftxt,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtLevelDifftxt,itfomt_lang_leveldvt[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);

	itfomt_basic->itfomtLevelDiffnum_bck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建幅度偏差背景
	lv_obj_set_size(itfomt_basic->itfomtLevelDiffnum_bck, 150, 40);
	lv_obj_set_pos(itfomt_basic->itfomtLevelDiffnum_bck,base_levelDiff_pos_x-50,base_levelDiff_pos_y+30);
	lv_obj_set_style(itfomt_basic->itfomtLevelDiffnum_bck, &itfomt_basic->itfomtFreqObjBckStyle);

	itfomt_basic->itfomtLevelDiffnum = lv_label_create(itfomt_basic->itfomtLevelDiffnum_bck,NULL);//创建幅度偏差
	lv_obj_set_pos(itfomt_basic->itfomtLevelDiffnum,0,0);
	lv_obj_set_style(itfomt_basic->itfomtLevelDiffnum,&itfomt_basic->itfomtObjBckNumStyle);
	snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.level);
	lv_label_set_text(itfomt_basic->itfomtLevelDiffnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtLevelDiffnum,itfomt_basic->itfomtLevelDiffnum_bck,LV_ALIGN_IN_RIGHT_MID,-5,0);

	itfomt_basic->itfomtLevelDiffnum_unit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建相位偏差的单位
	lv_obj_set_pos(itfomt_basic->itfomtLevelDiffnum_unit,base_levelDiff_pos_x+105,base_levelDiff_pos_y+32);
	lv_obj_set_style(itfomt_basic->itfomtLevelDiffnum_unit,&itfomt_basic->itfomtObjBckNumStyle);
	lv_label_set_text(itfomt_basic->itfomtLevelDiffnum_unit,"dB");
	/******************************************/
	#define base_phaseDiff_pos_x 620
	#define base_phaseDiff_pos_y 63
	itfomt_basic->itfomtPhaseDifftxt = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建相位偏差的文本
	lv_obj_set_pos(itfomt_basic->itfomtPhaseDifftxt,base_phaseDiff_pos_x-45,base_phaseDiff_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtPhaseDifftxt,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtPhaseDifftxt,itfomt_lang_phaseldvt[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);

	itfomt_basic->itfomtPhaseDiffnum_bck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建相位偏差背景
	lv_obj_set_size(itfomt_basic->itfomtPhaseDiffnum_bck, 150, 40);
	lv_obj_set_pos(itfomt_basic->itfomtPhaseDiffnum_bck,base_phaseDiff_pos_x-50,base_phaseDiff_pos_y+30);
	lv_obj_set_style(itfomt_basic->itfomtPhaseDiffnum_bck, &itfomt_basic->itfomtFreqObjBckStyle);

	itfomt_basic->itfomtPhaseDiffnum = lv_label_create(itfomt_basic->itfomtPhaseDiffnum_bck,NULL);//创建相位偏差的
	lv_obj_set_pos(itfomt_basic->itfomtPhaseDiffnum,0,0);
	lv_obj_set_style(itfomt_basic->itfomtPhaseDiffnum,&itfomt_basic->itfomtObjBckNumStyle);
	snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.phase);
	lv_label_set_text(itfomt_basic->itfomtPhaseDiffnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtPhaseDiffnum,itfomt_basic->itfomtPhaseDiffnum_bck,LV_ALIGN_IN_RIGHT_MID,-5,0);

	itfomt_basic->itfomtPhaseDiffnum_unit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建相位偏差的单位
	lv_obj_set_pos(itfomt_basic->itfomtPhaseDiffnum_unit,base_phaseDiff_pos_x+105,base_phaseDiff_pos_y+30);
	lv_obj_set_style(itfomt_basic->itfomtPhaseDiffnum_unit,&itfomt_basic->itfomtObjBckNumStyle1);
	lv_label_set_text(itfomt_basic->itfomtPhaseDiffnum_unit,"°");

	/******************************************/
	#define base_levelA_pos_x 570
	#define base_levelA_pos_y 138
	itfomt_basic->itfomtLevelAtop = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//A通道的标题
	lv_obj_set_pos(itfomt_basic->itfomtLevelAtop,base_levelA_pos_x,base_levelA_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtLevelAtop,&itfomt_basic->itfomtObjBckNumStyle1);
	lv_label_set_text(itfomt_basic->itfomtLevelAtop,itfomt_lang_LevelA[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);

	itfomt_basic->itfomtLevelABck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建相位偏差背景
	lv_obj_set_size(itfomt_basic->itfomtLevelABck, 80, 22);
	lv_obj_set_pos(itfomt_basic->itfomtLevelABck,base_levelA_pos_x,base_levelA_pos_y+26);
	lv_obj_set_style(itfomt_basic->itfomtLevelABck, &itfomt_basic->itfomtFreqObjBckStyle);

	itfomt_basic->itfomtLevelA = lv_label_create(itfomt_basic->itfomtLevelABck,NULL);//A通道的幅度
	lv_obj_set_style(itfomt_basic->itfomtLevelA,&itfomt_basic->itfomtObjBckNumStyle1);
	snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.levelA);
	lv_label_set_text(itfomt_basic->itfomtLevelA,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtLevelA,itfomt_basic->itfomtLevelABck,LV_ALIGN_IN_RIGHT_MID,-5,0);

	itfomt_basic->itfomtLevelAUnit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//A通道的幅度的单位
	lv_obj_set_pos(itfomt_basic->itfomtLevelAUnit,base_levelA_pos_x+94,base_levelA_pos_y+26);
	lv_obj_set_style(itfomt_basic->itfomtLevelAUnit,&itfomt_basic->itfomtObjBckNumStyle1);
	lv_label_set_text(itfomt_basic->itfomtLevelAUnit,"dBm");
	/******************************************/
	#define base_levelB_pos_x 715
	#define base_levelB_pos_y 138
	itfomt_basic->itfomtLevelBtop = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//B通道的标题
	lv_obj_set_pos(itfomt_basic->itfomtLevelBtop,base_levelB_pos_x,base_levelB_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtLevelBtop,&itfomt_basic->itfomtObjBckNumStyle1);
	lv_label_set_text(itfomt_basic->itfomtLevelBtop,itfomt_lang_LevelB[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);

	itfomt_basic->itfomtLevelBBck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建相位偏差背景
	lv_obj_set_size(itfomt_basic->itfomtLevelBBck, 80, 22);
	lv_obj_set_pos(itfomt_basic->itfomtLevelBBck,base_levelB_pos_x,base_levelB_pos_y+26);
	lv_obj_set_style(itfomt_basic->itfomtLevelBBck, &itfomt_basic->itfomtFreqObjBckStyle);

	itfomt_basic->itfomtLevelB = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//B通道的幅度
	lv_obj_set_style(itfomt_basic->itfomtLevelB,&itfomt_basic->itfomtObjBckNumStyle1);
	snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.levelB);
	lv_label_set_text(itfomt_basic->itfomtLevelB,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtLevelB,itfomt_basic->itfomtLevelBBck,LV_ALIGN_IN_LEFT_MID,10,0);
	/*************************************/
	#define base_Port_pos_x 15
	#define base_Port_pos_y 165
	itfomt_basic->itfomtPortObjBck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建Port背景
	lv_obj_set_size(itfomt_basic->itfomtPortObjBck, 120, 28);
	lv_obj_set_pos(itfomt_basic->itfomtPortObjBck,base_Port_pos_x,base_Port_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtPortObjBck, &itfomt_basic->itfomtObjBckTopStyle);
	////
	itfomt_basic->itfomtPortObjBcklab = lv_label_create(itfomt_basic->itfomtPortObjBck,NULL);//创建Port文本
	lv_obj_set_style(itfomt_basic->itfomtPortObjBcklab,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtPortObjBcklab,itfomt_lang_refport2[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_obj_align(itfomt_basic->itfomtPortObjBcklab,itfomt_basic->itfomtPortObjBck,LV_ALIGN_IN_LEFT_MID,3,0);
	////
	////
	itfomt_basic->itfomtPortObjBcknum=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建Port背景
	lv_obj_set_size(itfomt_basic->itfomtPortObjBcknum, 80, 28);
	lv_obj_set_pos(itfomt_basic->itfomtPortObjBcknum,base_Port_pos_x+130,base_Port_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtPortObjBcknum, &itfomt_basic->itfomtObjBckNumStyle1);

	itfomt_basic->itfomtPortObjnum = lv_label_create(itfomt_basic->itfomtPortObjBcknum,NULL);//创建Port
	lv_obj_set_style(itfomt_basic->itfomtPortObjnum,&itfomt_basic->itfomtObjBckNumStyle1);
	if(itfomtSaveValue.base_port == PORT1)snprintf(itfomt_basic->basic_buf,100,"%s","P1");
	else snprintf(itfomt_basic->basic_buf,100,"%s","P2");
	lv_label_set_text(itfomt_basic->itfomtPortObjnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtPortObjnum,itfomt_basic->itfomtPortObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);
	/******************************************/
	#define base_BW_pos_x 15
	#define base_BW_pos_y 195
	itfomt_basic->itfomtBWObjBck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建相位补偿背景
	lv_obj_set_size(itfomt_basic->itfomtBWObjBck, 120, 28);
	lv_obj_set_pos(itfomt_basic->itfomtBWObjBck,base_BW_pos_x,base_BW_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtBWObjBck, &itfomt_basic->itfomtObjBckTopStyle);

	itfomt_basic->itfomtBWObjBcklab = lv_label_create(itfomt_basic->itfomtBWObjBck,NULL);//创建相位补偿文本
	lv_obj_set_style(itfomt_basic->itfomtBWObjBcklab,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtBWObjBcklab,itfomt_lang_BW[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_obj_align(itfomt_basic->itfomtBWObjBcklab,itfomt_basic->itfomtBWObjBck,LV_ALIGN_IN_LEFT_MID,3,0);


	itfomt_basic->itfomtBWObjBcknum=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建相位补偿背景
	lv_obj_set_size(itfomt_basic->itfomtBWObjBcknum, 80, 28);
	lv_obj_set_pos(itfomt_basic->itfomtBWObjBcknum,base_BW_pos_x+130,base_BW_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtBWObjBcknum, &itfomt_basic->itfomtObjBckNumStyle1);

	itfomt_basic->itfomtBWObjnum = lv_label_create(itfomt_basic->itfomtBWObjBcknum,NULL);//创建相位补偿
	lv_obj_set_style(itfomt_basic->itfomtBWObjnum,&itfomt_basic->itfomtObjBckNumStyle1);
	snprintf(itfomt_basic->basic_buf,100,"% 3.3f",itfomtSaveValue.ps_bw);
	lv_label_set_text(itfomt_basic->itfomtBWObjnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtBWObjnum,itfomt_basic->itfomtBWObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);

	itfomt_basic->itfomtBWObjunit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建幅度补偿的单位
	lv_obj_set_pos(itfomt_basic->itfomtBWObjunit,base_BW_pos_x+214,base_BW_pos_y+4);
	lv_obj_set_style(itfomt_basic->itfomtBWObjunit,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtBWObjunit,"kHz");
	/******************************************/
	#define base_gain1_pos_x 15
	#define base_gain1_pos_y 225
	itfomt_basic->itfomtGain1ObjBck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建gain背景
	lv_obj_set_size(itfomt_basic->itfomtGain1ObjBck, 120, 28);
	lv_obj_set_pos(itfomt_basic->itfomtGain1ObjBck,base_gain1_pos_x,base_gain1_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtGain1ObjBck, &itfomt_basic->itfomtObjBckTopStyle);

	itfomt_basic->itfomtGain1ObjBcklab = lv_label_create(itfomt_basic->itfomtGain1ObjBck,NULL);//创建gain文本
	lv_obj_set_style(itfomt_basic->itfomtGain1ObjBcklab,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtGain1ObjBcklab,itfomt_lang_gain1[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_obj_align(itfomt_basic->itfomtGain1ObjBcklab,itfomt_basic->itfomtGain1ObjBck,LV_ALIGN_IN_LEFT_MID,3,0);


	itfomt_basic->itfomtGain1ObjBcknum=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建gain背景
	lv_obj_set_size(itfomt_basic->itfomtGain1ObjBcknum, 80, 28);
	lv_obj_set_pos(itfomt_basic->itfomtGain1ObjBcknum,base_gain1_pos_x+130,base_gain1_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtGain1ObjBcknum, &itfomt_basic->itfomtObjBckNumStyle1);

	itfomt_basic->itfomtGain1Objnum = lv_label_create(itfomt_basic->itfomtGain1ObjBcknum,NULL);//创建gain
	lv_obj_set_style(itfomt_basic->itfomtGain1Objnum,&itfomt_basic->itfomtObjBckNumStyle1);
	snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.ps_gain1);
	lv_label_set_text(itfomt_basic->itfomtGain1Objnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtGain1Objnum,itfomt_basic->itfomtGain1ObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);

	itfomt_basic->itfomtGain1Objunit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建gain的单位
	lv_obj_set_pos(itfomt_basic->itfomtGain1Objunit,base_gain1_pos_x+214,base_gain1_pos_y+4);
	lv_obj_set_style(itfomt_basic->itfomtGain1Objunit,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtGain1Objunit,"dBm");
	/******************************************/
	#define base_gain2_pos_x 15
	#define base_gain2_pos_y 255
	itfomt_basic->itfomtGain2ObjBck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建gain背景
	lv_obj_set_size(itfomt_basic->itfomtGain2ObjBck, 120, 28);
	lv_obj_set_pos(itfomt_basic->itfomtGain2ObjBck,base_gain2_pos_x,base_gain2_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtGain2ObjBck, &itfomt_basic->itfomtObjBckTopStyle);

	itfomt_basic->itfomtGain2ObjBcklab = lv_label_create(itfomt_basic->itfomtGain2ObjBck,NULL);//创建gain文本
	lv_obj_set_style(itfomt_basic->itfomtGain2ObjBcklab,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtGain2ObjBcklab,itfomt_lang_gain2[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_obj_align(itfomt_basic->itfomtGain2ObjBcklab,itfomt_basic->itfomtGain2ObjBck,LV_ALIGN_IN_LEFT_MID,3,0);


	itfomt_basic->itfomtGain2ObjBcknum=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建gain背景
	lv_obj_set_size(itfomt_basic->itfomtGain2ObjBcknum, 80, 28);
	lv_obj_set_pos(itfomt_basic->itfomtGain2ObjBcknum,base_gain2_pos_x+130,base_gain2_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtGain2ObjBcknum, &itfomt_basic->itfomtObjBckNumStyle1);

	itfomt_basic->itfomtGain2Objnum = lv_label_create(itfomt_basic->itfomtGain2ObjBcknum,NULL);//创建gain
	lv_obj_set_style(itfomt_basic->itfomtGain2Objnum,&itfomt_basic->itfomtObjBckNumStyle1);
	snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.ps_gain2);
	lv_label_set_text(itfomt_basic->itfomtGain2Objnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtGain2Objnum,itfomt_basic->itfomtGain2ObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);

	itfomt_basic->itfomtGain2Objunit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建gain的单位
	lv_obj_set_pos(itfomt_basic->itfomtGain2Objunit,base_gain2_pos_x+214,base_gain2_pos_y+4);
	lv_obj_set_style(itfomt_basic->itfomtGain2Objunit,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtGain2Objunit,"dBm");

	/******************************************/

	#define base_trigger_pos_x 15
	#define base_trigger_pos_y 285

	itfomt_basic->itfomtTriggerObjBck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建Trigger背景
	lv_obj_set_size(itfomt_basic->itfomtTriggerObjBck, 120, 28);
	lv_obj_set_pos(itfomt_basic->itfomtTriggerObjBck,base_trigger_pos_x,base_trigger_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtTriggerObjBck, &itfomt_basic->itfomtObjBckTopStyle);

	itfomt_basic->itfomtTriggerObjBcklab = lv_label_create(itfomt_basic->itfomtTriggerObjBck,NULL);//创建Trigger文本
	lv_obj_set_style(itfomt_basic->itfomtTriggerObjBcklab,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtTriggerObjBcklab,itfomt_lang_trigger_level[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_obj_align(itfomt_basic->itfomtTriggerObjBcklab,itfomt_basic->itfomtTriggerObjBck,LV_ALIGN_IN_LEFT_MID,3,0);


	itfomt_basic->itfomtTriggerObjBcknum=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建Trigger背景
	lv_obj_set_size(itfomt_basic->itfomtTriggerObjBcknum, 80, 28);
	lv_obj_set_pos(itfomt_basic->itfomtTriggerObjBcknum,base_trigger_pos_x+130,base_trigger_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtTriggerObjBcknum, &itfomt_basic->itfomtObjBckNumStyle1);

	itfomt_basic->itfomtTriggerObjnum = lv_label_create(itfomt_basic->itfomtTriggerObjBcknum,NULL);//创建Trigger
	lv_obj_set_style(itfomt_basic->itfomtTriggerObjnum,&itfomt_basic->itfomtObjBckNumStyle1);
	snprintf(itfomt_basic->basic_buf,100,"% 3.2f",itfomtSaveValue.triggerLev);
	lv_label_set_text(itfomt_basic->itfomtTriggerObjnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtTriggerObjnum,itfomt_basic->itfomtTriggerObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);

	itfomt_basic->itfomtTriggerObjunit = lv_label_create(itfomt_init_str->app_itfomt_father_obj,NULL);//创建Trigger的单位
	lv_obj_set_pos(itfomt_basic->itfomtTriggerObjunit,base_trigger_pos_x+214,base_trigger_pos_y+4);
	lv_obj_set_style(itfomt_basic->itfomtTriggerObjunit,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtTriggerObjunit,"dBm");

	/******************************************/

	#define base_AverTimes_pos_x 15
	#define base_AverTimes_pos_y 315
	itfomt_basic->last_y_pos = 315;//add=30
	itfomt_basic->itfomtAverTimesObjBck=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建AverTimes背景
	lv_obj_set_size(itfomt_basic->itfomtAverTimesObjBck, 120, 28);
	lv_obj_set_pos(itfomt_basic->itfomtAverTimesObjBck,base_AverTimes_pos_x,base_AverTimes_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtAverTimesObjBck, &itfomt_basic->itfomtObjBckTopStyle);

	itfomt_basic->itfomtAverTimesObjBcklab = lv_label_create(itfomt_basic->itfomtAverTimesObjBck,NULL);//创建AverTimes文本
	lv_obj_set_style(itfomt_basic->itfomtAverTimesObjBcklab,&itfomt_basic->itfomtObjBckTopStyle);
	lv_label_set_text(itfomt_basic->itfomtAverTimesObjBcklab,itfomt_lang_AverTimes[str_interferometer.en_lan][APP_INTERFEROMETER_NAME]);
	lv_obj_align(itfomt_basic->itfomtAverTimesObjBcklab,itfomt_basic->itfomtAverTimesObjBck,LV_ALIGN_IN_LEFT_MID,3,0);


	itfomt_basic->itfomtAverTimesObjBcknum=lv_obj_create(itfomt_init_str->app_itfomt_father_obj, NULL);//创建AverTimes背景
	lv_obj_set_size(itfomt_basic->itfomtAverTimesObjBcknum, 80, 28);
	lv_obj_set_pos(itfomt_basic->itfomtAverTimesObjBcknum,base_AverTimes_pos_x+130,base_AverTimes_pos_y);
	lv_obj_set_style(itfomt_basic->itfomtAverTimesObjBcknum, &itfomt_basic->itfomtObjBckNumStyle1);

	itfomt_basic->itfomtAverTimesObjnum = lv_label_create(itfomt_basic->itfomtAverTimesObjBcknum,NULL);//创建AverTimes
	lv_obj_set_pos(itfomt_basic->itfomtAverTimesObjnum,5,0);
	lv_obj_set_style(itfomt_basic->itfomtAverTimesObjnum,&itfomt_basic->itfomtObjBckNumStyle1);
	snprintf(itfomt_basic->basic_buf,100,"% 5.0f",itfomtSaveValue.AverTimes);
	lv_label_set_text(itfomt_basic->itfomtAverTimesObjnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtAverTimesObjnum,itfomt_basic->itfomtAverTimesObjBcknum,LV_ALIGN_IN_RIGHT_MID,-2,2);

	/***********************************************************/
	if(itfomtSaveValue.graph_mode == 1)
	{
		creat_ablen_obj();
	}


	/******************************************/

	itfomt_list *p,*t;//创建链表头
	itfomt_list *head;
	head=(itfomt_list *)malloc(sizeof(itfomt_list));//
	memset(head, 0, sizeof(itfomt_list));
	p = head;

	p->objTopBck = itfomt_basic->itfomtFreqObjBckTop;
	p->objTopLab = itfomt_basic->itfomtFreqObjBckToplab;
	p->objNumBck = itfomt_basic->itfomtFreqObjBck;
	p->objNumLab = itfomt_basic->itfomtFreqObjNum;
	p->NumBck_style = &itfomt_basic->itfomtObjBckNumStyle;
	p->itfomtID = itfomt_frequency;
	p->funok = NULL;
	p->funInitNumKey = itfomtFreqDgtKeyInit;
	t = p;

	/***************************************/
	p=(itfomt_list *)malloc(sizeof(itfomt_list));
	memset(p, 0, sizeof(itfomt_list));
	t->next = p;
	p->prev = t;
	t = p;

	p->objTopBck = itfomt_basic->itfomtAmpCpstObjBck;
	p->objTopLab = itfomt_basic->itfomtAmpCpstObjBcklab;
	p->objNumBck = itfomt_basic->itfomtAmpCpstObjBcknum;
	p->objNumLab = itfomt_basic->itfomtAmpCpstObjnum;
	p->NumBck_style = &itfomt_basic->itfomtObjBckNumStyle1;
	p->itfomtID= itfomt_amp_shift;
	p->funok = itfomtSetLevelEnterFun;
	p->funInitNumKey = itfomtLevelShiftDgtKeyInit;

	/***************************************/
	p=(itfomt_list *)malloc(sizeof(itfomt_list));
	memset(p, 0, sizeof(itfomt_list));
	t->next = p;
	p->prev = t;
	t = p;

	p->objTopBck = itfomt_basic->itfomtPhaseCpstObjBck;
	p->objTopLab = itfomt_basic->itfomtPhaseCpstObjBcklab;
	p->objNumBck = itfomt_basic->itfomtPhaseCpstObjBcknum;
	p->objNumLab = itfomt_basic->itfomtPhaseCpstObjnum;
	p->NumBck_style = &itfomt_basic->itfomtObjBckNumStyle1;
	p->itfomtID= itfomt_phase_shift;
	p->funok = itfomtSetPhaseEnterFun;
	p->funInitNumKey = itfomtPhaseShiftDgtKeyInit;

	/***************************************/
	p=(itfomt_list *)malloc(sizeof(itfomt_list));
	memset(p, 0, sizeof(itfomt_list));
	t->next = p;
	p->prev = t;
	t = p;

	p->objTopBck = itfomt_basic->itfomtPortObjBck;
	p->objTopLab = itfomt_basic->itfomtPortObjBcklab;
	p->objNumBck = itfomt_basic->itfomtPortObjBcknum;
	p->objNumLab = itfomt_basic->itfomtPortObjnum;
	p->NumBck_style = &itfomt_basic->itfomtObjBckNumStyle1;
	p->itfomtID= itfomt_PORT;
	p->funok = NULL;
	p->funInitNumKey = itfomtPortSet;

	/***************************************/
	p=(itfomt_list *)malloc(sizeof(itfomt_list));
	memset(p, 0, sizeof(itfomt_list));
	t->next = p;
	p->prev = t;
	t = p;

	p->objTopBck = itfomt_basic->itfomtBWObjBck;
	p->objTopLab = itfomt_basic->itfomtBWObjBcklab;
	p->objNumBck = itfomt_basic->itfomtBWObjBcknum;
	p->objNumLab = itfomt_basic->itfomtBWObjnum;
	p->NumBck_style = &itfomt_basic->itfomtObjBckNumStyle1;
	p->itfomtID= itfomt_BW;
	p->funok = NULL;
	p->funInitNumKey = itfomtBWDgtKeyInit;

	/***************************************/
	p=(itfomt_list *)malloc(sizeof(itfomt_list));
	memset(p, 0, sizeof(itfomt_list));
	t->next = p;
	p->prev = t;
	t = p;

	p->objTopBck = itfomt_basic->itfomtGain1ObjBck;
	p->objTopLab = itfomt_basic->itfomtGain1ObjBcklab;
	p->objNumBck = itfomt_basic->itfomtGain1ObjBcknum;
	p->objNumLab = itfomt_basic->itfomtGain1Objnum;
	p->NumBck_style = &itfomt_basic->itfomtObjBckNumStyle1;
	p->itfomtID= itfomt_Gain1;
	p->funok = NULL;
	p->funInitNumKey = itfomtGain1DgtKeyInit;

	/***************************************/
	p=(itfomt_list *)malloc(sizeof(itfomt_list));
	memset(p, 0, sizeof(itfomt_list));
	t->next = p;
	p->prev = t;
	t = p;

	p->objTopBck = itfomt_basic->itfomtGain2ObjBck;
	p->objTopLab = itfomt_basic->itfomtGain2ObjBcklab;
	p->objNumBck = itfomt_basic->itfomtGain2ObjBcknum;
	p->objNumLab = itfomt_basic->itfomtGain2Objnum;
	p->NumBck_style = &itfomt_basic->itfomtObjBckNumStyle1;
	p->itfomtID= itfomt_Gain2;
	p->funok = NULL;
	p->funInitNumKey = itfomtGain2DgtKeyInit;

	/***************************************/
	p=(itfomt_list *)malloc(sizeof(itfomt_list));
	memset(p, 0, sizeof(itfomt_list));
	t->next = p;
	p->prev = t;
	t = p;

	p->objTopBck = itfomt_basic->itfomtTriggerObjBck;
	p->objTopLab = itfomt_basic->itfomtTriggerObjBcklab;
	p->objNumBck = itfomt_basic->itfomtTriggerObjBcknum;
	p->objNumLab = itfomt_basic->itfomtTriggerObjnum;
	p->NumBck_style = &itfomt_basic->itfomtObjBckNumStyle1;
	p->itfomtID= itfomt_TriggerLev;
	p->funok = itfomtSetLevTrigEnterFun;
	p->funInitNumKey = itfomtLevTrigDgtKeyInit;

	/***************************************/
	p=(itfomt_list *)malloc(sizeof(itfomt_list));
	memset(p, 0, sizeof(itfomt_list));
	t->next = p;
	p->prev = t;
	t = p;

	p->objTopBck = itfomt_basic->itfomtAverTimesObjBck;
	p->objTopLab = itfomt_basic->itfomtAverTimesObjBcklab;
	p->objNumBck = itfomt_basic->itfomtAverTimesObjBcknum;
	p->objNumLab = itfomt_basic->itfomtAverTimesObjnum;
	p->NumBck_style = &itfomt_basic->itfomtObjBckNumStyle1;
	p->itfomtID= itfomt_AverTimes;
	p->funok = NULL;
	p->funInitNumKey = itfomtAverTimesDgtKeyInit;

	if(itfomtSaveValue.graph_mode == 1)
	{
		/***************************************/
		p=(itfomt_list *)malloc(sizeof(itfomt_list));
		memset(p, 0, sizeof(itfomt_list));
		t->next = p;
		p->prev = t;
		t = p;

		p->objTopBck = itfomt_basic->itfomtablenObjBck;
		p->objTopLab = itfomt_basic->itfomtablenObjBcklab;
		p->objNumBck = itfomt_basic->itfomtablenObjBcknum;
		p->objNumLab = itfomt_basic->itfomtablenObjnum;
		p->NumBck_style = &itfomt_basic->itfomtObjBckNumStyle1;
		p->itfomtID= itfomt_ablen;
		p->funok = NULL;
		p->funInitNumKey = itfomtablenDgtKeyInit;

		/********last*****/
		head->prev = t;
		t->next = head;
		itfomt_basic->list_num = 8;
		/*************/
	}
	else
	{
		/********last*****/
		head->prev = t;
		t->next = head;
		itfomt_basic->list_num = 7;
		/*************/
	}

	itfomt_basic->itfomtlist_now_ptr = head;
	itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);
	itfomt_crt_bar1();
	itfomt_crt_bar2();
	itfomtInitScale(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	dis_pic();
	if(itfomtSaveValue.graph_mode == 0)
	{
		creat_drawing_phase();
	}
	else
	{
		creat_drawing_dir();
	}

	itf_itfomt_RefPort(itfomtSaveValue.base_port);
	itf_set_itfomt_freq((int64_t)(itfomtSaveValue.freq_value * 1e6));
	itfomtTriggerinit();


}
void itfomt_delete_list(itfomtIDenum itfomtID,void *param)
{
	itfomt_basic->list_num = itfomt_basic->list_num - 1;
	itfomt_list * now_ptr = itfomt_basic->itfomtlist_now_ptr;

	itfomtIDenum now_ID = now_ptr->itfomtID;

	if(now_ID == itfomtID)
	{
		pubNumKey_enter_exit();
		itfomt_basic->itfomtlist_now_ptr = itfomt_basic->itfomtlist_now_ptr->next;
		itfomt_list *p ,*n;
		p = now_ptr->prev;
		n = now_ptr->next;
		n->prev = p;
		p->next = n;
		lv_obj_del(now_ptr->objNumBck);
		lv_obj_del(now_ptr->objTopBck);
		free(now_ptr);
		itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);//初始化新的id对象
		lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopBck, &itfomt_basic->itfomtNowObjBckTopStyle);//设定对应ID 对象的头的风格
		lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objTopLab, &itfomt_basic->itfomtNowObjBckTopStyle);
	}
	else
	{
		for(int i = 0; i <  itfomt_other;i++)//查找对应的ID
		{
			if(now_ptr->itfomtID == itfomtID)
			{
				break;
			}
			else
			{
				now_ptr = now_ptr->next;
			}
		}
		itfomt_list *p ,*n;
		p = now_ptr->prev;
		n = now_ptr->next;
		n->prev = p;
		p->next = n;
		lv_obj_del(now_ptr->objNumBck);
		lv_obj_del(now_ptr->objTopBck);
		free(now_ptr);
	}
}


void itfomt_add_list(itfomtIDenum itfomtID_perv,
		lv_obj_t * itfomtObjBck,lv_obj_t * itfomtObjBcklab,
		lv_obj_t * itfomtObjBcknum,lv_obj_t * itfomtObjnum,
		lv_style_t * style,
		itfomtIDenum itfomtID_now,
		void (*funok)(void),
		void (*funInitNumKey)(uint8_t style),
		void *param)
{
	itfomt_basic->list_num = itfomt_basic->list_num + 1;
	itfomt_list * add_ptrp=(itfomt_list *)malloc(sizeof(itfomt_list));
	memset(add_ptrp, 0, sizeof(itfomt_list));
	itfomt_list * now_ptr = itfomt_basic->itfomtlist_now_ptr;
	for(int i = 0; i <  itfomt_other;i++)//查找对应的ID
	{
		if(now_ptr->itfomtID == itfomtID_perv)
		{
			break;
		}
		else
		{
			now_ptr = now_ptr->next;
		}
	}

	itfomt_list *p ,*n;
	p = now_ptr;
	n = now_ptr->next;

	add_ptrp->prev = p;
	add_ptrp->next = n;

	n->prev = add_ptrp;
	p->next = add_ptrp;
	add_ptrp->funInitNumKey = funInitNumKey;
	add_ptrp->funok = funok;
	add_ptrp->itfomtID = itfomtID_now;
	add_ptrp->objTopBck = itfomtObjBck;
	add_ptrp->objTopLab = itfomtObjBcklab;
	add_ptrp->objNumBck = itfomtObjBcknum;
	add_ptrp->objNumLab = itfomtObjnum;
	add_ptrp->NumBck_style = style;
}

//#define ITFOMT_MENU_NUM 7
static void app_itfomt_menu_delect_list(void)
{
	itfomt_list *temp;
	for (int i=0;i < itfomt_basic->list_num;i ++)
	{
		temp = itfomt_basic->itfomtlist_now_ptr;
		itfomt_basic->itfomtlist_now_ptr = itfomt_basic->itfomtlist_now_ptr->next;
		free(temp);
	}
}
extern bool itfomtTaskFlag ;
void itfomtexitBasic(void)
{
	if(itfomtTaskFlag == true)
	{
//		lv_task_del(itfomt_basic->itfomt_create_task);
		itfomtTaskFlag = false;
	}
	app_itfomt_menu_delect_list();
	if(itfomt_basic != NULL)
	free(itfomt_basic);
//	if(com_dgt_key != NULL)
//	free(com_dgt_key);
	itfomt_basic = NULL;
//	com_dgt_key = NULL;
//	comFreedgtKey();//清空结构.
}

void run_stop_sig(void)
{
	void * param = NULL;
	itfomt_refresh_value(param);
}
void run_stop_deal(uint8_t menu)
{
	if(menu == 1)
	{
//		itfomt_basic->itfomt_create_task=lv_task_create(itfomt_refresh_value, 5, LV_TASK_PRIO_HIGH, NULL);
		itfomtTaskFlag = true;
	}
	else if(menu == 0)
	{
//		lv_task_del(itfomt_basic->itfomt_create_task);
		itfomtTaskFlag = false;
	}
}

static void itfomt_refresh_value(void *paramter)
{
	itf_get_realtime_value(&itfomt_basic->itfomt_realRefresh);
	if(itfomtSaveValue.SwitchLevelShift_flag == true)
	{
		itfomtSaveValue.level = itfomt_basic->itfomt_realRefresh.itfomtRelaLevel + itfomtSaveValue.level_shift;
	}
	else
	{
		itfomtSaveValue.level = itfomt_basic->itfomt_realRefresh.itfomtRelaLevel;
	}
	if(itfomtSaveValue.SwitchPhaseShift_flag == true)
	{
		itfomtSaveValue.phase = itfomt_basic->itfomt_realRefresh.itfomtRelaPhase + itfomtSaveValue.phase_shift;
		if(itfomtSaveValue.phase > 180)
		{
			itfomtSaveValue.phase = itfomtSaveValue.phase - 360;
		}
		else if(itfomtSaveValue.phase < -180)
		{
			itfomtSaveValue.phase = itfomtSaveValue.phase + 360;
		}
	}
	else
	{
		itfomtSaveValue.phase = itfomt_basic->itfomt_realRefresh.itfomtRelaPhase;
	}
	itfomtSaveValue.levelA = itfomt_basic->itfomt_realRefresh.itfomtAbsLevelA;
	itfomtSaveValue.levelB = itfomt_basic->itfomt_realRefresh.itfomtAbsLevelB;

	itfomtSetBarValue(itfomtSaveValue.levelA,0);
	itfomtSetBarValue(itfomtSaveValue.levelB,1);

	snprintf(itfomt_basic->basic_buf,100,"%3.2f",itfomtSaveValue.level);
	lv_label_set_text(itfomt_basic->itfomtLevelDiffnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtLevelDiffnum,itfomt_basic->itfomtLevelDiffnum_bck,LV_ALIGN_IN_RIGHT_MID,-5,0);
	snprintf(itfomt_basic->basic_buf,100,"%3.2f",itfomtSaveValue.phase);
	lv_label_set_text(itfomt_basic->itfomtPhaseDiffnum,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtPhaseDiffnum,itfomt_basic->itfomtPhaseDiffnum_bck,LV_ALIGN_IN_RIGHT_MID,-5,0);

	snprintf(itfomt_basic->basic_buf,100,"%3.2f",itfomtSaveValue.levelA);
	lv_label_set_text(itfomt_basic->itfomtLevelA,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtLevelA,itfomt_basic->itfomtLevelABck,LV_ALIGN_IN_RIGHT_MID,-5,0);
	snprintf(itfomt_basic->basic_buf,100,"%3.2f",itfomtSaveValue.levelB);
	lv_label_set_text(itfomt_basic->itfomtLevelB,itfomt_basic->basic_buf);
	lv_obj_align(itfomt_basic->itfomtLevelB,itfomt_basic->itfomtLevelBBck,LV_ALIGN_IN_LEFT_MID,10,0);
	if(itfomtSaveValue.graph_mode == 0)
	drawing_phase(itfomtSaveValue.phase);
	else if( itfomtSaveValue.graph_mode ==1)
	drawing_dir(itfomtSaveValue.freq_value,itfomtSaveValue.phase,itfomtSaveValue.base_port,itfomtSaveValue.ablen);
}

void itfomtExitNumKeyBasic(void)
{
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objNumBck,itfomt_basic->itfomtlist_now_ptr->NumBck_style);
	lv_obj_set_style(itfomt_basic->itfomtlist_now_ptr->objNumLab,itfomt_basic->itfomtlist_now_ptr->NumBck_style);
	itfomtInitButton();
	itfomtFindNowButton(itfomt_basic->itfomtlist_now_ptr->itfomtID,itfomt_basic->enableManualEnterMenu);
}
static void itfomtSetFreq(uint8_t style)
{
	itfomtSaveValue.freq_value = pubNumKey->set_value;
	itfomtSaveValue.freq_step = pubNumKey->set_step;
	if(pubNumKey->set_value < 0.0004)
	{
		itfomtSaveValue.center_spec = 0.0004;
	}
	else
	{
		itfomtSaveValue.center_spec = pubNumKey->set_value;
	}
	itfomtSaveValue.center_step_spec = pubNumKey->set_step;
	if(style == 1)return;
	int64_t freq = (int64_t)(pubNumKey->set_value * 1e6);
	itf_set_itfomt_freq(freq);
//	itfomtFreqDgtKeyInit(1);
	itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);
}
//

void itfomtFreqDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 4;
	pubNumKey->data_accuracy.decimal_long = 7;
	pubNumKey->data_accuracy.bufsize_long = 12;
	pubNumKey->data_redefine_uint = true;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = KC908FreqRange.RX_PORT12_MAXFREQ;
	pubNumKey->set_min_value = KC908FreqRange.RX_PORT12_MINFREQ;
	pubNumKey->set_step =itfomtSaveValue.freq_step;
	pubNumKey->set_value =itfomtSaveValue.freq_value;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasic;
	pubNumKey->set_value_fun = itfomtSetFreq;
	pubNumKey->topObjBck = NULL;
	pubNumKey->numObj = itfomt_basic->itfomtlist_now_ptr->objNumLab;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &itfomt_basic->itfomtObjBckNumStyle;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 30;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = itfomt_basic->itfomtlist_now_ptr->objNumBck;
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
static void itfomtSetLevelShift(uint8_t style)
{
	itfomtSaveValue.level_shift = (float)pubNumKey->set_value;
	itfomtSaveValue.level_shift_step = (float)pubNumKey->set_step;
//	printf_str("itfomtSaveValue.level_shift = %f\n",itfomtSaveValue.level_shift);
	if(style == 1)return;
	itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);
}
static void itfomtSetLevelEnterFun(void )
{
	itfomtSaveValue.SwitchLevelShift_flag = true;
}
void itfomtLevelShiftDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 2;
	pubNumKey->data_accuracy.bufsize_long = 6;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 200;
	pubNumKey->set_min_value = -200;
	pubNumKey->set_step =(double)itfomtSaveValue.level_shift_step;
	pubNumKey->set_value =(double)itfomtSaveValue.level_shift;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasic;
	pubNumKey->set_value_fun = itfomtSetLevelShift;
	pubNumKey->topObjBck = NULL;
	pubNumKey->numObj = itfomt_basic->itfomtlist_now_ptr->objNumLab;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &itfomt_basic->itfomtObjBckNumStyle1;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 30;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = itfomt_basic->itfomtlist_now_ptr->objNumBck;
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static void itfomtSetPhaseShift(uint8_t style)
{
	itfomtSaveValue.phase_shift = (float)pubNumKey->set_value;
	itfomtSaveValue.phase_shift_step = (float)pubNumKey->set_step;
	if(style == 1)return;
	itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);
}
static void itfomtSetPhaseEnterFun(void )
{
	itfomtSaveValue.SwitchPhaseShift_flag = true;
}
void itfomtPhaseShiftDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 2;
	pubNumKey->data_accuracy.bufsize_long = 6;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 180;
	pubNumKey->set_min_value = -180;
	pubNumKey->set_step =(double)itfomtSaveValue.phase_shift_step;
	pubNumKey->set_value =(double)itfomtSaveValue.phase_shift;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasic;
	pubNumKey->set_value_fun = itfomtSetPhaseShift;
	pubNumKey->topObjBck = NULL;
	pubNumKey->numObj = itfomt_basic->itfomtlist_now_ptr->objNumLab;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &itfomt_basic->itfomtObjBckNumStyle1;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 30;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = itfomt_basic->itfomtlist_now_ptr->objNumBck;
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static void itfomtSetBW(uint8_t style)
{
	itfomtSaveValue.ps_bw = (float)pubNumKey->set_value;
	itfomtSaveValue.ps_bw_step = (float)pubNumKey->set_step;
	if(style == 1)return;
	itf_itfomt_set_bw((int64_t)(itfomtSaveValue.ps_bw * 1e3));//(kHz)
	itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);
//	printf_str("ssss=%f\n",itfomtSaveValue.ps_bw);
}
void itfomtBWDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 3;
	pubNumKey->data_accuracy.bufsize_long = 7;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 200;
	pubNumKey->set_min_value = 0.5;
	pubNumKey->set_step =(double)itfomtSaveValue.ps_bw_step;
	pubNumKey->set_value =(double)itfomtSaveValue.ps_bw;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasic;
	pubNumKey->set_value_fun = itfomtSetBW;
	pubNumKey->topObjBck = NULL;
	pubNumKey->numObj = itfomt_basic->itfomtlist_now_ptr->objNumLab;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &itfomt_basic->itfomtObjBckNumStyle1;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 30;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = itfomt_basic->itfomtlist_now_ptr->objNumBck;
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static void itfomtSetGain1(uint8_t style)
{
	itfomtSaveValue.ps_gain1 = (float)pubNumKey->set_value;
	itfomtSaveValue.ps_gain1_step = (float)pubNumKey->set_step;
	itfomtSaveValue.RefLevA_spec = (float)pubNumKey->set_value;
	itfomtSaveValue.RefLevA_step_spec = (float)pubNumKey->set_step;
	if(style == 1)return;
	itf_set_itfomt_Ref(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);
}
void itfomtGain1DgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 2;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 20;
	pubNumKey->set_min_value = -140;
	pubNumKey->set_step =(double)itfomtSaveValue.ps_gain1_step;
	pubNumKey->set_value =(double)itfomtSaveValue.ps_gain1;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasic;
	pubNumKey->set_value_fun = itfomtSetGain1;
	pubNumKey->topObjBck = NULL;
	pubNumKey->numObj = itfomt_basic->itfomtlist_now_ptr->objNumLab;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &itfomt_basic->itfomtObjBckNumStyle1;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 30;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = itfomt_basic->itfomtlist_now_ptr->objNumBck;
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static void itfomtSetGain2(uint8_t style)
{
	itfomtSaveValue.ps_gain2 = (float)pubNumKey->set_value;
	itfomtSaveValue.ps_gain2_step = (float)pubNumKey->set_step;
	itfomtSaveValue.RefLevB_spec = (float)pubNumKey->set_value;
	itfomtSaveValue.RefLevB_step_spec = (float)pubNumKey->set_step;
	if(style == 1)return;
	itf_set_itfomt_Ref(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2);
	refreshScaleLine(itfomtSaveValue.ps_gain1,itfomtSaveValue.ps_gain2,itfomtSaveValue.dbDivA,itfomtSaveValue.dbDivB);
	itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);
}
void itfomtGain2DgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 2;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 20;
	pubNumKey->set_min_value = -140;
	pubNumKey->set_step =(double)itfomtSaveValue.ps_gain2_step;
	pubNumKey->set_value =(double)itfomtSaveValue.ps_gain2;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasic;
	pubNumKey->set_value_fun = itfomtSetGain2;
	pubNumKey->topObjBck = NULL;
	pubNumKey->numObj = itfomt_basic->itfomtlist_now_ptr->objNumLab;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &itfomt_basic->itfomtObjBckNumStyle1;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 30;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = itfomt_basic->itfomtlist_now_ptr->objNumBck;
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

static void itfomtSetLevTrigger(uint8_t style)
{
	itfomtSaveValue.triggerLev = (float)pubNumKey->set_value;
	itfomtSaveValue.triggerLev_step = (float)pubNumKey->set_step;
	if(style == 1)return;
	itfomtSaveValue.triSwi_flag = true;
	itf_set_itfomt_LevTrigger(itfomtSaveValue.triggerLev,itfomtSaveValue.triSwi_flag,1);
	itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);
}

static void itfomtSetLevTrigEnterFun(void )
{
//	printf_str("1111111111");
	itfomtSaveValue.triSwi_flag = true;
	itf_set_itfomt_LevTrigger(itfomtSaveValue.triggerLev,itfomtSaveValue.triSwi_flag,1);
}
void itfomtLevTrigDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 3;
	pubNumKey->data_accuracy.decimal_long = 2;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 20;
	pubNumKey->set_min_value = -160;
	pubNumKey->set_step =(double)itfomtSaveValue.triggerLev_step;
	pubNumKey->set_value =(double)itfomtSaveValue.triggerLev;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasic;
	pubNumKey->set_value_fun = itfomtSetLevTrigger;
	pubNumKey->topObjBck = NULL;
	pubNumKey->numObj = itfomt_basic->itfomtlist_now_ptr->objNumLab;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &itfomt_basic->itfomtObjBckNumStyle1;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 30;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = itfomt_basic->itfomtlist_now_ptr->objNumBck;
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

/**********************************************/
static void itfomtSetLevAverTimes(uint8_t style)
{
	itfomtSaveValue.AverTimes = (float)pubNumKey->set_value;
	itfomtSaveValue.AverTimes_step = (float)pubNumKey->set_step;
	if(style == 1)return;
	itf_set_itfomt_AverTimes(itfomtSaveValue.AverTimes);
	itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);
}
void itfomtAverTimesDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 5;
	pubNumKey->data_accuracy.decimal_long = 0;
	pubNumKey->data_accuracy.bufsize_long = 5;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =false;
	pubNumKey->set_max_value = 20;
	pubNumKey->set_min_value = 1.0;
	pubNumKey->set_step =itfomtSaveValue.AverTimes_step;
	pubNumKey->set_value =itfomtSaveValue.AverTimes;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasic;
	pubNumKey->set_value_fun = itfomtSetLevAverTimes;
	pubNumKey->topObjBck = NULL;
	pubNumKey->numObj = itfomt_basic->itfomtlist_now_ptr->objNumLab;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &itfomt_basic->itfomtObjBckNumStyle1;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 30;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = itfomt_basic->itfomtlist_now_ptr->objNumBck;
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}

/**********************************************/
static void itfomtSetablen(uint8_t style)
{
	itfomtSaveValue.ablen = (float)pubNumKey->set_value;
	itfomtSaveValue.ablen_step = (float)pubNumKey->set_step;
	if(style == 1)return;
	itfomt_basic->itfomtlist_now_ptr->funInitNumKey(1);
}

void itfomtablenDgtKeyInit(uint8_t style)
{
	pubNumKey->data_accuracy.interger_long = 4;
	pubNumKey->data_accuracy.decimal_long = 2;
	pubNumKey->data_accuracy.bufsize_long = 7;
	pubNumKey->data_redefine_uint = false;
	pubNumKey->data_symbol =true;
	pubNumKey->set_max_value = 1000;
	pubNumKey->set_min_value = 0.01;
	pubNumKey->set_step =(float)itfomtSaveValue.ablen_step;
	pubNumKey->set_value =(float)itfomtSaveValue.ablen;
	pubNumKey->exit_refresh_button = itfomtExitNumKeyBasic;
	pubNumKey->set_value_fun = itfomtSetablen;
	pubNumKey->topObjBck = NULL;
	pubNumKey->numObj = itfomt_basic->itfomtlist_now_ptr->objNumLab;
	pubNumKey->unitObj = NULL;
	pubNumKey->now_num_style = &itfomt_basic->itfomtObjBckNumStyle1;
	pubNumKey->Str_pubMainMenuVFO = &itfomtMainMenuVFO;
	pubNumKey->pubdgtbtn = &itfomtDgtBtn;
	pubNumKey->pubMainMenu =&itfomtMainMenu;
	pubNumKey->align_style = 30;
	pubNumKey->enableDisStr = false;
	pubNumKey->enableNumUnitBck = true;
	pubNumKey->numUnitBck_obj = itfomt_basic->itfomtlist_now_ptr->objNumBck;
	if(style == 0)
	{
		pub_numkey_init();
	}
	else
	{
		other_pubnumkey_enterinit();
	}
}
extern int itfomtRefPortMenu5(void * param);
extern void itfomtButtonRefClear_port(void);
static void itfomtPortSet(uint8_t style)
{
	itfomtButtonRefClear_port();
	itfomtMenStrInitOnlyChgFun(&itfomtDgtBtn.Enter,KEY_NOR_ENTER_DOWN,itfomtRefPortMenu5);
}



