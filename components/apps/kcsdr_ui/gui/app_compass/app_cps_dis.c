#include "app_cps_dis.h"
#include "zq_CV.h"
#define base_cps_lev_H 50
#define base_cps_Tilt_pos 80

#define base_img_size_x 288
#define base_img_size_y 282
#define base_img_x 0
#define base_img_y 0

#define base_img_r 122
#define base_zero_x base_img_x+base_img_size_x/2+1
#define base_zero_y base_img_y+base_img_r + 19

static void dis_pic(void);
static void drawing_phase(float phase);
static void cpsLevCrtObj(void);
static void cpsLevCrtStyle(void);
static void cpsTiltAngleCrtObj(void);
static void cpsRollAngleCrtObj(void);
static void cps_rollPinCrtObj(void);
Compass_str_t * Compass = NULL;

int compass_obj_Exit(void* param)
{
	if(Compass->compass_task != NULL)
	{
		lv_task_del(Compass->compass_task);
		Compass->compass_task = NULL;
	}
	lv_obj_del(Compass->bck_obj1);
	free(Compass);
	Compass = NULL;
	return 0;
}
static void cps_dis_pin_crt_obj(void)
{
	dis_pic();//创建图片背景
//
	Compass->cps_n.bck = lv_obj_create(Compass->img_sym,NULL);//创建北方背景
	lv_obj_set_size(Compass->cps_n.bck, 9,16);
	lv_obj_set_pos(Compass->cps_n.bck,141,20);
	lv_obj_set_style(Compass->cps_n.bck, &Compass->cps_style);

	Compass->cps_n.num = lv_label_create(Compass->cps_n.bck,NULL);//创建北方文字
	lv_label_set_text(Compass->cps_n.num,"N");
	lv_obj_align(Compass->cps_n.num,Compass->cps_n.bck,LV_ALIGN_CENTER,0,0);
	lv_obj_set_style(Compass->cps_n.num, &Compass->cps_style);

	Compass->cps_e.bck = lv_obj_create(Compass->img_sym,NULL);//创建东方背景
	lv_obj_set_size(Compass->cps_e.bck, 10,16);
	lv_obj_set_pos(Compass->cps_e.bck,258,134);
	lv_obj_set_style(Compass->cps_e.bck, &Compass->cps_style);

	Compass->cps_e.num = lv_label_create(Compass->cps_e.bck,NULL);//创建东方文字
	lv_label_set_text(Compass->cps_e.num,"E");
	lv_obj_align(Compass->cps_e.num,Compass->cps_e.bck,LV_ALIGN_CENTER,0,0);
	lv_obj_set_style(Compass->cps_e.num, &Compass->cps_style);

	Compass->cps_s.bck = lv_obj_create(Compass->img_sym,NULL);//创建南方背景
	lv_obj_set_size(Compass->cps_s.bck, 10,16);
	lv_obj_set_pos(Compass->cps_s.bck,141,247);
	lv_obj_set_style(Compass->cps_s.bck, &Compass->cps_style);

	Compass->cps_s.num = lv_label_create(Compass->cps_s.bck,NULL);//创建南方文字
	lv_label_set_text(Compass->cps_s.num,"S");
	lv_obj_align(Compass->cps_s.num,Compass->cps_s.bck,LV_ALIGN_CENTER,-1,0);
	lv_obj_set_style(Compass->cps_s.num, &Compass->cps_style);


	Compass->cps_w.bck = lv_obj_create(Compass->img_sym,NULL);//创建西方文字
	lv_obj_set_size(Compass->cps_w.bck, 12,16);
	lv_obj_set_pos(Compass->cps_w.bck,24,134);
	lv_obj_set_style(Compass->cps_w.bck, &Compass->cps_style);

	Compass->cps_w.num = lv_label_create(Compass->cps_w.bck,NULL);//创建西方文字west
	lv_label_set_text(Compass->cps_w.num,"W");
	lv_obj_align(Compass->cps_w.num,Compass->cps_w.bck,LV_ALIGN_CENTER,-1,0);
	lv_obj_set_style(Compass->cps_w.num, &Compass->cps_style);


	Compass->cps_line_obj = lv_line_create(Compass->img_sym, NULL);//创建指针对象
	lv_line_set_style(Compass->cps_line_obj, &Compass->cps_lineN_style);
	Compass->cps_line_obj1 = lv_line_create(Compass->img_sym, NULL);//创建指针对象
	lv_line_set_style(Compass->cps_line_obj1, &Compass->cps_lineS_style);

	Compass->cps_RollLine_obj = lv_line_create(Compass->imgRoll_sym, NULL);//创建指针对象
	lv_line_set_style(Compass->cps_RollLine_obj, &Compass->cps_lineN_style);
//
	drawing_phase(0);//创建初始指针相位
}
//
////static void compass_canvas_l(void);
void cps_dis_crt_obj(void)
{
	if(Compass == NULL)
	{
		Compass = (Compass_str_t*)malloc(sizeof(Compass_str_t));
		memset(Compass, 0, sizeof(Compass_str_t));
	}
//
	lv_style_copy(&Compass->bck_top_style, &lv_style_plain);//蓝色背景白色字体
	Compass->bck_top_style.body.main_color=LV_COLOR_MAKE(0x3A, 0x5F, 0xCD);
	Compass->bck_top_style.body.grad_color=LV_COLOR_MAKE(0x3A, 0x5F, 0xCD);
	Compass->bck_top_style.text.color=LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
//
	lv_style_copy(&Compass->bck_style, &lv_style_plain);//黑色背景白色字体
	Compass->bck_style.body.main_color=LV_COLOR_MAKE(0x00, 0x00, 0x00);
	Compass->bck_style.body.grad_color=LV_COLOR_MAKE(0x00, 0x00, 0x00);
	Compass->bck_style.text.color=LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);//黑色

	Compass->bck_style.text.letter_space = 2;
	Compass->bck_style.text.line_space = 1;
	Compass->bck_style.line.width = 5;
	Compass->bck_style.line.color = LV_COLOR_MAKE(0xFF, 0x00, 0x00);
	Compass->bck_style.body.empty = false;
	Compass->bck_style.body.border.opa = LV_OPA_100;
	Compass->bck_style.body.border.width = 0;
	Compass->bck_style.body.padding.hor = 4;
	Compass->bck_style.body.padding.ver = -3;
	Compass->bck_style.body.radius = 6;
	Compass->bck_style.body.border.part = LV_BORDER_BOTTOM;


	lv_style_copy(&Compass->cps_mHpa_style,&lv_style_plain);
	Compass->cps_mHpa_style.body.shadow.width = 0;
	Compass->cps_mHpa_style.line.color = LV_COLOR_MAKE(0x36, 0x36, 0x36);//浅灰色
//	Compass->cps_mHpa_style.body.main_color = LV_COLOR_WHITE;
//	Compass->cps_mHpa_style.body.grad_color = LV_COLOR_WHITE;
	Compass->cps_mHpa_style.body.border.color = LV_COLOR_WHITE;//银色
	Compass->cps_mHpa_style.body.border.width = 2;
	Compass->cps_mHpa_style.body.shadow.color = LV_COLOR_BLACK;
