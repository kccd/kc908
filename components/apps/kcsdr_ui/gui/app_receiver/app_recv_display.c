#include "app_recv_display.h"
#include "math.h"
#include "../common/statusBar.h"

static void recv_refresh_mrk_delta_symbol(uint8_t style);
void recv_delete_mrk_delta_symbol(uint8_t mrk_x);
static int16_t recv_get_coordt_y(lv_obj_t * chart,float y_amp,uint8_t style);

apprecv_display_t * recv_dis = NULL;
#define MRK_Y_AD_POS 22
#define MRK_X_HZ_POS 154-25
#define MRK_X_M_POS 319-25-3
#define MRK_X_TA_POS 287-25
#define MRK_X_ARRO_POS 329-25-3
#define MRK_X_AMP_POS 117-25
#define MRK_X_DBM_POS 48-25
#define MRK_X_DELTA_POS	449-25-3
#define MRK_X_DELTA_POS_Y_OFFSET 3
#define MRK_TA_LEN 134
static bool apeak_mask_list[CH_OTHER][RECVDISLEN];
void recv_apeak_mask_list_init_write(int ch,int index,uint8_t data)
{
	if(data == 1)
	{
		apeak_mask_list[ch][index] = true;
	}
}

bool recv_apeak_mask_list_init_read(int ch,int index)
{
	return apeak_mask_list[ch][index];
}

extern lv_font_t kcfont24equaldgt;
static 	char spec_mk_lab_text[4][3] = {{'0','0','\0'},{'0','0','\0'},{'0','0','\0'},{'0','0','\0'}};

static warnStr warn_recv_display =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 40,
	.str_dis.str_disBase.u16_offCount = 10,
};

static void recv_display_warn(char * txt)
{
	strfunc_statusBar.warn_on(&warn_recv_display, txt);
	itf_beep_sound(1);
}

void init_recv_dis(void)
{
	if(recv_dis != NULL)return;
	recv_dis = (apprecv_display_t*)realloc(recv_dis,sizeof(apprecv_display_t));
	memset(recv_dis,0,sizeof(apprecv_display_t));
	memset(recv_dis->peak_list,0,sizeof(recv_dis->peak_list));
	uint8_t i=0;
	for(i = 0;i < 4;i ++)
	{
		recv_dis->marker_points[i] = NULL;
		recv_dis->marker_points_fill[i] = NULL;
		recv_dis->mrk_onoff[i]=OFF0;
		recv_dis->mrkAutoOnOff[i] = apprecvSaveValue[apprecv_base_chan].mrkAutoOnOff_SAVE[i];
		recv_dis->mrk_on_list[i] = -1;
		recv_dis->edit_mrk_flag[i] = false;
		printf("init_recv_dis = %d;apprecv_base_chan = %d\n",apprecvSaveValue[apprecv_base_chan].mrkAutoOnOff_SAVE[i],apprecv_base_chan);
	}


	recv_dis->spec_mrkx_arrow_lab = NULL;

	recv_dis->marker_cnt = 0x04;//最后一个（默认值:非法值）
	recv_dis->mrk_onoff[recv_dis->marker_cnt]=OFF0;
//	recv_dis->dir_flag = false;
	recv_dis->mark_on_cnt = 0;
//	recv_dis->spec_span = 100000000;
//	dis_pic_spec();
	recv_dis->mrk_delta_mode = false;

	recv_dis->mrk_delta_lab[0] = NULL;
	recv_dis->mrk_delta_lab[1] = NULL;
	recv_dis->mrk_delta_lab[2] = NULL;

}
void exit_recv_dis(void)
{
	uint8_t i=0;
	for(i = 0;i < 4;i ++)
	{
		if(recv_dis->marker_points[i] != NULL)
		{
			free(recv_dis->marker_points[i]);
			recv_dis->marker_points[i] = NULL;
		}
		if(recv_dis->marker_points_fill[i] != NULL)
		{
			free(recv_dis->marker_points_fill[i]);
			recv_dis->marker_points_fill[i] = NULL;
		}
	}
	free(recv_dis);
	recv_dis = NULL;
}
//void recv_marker_add_auto_to_display(void)
//{
//	for(int i=0; i<4; i++)
//	{
//		if(recv_dis->mrkAutoOnOff[i] == ON1)
//		{
//			snprintf(spec_mk_lab_text[recv_dis->marker_cnt],3,"%dA",recv_dis->marker_cnt+1);
//		}
//		else
//		{
//			snprintf(spec_mk_lab_text[recv_dis->marker_cnt],3,"%d",recv_dis->marker_cnt+1);
//		}
//		lv_label_set_text(recv_dis->spec_mk_lab[recv_dis->marker_cnt],spec_mk_lab_text[recv_dis->marker_cnt]);
//	}
//}
/**
 * @brief add a marker(hollow triangle)
 * @param xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 */
void recv_add_solid_marker(lv_point_t xy,float now_amp,lv_obj_t * now_chart,uint8_t style)
{
	uint8_t temp_px = 0;
	if(recv_dis->marker_cnt > 3)
	{
		return;
	}
	recv_dis->mrk_yamp[recv_dis->marker_cnt] = now_amp;
	xy.y = recv_get_coordt_y(now_chart,now_amp,style);
//
//	// init display a marker label "1",...
	recv_dis->spec_mk_lab[recv_dis->marker_cnt] = lv_label_create(now_chart,NULL);
	lv_style_copy(&recv_dis->style_marker_lab[recv_dis->marker_cnt], &lv_style_plain);
	switch(recv_dis->marker_cnt)
	{
		case 0:	recv_dis->style_marker_lab[recv_dis->marker_cnt].text.color = LV_COLOR_MRK1; break;	//marker1 color
		case 1:	recv_dis->style_marker_lab[recv_dis->marker_cnt].text.color = LV_COLOR_MRK2;	break; //marker2 color
		case 2:	recv_dis->style_marker_lab[recv_dis->marker_cnt].text.color = LV_COLOR_MRK3;	break; //marker3 color
		case 3:	recv_dis->style_marker_lab[recv_dis->marker_cnt].text.color = LV_COLOR_MRK4;	break; //marker4 color
		default:break;	//marker1 color
	}
	recv_dis->style_marker_lab[recv_dis->marker_cnt].text.font = &lv_font16;
//	recv_dis->style_marker_lab[recv_dis->marker_cnt].text.font = &kcfont24equaldgt;
	recv_dis->style_marker_lab[recv_dis->marker_cnt].text.letter_space = 1;
	recv_dis->style_marker_lab[recv_dis->marker_cnt].text.line_space = 1;
	lv_obj_set_style(recv_dis->spec_mk_lab[recv_dis->marker_cnt], &recv_dis->style_marker_lab[recv_dis->marker_cnt]);
//
	snprintf(spec_mk_lab_text[recv_dis->marker_cnt],3,"%d",recv_dis->marker_cnt+1);
//
	lv_label_set_text(recv_dis->spec_mk_lab[recv_dis->marker_cnt],spec_mk_lab_text[recv_dis->marker_cnt]);
//
	if(xy.y > 18)
	{
		xy.y = xy.y - 2;
		lv_obj_set_pos(recv_dis->spec_mk_lab[recv_dis->marker_cnt],xy.x-3,xy.y - 13 - SPEC_MK_H_PX);	//lab:'1','2',...

		if(recv_dis->marker_points[recv_dis->marker_cnt] == NULL)
		{
			recv_dis->marker_points[recv_dis->marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t)*4);//lv_point_t = 4 points,hollow triangle
			recv_dis->marker_points_fill[recv_dis->marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t)*17);//lv_point_t = 12 points,solid triangle
		}
		// init draw a solid triangle, down triangle
		for(temp_px=0; temp_px<SPEC_MK_H_PX; temp_px++)
		{
			// initial triangle coordinate, down triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			recv_dis->marker_points_fill[recv_dis->marker_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_W_PX - temp_px);
			recv_dis->marker_points_fill[recv_dis->marker_cnt][temp_px*2+0].y = xy.y-(SPEC_MK_H_PX - temp_px);
			recv_dis->marker_points_fill[recv_dis->marker_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_W_PX - temp_px);
			recv_dis->marker_points_fill[recv_dis->marker_cnt][temp_px*2+1].y = xy.y-(SPEC_MK_H_PX - temp_px);
		}
		recv_dis->marker_points_fill[recv_dis->marker_cnt][16].x = xy.x;
		recv_dis->marker_points_fill[recv_dis->marker_cnt][16].y = xy.y;
	}
	else
	{
		xy.y = xy.y + 2;
		lv_obj_set_pos(recv_dis->spec_mk_lab[recv_dis->marker_cnt],xy.x-3,xy.y + SPEC_MK_H_PX);	//lab:'1','2',...

		if(recv_dis->marker_points[recv_dis->marker_cnt] == NULL)
		{
			recv_dis->marker_points[recv_dis->marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t)*4);//lv_point_t = 4 points,hollow triangle
			recv_dis->marker_points_fill[recv_dis->marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t)*17);//lv_point_t = 12 points,solid triangle
		}
		// init draw a holow triangle,up triangle
		// init draw a solid triangle, down triangle
		for(temp_px=0; temp_px<SPEC_MK_H_PX; temp_px++)
		{
			// initial triangle coordinate ,up triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			recv_dis->marker_points_fill[recv_dis->marker_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_W_PX - temp_px);
			recv_dis->marker_points_fill[recv_dis->marker_cnt][temp_px*2+0].y = xy.y+(SPEC_MK_H_PX - temp_px);
			recv_dis->marker_points_fill[recv_dis->marker_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_W_PX - temp_px);
			recv_dis->marker_points_fill[recv_dis->marker_cnt][temp_px*2+1].y = xy.y+(SPEC_MK_H_PX - temp_px);
		}
		recv_dis->marker_points_fill[recv_dis->marker_cnt][16].x = xy.x;
		recv_dis->marker_points_fill[recv_dis->marker_cnt][16].y = xy.y;
	}
//
	recv_dis->spec_marker[recv_dis->marker_cnt] = lv_line_create(now_chart,NULL);