//	Compass->cps_mHpa_style.text.color = LV_COLOR_BLACK;
//	Compass->cps_mHpa_style.text.font = &kcfont30_genp;
	Compass->cps_mHpa_style.text.line_space = 2 * LV_DOWNSCALE;
	Compass->cps_mHpa_style.text.letter_space = 1 * LV_DOWNSCALE;
	Compass->cps_mHpa_style.line.width = 1 ;
	Compass->cps_mHpa_style.body.radius = 0;
	Compass->cps_mHpa_style.body.main_color = LV_COLOR_BLACK;
	Compass->cps_mHpa_style.body.grad_color = LV_COLOR_BLACK;
	Compass->cps_mHpa_style.text.color = LV_COLOR_WHITE;
	Compass->cps_mHpa_style.text.font = &kcfont40_genp;


	lv_style_copy(&Compass->cps_style, &lv_style_plain);//蓝色背景白色字体
	Compass->cps_style.body.main_color=LV_COLOR_MAKE(0x00, 0x00, 0x00);
	Compass->cps_style.body.grad_color=LV_COLOR_MAKE(0x00, 0x00, 0x00);
	Compass->cps_style.text.color= LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	Compass->cps_style.line.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);

	lv_style_copy(&Compass->cpsRealMsg_style, &Compass->cps_style);//蓝色背景白色字体
	Compass->cpsRealMsg_style.text.font = & kcfont30_genp;

	lv_style_copy(&Compass->cpsDegreeMsg_style, &Compass->cps_style);//显示度数
	Compass->cpsDegreeMsg_style.text.font = & kcfont40_genp;

	lv_style_copy(&Compass->cps_lineN_style, &Compass->cps_style);//指针的风格
	Compass->cps_lineN_style.line.color = LV_COLOR_MAKE(0xFF, 0x00, 0x00);
	lv_style_copy(&Compass->cps_lineS_style, &Compass->cps_style);//指针的风格
	Compass->cps_lineS_style.line.color = LV_COLOR_MAKE(0x00, 0x00, 0xFF);

//	Compass->cps_lineS_style.body.main_color=LV_COLOR_MAKE(0xFF, 0x00, 0x00);
//	Compass->cps_lineS_style.body.grad_color=LV_COLOR_MAKE(0xFF, 0x00, 0x00);

//	Compass->bck_top_obj = lv_obj_create(cps_init_str->father_obj,NULL);//创建头背景
//	lv_obj_set_size(Compass->bck_top_obj, 800, 30);
//	lv_obj_set_pos(Compass->bck_top_obj,0,0);
//	lv_obj_set_style(Compass->bck_top_obj, &Compass->bck_top_style);

//	Compass->txt_top_obj =  lv_label_create(Compass->bck_top_obj, NULL);//创建头文字
//	lv_label_set_text(Compass->txt_top_obj, config_cp_lan_sys_Compass[str_cps.en_lan][APP_CPS_NM]);
//	lv_obj_set_style(Compass->txt_top_obj, &Compass->bck_top_style);
//	lv_obj_set_pos(Compass->txt_top_obj, 10 , 4);

	Compass->bck_obj1 = lv_obj_create(cps_init_str->father_obj,NULL);//创建总背景
	lv_obj_set_size(Compass->bck_obj1, 800, 420);
	lv_obj_set_pos(Compass->bck_obj1,0,0);
	lv_obj_set_style(Compass->bck_obj1, &Compass->bck_style);

//	Compass->canvas_compass_l = lv_obj_create(Compass->bck_obj1,NULL);//创建左边背景
//	lv_obj_set_size(Compass->canvas_compass_l, 500,420);
//	lv_obj_set_pos(Compass->canvas_compass_l,0,0);
//	lv_obj_set_style(Compass->canvas_compass_l, &Compass->bck_style);

	Compass->canvas_compass_r = lv_obj_create(Compass->bck_obj1,NULL);//创创建右边背景
	lv_obj_set_size(Compass->canvas_compass_r, 300,420);
	lv_obj_set_pos(Compass->canvas_compass_r,501,0);
	lv_obj_set_style(Compass->canvas_compass_r, &Compass->bck_style);

	cps_dis_pin_crt_obj();



	Compass->cps_realMsg.bck = lv_obj_create(Compass->canvas_compass_r,NULL);//创建实时度数背景
	lv_obj_set_size(Compass->cps_realMsg.bck, 299,47);
	lv_obj_set_pos(Compass->cps_realMsg.bck,0,283 + base_img_y + base_cps_lev_H + 37);
	lv_obj_set_style(Compass->cps_realMsg.bck, &Compass->cps_style);

	Compass->cps_realMsg.num = lv_label_create(Compass->cps_realMsg.bck,NULL);//创建实时度数
	lv_label_set_text(Compass->cps_realMsg.num,"0");
	lv_obj_align(Compass->cps_realMsg.num,Compass->cps_realMsg.bck,LV_ALIGN_CENTER,0,0);
	lv_obj_set_style(Compass->cps_realMsg.num, &Compass->cpsRealMsg_style);
	lv_label_set_recolor(Compass->cps_realMsg.num, true);

	Compass->cps_degreeMsg.bck = lv_obj_create(Compass->canvas_compass_r,NULL);//创建实时度数背景
	lv_obj_set_size(Compass->cps_degreeMsg.bck, 299,47);
	lv_obj_set_pos(Compass->cps_degreeMsg.bck,0,283 + base_img_y + base_cps_lev_H);
	lv_obj_set_style(Compass->cps_degreeMsg.bck, &Compass->cps_style);

	Compass->cps_degreeMsg.num = lv_label_create(Compass->cps_degreeMsg.bck,NULL);//创建实时度数
	lv_label_set_text(Compass->cps_degreeMsg.num,"0°");
	lv_obj_align(Compass->cps_degreeMsg.num,Compass->cps_degreeMsg.bck,LV_ALIGN_CENTER,0,0);
	lv_obj_set_style(Compass->cps_degreeMsg.num, &Compass->cpsDegreeMsg_style);
	lv_label_set_recolor(Compass->cps_degreeMsg.num, true);


	Compass->cps_rollMsg.bck = lv_obj_create(Compass->bck_obj1,NULL);//创建实时度数背景
	lv_obj_set_size(Compass->cps_rollMsg.bck, 299,47);
	lv_obj_set_pos(Compass->cps_rollMsg.bck,140,283 + base_img_y + base_cps_lev_H + 37);
	lv_obj_set_style(Compass->cps_rollMsg.bck, &Compass->cps_style);

	Compass->cps_rollMsg.num = lv_label_create(Compass->cps_rollMsg.bck,NULL);//创建实时度数
	lv_label_set_text(Compass->cps_rollMsg.num,cps_lg_rollAngle[str_cps.en_lan][APP_CPS_NM]);
	lv_obj_align(Compass->cps_rollMsg.num,Compass->cps_rollMsg.bck,LV_ALIGN_CENTER,0,0);
	lv_obj_set_style(Compass->cps_rollMsg.num, &Compass->cpsRealMsg_style);
	lv_label_set_recolor(Compass->cps_rollMsg.num, true);

	Compass->cps_rollDegreeMsg.bck = lv_obj_create(Compass->bck_obj1,NULL);//创建实时度数背景
	lv_obj_set_size(Compass->cps_rollDegreeMsg.bck, 299,47);
	lv_obj_set_pos(Compass->cps_rollDegreeMsg.bck,150,283 + base_img_y + base_cps_lev_H);
	lv_obj_set_style(Compass->cps_rollDegreeMsg.bck, &Compass->cps_style);

	Compass->cps_rollDegreeMsg.num = lv_label_create(Compass->cps_rollDegreeMsg.bck,NULL);//创建实时度数
	lv_label_set_text(Compass->cps_rollDegreeMsg.num,"0°");
	lv_obj_align(Compass->cps_rollDegreeMsg.num,Compass->cps_rollDegreeMsg.bck,LV_ALIGN_CENTER,0,0);
	lv_obj_set_style(Compass->cps_rollDegreeMsg.num, &Compass->cpsDegreeMsg_style);
	lv_label_set_recolor(Compass->cps_rollDegreeMsg.num, true);