//
	lv_style_copy(&recv_dis->style_marker[recv_dis->marker_cnt], &lv_style_plain);
	switch(recv_dis->marker_cnt)
	{
		case 0:	recv_dis->style_marker[recv_dis->marker_cnt].line.color = LV_COLOR_MRK1; break;	//marker1 color
		case 1:	recv_dis->style_marker[recv_dis->marker_cnt].line.color = LV_COLOR_MRK2;	break; //marker2 color
		case 2:	recv_dis->style_marker[recv_dis->marker_cnt].line.color = LV_COLOR_MRK3;	break; //marker3 color
		case 3:	recv_dis->style_marker[recv_dis->marker_cnt].line.color = LV_COLOR_MRK4;	break; //marker4 color
		default:break;	//marker1 color
	}
	recv_dis->style_marker[recv_dis->marker_cnt].line.width = 1;
	lv_obj_set_style(recv_dis->spec_marker[recv_dis->marker_cnt], &recv_dis->style_marker[recv_dis->marker_cnt]);
	// draw hollow triangle
    //lv_line_set_points(spec_marker[marker_cnt], marker_points[marker_cnt], 4);
	// draw solid triangle
	lv_line_set_points(recv_dis->spec_marker[recv_dis->marker_cnt], recv_dis->marker_points_fill[recv_dis->marker_cnt], 17);
}

void recv_mrkx_lab_amp_unit_refresh(void)
{
//	printf_str("uint refresd\n");
	uint8_t i;
	uint8_t temp = 0;
	if(apprecvSaveValue[apprecv_base_chan].mrk_delta_ref > 0)
	{
		temp = apprecvSaveValue[apprecv_base_chan].mrk_delta_ref - 1;
	}
	for(i=0; i<4; i++)
	{
		if(recv_dis->mrk_onoff[i] == ON1)
		{

			if(recv_dis->mrk_delta_mode == false || i == temp)
			{
				switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
				{
					case 0:	lv_label_set_text(recv_dis->spec_mrkx_dBm_lab[i], "dBm"); break;
					case 1:	lv_label_set_text(recv_dis->spec_mrkx_dBm_lab[i], "dBμV"); break;
					case 2: lv_label_set_text(recv_dis->spec_mrkx_dBm_lab[i], "dBμA"); break;
					case 3: lv_label_set_text(recv_dis->spec_mrkx_dBm_lab[i], "dBμV/m"); break;//
					case 4: lv_label_set_text(recv_dis->spec_mrkx_dBm_lab[i], "dBW/m²"); break;//dBW/m²
					default: break;
				}
			}
			else
				lv_label_set_text(recv_dis->spec_mrkx_dBm_lab[i], "dB");
		}
	}
}
/**
 * @brief  initial marker x lab
 * @param
 */

void recv_init_mrkx_lab(float now_amp,lv_obj_t * chart,uint8_t style)
{
	uint8_t i,j=0;
	char str_mrk_amp[20];	//[7]='\0'
	recv_dis->spec_mrkx_lab[recv_dis->marker_cnt] = lv_label_create(chart, NULL);
	recv_dis->spec_mrkx_Hz_lab[recv_dis->marker_cnt] = lv_label_create(chart, NULL);
	recv_dis->spec_mrkx_amp_lab[recv_dis->marker_cnt] = lv_label_create(chart, NULL);
	recv_dis->spec_mrkx_dBm_lab[recv_dis->marker_cnt] = lv_label_create(chart, NULL);

//	/****************/
	for(i=0; i<4; i++)
	{
		lv_style_copy(&recv_dis->style_Mx_lab[i], &lv_style_plain);
		recv_dis->style_Mx_lab[i].text.font = &kcfont24equaldgt;
		recv_dis->style_Mx_lab[i].text.letter_space = 1;
		recv_dis->style_Mx_lab[i].text.line_space = 1;
		switch(i)
		{
			case 0:	recv_dis->style_Mx_lab[i].text.color = LV_COLOR_MRK1;	break;
			case 1:	recv_dis->style_Mx_lab[i].text.color = LV_COLOR_MRK2;	break;
			case 2:	recv_dis->style_Mx_lab[i].text.color = LV_COLOR_MRK3;break;
			case 3:	recv_dis->style_Mx_lab[i].text.color = LV_COLOR_MRK4;	break;
			default:break;
		}
	}

	lv_obj_set_style(recv_dis->spec_mrkx_lab[recv_dis->marker_cnt], &recv_dis->style_Mx_lab[recv_dis->marker_cnt]);
	lv_obj_set_style(recv_dis->spec_mrkx_Hz_lab[recv_dis->marker_cnt], &recv_dis->style_Mx_lab[recv_dis->marker_cnt]);
	lv_obj_set_style(recv_dis->spec_mrkx_amp_lab[recv_dis->marker_cnt], &recv_dis->style_Mx_lab[recv_dis->marker_cnt]);
	lv_obj_set_style(recv_dis->spec_mrkx_dBm_lab[recv_dis->marker_cnt], &recv_dis->style_Mx_lab[recv_dis->marker_cnt]);

//	/****************/
	switch(recv_dis->marker_cnt)
	{
		case 0:	lv_label_set_text(recv_dis->spec_mrkx_lab[recv_dis->marker_cnt], "M1");	break;
		case 1:	lv_label_set_text(recv_dis->spec_mrkx_lab[recv_dis->marker_cnt], "M2");	break;
		case 2:	lv_label_set_text(recv_dis->spec_mrkx_lab[recv_dis->marker_cnt], "M3");	break;
		case 3:	lv_label_set_text(recv_dis->spec_mrkx_lab[recv_dis->marker_cnt], "M4");	break;
		default:break;
	}

//
	lv_label_set_text(recv_dis->spec_mrkx_Hz_lab[recv_dis->marker_cnt], "MHz");

	snprintf(str_mrk_amp,8,"%7.2f",now_amp);
	lv_label_set_text(recv_dis->spec_mrkx_amp_lab[recv_dis->marker_cnt], str_mrk_amp);
	recv_mrkx_lab_amp_unit_refresh();

//
//
	j=0;
//	uint8_t base_p_x = 7;
	for(i=0; i<4; i++)
	{
		if(recv_dis->mrk_onoff[i] == ON1)
		{
			if(style < 4)
			{
				lv_obj_set_pos(recv_dis->spec_mrkx_lab[i],RECVDISLEN-MRK_X_M_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_Hz_lab[i],RECVDISLEN-MRK_X_HZ_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_amp_lab[i],RECVDISLEN-MRK_X_AMP_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_dBm_lab[i],RECVDISLEN-MRK_X_DBM_POS,1+j*MRK_Y_AD_POS);
			}
			else
			{
				lv_obj_set_pos(recv_dis->spec_mrkx_lab[i],RECVDISLENmini-MRK_X_M_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_Hz_lab[i],RECVDISLENmini-MRK_X_HZ_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_amp_lab[i],RECVDISLENmini-MRK_X_AMP_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_dBm_lab[i],RECVDISLENmini-MRK_X_DBM_POS,1+j*MRK_Y_AD_POS);
			}
			j++;
		}
	}


}
/**
 * @brief  initial mrkx text area style
 * @param
 */

static void init_mrkx_ta_style(void)
{
	lv_style_copy(&recv_dis->style_ta_mrkx[recv_dis->marker_cnt], &lv_style_plain);
	recv_dis->style_ta_mrkx[recv_dis->marker_cnt].body.empty = true;
	recv_dis->style_ta_mrkx[recv_dis->marker_cnt].body.main_color = LV_COLOR_WHITE;
	recv_dis->style_ta_mrkx[recv_dis->marker_cnt].body.grad_color = LV_COLOR_WHITE;
	recv_dis->style_ta_mrkx[recv_dis->marker_cnt].body.opa = LV_OPA_100;
	recv_dis->style_ta_mrkx[recv_dis->marker_cnt].text.font = &kcfont24equaldgt;
//	recv_dis->style_ta_mrkx[recv_dis->marker_cnt].body.border.width = 1;
//	recv_dis->style_ta_mrkx[recv_dis->marker_cnt].body.border.color = LV_COLOR_WHITE;
//	recv_dis->style_ta_mrkx[recv_dis->marker_cnt].body.padding.hor = 4;
//	recv_dis->style_ta_mrkx[recv_dis->marker_cnt].body.padding.ver = 0;
	recv_dis->style_ta_mrkx[recv_dis->marker_cnt].body.radius = 1;




	switch(recv_dis->marker_cnt)
	{
		case 0:	recv_dis->style_ta_mrkx[0].text.color = LV_COLOR_MRK1;	break;
		case 1:	recv_dis->style_ta_mrkx[1].text.color = LV_COLOR_MRK2;	break;
		case 2:	recv_dis->style_ta_mrkx[2].text.color = LV_COLOR_MRK3;break;
		case 3:	recv_dis->style_ta_mrkx[3].text.color = LV_COLOR_MRK4;	break;
		default:break;
	}

	recv_dis->style_ta_mrkx[recv_dis->marker_cnt].body.padding.hor = 1;
	recv_dis->style_ta_mrkx[recv_dis->marker_cnt].body.padding.ver = 0;
}
/**
 * @brief  initial mrkx text area (freq)
 * @param
 */
static void insert_comma_symbol(char *str, int64_t freq);
void recv_init_mrkx_ta_text(int64_t freq,lv_obj_t * chart,uint8_t style)
{
//	uint8_t i;
	char str_mrk_freq[30];	//[17]='\0'
	init_mrkx_ta_style();
	recv_dis->ta_mrkx[recv_dis->marker_cnt] = lv_ta_create(chart, NULL);
	lv_obj_set_size(recv_dis->ta_mrkx[recv_dis->marker_cnt], MRK_TA_LEN, 15);
//	if(style < 4)
//		lv_obj_set_x(recv_dis->ta_mrkx[recv_dis->marker_cnt],RECVDISLEN-MRK_X_TA_POS);
//	else
//		lv_obj_set_x(recv_dis->ta_mrkx[recv_dis->marker_cnt],RECVDISLENmini-MRK_X_TA_POS);

//	for(i=0; i<4; i++)
//	{
//		if(recv_dis->mrk_onoff[i] == ON1)
//			lv_obj_set_y(recv_dis->ta_mrkx[i],lv_obj_get_y(recv_dis->spec_mrkx_lab[i]));
//	}

	lv_ta_set_one_line(recv_dis->ta_mrkx[recv_dis->marker_cnt], true);
	lv_ta_set_style(recv_dis->ta_mrkx[recv_dis->marker_cnt],LV_TA_STYLE_BG, &recv_dis->style_ta_mrkx[recv_dis->marker_cnt]);                   /*set style*/
	snprintf(str_mrk_freq,30,"%17ld",freq);

//	printf_str("mrk_freq=%s\n",str_mrk_freq);
	insert_comma_symbol(str_mrk_freq,freq);
	lv_ta_set_text(recv_dis->ta_mrkx[recv_dis->marker_cnt], str_mrk_freq);
	lv_ta_set_cursor_type(recv_dis->ta_mrkx[recv_dis->marker_cnt],LV_CURSOR_HIDDEN);
	lv_obj_align(recv_dis->ta_mrkx[recv_dis->marker_cnt] ,recv_dis->spec_mrkx_Hz_lab[recv_dis->marker_cnt],LV_ALIGN_OUT_LEFT_MID,-1,0);
}