//	Compass->cps_calMsg.bck = lv_obj_create(Compass->canvas_compass_r,NULL);//创建需要校准的背景
//	lv_obj_set_size(Compass->cps_calMsg.bck, 299,30);
//	lv_obj_set_pos(Compass->cps_calMsg.bck,0,331);
//	lv_obj_set_style(Compass->cps_calMsg.bck, &Compass->cps_style);
//
//	Compass->cps_calMsg.num = lv_label_create(Compass->cps_calMsg.bck,NULL);//创建需要校准的文字
//	lv_label_set_text(Compass->cps_calMsg.num,"0");
//	lv_obj_align(Compass->cps_calMsg.num,Compass->cps_calMsg.bck,LV_ALIGN_CENTER,0,0);
//	lv_obj_set_style(Compass->cps_calMsg.num, &Compass->cps_style);
//	lv_label_set_recolor(Compass->cps_calMsg.num, true);
//	lv_obj_set_hidden(Compass->cps_calMsg.num, true);

	Compass->cps_mBckObj = lv_obj_create(Compass->bck_obj1,NULL);//创建实时度数背景
	lv_obj_set_size(Compass->cps_mBckObj, (500-(base_cps_lev_H + base_cps_Tilt_pos))/2,base_cps_lev_H);
	lv_obj_set_pos(Compass->cps_mBckObj,base_cps_lev_H + base_cps_Tilt_pos,0);
	lv_obj_set_style(Compass->cps_mBckObj, &Compass->cps_mHpa_style);

	/******************Alt*********************/
	Compass->altMenu_obj = lv_label_create(Compass->cps_mBckObj ,NULL);//高度头
	lv_obj_set_style(Compass->altMenu_obj,&Compass->cps_mHpa_style);
	lv_label_set_text(Compass->altMenu_obj,cps_lg_altitude1[str_cps.en_lan][APP_CPS_NM]);
	lv_obj_align(Compass->altMenu_obj,Compass->cps_mBckObj,LV_ALIGN_IN_LEFT_MID,5,0);

	Compass->altNum_obj = lv_label_create(Compass->cps_mBckObj ,NULL);//高度
	lv_obj_set_style(Compass->altNum_obj,&Compass->cps_mHpa_style);


	Compass->cps_phaBckObj = lv_obj_create(Compass->bck_obj1,NULL);//创建实时度数背景
	lv_obj_set_size(Compass->cps_phaBckObj, (500-(base_cps_lev_H + base_cps_Tilt_pos))/2+3,base_cps_lev_H);
	lv_obj_set_pos(Compass->cps_phaBckObj,base_cps_lev_H + base_cps_Tilt_pos + (500-(base_cps_lev_H + base_cps_Tilt_pos))/2 - 2,0);
	lv_obj_set_style(Compass->cps_phaBckObj, &Compass->cps_mHpa_style);

	/******************press*********************/
	Compass->pressMenu_obj = lv_label_create(Compass->cps_phaBckObj ,NULL);//气压头
	lv_obj_set_style(Compass->pressMenu_obj,&Compass->cps_mHpa_style);
	lv_label_set_text(Compass->pressMenu_obj,cps_lg_pressure1[str_cps.en_lan][APP_CPS_NM]);
	lv_obj_align(Compass->pressMenu_obj,Compass->cps_phaBckObj,LV_ALIGN_IN_LEFT_MID,5,0);
	Compass->pressNum_obj = lv_label_create(Compass->bck_obj1,NULL);//气压
	lv_obj_set_style(Compass->pressNum_obj,&Compass->cps_mHpa_style);

	cpsLevCrtStyle();
	cpsLevCrtObj();
	cpsTiltAngleCrtObj();
//	cpsRollAngleCrtObj();

//	cps_rollPinCrtObj();
}

//
/******************************
 *
 *
 *NEW OBJ
 *
 *
 *********************************/
#include "math.h"
extern const uint8_t img_map[];
//ZqImage  src_pic = {
//		base_img_size_x,// int width;
//		base_img_size_y,// int height;
//	    4,// int channels;
//	    NULL,//unsigned char* imageData;
//};
//
//ZqImage  des_pic = {
//		base_img_size_x,// int width;
//		base_img_size_y,// int height;
//	    4,// int channels;
//	    NULL,//unsigned char* imageData;
//};
//static void cps_pic_init(void)
//{
//	if(des_pic.imageData == NULL)
//	{
//		des_pic.imageData = ( unsigned char*)malloc(sizeof(unsigned char)*des_pic.width*des_pic.height*des_pic.channels);
//	}
//	src_pic.imageData = img_map;
//}
//void refresh_cps_pic(uint16_t phase)
//{
////	ZqImage* imrotate(ZqImage* bmpImg,int Angle,ZqImage* bmpImgRot)
//	imrotate(&src_pic,(int)phase,&des_pic);//旋转原始图像73°
////	refreshdis_pic(des_pic.imageData);
//	Compass->img_style.data = des_pic.imageData;	/*Pointer the array of image pixels.*/
//	lv_img_set_src(Compass->img_sym,&Compass->img_style);
//}



static void dis_pic(void)
{
	Compass->img_style.header.w = base_img_size_x,			/*Image width in pixel count*/
	Compass->img_style.header.h = base_img_size_y,			/*Image height in pixel count*/

	Compass->img_style.data = img_map;	/*Pointer the array of image pixels.*/
	Compass->img_style.header.always_zero = 0;
	Compass->img_style.data_size = base_img_size_x * base_img_size_y * LV_COLOR_SIZE / 8;
	Compass->img_style.header.cf = LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED;

	Compass->img_sym = lv_img_create(Compass->canvas_compass_r,NULL);
	lv_img_set_src(Compass->img_sym,&Compass->img_style);
	lv_obj_set_pos(Compass->img_sym,base_img_x,base_img_y + base_cps_lev_H);
	lv_obj_set_size(Compass->img_sym,base_img_size_x,base_img_size_y);

	Compass->imgRoll_style.header.w = base_img_size_x,			/*Image width in pixel count*/
	Compass->imgRoll_style.header.h = base_img_size_y,			/*Image height in pixel count*/

	Compass->imgRoll_style.data = img_map;	/*Pointer the array of image pixels.*/
	Compass->imgRoll_style.header.always_zero = 0;
	Compass->imgRoll_style.data_size = base_img_size_x * base_img_size_y * LV_COLOR_SIZE / 8;
	Compass->imgRoll_style.header.cf = LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED;

	Compass->imgRoll_sym = lv_img_create(Compass->bck_obj1,NULL);
	lv_img_set_src(Compass->imgRoll_sym,&Compass->imgRoll_style);
	lv_obj_set_pos(Compass->imgRoll_sym,base_img_x+150,base_img_y + base_cps_lev_H);
	lv_obj_set_size(Compass->imgRoll_sym,base_img_size_x,base_img_size_y);

//	cps_pic_init();
}
//
//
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
/*drawing_phase_spec 根据相位画箭头
 *phase ,当前的相位偏差，
 *line_obj，当前的对象，
 *style 选择风格，是显示相位还是显示方向，显示方向的话，方向刚好取反，0-》正常相位。1-》去反，
 */