void recv_mrk_taStyle_return(uint8_t style)
{
	for(int i=0; i<4; i++)
	{
		if(recv_dis->mrk_onoff[i] == ON1)
		{
			lv_obj_set_size(recv_dis->ta_mrkx[i], MRK_TA_LEN, 15);
			lv_ta_set_style(recv_dis->ta_mrkx[i],LV_TA_STYLE_BG, &recv_dis->style_ta_mrkx[i]);
			lv_obj_align(recv_dis->ta_mrkx[i] ,recv_dis->spec_mrkx_Hz_lab[i],LV_ALIGN_OUT_LEFT_MID,-1,0);
		}
	}
}
void recv_Mrk_MHz_set(void)
{
	lv_label_set_text(recv_dis->spec_mrkx_Hz_lab[recv_dis->marker_cnt], "MHz");
}

/**
 * @brief  insert comma symbol in the string.
 * @param
 */
static void insert_comma_symbol(char *str, int64_t freq)
{
	if(abs(freq) > 999999999)
	{
		str[2] = str[5];    str[3] = str[6];	str[4] = str[7];
		str[5] = ',';
		str[6] = str[8];	str[7] = str[9];	str[8] = str[10];
		str[9] = ',';
		str[10] = str[11];	str[11] = str[12];	str[12] = str[13];
		str[13] = ',';
	}
	else if(abs(freq) > 999999)
	{
		str[5] = str[7];    str[6] = str[8];	str[7] = str[9];	str[8] = str[10];
		str[9] = ',';
		str[10] = str[11];	str[11] = str[12];	str[12] = str[13];
		str[13] = ',';
	}
	else if(abs(freq) > 999)
	{
		str[9] = str[10];   str[10] = str[11];	str[11] = str[12];	str[12] = str[13];
		str[13] = ',';
	}
}

static void recv_auto_unit_judge(lv_obj_t * ta, int64_t i_freq,char *a ,uint8_t x,uint8_t style)
{
	double f_temp;

	if(i_freq >= 1000000000  ||  i_freq <= -1000000000)
	{
		f_temp = (double)i_freq/1000000000;
		if(i_freq%1000000000 == 0)
			snprintf(a,18,"%17.9f",f_temp);
		else if(i_freq%100000000 == 0)
			snprintf(a,18,"%17.9f",f_temp);
		else if(i_freq%10000000 == 0)
			snprintf(a,18,"%17.9f",f_temp);
		else if(i_freq%1000000 == 0)
			snprintf(a,18,"%17.9f",f_temp);
		else if(i_freq%100000 == 0)
			snprintf(a,18,"%17.9f",f_temp);
		else if(i_freq%10000 == 0)
			snprintf(a,18,"%17.9f",f_temp);
		else if(i_freq%1000 == 0)
			snprintf(a,18,"%17.9f",f_temp);
		else if(i_freq%100 == 0)
			snprintf(a,18,"%17.9f",f_temp);
		else if(i_freq%10 == 0)
			snprintf(a,18,"%17.9f",f_temp);
		else
			snprintf(a,18,"%17.9f",f_temp);
//		strcat(a," GHz");
//		lv_obj_set_x(spec_mrkx_Hz_lab[x], SPEC_MRK_HZ_POS_X + 3);
//		lv_label_set_text(spec_mrkx_Hz_lab[x], "GHz");
		if(style >= 4)
			lv_obj_set_x(recv_dis->spec_mrkx_Hz_lab[x],RECVDISLENmini-MRK_X_HZ_POS);
		else
			lv_obj_set_x(recv_dis->spec_mrkx_Hz_lab[x],RECVDISLEN-MRK_X_HZ_POS);
		lv_label_set_text(recv_dis->spec_mrkx_Hz_lab[x], "GHz");
	}
	else if(i_freq >= 1000000 || i_freq <= -1000000)
	{
		f_temp = (double)i_freq/1000000;
		if(i_freq%1000000 == 0)
			snprintf(a,18,"%17.6f",f_temp);
		else if(i_freq%100000 == 0)
			snprintf(a,18,"%17.6f",f_temp);
		else if(i_freq%10000 == 0)
			snprintf(a,18,"%17.6f",f_temp);
		else if(i_freq%1000 == 0)
			snprintf(a,18,"%17.6f",f_temp);
		else if(i_freq%100 == 0)
			snprintf(a,18,"%17.6f",f_temp);
		else if(i_freq%10 == 0)
			snprintf(a,18,"%17.6f",f_temp);
		else
			snprintf(a,18,"%17.6f",f_temp);
//		strcat(a," MHz");
//		lv_obj_set_x(spec_mrkx_Hz_lab[x], SPEC_MRK_HZ_POS_X);
//		lv_label_set_text(spec_mrkx_Hz_lab[x], "MHz");
		if(style >= 4)
			lv_obj_set_x(recv_dis->spec_mrkx_Hz_lab[x],RECVDISLENmini-MRK_X_HZ_POS);
		else
			lv_obj_set_x(recv_dis->spec_mrkx_Hz_lab[x],RECVDISLEN-MRK_X_HZ_POS);
		lv_label_set_text(recv_dis->spec_mrkx_Hz_lab[x], "MHz");
	}
	else
	{
		f_temp = (double)i_freq/1000;

		if(i_freq%1000 == 0)
			snprintf(a,18,"%17.3f",f_temp);
		else if(i_freq%100 == 0)
			snprintf(a,18,"%17.3f",f_temp);
		else if(i_freq%10 == 0)
			snprintf(a,18,"%17.3f",f_temp);
		else
			snprintf(a,18,"%17.3f",f_temp);
//		strcat(a," kHz");
//		lv_obj_set_x(spec_mrkx_Hz_lab[x], SPEC_MRK_HZ_POS_X + 6);
//		lv_label_set_text(spec_mrkx_Hz_lab[x], "kHz");
		if(style >= 4)
			lv_obj_set_x(recv_dis->spec_mrkx_Hz_lab[x],RECVDISLENmini-MRK_X_HZ_POS);
		else
			lv_obj_set_x(recv_dis->spec_mrkx_Hz_lab[x],RECVDISLEN-MRK_X_HZ_POS);
		lv_label_set_text(recv_dis->spec_mrkx_Hz_lab[x], "kHz");
	}
	lv_ta_set_text(ta,a);
}
/**
 * @brief  spec display marker's frequency and amplitude
 * @param
 */
static void recvdis_mrk_freq_amp(uint8_t x, int64_t freq, float amp)
{
	char str_mrk_freq[18];	//[17]='\0'

#if __SIZEOF_POINTER__  == 8
	snprintf(str_mrk_freq,18,"%17ld",freq);
#else
	snprintf(str_mrk_freq,18,"%17lld",freq);
#endif
//	printf_str("freq = %s",str_mrk_freq);
	if(1)
	{
		if(recv_dis->edit_mrk_flag[x] == false)
		recv_auto_unit_judge(recv_dis->ta_mrkx[x], freq, str_mrk_freq, x,appRecv_WinStyle);
	}
	else
	{
		insert_comma_symbol(str_mrk_freq,freq);
		if(recv_dis->edit_mrk_flag[x] == false)
		lv_ta_set_text(recv_dis->ta_mrkx[x], str_mrk_freq);
	}

	char str_mrk_amp[30];	//[7]='\0'
	snprintf(str_mrk_amp,30,"%7.2f",amp);
	lv_label_set_text(recv_dis->spec_mrkx_amp_lab[x], str_mrk_amp);
	lv_obj_align(recv_dis->ta_mrkx[x] ,recv_dis->spec_mrkx_Hz_lab[x],LV_ALIGN_OUT_LEFT_MID,-1,0);
}
/**
 * @brief  initial current marker arrow lab symbol
 * @param
 */
void recv_init_mrkx_arrow_lab(lv_obj_t *chart,uint8_t style)
{
	if(recv_dis->spec_mrkx_arrow_lab == NULL)
	{
		recv_dis->spec_mrkx_arrow_lab = lv_label_create(chart, NULL);
//		debug("create arrow\n");
	}
	else
	{
		lv_obj_set_hidden(recv_dis->spec_mrkx_arrow_lab, false);
	}
	lv_obj_set_style(recv_dis->spec_mrkx_arrow_lab, &recv_dis->style_Mx_lab[recv_dis->marker_cnt]);

	if(style < 4)
		lv_obj_set_pos(recv_dis->spec_mrkx_arrow_lab,RECVDISLEN-MRK_X_ARRO_POS,lv_obj_get_y(recv_dis->spec_mrkx_lab[recv_dis->marker_cnt]));
	else
		lv_obj_set_pos(recv_dis->spec_mrkx_arrow_lab,RECVDISLENmini-MRK_X_ARRO_POS,lv_obj_get_y(recv_dis->spec_mrkx_lab[recv_dis->marker_cnt]));

	lv_label_set_text(recv_dis->spec_mrkx_arrow_lab, "*");

}


/**
 * @brief  move current marker arrow lab symbol
 * @param
 */
void recv_move_mrkx_arrow_lab(uint8_t style)
{
	if(lv_obj_get_hidden(recv_dis->spec_mrkx_arrow_lab) == true)
	{
		lv_obj_set_hidden(recv_dis->spec_mrkx_arrow_lab,false);
	}
	lv_obj_set_style(recv_dis->spec_mrkx_arrow_lab, &recv_dis->style_Mx_lab[recv_dis->marker_cnt]);
	if(style < 4)
	{
		lv_obj_set_pos(recv_dis->spec_mrkx_arrow_lab,RECVDISLEN-MRK_X_ARRO_POS,lv_obj_get_y(recv_dis->spec_mrkx_lab[recv_dis->marker_cnt]));
	}
	else
	{
		lv_obj_set_pos(recv_dis->spec_mrkx_arrow_lab,RECVDISLENmini-MRK_X_ARRO_POS,lv_obj_get_y(recv_dis->spec_mrkx_lab[recv_dis->marker_cnt]));
	}
}

/**
 * @brief 	display a solid marker on the coordinate(fill triangle)
 * @param 	xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 * @param	mx_cnt:which one the marker
 */
static void dis_solid_marker(lv_point_t xy,float now_amp, uint8_t mx_cnt,lv_obj_t *now_chart,uint8_t style)
{
	if(recv_dis->marker_cnt > 3)
	{
		return;
	}
	xy.y = recv_get_coordt_y(now_chart,now_amp,style);
	if(style > 3)
	{
		xy.x = (int16_t)((float)xy.x * 0.75 + 0.5);
	}
//
//	printf_str("xy.y=%d;now_amp = %f\n",xy.y,now_amp);
	uint8_t temp_px;
	if(xy.y > 18)
	{
		xy.y = xy.y - 2;
		lv_obj_set_pos(recv_dis->spec_mk_lab[mx_cnt], xy.x-3, xy.y - 13 - SPEC_MK_H_PX);	//lab:'1','2',...
		for(temp_px=0; temp_px<SPEC_MK_H_PX; temp_px++)
		{
			// initial triangle coordinate, down triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			recv_dis->marker_points_fill[mx_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_W_PX - temp_px);
			recv_dis->marker_points_fill[mx_cnt][temp_px*2+0].y = xy.y-(SPEC_MK_H_PX - temp_px);
			recv_dis->marker_points_fill[mx_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_W_PX - temp_px);
			recv_dis->marker_points_fill[mx_cnt][temp_px*2+1].y = xy.y-(SPEC_MK_H_PX - temp_px);
		}
		recv_dis->marker_points_fill[mx_cnt][16].x = xy.x;
		recv_dis->marker_points_fill[mx_cnt][16].y = xy.y;
		// draw triangle
		lv_line_set_points(recv_dis->spec_marker[mx_cnt], recv_dis->marker_points_fill[mx_cnt], 17);
	}
	else
	{
		xy.y = xy.y + 2;
		lv_obj_set_pos(recv_dis->spec_mk_lab[mx_cnt], xy.x-3, xy.y + SPEC_MK_H_PX);	//lab:'1','2',...
		for(temp_px=0; temp_px<SPEC_MK_H_PX; temp_px++)
		{
			// initial triangle coordinate ,up triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			recv_dis->marker_points_fill[mx_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_W_PX - temp_px);
			recv_dis->marker_points_fill[mx_cnt][temp_px*2+0].y = xy.y+(SPEC_MK_H_PX - temp_px);
			recv_dis->marker_points_fill[mx_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_W_PX - temp_px);
			recv_dis->marker_points_fill[mx_cnt][temp_px*2+1].y = xy.y+(SPEC_MK_H_PX - temp_px);
		}
		recv_dis->marker_points_fill[mx_cnt][16].x = xy.x;
		recv_dis->marker_points_fill[mx_cnt][16].y = xy.y;
		// draw triangle
		lv_line_set_points(recv_dis->spec_marker[mx_cnt], recv_dis->marker_points_fill[mx_cnt], 17);
	}
}
/**
 * @brief 	display a marker on the coordinate(hollow triangle)
 * @param 	xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 * @param	mx_cnt:which one the marker
 */
static void dis_hollow_marker(lv_point_t xy,float now_amp, uint8_t mx_cnt,lv_obj_t *now_chart,uint8_t style)
{
	if(recv_dis->marker_cnt > 3)
	{
		return;
	}
	xy.y = recv_get_coordt_y(now_chart,now_amp,style);
	if(style > 3)
	{
		xy.x = (int16_t)((float)xy.x * 0.75 + 0.5);
	}
////	debug("xy.y=%d\n",xy.y);
//
	if(xy.y > 18)
	{
		xy.y = xy.y - 2;
		lv_obj_set_pos(recv_dis->spec_mk_lab[mx_cnt], xy.x-3, xy.y - 13 - SPEC_MK_H_PX);	//lab:'1','2',...
		// initial hollow triangle coordinate
		recv_dis->marker_points[mx_cnt][0].x = xy.x-SPEC_MK_W_PX;
		recv_dis->marker_points[mx_cnt][0].y = xy.y-SPEC_MK_H_PX;
		recv_dis->marker_points[mx_cnt][1].x = xy.x;
		recv_dis->marker_points[mx_cnt][1].y = xy.y;
		recv_dis->marker_points[mx_cnt][2].x = xy.x+SPEC_MK_W_PX;
		recv_dis->marker_points[mx_cnt][2].y = xy.y-SPEC_MK_H_PX;
		recv_dis->marker_points[mx_cnt][3].x = xy.x-SPEC_MK_W_PX;
		recv_dis->marker_points[mx_cnt][3].y = xy.y-SPEC_MK_H_PX;
	}
	else
	{
		xy.y = xy.y + 2;
		lv_obj_set_pos(recv_dis->spec_mk_lab[mx_cnt], xy.x-3, xy.y + SPEC_MK_H_PX);	//lab:'1','2',...
		// initial hollow triangle coordinate
		recv_dis->marker_points[mx_cnt][0].x = xy.x-SPEC_MK_W_PX;
		recv_dis->marker_points[mx_cnt][0].y = xy.y+SPEC_MK_H_PX;
		recv_dis->marker_points[mx_cnt][1].x = xy.x;
		recv_dis->marker_points[mx_cnt][1].y = xy.y;
		recv_dis->marker_points[mx_cnt][2].x = xy.x+SPEC_MK_W_PX;
		recv_dis->marker_points[mx_cnt][2].y = xy.y+SPEC_MK_H_PX;
		recv_dis->marker_points[mx_cnt][3].x = xy.x-SPEC_MK_W_PX;
		recv_dis->marker_points[mx_cnt][3].y = xy.y+SPEC_MK_H_PX;
	}
	// draw triangle
	lv_line_set_points(recv_dis->spec_marker[mx_cnt], recv_dis->marker_points[mx_cnt], 4);
}

/**
 * @brief  marker refresh display
 * @param
 */
void recv_marker_refresh(lv_obj_t * chart,uint8_t style)
{
	uint8_t i=0;
//	debug("marker_reflesh\n");
	int64_t delta_freq = 0;
	float delta_amp = 0.0;
	uint8_t temp = 0;
	if(apprecvSaveValue[apprecv_base_chan].mrk_delta_ref > 0)
	{
		temp = apprecvSaveValue[apprecv_base_chan].mrk_delta_ref - 1;
	}
	for(i=0; i<4; i++)
	{
		if(recv_dis->mrk_onoff[i] == ON1)
		{

			if(recv_dis->mrkAutoOnOff[i] == ON1)
			{
				snprintf(spec_mk_lab_text[i],3,"%dA",i+1);
			}
			else
			{
				snprintf(spec_mk_lab_text[i],3,"%d",i+1);
			}
			lv_label_set_text(recv_dis->spec_mk_lab[i],spec_mk_lab_text[i]);

//			printf_str("i = %d;marker_cnt = %d\n",i,recv_dis->marker_cnt);
			if(i == recv_dis->marker_cnt)
			{
				dis_solid_marker(recv_dis->mrk_xy[i],recv_dis->mrk_yamp[i],i,chart,style);
			}
			else
			{
				dis_hollow_marker(recv_dis->mrk_xy[i],recv_dis->mrk_yamp[i],i,chart,style);
			}
//			recvdis_mrk_freq_amp(i,recv_dis->mrk_xfreq[i],recv_dis->mrk_yamp[i]);

			if(recv_dis->mrk_delta_mode == false || (recv_dis->mrk_delta_mode == true && i == temp))
				recvdis_mrk_freq_amp(i,recv_dis->mrk_xfreq[i],recv_dis->mrk_yamp[i]);
			else
			{
//				if(recv_dis->mrk_xy[0].x > recv_dis->mrk_xy[i].x)
//				{
//					delta_freq = recv_dis->mrk_xfreq[0] - recv_dis->mrk_xfreq[i];
//				}
//				else
//				{
//					delta_freq = recv_dis->mrk_xfreq[i] - recv_dis->mrk_xfreq[0];
//				}
				delta_freq = recv_dis->mrk_xfreq[i] - recv_dis->mrk_xfreq[temp];
				delta_amp = recv_dis->mrk_yamp[temp] - recv_dis->mrk_yamp[i];
//				printf_str("recv_dis->mrk_xy[i].x = %d,delta_freq =%d\n",recv_dis->mrk_xy[i].x,delta_freq);
				recvdis_mrk_freq_amp(i,delta_freq,delta_amp);
			}

		}
	}

//	void recv_marker_add_auto_to_display(void)
}
/**
 * @brief  get y coordinate by y_amplitude
 * @param  y_amp:amplitude, chart:current chart object.
 */
static int16_t recv_get_coordt_y(lv_obj_t * chart,float y_amp,uint8_t style)
{
	int recv_chart_height = 0;
	switch(style)
	{
		case 0://1:1
		case 4://1:1
			recv_chart_height = 180;break;
		case 1:
		case 5://1:1
			recv_chart_height = 90;break;
		case 2:
		case 6://1:1
			recv_chart_height = 270;break;
		case 3:
		case 7://1:1
			recv_chart_height = 341;break;
		default:break;
	}
	int16_t coord_y;
	float y_tmp;

	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
//    lv_coord_t y1_ofs = chart->coords.y1;
//    lv_coord_t y2_ofs = chart->coords.y2;

	y_tmp = ( y_amp - ext->ymin) * recv_chart_height;
	y_tmp = y_tmp / (ext->ymax - ext->ymin);
	coord_y = (int16_t)(recv_chart_height - y_tmp + 0.5);// +0.5:rounding off

	if(coord_y < 1)
	{
		coord_y = 0;
	}
	else if(coord_y > recv_chart_height)
	{
		coord_y = recv_chart_height;
	}

	return coord_y;
}
/**
 * @brief	search a next maximum value on a array.
 * @param	x_array:array
 * @param	cur_mrk_amp:current marker amplitude value;
 * @param	new_or_next_flag: =1: turn on a marker, =2:search the next peak; = 3 在自动峰值的时候查找最大值（与1类似，只是多了一个判断条件）。
 * @return	the position on array.
 */