static void drawing_phase1(float phase,lv_obj_t * line_obj ,uint8_t style)
{
	if(phase > 360  || phase < -360)
	{
		phase = 90;
	}
//	printf_str("Phase = %f \n",phase);
	float new_phase = phase;
	if(style == 1)
	{
		if(phase < 180)
		{
			new_phase = phase + 180;
		}
		else
		{
			new_phase = phase - 180;
		}
	}
	uint16_t x0 = base_zero_x,x1 = base_zero_x;
	uint16_t y0 = base_zero_y,y1 = base_zero_y;

	uint16_t x2 = base_zero_x,x3 = base_zero_x;
	uint16_t y2 = base_zero_y,y3 = base_zero_y;
	uint16_t r = base_img_r,r1 = base_img_r - 7;

	x1 = (uint16_t)(x0 + r * cos(new_phase * 3.14159265 /180));
	y1 = (uint16_t)(y0 + r * sin(new_phase * 3.14159265 /180));

	x2 = (uint16_t)(x0 + r1 * cos((new_phase+3) * 3.14159265 /180));
	y2 = (uint16_t)(y0 + r1 * sin((new_phase+3) * 3.14159265 /180));

	x3 = (uint16_t)(x0 + r1 * cos((new_phase-3) * 3.14159265 /180));
	y3 = (uint16_t)(y0 + r1 * sin((new_phase-3) * 3.14159265 /180));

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

/*drawing_phase_spec 根据相位画箭头
 *phase ,当前的相位偏差，
 *line_obj，当前的对象，
 *style 选择风格，是显示相位还是显示方向，显示方向的话，方向刚好取反，0-》正常相位。1-》去反，
 */
static void drawing_phase1_1(float phase,lv_obj_t * line_obj ,uint8_t style)
{
	if(phase > 360  || phase < -360)
	{
		phase = 90;
	}
//	printf_str("Phase = %f \n",phase);
	float new_phase = phase;
	if(style == 1)
	{
		if(phase < 180)
		{
			new_phase = phase + 180;
		}
		else
		{
			new_phase = phase - 180;
		}
	}
	uint16_t x0 = base_zero_x,x1 = base_zero_x;
	uint16_t y0 = base_zero_y,y1 = base_zero_y;

	uint16_t x2 = base_zero_x,x3 = base_zero_x;
	uint16_t y2 = base_zero_y,y3 = base_zero_y;
	uint16_t r = base_img_r,r1 = base_img_r - 7;

	x1 = (uint16_t)(x0 + r * cos(new_phase * 3.14159265 /180));
	y1 = (uint16_t)(y0 + r * sin(new_phase * 3.14159265 /180));

	x2 = (uint16_t)(x1 + r * cos((6 - 180 + new_phase) * 3.14159265 /180));
	y2 = (uint16_t)(y1 + r * sin((6 - 180 + new_phase) * 3.14159265 /180));

	x3 = (uint16_t)(x1 + r * cos((-6 - 180 + new_phase) * 3.14159265 /180));
	y3 = (uint16_t)(y1 + r * sin((-6 - 180 + new_phase) * 3.14159265 /180));


	if(style == 0)
	{
		phase_line_points[0].x = x0;phase_line_points[0].y = y0;
		phase_line_points[1].x = x2;phase_line_points[1].y = y2;
		phase_line_points[2].x = x1;phase_line_points[2].y = y1;
		phase_line_points[3].x = x3;phase_line_points[3].y = y3;
		phase_line_points[4].x = x0;phase_line_points[4].y = y0;
		lv_line_set_points(line_obj , phase_line_points, 5);
	}
	else
	{
		phase_line_points1[0].x = x0;phase_line_points1[0].y = y0;
		phase_line_points1[1].x = x2;phase_line_points1[1].y = y2;
		phase_line_points1[2].x = x1;phase_line_points1[2].y = y1;
		phase_line_points1[3].x = x3;phase_line_points1[3].y = y3;
		phase_line_points1[4].x = x0;phase_line_points1[4].y = y0;
		lv_line_set_points(line_obj , phase_line_points1, 5);
	}
}

static lv_point_t phase_line_points2[5] = {{base_zero_x,base_zero_y},
								   {base_zero_x,base_zero_y},
								   {base_zero_x,base_zero_y},
								   {base_zero_x,base_zero_y},
								   {base_zero_x,base_zero_y},};
/*drawing_phase_spec 根据相位画箭头
 *phase ,当前的相位偏差，
 *line_obj，当前的对象，
 *style 选择风格，是显示相位还是显示方向，显示方向的话，方向刚好取反，0-》正常相位。1-》去反，
 */
static void drawing_phase2(float phase,lv_obj_t * line_obj ,uint8_t style)
{
	if(phase > 360  || phase < -360)
	{
		phase = 90;
	}
//	printf_str("Phase = %f \n",phase);
	float new_phase = phase;
	if(style == 1)
	{
		if(phase < 180)
		{
			new_phase = phase + 180;
		}
		else
		{
			new_phase = phase - 180;
		}
	}
	uint16_t x0 = base_zero_x,x1 = base_zero_x;
	uint16_t y0 = base_zero_y,y1 = base_zero_y;

	uint16_t x2 = base_zero_x,x3 = base_zero_x;
	uint16_t y2 = base_zero_y,y3 = base_zero_y;
	uint16_t r = base_img_r,r1 = base_img_r - 7;

	x1 = (uint16_t)(x0 + r * cos(new_phase * 3.14159265 /180));
	y1 = (uint16_t)(y0 + r * sin(new_phase * 3.14159265 /180));

	x2 = (uint16_t)(x0 + r1 * cos((new_phase+3) * 3.14159265 /180));
	y2 = (uint16_t)(y0 + r1 * sin((new_phase+3) * 3.14159265 /180));

	x3 = (uint16_t)(x0 + r1 * cos((new_phase-3) * 3.14159265 /180));
	y3 = (uint16_t)(y0 + r1 * sin((new_phase-3) * 3.14159265 /180));

//	if(style == 0)
//	{
		phase_line_points2[0].x = x0;phase_line_points2[0].y = y0;
		phase_line_points2[1].x = x1;phase_line_points2[1].y = y1;
		phase_line_points2[2].x = x2;phase_line_points2[2].y = y2;
		phase_line_points2[3].x = x1;phase_line_points2[3].y = y1;
		phase_line_points2[4].x = x3;phase_line_points2[4].y = y3;
		lv_line_set_points(line_obj , phase_line_points2, 5);
//	}
//	else
//	{
//		phase_line_points1[0].x = x0;phase_line_points1[0].y = y0;
//		phase_line_points1[1].x = x1;phase_line_points1[1].y = y1;
//		phase_line_points1[2].x = x2;phase_line_points1[2].y = y2;
//		phase_line_points1[3].x = x1;phase_line_points1[3].y = y1;
//		phase_line_points1[4].x = x3;phase_line_points1[4].y = y3;
//		lv_line_set_points(line_obj , phase_line_points1, 5);
//	}
}
static void drawing_phase(float phase)
{
	float new_phase = phase - 90.0;
	drawing_phase1_1(new_phase,Compass->cps_line_obj,0);
	drawing_phase1_1(new_phase,Compass->cps_line_obj1,1);
}
static void drawing_rollPhase(float phase)
{
	float new_phase = phase - 90.0;
	drawing_phase2(new_phase,Compass->cps_RollLine_obj,0);
}
//
void cpsRefreshPtrMsg(float phase,bool isNeedCal)
{
//	void refresh_cps_pic(uint16_t phase)
//	refresh_cps_pic((uint16_t)phase);
	drawing_phase(phase);
	char baseBuf[10];
	char buf[200];
	uint16_t phase_uint = (uint16_t)(phase + 0.5);
	if(phase_uint == 0)
	{
		snprintf(baseBuf,10,"%s",cps_lg_rightnorth[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint > 0 && phase_uint <= 22)
	{
		snprintf(baseBuf,10,"%s",cps_lg_north[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint > 22 && phase_uint <= 68)
	{
		snprintf(baseBuf,10,"%s",cps_lg_northeast[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint > 68 && phase_uint < 90)
	{
		snprintf(baseBuf,10,"%s",cps_lg_east[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint == 90)
	{
		snprintf(baseBuf,10,"%s",cps_lg_righteast[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint > 90 && phase_uint <=112)
	{
		snprintf(baseBuf,10,"%s",cps_lg_east[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint > 112 && phase_uint <=158)
	{
		snprintf(baseBuf,10,"%s",cps_lg_southeast[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint > 158 && phase_uint < 180)
	{
		snprintf(baseBuf,10,"%s",cps_lg_south[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint == 180)
	{
		snprintf(baseBuf,10,"%s",cps_lg_rightsouth[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint > 180 && phase_uint <= 202)
	{
		snprintf(baseBuf,10,"%s",cps_lg_south[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint > 202 && phase_uint <= 248)
	{
		snprintf(baseBuf,10,"%s",cps_lg_southwest[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint > 248 && phase_uint < 270)
	{
		snprintf(baseBuf,10,"%s",cps_lg_west[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint == 270)
	{
		snprintf(baseBuf,10,"%s",cps_lg_rightwest[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint > 270 && phase_uint <= 292)
	{
		snprintf(baseBuf,10,"%s",cps_lg_west[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint > 292 && phase_uint <= 338)
	{
		snprintf(baseBuf,10,"%s",cps_lg_northwest[str_cps.en_lan][APP_CPS_NM]);
	}
	else if(phase_uint > 338 && phase_uint <= 360)
	{
		snprintf(baseBuf,10,"%s",cps_lg_north[str_cps.en_lan][APP_CPS_NM]);
	}
	else
	{
		snprintf(baseBuf,10,"%s","ERROR");
	}
	if(isNeedCal == true)
	{
//		lv_obj_set_hidden(Compass->cps_calMsg.num, false);
		snprintf(buf,200,"#FF0000 %s(%d°) 需要校准#",baseBuf,phase_uint);
		lv_label_set_text(Compass->cps_realMsg.num,buf);
		lv_obj_align(Compass->cps_realMsg.num,Compass->cps_realMsg.bck,LV_ALIGN_CENTER,0,0);
//		lv_label_set_text(Compass->cps_calMsg.num,"#FF0000 需要校准，请画8字！#");
//		lv_obj_align(Compass->cps_calMsg.num,Compass->cps_calMsg.bck,LV_ALIGN_CENTER,0,0);
	}
	else
	{
		snprintf(buf,200,"%d°",phase_uint);
		lv_label_set_text(Compass->cps_degreeMsg.num,buf);
		lv_obj_align(Compass->cps_degreeMsg.num,Compass->cps_degreeMsg.bck,LV_ALIGN_CENTER,0,0);

		snprintf(buf,200,"%s",baseBuf);
		lv_label_set_text(Compass->cps_realMsg.num,buf);
		lv_obj_align(Compass->cps_realMsg.num,Compass->cps_realMsg.bck,LV_ALIGN_CENTER,0,0);
//		lv_obj_set_hidden(Compass->cps_calMsg.num, true);
	}
}

void rollRefreshPtrMsg(float phase)
{
	char buf[200];
	drawing_rollPhase(phase);
	snprintf(buf,200,"%.2f°",phase);
	lv_label_set_text(Compass->cps_rollDegreeMsg.num,buf);
	lv_obj_align(Compass->cps_rollDegreeMsg.num,Compass->cps_rollDegreeMsg.bck,LV_ALIGN_CENTER,0,0);
}

/**************
 *
 * compass level obj
 *
 *****************/

static lv_point_t cpsLev_line_points_H[267];
static lv_point_t cpsLev_line_points_L[267];
static void cpsLevObjPointInit(void)
{
	int i = 0;
	int H = 10;
	int X_INDEX = 50;
	int base_index = 0;
	for(i = 0;i <= 264;)
	{
//		printf_str("i = %d\n",i);
		cpsLev_line_points_H[i].x = X_INDEX * base_index;
		cpsLev_line_points_H[i].y = 1;
		cpsLev_line_points_L[i].x = X_INDEX * base_index;
		cpsLev_line_points_L[i].y = base_cps_lev_H - 1;
		i++;
		if(base_index % 2 == 1)
		{
			cpsLev_line_points_H[i].x = X_INDEX * base_index;
			cpsLev_line_points_H[i].y = H/2;
			cpsLev_line_points_L[i].x = X_INDEX * base_index;
			cpsLev_line_points_L[i].y = base_cps_lev_H - H/2;
		}
		else
		{
			cpsLev_line_points_H[i].x = X_INDEX * base_index;
			cpsLev_line_points_H[i].y = H;
			cpsLev_line_points_L[i].x = X_INDEX * base_index;
			cpsLev_line_points_L[i].y = base_cps_lev_H - H;
		}
		i++;
		cpsLev_line_points_H[i].x = X_INDEX * base_index;
		cpsLev_line_points_H[i].y = 1;
		cpsLev_line_points_L[i].x = X_INDEX * base_index;
		cpsLev_line_points_L[i].y = base_cps_lev_H - 1;
		i++;
		base_index++;
	}
}
static lv_point_t cpsTilt_line_points_H[255];
static lv_point_t cpsTilt_line_points_L[255];
static void cpsTiltObjPointInit(void)
{
	int i = 0;
	int H = 10;
	int X_INDEX = 50;
	int base_index = 0;
	int base_x = 0;
	for(i = 0;i <= 252;)
	{
//		printf_str("i = %d\n",i);
		cpsTilt_line_points_H[i].x = base_x;
		cpsTilt_line_points_H[i].y = X_INDEX * base_index;
		cpsTilt_line_points_L[i].x = base_cps_lev_H + base_x + base_cps_Tilt_pos;
		cpsTilt_line_points_L[i].y = X_INDEX * base_index;
		i++;
		if(base_index % 2 == 1)
		{
			cpsTilt_line_points_H[i].x = H/2 + base_x;
			cpsTilt_line_points_H[i].y = X_INDEX * base_index;
			cpsTilt_line_points_L[i].x = base_cps_lev_H - H/2  + base_x + base_cps_Tilt_pos;
			cpsTilt_line_points_L[i].y = X_INDEX * base_index;
		}
		else
		{
			cpsTilt_line_points_H[i].x = H + base_x;
			cpsTilt_line_points_H[i].y = X_INDEX * base_index;
			cpsTilt_line_points_L[i].x = base_cps_lev_H - H + base_x + base_cps_Tilt_pos;
			cpsTilt_line_points_L[i].y = X_INDEX * base_index;
		}
		i++;
		cpsTilt_line_points_H[i].x = base_x + base_x;
		cpsTilt_line_points_H[i].y = X_INDEX * base_index;
		cpsTilt_line_points_L[i].x = base_cps_lev_H + base_x + base_cps_Tilt_pos;
		cpsTilt_line_points_L[i].y = X_INDEX * base_index;
		i++;
		base_index++;
	}
}
static lv_point_t cpsRoll_line_points_H[159];
static lv_point_t cpsRoll_line_points_L[159];
static void cpsRollObjPointInit(void)
{
	int i = 0;
	int H = 10;
	int X_INDEX = 50;
	int base_index = 0;
	for(i = 0;i <= 156;)
	{
//		printf_str("i = %d\n",i);
		cpsRoll_line_points_H[i].x = X_INDEX * base_index;
		cpsRoll_line_points_H[i].y = 0;
		cpsRoll_line_points_L[i].x = X_INDEX * base_index;
		cpsRoll_line_points_L[i].y = base_cps_lev_H;
		i++;
		if(base_index % 2 == 1)
		{
			cpsRoll_line_points_H[i].x = X_INDEX * base_index;
			cpsRoll_line_points_H[i].y = H/2;
			cpsRoll_line_points_L[i].x = X_INDEX * base_index;
			cpsRoll_line_points_L[i].y = base_cps_lev_H - H/2;
		}
		else
		{
			cpsRoll_line_points_H[i].x = X_INDEX * base_index;
			cpsRoll_line_points_H[i].y = H;
			cpsRoll_line_points_L[i].x = X_INDEX * base_index;
			cpsRoll_line_points_L[i].y = base_cps_lev_H - H;
		}
		i++;
		cpsRoll_line_points_H[i].x = X_INDEX * base_index;
		cpsRoll_line_points_H[i].y = 0;
		cpsRoll_line_points_L[i].x = X_INDEX * base_index;
		cpsRoll_line_points_L[i].y = base_cps_lev_H;
		i++;
		base_index++;
	}
}
static void cpsLevNumDisCrtObj(void)
{
	int i = 0;
	int X_INDEX = 50;
	for(i = 0;i < 45;i++)
	{
		Compass->cps_lev.NumDisObj[i].bck = lv_obj_create(Compass->cps_lev.bck,NULL);//cps lev back
		lv_obj_set_size(Compass->cps_lev.NumDisObj[i].bck, 50,29);
		lv_obj_set_style(Compass->cps_lev.NumDisObj[i].bck, &Compass->cps_levBckStyle);
		Compass->cps_lev.NumDisObj[i].num = lv_label_create(Compass->cps_lev.NumDisObj[i].bck,NULL);//创建实时度数
		lv_obj_set_style(Compass->cps_lev.NumDisObj[i].num, &Compass->cps_levBckStyle);
	}
	char buf[10];int temp = 0;
	for(i = 0;i < 45;i++)
	{
		lv_obj_set_pos(Compass->cps_lev.NumDisObj[i].bck,-25 + X_INDEX * i * 2,11);
		if(i < 4)
		{
			temp = 320 + i * 10;
		}
		else if(i < 40)
		{
			temp = (i - 4) * 10;
		}
		else
		{
			temp = (i - 40) * 10;
		}
//		printf_str(" temp = %d\n",temp);
		snprintf(buf,10,"%d",temp);
		lv_label_set_text(Compass->cps_lev.NumDisObj[i].num,buf);
		lv_obj_align(Compass->cps_lev.NumDisObj[i].num,Compass->cps_lev.NumDisObj[i].bck,LV_ALIGN_CENTER,0,0);
	}
}
static void cpsTiltNumDisCrtObj(void)
{
	int i = 0;
	int X_INDEX = 50;
	for(i = 0;i < 43;i++)
	{
		Compass->cps_TiltAngle.NumDisObj[i].bck = lv_obj_create(Compass->cps_TiltAngle.bck,NULL);//cps lev back
		lv_obj_set_size(Compass->cps_TiltAngle.NumDisObj[i].bck, 60,29);
		lv_obj_set_style(Compass->cps_TiltAngle.NumDisObj[i].bck, &Compass->cps_levBckStyle);
		Compass->cps_TiltAngle.NumDisObj[i].num = lv_label_create(Compass->cps_TiltAngle.NumDisObj[i].bck,NULL);//创建实时度数
		lv_obj_set_style(Compass->cps_TiltAngle.NumDisObj[i].num, &Compass->cps_levBckStyle);
	}
	char buf[10];int temp = 0;
	for(i = 0;i < 43;i++)
	{
		lv_obj_set_pos(Compass->cps_TiltAngle.NumDisObj[i].bck,(base_cps_Tilt_pos + 50)/2-30,-14 + X_INDEX * i * 2);
		if(i < 3)
		{
			temp = -150 - i * 10;
		}
		else if(i < 40)
		{
			temp = 180 - (i - 3) * 10;
		}
		else
		{
			temp = 170 - (i - 40) * 10;
		}
//		printf_str(" temp = %d\n",temp);
		snprintf(buf,10,"%d",temp);
		lv_label_set_text(Compass->cps_TiltAngle.NumDisObj[i].num,buf);
		lv_obj_align(Compass->cps_TiltAngle.NumDisObj[i].num,Compass->cps_TiltAngle.NumDisObj[i].bck,LV_ALIGN_CENTER,0,0);
	}
}
static void cpsRollNumDisCrtObj(void)
{
	int i = 0;
	int X_INDEX = 50;
	for(i = 0;i < 27;i++)
	{
		Compass->cps_RollAngle.NumDisObj[i].bck = lv_obj_create(Compass->cps_RollAngle.bck,NULL);//cps lev back
		lv_obj_set_size(Compass->cps_RollAngle.NumDisObj[i].bck, 50,29);
		lv_obj_set_style(Compass->cps_RollAngle.NumDisObj[i].bck, &Compass->cps_levBckStyle);
		Compass->cps_RollAngle.NumDisObj[i].num = lv_label_create(Compass->cps_RollAngle.NumDisObj[i].bck,NULL);//创建实时度数
		lv_obj_set_style(Compass->cps_RollAngle.NumDisObj[i].num, &Compass->cps_levBckStyle);
	}
	char buf[10];int temp = 0;
	for(i = 0;i < 27;i++)
	{
		lv_obj_set_pos(Compass->cps_RollAngle.NumDisObj[i].bck,-25 + X_INDEX * i * 2,11);
		if(i < 4)
		{
			temp = 50 + i * 10;
		}
		else if(i < 23)
		{
			temp = -90 + (i - 4) * 10;
		}
		else
		{
			temp = -80 + (i - 23) * 10;
		}
//		printf_str(" temp = %d\n",temp);
		snprintf(buf,10,"%d",temp);
		lv_label_set_text(Compass->cps_RollAngle.NumDisObj[i].num,buf);
		lv_obj_align(Compass->cps_RollAngle.NumDisObj[i].num,Compass->cps_RollAngle.NumDisObj[i].bck,LV_ALIGN_CENTER,0,0);
	}
}
void cpsLevCrtObjRefresh(uint16_t phase)
{
	lv_obj_set_pos(Compass->cps_lev.bck,-250 - 10 * phase,0);
	char buf[10];
	snprintf(buf,10,"%d",phase);
	lv_label_set_text(Compass->cps_lev.NumDisplayNowObj.num,buf);
	lv_obj_align(Compass->cps_lev.NumDisplayNowObj.num,Compass->cps_lev.NumDisplayNowObj.bck,LV_ALIGN_CENTER,0,0);
}

void cpsTiltCrtObjRefresh(float phase)
{
	lv_obj_set_pos(Compass->cps_TiltAngle.bck,0,-90 - 10 * (180 - phase));
	char buf[10];
	snprintf(buf,10,"%.2f",phase);
	lv_label_set_text(Compass->cps_TiltAngle.NumDisplayNowObj.num,buf);
	lv_obj_align(Compass->cps_TiltAngle.NumDisplayNowObj.num,Compass->cps_TiltAngle.NumDisplayNowObj.bck,LV_ALIGN_CENTER,0,0);
}


void cpsRollCrtObjRefresh(int16_t phase)
{
	lv_obj_set_pos(Compass->cps_RollAngle.bck,0 - 10 * (phase + 90),420 - base_cps_lev_H);
	char buf[10];
	snprintf(buf,10,"%d",phase);
	lv_label_set_text(Compass->cps_RollAngle.NumDisplayNowObj.num,buf);
	lv_obj_align(Compass->cps_RollAngle.NumDisplayNowObj.num,Compass->cps_RollAngle.NumDisplayNowObj.bck,LV_ALIGN_CENTER,0,0);
}

static void cpsLevCrtStyle(void)
{
	lv_style_copy(&Compass->cps_levBckStyle, &Compass->cps_style);//指针的风格
	Compass->cps_levBckStyle.body.main_color=LV_COLOR_MAKE(0x00, 0x00, 0x00);
	Compass->cps_levBckStyle.body.grad_color=LV_COLOR_MAKE(0x00, 0x00, 0x00);
	Compass->cps_levBckStyle.body.opa = 0;
	Compass->cps_levBckStyle.text.font = &kcfont30_genp;

	lv_style_copy(&Compass->tilt_Hdis_style, &Compass->cps_style);//指针的风格
	Compass->tilt_Hdis_style.body.main_color=LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	Compass->tilt_Hdis_style.body.grad_color=LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	Compass->tilt_Hdis_style.body.opa = 125;
	Compass->tilt_Hdis_style.text.font = &kcfont30_genp;


	lv_style_copy(&Compass->cps_levRealNumStyle, &lv_style_btn_ina);//指针的风格
//	Compass->cps_levRealNumStyle.body.main_color=LV_COLOR_MAKE(0x00, 0xFF, 0x00);
//	Compass->cps_levRealNumStyle.body.grad_color=LV_COLOR_MAKE(0x00, 0xFF, 0x00);
	Compass->cps_levRealNumStyle.text.font = &kcfont40_genp;
	Compass->cps_levRealNumStyle.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
}
static void cpsLevCrtObj(void)
{
	cpsLevObjPointInit();

	Compass->cps_lev.bck = lv_obj_create(Compass->canvas_compass_r,NULL);//cps lev back
	lv_obj_set_size(Compass->cps_lev.bck, 4400,base_cps_lev_H);
	lv_obj_set_pos(Compass->cps_lev.bck,-250,0);
	lv_obj_set_style(Compass->cps_lev.bck, &Compass->cps_levBckStyle);

	Compass->cps_lev.H_line = lv_line_create(Compass->cps_lev.bck, NULL);//创建指针对象
	lv_line_set_style(Compass->cps_lev.H_line, &Compass->cps_style);
	Compass->cps_lev.L_line = lv_line_create(Compass->cps_lev.bck, NULL);//创建指针对象
	lv_line_set_style(Compass->cps_lev.L_line, &Compass->cps_style);

	lv_line_set_points(Compass->cps_lev.H_line , cpsLev_line_points_H, 267);
	lv_line_set_points(Compass->cps_lev.L_line , cpsLev_line_points_L, 267);

	cpsLevNumDisCrtObj();

	Compass->cps_lev.NumDisplayNowObj.bck = lv_obj_create(Compass->bck_obj1,NULL);//cps lev back
	lv_obj_set_size(Compass->cps_lev.NumDisplayNowObj.bck, 70,42);
	lv_obj_set_style(Compass->cps_lev.NumDisplayNowObj.bck, &Compass->cps_levRealNumStyle);
	lv_obj_set_pos(Compass->cps_lev.NumDisplayNowObj.bck,615,4);

	Compass->cps_lev.NumDisplayNowObj.num = lv_label_create(Compass->cps_lev.NumDisplayNowObj.bck,NULL);//创建实时度数
	lv_obj_set_style(Compass->cps_lev.NumDisplayNowObj.num, &Compass->cps_levRealNumStyle);
	lv_label_set_text(Compass->cps_lev.NumDisplayNowObj.num,"0");
	lv_obj_align(Compass->cps_lev.NumDisplayNowObj.num,Compass->cps_lev.NumDisplayNowObj.bck,LV_ALIGN_CENTER,0,0);
//	cpsLevCrtObjRefresh(100);
}

static void cpsTiltAngleCrtObj(void)
{
	cpsTiltObjPointInit();

	Compass->cps_tiltAngleBck = lv_obj_create(Compass->bck_obj1,NULL);//cps lev back
	lv_obj_set_size(Compass->cps_tiltAngleBck,base_cps_lev_H+2+base_cps_Tilt_pos,420);
	lv_obj_set_pos(Compass->cps_tiltAngleBck,0,0);
	lv_obj_set_style(Compass->cps_tiltAngleBck, &Compass->cps_levBckStyle);

	Compass->cps_TiltAngle.bck = lv_obj_create(Compass->cps_tiltAngleBck,NULL);//cps lev back
	lv_obj_set_size(Compass->cps_TiltAngle.bck,base_cps_lev_H+2+base_cps_Tilt_pos,4200);
	lv_obj_set_pos(Compass->cps_TiltAngle.bck,0,-90);
	lv_obj_set_style(Compass->cps_TiltAngle.bck, &Compass->cps_levBckStyle);

	Compass->tilt_HdisBckObj[0] = lv_obj_create(Compass->cps_TiltAngle.bck,NULL);//cps lev back
	lv_obj_set_size(Compass->tilt_HdisBckObj[0],base_cps_lev_H+base_cps_Tilt_pos,1800);
	lv_obj_set_pos(Compass->tilt_HdisBckObj[0],0,300);
	lv_obj_set_style(Compass->tilt_HdisBckObj[0], &Compass->tilt_Hdis_style);

	Compass->tilt_HdisBckObj[1] = lv_obj_create(Compass->cps_TiltAngle.bck,NULL);//cps lev back
	lv_obj_set_size(Compass->tilt_HdisBckObj[1],base_cps_lev_H+base_cps_Tilt_pos,300);
	lv_obj_set_pos(Compass->tilt_HdisBckObj[1],0,3900);
	lv_obj_set_style(Compass->tilt_HdisBckObj[1], &Compass->tilt_Hdis_style);



	Compass->cps_TiltAngle.H_line = lv_line_create(Compass->cps_TiltAngle.bck, NULL);//创建指针对象
	lv_line_set_style(Compass->cps_TiltAngle.H_line, &Compass->cps_style);
	Compass->cps_TiltAngle.L_line = lv_line_create(Compass->cps_TiltAngle.bck, NULL);//创建指针对象
	lv_line_set_style(Compass->cps_TiltAngle.L_line, &Compass->cps_style);

	lv_line_set_points(Compass->cps_TiltAngle.H_line , cpsTilt_line_points_H, 255);
	lv_line_set_points(Compass->cps_TiltAngle.L_line , cpsTilt_line_points_L, 255);

	cpsTiltNumDisCrtObj();

	Compass->cps_TiltAngle.NumDisplayNowObj.bck = lv_obj_create(Compass->bck_obj1,NULL);//cps lev back
	lv_obj_set_size(Compass->cps_TiltAngle.NumDisplayNowObj.bck, base_cps_Tilt_pos+50-8,42);
	lv_obj_set_style(Compass->cps_TiltAngle.NumDisplayNowObj.bck, &Compass->cps_levRealNumStyle);
	lv_obj_set_pos(Compass->cps_TiltAngle.NumDisplayNowObj.bck,5,210-21);

	Compass->cps_TiltAngle.NumDisplayNowObj.num = lv_label_create(Compass->cps_TiltAngle.NumDisplayNowObj.bck,NULL);//创建实时度数
	lv_obj_set_style(Compass->cps_TiltAngle.NumDisplayNowObj.num, &Compass->cps_levRealNumStyle);
	lv_label_set_text(Compass->cps_TiltAngle.NumDisplayNowObj.num,"-180.00");
	lv_obj_align(Compass->cps_TiltAngle.NumDisplayNowObj.num,Compass->cps_TiltAngle.NumDisplayNowObj.bck,LV_ALIGN_CENTER,0,0);
//	cpsTiltCrtObjRefresh(100);
}
static void cpsRollAngleCrtObj(void)
{
	cpsRollObjPointInit();
	Compass->cps_RollAngle.bck = lv_obj_create(Compass->bck_obj1,NULL);//cps lev back
	lv_obj_set_size(Compass->cps_RollAngle.bck,2600,base_cps_lev_H);
	lv_obj_set_pos(Compass->cps_RollAngle.bck,0,420 - base_cps_lev_H);
	lv_obj_set_style(Compass->cps_RollAngle.bck, &Compass->cps_levBckStyle);

	Compass->cps_RollAngle.H_line = lv_line_create(Compass->cps_RollAngle.bck, NULL);//创建指针对象
	lv_line_set_style(Compass->cps_RollAngle.H_line, &Compass->cps_style);
	Compass->cps_RollAngle.L_line = lv_line_create(Compass->cps_RollAngle.bck, NULL);//创建指针对象
	lv_line_set_style(Compass->cps_RollAngle.L_line, &Compass->cps_style);

	lv_line_set_points(Compass->cps_RollAngle.H_line , cpsRoll_line_points_H, 159);
	lv_line_set_points(Compass->cps_RollAngle.L_line , cpsRoll_line_points_L, 159);

	cpsRollNumDisCrtObj();

	Compass->cps_RollAngle.NumDisplayNowObj.bck = lv_obj_create(Compass->bck_obj1,NULL);//cps lev back
	lv_obj_set_size(Compass->cps_RollAngle.NumDisplayNowObj.bck, 70,42);
	lv_obj_set_style(Compass->cps_RollAngle.NumDisplayNowObj.bck, &Compass->cps_levRealNumStyle);
	lv_obj_set_pos(Compass->cps_RollAngle.NumDisplayNowObj.bck,365,5+420-50);

	Compass->cps_RollAngle.NumDisplayNowObj.num = lv_label_create(Compass->cps_RollAngle.NumDisplayNowObj.bck,NULL);//创建实时度数
	lv_obj_set_style(Compass->cps_RollAngle.NumDisplayNowObj.num, &Compass->cps_levRealNumStyle);
	lv_label_set_text(Compass->cps_RollAngle.NumDisplayNowObj.num,"0");
	lv_obj_align(Compass->cps_RollAngle.NumDisplayNowObj.num,Compass->cps_RollAngle.NumDisplayNowObj.bck,LV_ALIGN_CENTER,0,0);
}

/*******************
 *
 * 创建指针模块
 *
 ********************/
static void cps_rollPinStyleCrt(void)
{
	lv_style_copy(&Compass->cps_rollPinStyle, &lv_style_plain);
	Compass->cps_rollPinStyle.body.main_color = LV_COLOR_HEX3(0x666);     /*Line color at the beginning*/
	Compass->cps_rollPinStyle.body.grad_color =  LV_COLOR_HEX3(0x666);    /*Line color at the end*/
	Compass->cps_rollPinStyle.body.padding.hor = 10;                      /*Scale line length*/
	Compass->cps_rollPinStyle.body.padding.inner = 8 ;                    /*Scale label padding*/
	Compass->cps_rollPinStyle.body.border.color = LV_COLOR_HEX3(0x333);   /*Needle middle circle color*/
	Compass->cps_rollPinStyle.line.width = 3;
	Compass->cps_rollPinStyle.text.color = LV_COLOR_HEX3(0x333);
	Compass->cps_rollPinStyle.line.color = LV_COLOR_RED;                  /*Line color after the critical value*/
//	Compass->cps_rollPinStyle.text = 20;

}
static void cps_rollPinCrtObj(void)
{
	cps_rollPinStyleCrt();
	/*Describe the color for the needles*/
	const lv_color_t needle_colors[] = {LV_COLOR_BLUE};
	/*Create a gauge*/
	Compass->cps_rollPinGauge = lv_gauge_create(lv_scr_act(), NULL);
	lv_gauge_set_style(Compass->cps_rollPinGauge, &Compass->cps_rollPinStyle);
	lv_gauge_set_needle_count(Compass->cps_rollPinGauge, 1, needle_colors);
	lv_obj_align(Compass->cps_rollPinGauge, NULL, LV_ALIGN_CENTER, -200, 20);
	lv_gauge_set_scale(Compass->cps_rollPinGauge, 180, 25, 7);
	lv_gauge_set_critical_value(Compass->cps_rollPinGauge, 90);
	lv_gauge_set_range(Compass->cps_rollPinGauge, -90, 90);
	lv_obj_set_size(Compass->cps_rollPinGauge, 4 * LV_DPI, 4 * LV_DPI);
	/*Set the values*/
	lv_gauge_set_value(Compass->cps_rollPinGauge, 0, 0);
}
void refresh_rollPinObj(int16_t phase)
{
	lv_gauge_set_value(Compass->cps_rollPinGauge, 0, phase);
}