uint16_t recv_search_next_maxamp(float * x_array,float cur_mrk_amp, uint8_t new_or_next_flag)
{
//	printf_str("now marker = %f;\n" , cur_mrk_amp);
	uint16_t index;
	uint16_t pl_index = 0;	//peak list index
	uint16_t valley_index;
	uint16_t crest_index;
	uint8_t found_crest_flag = 0;	//=1:have a wave crest
	uint8_t found_valley_flag = 0;	//=1:have a wave valley
	if(x_array[0] > x_array[1])
	{
		crest_index = 0;
		found_crest_flag = 1;
	}
	else
	{
		valley_index = 0;
		found_valley_flag = 1;
	}
	for(index = 1; index < RECVDISLEN; index++)
	{
		if(x_array[(index-1)] > x_array[index] && x_array[index] < x_array[(index+1)])	//judge valley
		{//crest_index < valley_index
			valley_index = index;
			found_valley_flag = 1;
			if(found_crest_flag == 1)
			{
				if(x_array[crest_index] - x_array[valley_index] > 1.0)
				{
					recv_dis->peak_list[pl_index++] = crest_index;	//crest valid
				}
			}
			found_crest_flag = 0;	//crest falg clear
		}
		else if(x_array[(index-1)] < x_array[index] && x_array[index] > x_array[(index+1)])	//judge wave crest
		{//crest_index > valley_index
			crest_index = index;
			found_crest_flag = 1;
			if(found_valley_flag == 1)
			{
				if(x_array[crest_index] - x_array[valley_index] > 1.0)
				{
					recv_dis->peak_list[pl_index++] = crest_index;	//crest valid
					found_crest_flag = 0;
				}
			}
			found_valley_flag = 0;
		}
	}

	uint16_t i,j;
	float temp;
	//bubble sort
	for(i=0; i<pl_index; i++)
	{
		for(j= i+1; j<pl_index; j++)
		{

			if(x_array[recv_dis->peak_list[i]] < x_array[recv_dis->peak_list[j]])
			{
				temp = recv_dis->peak_list[i];
				recv_dis->peak_list[i] = recv_dis->peak_list[j];
				recv_dis->peak_list[j] = temp;
			}
		}
	}
//	for(i=0; i<pl_index; i++)
//	{
//		printf_str("peak_list[%d] = %d, amp=%f\n",i , recv_dis->peak_list[i], x_array[recv_dis->peak_list[i]]);
//	}

	uint8_t k;
	if(new_or_next_flag == 1)	//turn on the new marker
	{

		uint8_t l = 0;
		uint8_t move_next_flag = 0;
		if(pl_index > 0)
		{
			for(l=0; l<4; l++)
			{
				if(l == pl_index)
				{
					l = pl_index-1;
					return (recv_dis->peak_list[l]);
				}
				for(k=0; k<4; k++)
				{
					if( recv_dis->mrk_onoff[k] == ON1 && recv_dis->mrk_xy[k].x == recv_dis->peak_list[l] && k != recv_dis->marker_cnt)
					{
						move_next_flag = 1;
					}
				}
				if(move_next_flag == 1)
				{
					move_next_flag = 0;
				}
				else
				{
					return (recv_dis->peak_list[l]);
				}
			}
		}
		else
		{
			return (599);
		}
//		printf_str("return peak_list[%d] =%d\n",l,recv_dis->peak_list[l]);
		return (recv_dis->peak_list[l]);
	}
	else if(new_or_next_flag == 2)	//to next peak
	{
		for(k=0; k<pl_index; k++)
		{
			if(cur_mrk_amp == x_array[recv_dis->peak_list[k]])
			{
				if(recv_dis->mrk_xy[recv_dis->marker_cnt].x != recv_dis->peak_list[k])
				{
//					printf_str("return peak_list[%d] =%d\n",k,recv_dis->peak_list[k]);
					return (recv_dis->peak_list[k]);
					}
			}
			else if(cur_mrk_amp > x_array[recv_dis->peak_list[k]])
			{
//				printf_str("return peak_list[%d] =%d\n",k,recv_dis->peak_list[k]);
				return (recv_dis->peak_list[k]);
			}
		}
	}
	else if(new_or_next_flag == 3)	//
	{

		uint8_t l = 0;
		uint8_t move_next_flag = 0;
		uint8_t mrk_cnt = 0;
		if(pl_index > 0)
		{
			for(l=0; l<4; l++)
			{
				if(l == pl_index)
				{
					l = pl_index-1;
//					printf_str("return peak_list[%d] =%d\n",l,recv_dis->peak_list[l]);
					return (recv_dis->peak_list[l]);
				}
				for(k=0; k<4; k++)
				{
					if(recv_dis->mrk_onoff[k] == ON1 && recv_dis->mrkAutoOnOff[k] == ON1)
					{
						mrk_cnt = mrk_cnt + 1;
					}
					if( recv_dis->mrk_onoff[k] == ON1 && recv_dis->mrk_xy[k].x != recv_dis->peak_list[l]
						 && recv_dis->mrkAutoOnOff[k] == ON1)
					{
						move_next_flag = 1;
					}
				}
				if(move_next_flag == 1)
				{
					move_next_flag = 0;
				}
				else
				{
//					printf_str("return peak_list[%d] =%d\n",l,recv_dis->peak_list[l]);
					return (recv_dis->peak_list[l]);
				}
			}
		}
		else
		{
//			printf_str("return peak_list[%d] =%d\n",l,recv_dis->peak_list[l]);
			return (599);
		}
//		printf_str("return peak_list[%d] =%d\n",l,recv_dis->peak_list[l]);
		return (recv_dis->peak_list[l]);
	}
	return  0;
}
static lv_obj_t * mask_area_obj[200];
static lv_style_t mask_area_style;
static lv_style_t mask_area_style_sel;
static bool mask_init_finish_flag = false;
void recv_apeak_mask_display_init(lv_obj_t * father_obj)
{
	lv_style_copy(&mask_area_style,&lv_style_plain);
	mask_area_style.body.main_color = LV_COLOR_MAKE(0xFF,0xFF,0xFF);
	mask_area_style.body.grad_color = LV_COLOR_MAKE(0xFF,0xFF,0xFF);
	mask_area_style.body.radius = 0;
	mask_area_style.body.opa = 70;
	mask_area_style.line.color = LV_COLOR_GREEN;//银色
	mask_area_style.line.width = 1;//银色

	lv_style_copy(&mask_area_style_sel,&mask_area_style);
	mask_area_style_sel.body.main_color = LV_COLOR_MAKE(0x70,0xF3,0xFF);
	mask_area_style_sel.body.grad_color = LV_COLOR_MAKE(0x70,0xF3,0xFF);
	mask_area_style_sel.body.opa = LV_OPA_60;

	for(int i = 0;i < 200;i++)
	{
		mask_area_obj[i] = lv_obj_create(father_obj,NULL);
		lv_obj_set_style(mask_area_obj[i] , &mask_area_style);
		lv_obj_set_hidden(mask_area_obj[i], true);
	}
	mask_init_finish_flag = true;
}
void recv_apeak_mask_flag_clear(void)
{
	mask_init_finish_flag = false;
}
static uint16_t mask_rang_array[2][200];
static int mask_all_count = 0;
bool recv_apeakMaskEdit_flag = false;
int recv_apeakMaskEdit_index = 0;

void recv_refresh_apeak_mask_display(uint8_t style)
{
	if(mask_init_finish_flag == false)return;
	bool star_flag = false;
	int all_count = 0;

	if(apeak_mask_list[apprecv_base_chan][0] == true)
	{
		star_flag = true;
		mask_rang_array[0][all_count] = 0;
//		printf_str("mask_rang_array[0][%d] = %d\n",0,0);
	}
	for(int i = 0;i < 799;i++)
	{
		if(star_flag == false && apeak_mask_list[apprecv_base_chan][i+1] == true && apeak_mask_list[apprecv_base_chan][i] == false)
		{
			star_flag = true;
			if(style < 4)
				mask_rang_array[0][all_count] = i+1;
			else
				mask_rang_array[0][all_count] = (int)((float)(i+1) * 0.75 + 0.5);
//			printf_str("mask_rang_array[0][%d] = %d\n",all_count,mask_rang_array[0][all_count]);
		}
		if(star_flag == true && apeak_mask_list[apprecv_base_chan][i+1] == false && apeak_mask_list[apprecv_base_chan][i] == true)
		{
			if(style < 4)
				mask_rang_array[1][all_count] = i;
			else
				mask_rang_array[1][all_count] = (int)((float)(i) * 0.75 + 0.5);
//			printf_str("mask_rang_array[1][%d] = %d\n",all_count,mask_rang_array[1][all_count]);
			all_count++;
			if(all_count >= 199)break;
			star_flag = false;
		}
	}
	if(apeak_mask_list[apprecv_base_chan][799] == true && star_flag == true)
	{
		if(style < 4)
			mask_rang_array[1][all_count] = 799;
		else
			mask_rang_array[1][all_count] = 599;
//		printf_str("mask_rang_array[1][%d] = %d\n",all_count,mask_rang_array[1][all_count]);
		all_count++;
		star_flag = false;
	}
//	printf_str("all_count = %d\n",all_count);
	mask_all_count = all_count;

	int x_size = 0,x_pos = 0;

	for(int i = 0;i < mask_all_count;i++)
	{
		lv_obj_set_style(mask_area_obj[i] , &mask_area_style);
		if(recv_apeakMaskEdit_index == i && recv_apeakMaskEdit_flag == true)
		{
			lv_obj_set_style(mask_area_obj[i] , &mask_area_style_sel);
		}
		lv_obj_set_hidden(mask_area_obj[i], false);
		x_size = mask_rang_array[1][i] - mask_rang_array[0][i] + 1;
		x_pos = mask_rang_array[0][i];
		switch(style)
			{
				case 0://1:1
				case 4:
					lv_obj_set_size(mask_area_obj[i],x_size, 180);
					lv_obj_set_pos(mask_area_obj[i],x_pos,0);break;
				case 1:
				case 5:
					lv_obj_set_size(mask_area_obj[i], x_size, 90);
					lv_obj_set_pos(mask_area_obj[i],x_pos,0);break;
				case 2:
				case 6:
					lv_obj_set_size(mask_area_obj[i], x_size, 270);
					lv_obj_set_pos(mask_area_obj[i],x_pos,0);break;
				case 3:
				case 7:
					lv_obj_set_size(mask_area_obj[i], x_size, 341);
					lv_obj_set_pos(mask_area_obj[i],x_pos,0);break;
				default:break;
			}
	}
	for(int i = mask_all_count; i < 200;i++)
	{
//		printf_str("i = %d\n",i);
		if(mask_area_obj[i] == NULL)break;
		lv_obj_set_hidden(mask_area_obj[i], true);
	}

	recv_refresh_mrk_delta_symbol(style);
}

int recv_get_apeakMask_nowEdit_point(void)
{
	int x_pos = mask_rang_array[0][recv_apeakMaskEdit_index] +
			(mask_rang_array[1][recv_apeakMaskEdit_index] - mask_rang_array[0][recv_apeakMaskEdit_index] + 1)/2;
	return x_pos;
}
bool recv_get_apeakMask_nowEdit_flag(void)
{
	return recv_apeakMaskEdit_flag;
}
int recv_get_apeakMask_nowEdit_index(void)
{
	return recv_apeakMaskEdit_index;
}
int recv_get_apeakMask_nowEdit_MaxNumRange(void)
{
	return mask_all_count;
}
void recv_clear_apeak_mask_list(void)
{
	uint16_t i = 0;
	for(i = 0;i < RECVDISLEN;i++)
	{
		apeak_mask_list[apprecv_base_chan][i] = false;
	}
}
void recv_maskNowAPeak_fun(uint16_t now_point)
{
	if(now_point >= 800)return;
	uint16_t mask_point = 1;

	double now_demodBW = apprecvSaveValue[apprecv_base_chan].demodbw / 1000;
	double now_span = apprecvSaveValue[apprecv_base_chan].span;

	if(now_demodBW  >=  now_span * 2)
	{
		mask_point =  800;
	}
	else
	{
		mask_point =  (uint16_t)(now_demodBW/now_span * 400 + 0.5);
	}
	if(mask_point < 1) mask_point = 1;
//	printf_str("mask_point = %d;apprescvSaveValue[apprecv_base_chan].demodbw + \n",mask_point);

	if(apeak_mask_list[apprecv_base_chan][now_point] == false)
	{
		for(int i = 0;i < mask_point;i++)
		{

			if(now_point - i > 0)
			{
				apeak_mask_list[apprecv_base_chan][now_point - 1 - i] = true;
			}
			if(now_point + i < 799)
			{
				apeak_mask_list[apprecv_base_chan][now_point + 1 + i] = true;
			}

//			if(now_point > 0)
//			{
//				apeak_mask_list[apprecv_base_chan][now_point - 1] = true;
//			}
//			if(now_point < 799)
//			{
//				apeak_mask_list[apprecv_base_chan][now_point + 1] = true;
//			}
		}

		apeak_mask_list[apprecv_base_chan][now_point] = true;
	}
	else
	{
		recv_display_warn(cp_recv_warn_now_is_on_mask[str_recv.en_lan][APP_RECEIVER_NAME]);
	}
}

void recv_clearMaskNowAPeak_fun(uint16_t now_point)
{
	if(now_point >= 800)return;
	if(apeak_mask_list[apprecv_base_chan][now_point] == true)
	{
		apeak_mask_list[apprecv_base_chan][now_point] = false;
		int max_index = now_point,min_index = now_point;
		while(++max_index < 800)
		{
			if(apeak_mask_list[apprecv_base_chan][max_index] == false)
			{
				break;
			}
			else
			{
				apeak_mask_list[apprecv_base_chan][max_index] = false;
			}
		}

		while(--min_index >= 0)
		{
			if(apeak_mask_list[apprecv_base_chan][min_index] == false)
			{
				break;
			}
			else
			{
				apeak_mask_list[apprecv_base_chan][min_index] = false;
			}
		}
	}
	else
	{
		recv_display_warn(cp_recv_warn_no_clear_mask[str_recv.en_lan][APP_RECEIVER_NAME]);
	}
}
void recv_addRangAPeak_fun(uint16_t now_point)
{
	if(apeak_mask_list[apprecv_base_chan][now_point] == false)return;
	int max_index = now_point,min_index = now_point;
	int index = 0;
	while(++max_index < 800)
	{
		index++;if(index > 800)break;
		if(apeak_mask_list[apprecv_base_chan][max_index] == false)
		{
			apeak_mask_list[apprecv_base_chan][max_index] = true;
			break;
		}
	}
	index = 0;
	while(--min_index >= 0)
	{
		index++;if(index > 800)break;
		if(apeak_mask_list[apprecv_base_chan][min_index] == false)
		{
			apeak_mask_list[apprecv_base_chan][min_index] = true;
			break;
		}
	}
}

void recv_subRangAPeak_fun(uint16_t now_point)
{
	if(apeak_mask_list[apprecv_base_chan][now_point] == false)return;
	int max_index = now_point,min_index = now_point;
	int index = 0;

	while(++max_index < 800)
	{
		index++;
		if(apeak_mask_list[apprecv_base_chan][max_index] == false)
		{
			if(index > 2)
			{
				apeak_mask_list[apprecv_base_chan][max_index - 1] = false;
			}
			break;
		}
		if(max_index == 799 && apeak_mask_list[apprecv_base_chan][max_index] == true)
		{
			apeak_mask_list[apprecv_base_chan][799] = false;
		}
	}
	index = 0;
	while(--min_index >= 0)
	{
		index++;
		if(apeak_mask_list[apprecv_base_chan][min_index] == false)
		{
			if(index > 2)
			{
				apeak_mask_list[apprecv_base_chan][min_index + 1] = false;
			}
			break;
		}
		if(min_index == 0 && apeak_mask_list[apprecv_base_chan][min_index] == true)
		{
			apeak_mask_list[apprecv_base_chan][0] = false;
		}
	}
}
/**
 * @brief	search a Auto maximum value on a array.
 * @param	x_array:array
 * @param	cur_mrk_amp:current marker amplitude value;
 * @param	new_or_next_flag: =1: turn on a marker, =2:search the next peak; = 3 在自动峰值的时候查找最大值（与1类似，只是多了一个判断条件）。
 * @return	the position on array.
 */
//#include "stdlib.h"
uint16_t recv_search_Auto_maxamp(float * x_array,float cur_mrk_amp,uint8_t num_mrk)
{
//	printf_str("now marker = %f;\n" , cur_mrk_amp);
	uint16_t index;
	uint16_t pl_index = 0;	//peak list index
	uint16_t valley_index;
	uint16_t crest_index;
	uint8_t found_crest_flag = 0;	//=1:have a wave crest
	uint8_t found_valley_flag = 0;	//=1:have a wave valley
	if(x_array[0] > x_array[1])
	{
		crest_index = 0;
		found_crest_flag = 1;
	}
	else
	{
		valley_index = 0;
		found_valley_flag = 1;
	}
	for(index = 1; index < RECVDISLEN; index++)
	{
		if(apeak_mask_list[apprecv_base_chan][index - 1] == true)continue;
		if(x_array[(index-1)] > x_array[index] && x_array[index] < x_array[(index+1)])	//judge valley
		{//crest_index < valley_index
			valley_index = index;
			found_valley_flag = 1;
			if(found_crest_flag == 1)
			{
				if(x_array[crest_index] - x_array[valley_index] > 1.0)
				{

					recv_dis->peak_list[pl_index++] = crest_index;	//crest valid
					if(crest_index == 0)pl_index--;
				}
			}
			found_crest_flag = 0;	//crest falg clear

		}
		else if(x_array[(index-1)] < x_array[index] && x_array[index] > x_array[(index+1)])	//judge wave crest
		{//crest_index > valley_index
			crest_index = index;
			found_crest_flag = 1;
			if(found_valley_flag == 1)
			{

				if(x_array[crest_index] - x_array[valley_index] > 1.0)
				{
					recv_dis->peak_list[pl_index++] = crest_index;	//crest valid
					if(crest_index == 0)pl_index--;
					found_crest_flag = 0;
				}
			}
			found_valley_flag = 0;
		}
	}

	uint16_t i,j;
	float temp;
	//bubble sort
	for(i=0; i<pl_index; i++)
	{
		for(j= i+1; j<pl_index; j++)
		{

			if(x_array[recv_dis->peak_list[i]] < x_array[recv_dis->peak_list[j]])
			{
				temp = recv_dis->peak_list[i];
				recv_dis->peak_list[i] = recv_dis->peak_list[j];
				recv_dis->peak_list[j] = temp;
			}
		}
	}
//	uint16_t now_ret = recv_dis->peak_list[num_mrk];
//	printf_str("num_mrk =  %d;recv_dis->peak_list[num_mrk] = %d\n",num_mrk,recv_dis->peak_list[num_mrk]);
	return recv_dis->peak_list[num_mrk];
}
/**
 * @brief  refresh current marker delta lab symbol
 */
static void recv_refresh_mrk_delta_symbol(uint8_t style)
{
	uint8_t i;
	if(recv_dis->mrk_delta_mode == true)
	{
		for(i=0; i < 4; i++)
		{
//			if(recv_dis->mrk_onoff[i] == ON1 && recv_dis->mrk_delta_lab[i] != NULL)
//			{
//				lv_obj_set_pos(recv_dis->mrk_delta_lab[i], MRK_X_DELTA_POS, lv_obj_get_y(recv_dis->spec_mrkx_lab[i]) + MRK_X_DELTA_POS_Y_OFFSET);
//				lv_label_set_text(recv_dis->mrk_delta_lab[i], SYMBOL_VIDEO);
//			}
			if(style < 4)
			{
				if(recv_dis->mrk_onoff[i] == ON1 && recv_dis->mrk_delta_lab[i] != NULL)
				lv_obj_set_pos(recv_dis->mrk_delta_lab[i], MRK_X_DELTA_POS, lv_obj_get_y(recv_dis->spec_mrkx_lab[i]) + MRK_X_DELTA_POS_Y_OFFSET);
			}
			else
			{
				if(recv_dis->mrk_onoff[i] == ON1 && recv_dis->mrk_delta_lab[i] != NULL)
				lv_obj_set_pos(recv_dis->mrk_delta_lab[i], MRK_X_DELTA_POS - 200, lv_obj_get_y(recv_dis->spec_mrkx_lab[i]) + MRK_X_DELTA_POS_Y_OFFSET);
			}
		}
	}
}

void recv_move_mrkx_delta(uint8_t style)
{
	for(uint8_t i = 1;i < 4;i++)
	{
		if(style < 4)
		{
			if(recv_dis->mrk_onoff[i] == ON1 && recv_dis->mrk_delta_lab[i-1] != NULL)
			lv_obj_set_pos(recv_dis->mrk_delta_lab[i-1], MRK_X_DELTA_POS, lv_obj_get_y(recv_dis->spec_mrkx_lab[i]) + MRK_X_DELTA_POS_Y_OFFSET);
		}
		else
		{
			if(recv_dis->mrk_onoff[i] == ON1 && recv_dis->mrk_delta_lab[i-1] != NULL)
			lv_obj_set_pos(recv_dis->mrk_delta_lab[i-1], MRK_X_DELTA_POS - 200, lv_obj_get_y(recv_dis->spec_mrkx_lab[i]) + MRK_X_DELTA_POS_Y_OFFSET);
		}
	}
}
static void recv_mrk_delta_init_other(uint8_t style,uint8_t mark_cnt,float *arrayA,lv_obj_t*chart)
{
	recv_dis->mrk_onoff[recv_dis->marker_cnt] = ON1;
	apprecvSaveValue[apprecv_base_chan].mrk_OnOff_flag[recv_dis->marker_cnt] = 1;
	recv_dis->mrk_xy[recv_dis->marker_cnt].x = recv_search_next_maxamp(arrayA,0, 1);
	apprecvSaveValue[apprecv_base_chan].mrk_x[recv_dis->marker_cnt] = recv_dis->mrk_xy[recv_dis->marker_cnt].x;
	recv_dis->mrk_xy[recv_dis->marker_cnt].y = recv_get_coordt_y(chart,*(arrayA+recv_dis->mrk_xy[0].x),style);
	recv_add_solid_marker(recv_dis->mrk_xy[recv_dis->marker_cnt],
					*(arrayA + recv_dis->mrk_xy[recv_dis->marker_cnt].x),chart
					,style);
	recv_init_mrkx_lab(*(arrayA + recv_dis->mrk_xy[recv_dis->marker_cnt].x),chart,style);
	recv_init_mrkx_ta_text(recv_dis->mrk_xfreq[recv_dis->marker_cnt],chart,style);
	recv_init_mrkx_arrow_lab(chart,style);
}

/**
 *@brief add a marker(hollow triangle)
 *@param xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 */
static void recv_init_mrk_delta_symbol(uint8_t mrk_x,lv_obj_t * chart,uint8_t style);
void recv_mrk_delta(float *arrayA,lv_obj_t*chart,uint8_t style,uint8_t page)
{
	uint8_t i;
//	recv_dis->mrk_delta_mode = !recv_dis->mrk_delta_mode;
	if(apprecvSaveValue[apprecv_base_chan].mrk_delta_ref >= 1 && apprecvSaveValue[apprecv_base_chan].mrk_delta_ref <= 4)
	{
		recv_dis->mrk_delta_mode = true;
	}
	else
	{
		recv_dis->mrk_delta_mode = false;
	}

	if(recv_dis->mrk_delta_mode == true)
	{
		uint8_t marker_cnt = apprecvSaveValue[apprecv_base_chan].mrk_delta_ref - 1;

		if(recv_dis->mrk_onoff[marker_cnt] == OFF0)	//ensure marker 1 is on
		{
			recv_dis->marker_cnt = marker_cnt;
			recv_mrk_delta_init_other(style,recv_dis->marker_cnt,arrayA,chart);
		}
		bool mrk_onoff_flag = false;
		for(i = 0;i < 4;i++)
		{
			if(i != marker_cnt)
			{
				if(recv_dis->mrk_onoff[i] != OFF0)
				{
					mrk_onoff_flag = true;
				}
			}
		}

		if(mrk_onoff_flag == false)
		{
			if(marker_cnt == 0)
			{
				recv_dis->marker_cnt = 1;
			}
			else
			{
				recv_dis->marker_cnt = 0;
			}
			recv_mrk_delta_init_other(style,recv_dis->marker_cnt,arrayA,chart);
		}

		for(i=0; i<4; i++)
		{
			if(recv_dis->mrk_delta_lab[i] != NULL)
			{
				lv_obj_del(recv_dis->mrk_delta_lab[i]);
				recv_dis->mrk_delta_lab[i] = NULL;
			}
		}

		for(i=0; i<4; i++)
		{
			if(i != apprecvSaveValue[apprecv_base_chan].mrk_delta_ref - 1)
			{
				if(recv_dis->mrk_onoff[i] == ON1)
					recv_init_mrk_delta_symbol(i,chart,style);
			}
		}
	}
	else	//spec_mrk_delta_mode == false
	{
		for(i=0; i<4; i++)
		{
			if(recv_dis->mrk_delta_lab[i] != NULL)
			{
				lv_obj_del(recv_dis->mrk_delta_lab[i]);
				recv_dis->mrk_delta_lab[i] = NULL;
			}
		}
	}

	recv_mrkx_lab_amp_unit_refresh();
	recv_move_mrkx_arrow_lab(style);
	recv_marker_refresh(chart,style);
}

static void recv_init_mrk_delta_symbol(uint8_t mrk_x,lv_obj_t * chart,uint8_t style)
{
	if(recv_dis->mrk_delta_mode == true)
	{
		if(recv_dis->mrk_delta_lab[mrk_x] == NULL)
		{
//			printf_str("*********mrk_x = %d\n",mrk_x);
			uint8_t mrk_t = mrk_x;
			recv_dis->mrk_delta_lab[mrk_t] = lv_label_create(chart, NULL);
			lv_style_copy(&recv_dis->style_mrk_delta_sym[mrk_t], &lv_style_plain);
			recv_dis->style_mrk_delta_sym[mrk_t].text.font = &lv_font_dejavu_20;
			switch(mrk_t)
			{
				case 0: recv_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK1; break;
				case 1:	recv_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK2; break;
				case 2:	recv_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK3; break;
				case 3:	recv_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK4; break;
				default: break;
			}
//			recv_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_RED;
			lv_obj_set_style(recv_dis->mrk_delta_lab[mrk_t], &recv_dis->style_mrk_delta_sym[mrk_t]);
			lv_obj_set_pos(recv_dis->mrk_delta_lab[mrk_t], MRK_X_DELTA_POS, lv_obj_get_y(recv_dis->spec_mrkx_lab[mrk_x]) + MRK_X_DELTA_POS_Y_OFFSET);
			lv_label_set_text(recv_dis->mrk_delta_lab[mrk_t], SYMBOL_VIDEO);
		}
	}

	recv_refresh_mrk_delta_symbol(style);

}
/**
 *	@brief	function: markerx enter function
 *	@param	mx:1(m1),2(m2),3(m3),4(m4)...
 *	param :page = 0(m1,m2) page = 1(m3,m4)
 */
void recv_mx_enter_func(uint8_t mx,float *arrayA,lv_obj_t*chart,uint8_t page,uint8_t style,bool refresh_mrk_pos_x)
{

	uint8_t i;
	for(i=0; i<4; i++)
	{
		if(recv_dis->mrk_onoff[i] == ON1)
		{
			if(page)
			{
				switch(i)
				{
					case 2:	recvMainMenu.button1->background_color_index = 3;	break;
					case 3:	recvMainMenu.button2->background_color_index = 3;	break;
					default:break;
				}
			}
			else
			{
				switch(i)
				{
					case 0:	recvMainMenu.button1->background_color_index = 3;	break;
					case 1:	recvMainMenu.button2->background_color_index = 3;	break;
					default:break;
				}
			}

		}
	}

	recv_dis->marker_cnt = mx-1;
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == OFF0)
	{
		recv_dis->mrk_onoff[recv_dis->marker_cnt] = ON1;
		apprecvSaveValue[apprecv_base_chan].mrk_OnOff_flag[recv_dis->marker_cnt] = 1;
//		recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = OFF0;1
//		recv_dis->mrk_xy[recv_dis->marker_cnt].x = (recv_dis->marker_cnt+1)*30;
//		if(style < 8)
			recv_dis->mrk_xy[recv_dis->marker_cnt].x = recv_search_next_maxamp(arrayA, 0, 1);

			if(refresh_mrk_pos_x == true)
			apprecvSaveValue[apprecv_base_chan].mrk_x[recv_dis->marker_cnt] = recv_dis->mrk_xy[recv_dis->marker_cnt].x;
//		else
//			recv_dis->mrk_xy[recv_dis->marker_cnt].x = (uint16_t)((float)recv_search_next_maxamp(arrayA, 0, 1)*0.75);
		recvCalNowFreqSet(recv_dis->mrk_xy[recv_dis->marker_cnt].x);
//		printf_str("max x= %d;\n",recv_dis->mrk_xy[recv_dis->marker_cnt].x);
		recv_dis->mrk_xy[recv_dis->marker_cnt].y = recv_get_coordt_y(chart,*(arrayA+recv_dis->mrk_xy[recv_dis->marker_cnt].x),style);
		recv_add_solid_marker(recv_dis->mrk_xy[recv_dis->marker_cnt],
				*(arrayA + recv_dis->mrk_xy[recv_dis->marker_cnt].x),chart
				,style);
		recv_init_mrkx_lab(*(arrayA + recv_dis->mrk_xy[recv_dis->marker_cnt].x),chart,style);

		recv_init_mrkx_ta_text(recv_dis->mrk_xfreq[recv_dis->marker_cnt],chart,style);
		recv_init_mrkx_arrow_lab(chart,style);
		recv_init_mrk_delta_symbol(recv_dis->marker_cnt,chart,style);
	}
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == ON1)
	{
		recv_move_mrkx_arrow_lab(style);
		recv_marker_refresh(chart,style);
		if(page)
		{
			switch(recv_dis->marker_cnt)
		{
			case 2:	recvMainMenu.button1->background_color_index = 4;	break;
			case 3:	recvMainMenu.button2->background_color_index = 4;	break;
			default:break;
		}
		}
		else
		{
			switch(recv_dis->marker_cnt)
			{
				case 0:	recvMainMenu.button1->background_color_index = 4;	break;
				case 1:	recvMainMenu.button2->background_color_index = 4;	break;
				default:break;
			}
		}
	}
}
/**
 * @brief  marker label and text area position refresh
 * @param
 */
static void recv_spec_mrk_lab_pos_refresh(lv_obj_t * chart,uint8_t style)
{
	uint8_t i,j=0;
	for(i=0; i<4; i++)
	{
		if(recv_dis->mrk_onoff[i] == ON1)
		{
			if(style < 4)
			{
				lv_obj_set_pos(recv_dis->spec_mrkx_lab[i],RECVDISLEN-MRK_X_M_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_Hz_lab[i],RECVDISLEN-MRK_X_HZ_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_amp_lab[i],RECVDISLEN-MRK_X_AMP_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_dBm_lab[i],RECVDISLEN-MRK_X_DBM_POS,1+j*MRK_Y_AD_POS);

			}
			else
			{
				lv_obj_set_pos(recv_dis->spec_mrkx_lab[i],RECVDISLENmini-MRK_X_M_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_Hz_lab[i],RECVDISLENmini-MRK_X_HZ_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_amp_lab[i],RECVDISLENmini-MRK_X_AMP_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_dBm_lab[i],RECVDISLENmini-MRK_X_DBM_POS,1+j*MRK_Y_AD_POS);
			}
			lv_obj_set_y(recv_dis->ta_mrkx[i],j*MRK_Y_AD_POS);
			j++;
		}
	}
	recv_marker_refresh(chart,style);
}
/**
 * @brief  delete current marker delta lab symbol
 */
void recv_delete_mrk_delta_symbol(uint8_t mrk_x)
{
	if(recv_dis->mrk_delta_mode == true)
	{
		if(recv_dis->mrk_delta_lab[mrk_x] != NULL)
		{
			lv_obj_del(recv_dis->mrk_delta_lab[mrk_x]);
			recv_dis->mrk_delta_lab[mrk_x] = NULL;
		}
	}
}
void recv_spec_mrk_alloff_func(lv_obj_t * chart,uint8_t style)
{
	uint8_t i;
	for(i=0; i<4; i++)
	{
		if(recv_dis->mrk_onoff[i] == ON1)
		{

			lv_obj_del(recv_dis->spec_mk_lab[i]);
			lv_obj_del(recv_dis->spec_marker[i]);
			lv_obj_del(recv_dis->spec_mrkx_lab[i]);
			lv_obj_del(recv_dis->spec_mrkx_Hz_lab[i]);
			lv_obj_del(recv_dis->ta_mrkx[i]);
			lv_obj_del(recv_dis->spec_mrkx_amp_lab[i]);
			lv_obj_del(recv_dis->spec_mrkx_dBm_lab[i]);
			recv_delete_mrk_delta_symbol(i);
			if(recv_dis->mrkAutoOnOff[i] == ON1)
			{
				recv_dis->mrk_on_list[i] = -1;
				recv_dis->mark_on_cnt = 0;
			}

			recv_dis->mrk_onoff[i] = OFF0;
			recv_dis->mrkAutoOnOff[i] = OFF0;
			apprecvSaveValue[apprecv_base_chan].mrk_OnOff_flag[i] = 0;
			if(recv_dis->mrk_onoff[0] == OFF0 && recv_dis->mrk_onoff[1] == OFF0 &&
							recv_dis->mrk_onoff[2] == OFF0 && recv_dis->mrk_onoff[3] == OFF0)
			{
				lv_obj_del(recv_dis->spec_mrkx_arrow_lab);
				recv_dis->spec_mrkx_arrow_lab = NULL;
			}
			else
			{
				lv_obj_set_hidden(recv_dis->spec_mrkx_arrow_lab,true);
				recv_spec_mrk_lab_pos_refresh(chart,style);
			}

			switch(i)
			{
				case 0:	recvMainMenu.button1->background_color_index = 0;	break;
				case 1:	recvMainMenu.button2->background_color_index = 0;	break;
				case 2:	recvMainMenu.button1->background_color_index = 0;	break;
				case 3:	recvMainMenu.button2->background_color_index = 0;	break;
				default:break;
			}
		}
	}
	if(recv_dis->mrk_delta_mode == true)
	{
		recv_dis->mrk_delta_mode = false;
		apprecvSaveValue[apprecv_base_chan].mrk_delta_ref = 0;
//		recvMainMenu.button4->background_color_index = 0;
	}
	recv_dis->marker_cnt = 0x04;
}

/**
 * @brief on/off marker x (current_mrk)(hollow triangle)
 * @param xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 */
void recv_on_off_current_mrk(lv_obj_t * chart,uint8_t page,uint8_t style)
{
//	printf_str("off NOW_______________\n");
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == ON1)
	{
		lv_obj_del(recv_dis->spec_mk_lab[recv_dis->marker_cnt]);
		lv_obj_del(recv_dis->spec_marker[recv_dis->marker_cnt]);
		lv_obj_del(recv_dis->spec_mrkx_lab[recv_dis->marker_cnt]);
		lv_obj_del(recv_dis->spec_mrkx_Hz_lab[recv_dis->marker_cnt]);
		lv_obj_del(recv_dis->ta_mrkx[recv_dis->marker_cnt]);
		lv_obj_del(recv_dis->spec_mrkx_amp_lab[recv_dis->marker_cnt]);
		lv_obj_del(recv_dis->spec_mrkx_dBm_lab[recv_dis->marker_cnt]);

		recv_dis->mrk_onoff[recv_dis->marker_cnt] = OFF0;
		apprecvSaveValue[apprecv_base_chan].mrk_OnOff_flag[recv_dis->marker_cnt] = 0;
		uint8_t temp = 0;
		if(apprecvSaveValue[apprecv_base_chan].mrk_delta_ref > 0)
		{
			temp = apprecvSaveValue[apprecv_base_chan].mrk_delta_ref - 1;
		}
		if(recv_dis->marker_cnt == temp)
		{
			for(int i = 0;i < 4;i++)
			{
				if(i != recv_dis->marker_cnt)
				{
					recv_delete_mrk_delta_symbol(i);
				}
			}
			recv_dis->mrk_delta_mode = false;
			apprecvSaveValue[apprecv_base_chan].mrk_delta_ref = 0;
			recv_mrkx_lab_amp_unit_refresh();
		}
		else
		{
			recv_delete_mrk_delta_symbol(recv_dis->marker_cnt);
		}

		recv_dis->mrkAutoOnOff[recv_dis->marker_cnt] = OFF0;
		if(recv_dis->mrk_onoff[0] == OFF0 && recv_dis->mrk_onoff[1] == OFF0 &&
				recv_dis->mrk_onoff[2] == OFF0 && recv_dis->mrk_onoff[3] == OFF0)
		{
			lv_obj_del(recv_dis->spec_mrkx_arrow_lab);
			recv_dis->spec_mrkx_arrow_lab = NULL;

		}
		else
		{
			lv_obj_set_hidden(recv_dis->spec_mrkx_arrow_lab,true);
			recv_spec_mrk_lab_pos_refresh(chart,style);
		}
		if(page)
		{
			switch(recv_dis->marker_cnt)
			{
				case 2:	recvMainMenu.button1->background_color_index = 0;	break;
				case 3:	recvMainMenu.button2->background_color_index = 0;	break;
				default:break;
			}
		}
		else
		{
			switch(recv_dis->marker_cnt)
			{
				case 0:	recvMainMenu.button1->background_color_index = 0;	break;
				case 1:	recvMainMenu.button2->background_color_index = 0;	break;
				default:break;
			}
		}
	}
	recv_refresh_mrk_delta_symbol(style);
	int i = 0;
	for(i=0; i<4; i++)
	{
		if(recv_dis->mrk_onoff[i] == ON1)
		{
			recv_dis->marker_cnt = i;
			if(page)
			{
				switch(recv_dis->marker_cnt)
				{
					case 2:	recvMainMenu.button1->background_color_index = 3;	break;
					case 3:	recvMainMenu.button2->background_color_index = 3;	break;
					default:break;
				}
			}
			else
			{
				switch(recv_dis->marker_cnt)
				{
					case 0:	recvMainMenu.button1->background_color_index = 3;	break;
					case 1:	recvMainMenu.button2->background_color_index = 3;	break;
					default:break;
				}
			}
			recv_move_mrkx_arrow_lab(style);
			return;
		}
		else
		{
			recv_dis->marker_cnt = 0x04;
		}
	}

}

void refresh_mrk_dis_pos(uint8_t style)
{
	int i = 0;
	int j = 0;
	for(i=0; i<4; i++)
	{
		if(recv_dis->mrk_onoff[i] == ON1)
		{
			if(style < 4)
			{
				lv_obj_set_pos(recv_dis->spec_mrkx_lab[i],RECVDISLEN-MRK_X_M_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_Hz_lab[i],RECVDISLEN-MRK_X_HZ_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_amp_lab[i],RECVDISLEN-MRK_X_AMP_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_dBm_lab[i],RECVDISLEN-MRK_X_DBM_POS,1+j*MRK_Y_AD_POS);
			}
			else
			{
				lv_obj_set_pos(recv_dis->spec_mrkx_lab[i],RECVDISLENmini-MRK_X_M_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_Hz_lab[i],RECVDISLENmini-MRK_X_HZ_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_amp_lab[i],RECVDISLENmini-MRK_X_AMP_POS,1+j*MRK_Y_AD_POS);
				lv_obj_set_pos(recv_dis->spec_mrkx_dBm_lab[i],RECVDISLENmini-MRK_X_DBM_POS,1+j*MRK_Y_AD_POS);
			}
//			if(style < 4)
//				lv_obj_set_x(recv_dis->ta_mrkx[i],RECVDISLEN-MRK_X_TA_POS);
//			else
//				lv_obj_set_x(recv_dis->ta_mrkx[i],RECVDISLENmini-MRK_X_TA_POS);
			lv_obj_align(recv_dis->ta_mrkx[i] ,recv_dis->spec_mrkx_Hz_lab[i],LV_ALIGN_OUT_LEFT_MID,-1,0);
			j++;
		}
	}
	if(recv_dis->mrk_onoff[recv_dis->marker_cnt] == ON1)
	{
		if(style < 4)
		{
			lv_obj_set_pos(recv_dis->spec_mrkx_arrow_lab,RECVDISLEN-MRK_X_ARRO_POS,lv_obj_get_y(recv_dis->spec_mrkx_lab[recv_dis->marker_cnt]));
		}
		else
		{
			lv_obj_set_pos(recv_dis->spec_mrkx_arrow_lab,RECVDISLENmini-MRK_X_ARRO_POS,lv_obj_get_y(recv_dis->spec_mrkx_lab[recv_dis->marker_cnt]));
		}
	}

	recv_move_mrkx_delta(style);
}
