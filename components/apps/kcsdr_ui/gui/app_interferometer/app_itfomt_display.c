#include "app_itfomt_display.h"
#include "math.h"
extern itfomt_spec_basic_t * itfomt_spec_bsc;
itfomt_display_t * itfomt_dis = NULL;

#define ITFMRK_Y_AD_POS 22
#define ITFMRK_X_HZ_POS 154
#define ITFMRK_X_M_POS 351
#define ITFMRK_TA_WIDTH 164
#define ITFMRK_X_ARRO_POS 363
#define ITFMRK_X_AMP_POS 112
#define ITFMRK_X_DBM_POS 42

#define ITFMRK_X_DELTA_POS	215
#define ITFMRK_X_DELTA_POS_Y_OFFSET 3

extern lv_font_t kcfont24equaldgt;

static 	char spec_mk_lab_text[4][2] = {{'0','\0'},{'0','\0'},{'0','\0'},{'0','\0'}};
extern const uint8_t img_itfomt_map_spec[];
static void dis_pic_spec(void)
{
	itfomt_dis->img_style.header.w = 192,			/*Image width in pixel count*/
	itfomt_dis->img_style.header.h = 176,			/*Image height in pixel count*/
	itfomt_dis->img_style.data = img_itfomt_map_spec;	/*Pointer the array of image pixels.*/
	itfomt_dis->img_style.header.always_zero = 0;
	itfomt_dis->img_style.data_size = 192 * 176 * LV_COLOR_SIZE / 8;
	itfomt_dis->img_style.header.cf = LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED;

//	itfomt_dis->img_sym = lv_img_create(itfomt_init_str->app_itfomt_father_obj,NULL);//
	itfomt_dis->img_sym = lv_img_create(itfomt_spec_bsc->bsc_massage_bck[2],NULL);
	lv_img_set_src(itfomt_dis->img_sym,&itfomt_dis->img_style);
//	lv_obj_set_pos(itfomt_dis->img_sym,605,210);
	lv_obj_set_pos(itfomt_dis->img_sym, 6,1);
	lv_obj_set_size(itfomt_dis->img_sym,192,176);
}



void init_itfomt_dis(void)
{
	if(itfomt_dis != NULL)return;
	itfomt_dis = (itfomt_display_t*)realloc(itfomt_dis,sizeof(itfomt_display_t));
	memset(itfomt_dis,0,sizeof(itfomt_display_t));
	memset(itfomt_dis->peak_list,0,sizeof(itfomt_dis->peak_list));
	uint8_t i=0;
	for(i = 0;i < 4;i ++)
	{
		itfomt_dis->marker_points[0][i] = NULL;
		itfomt_dis->marker_points[1][i] = NULL;
		itfomt_dis->marker_points_fill[0][i] = NULL;
		itfomt_dis->marker_points_fill[1][i] = NULL;
		itfomt_dis->mrk_onoff[i]=OFF0;
		itfomt_dis->mrkAutoOnOff[i] = OFF0;
		itfomt_dis->mrk_diffCpstPhase[i] = 0.0;
		itfomt_dis->mrk_diffCpstPhase_step[i] = 1.0;
		itfomt_dis->mrk_diffCpstLev[i] = 0.0;
		itfomt_dis->mrk_diffCpstLev_step[i] = 1.0;
		itfomt_dis->mrk_diffCpstPhase_flag[i] = true;
		itfomt_dis->mrk_diffCpstLev_flag[i] = true;
		itfomt_dis->mrk_on_list[i] = -1;
	}
	itfomt_dis->spec_mrkx_arrow_lab[0] = NULL;
	itfomt_dis->spec_mrkx_arrow_lab[1] = NULL;
	itfomt_dis->marker_cnt = 0x04;//最后一个（默认值:非法值）
	itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt]=OFF0;
	itfomt_dis->dir_flag = false;
	itfomt_dis->mark_on_cnt = 0;
//	itfomt_dis->spec_span = 100000000;
	dis_pic_spec();

	itfomt_dis->mrk_delta_mode = false;
	itfomt_dis->mrk_delta_lab[0][0] = NULL;
	itfomt_dis->mrk_delta_lab[0][1] = NULL;
	itfomt_dis->mrk_delta_lab[0][2] = NULL;

	itfomt_dis->mrk_delta_lab[1][0] = NULL;
	itfomt_dis->mrk_delta_lab[1][1] = NULL;
	itfomt_dis->mrk_delta_lab[1][2] = NULL;

}
void exit_itfomt_dis(void)
{
	uint8_t i=0,j=0;
	for(i = 0;i < 4;i ++)
	{
		for( j = 0; j < 2; j ++)
		{
			if(itfomt_dis->marker_points[j][i] != NULL)
			{
				free(itfomt_dis->marker_points[j][i]);
				itfomt_dis->marker_points[j][i] = NULL;
//				printf_str("--");
			}
			if(itfomt_dis->marker_points_fill[j][i] != NULL)
			{
				free(itfomt_dis->marker_points_fill[j][i]);
				itfomt_dis->marker_points_fill[j][i] = NULL;
//				printf_str(">>");
			}
		}
	}
	free(itfomt_dis);
	itfomt_dis = NULL;
}


/**
 * @brief	search a next maximum value on a array.
 * @param	x_array:array
 * @param	cur_mrk_amp:current marker amplitude value;
 * @param	new_or_next_flag: =1: turn on a marker, =2:search the next peak; = 3 在自动峰值的时候查找最大值（与1类似，只是多了一个判断条件）。
 * @return	the position on array.
 */

uint16_t itfomt_search_next_maxamp(float * x_array,float cur_mrk_amp, uint8_t new_or_next_flag)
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
	for(index = 1; index < ITFOMTDISLEN; index++)
	{
		if(x_array[(index-1)] > x_array[index] && x_array[index] < x_array[(index+1)])	//judge valley
		{//crest_index < valley_index
			valley_index = index;
			found_valley_flag = 1;
			if(found_crest_flag == 1)
			{
				if(x_array[crest_index] - x_array[valley_index] > 1.0)
				{
					itfomt_dis->peak_list[pl_index++] = crest_index;	//crest valid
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
					itfomt_dis->peak_list[pl_index++] = crest_index;	//crest valid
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

			if(x_array[itfomt_dis->peak_list[i]] < x_array[itfomt_dis->peak_list[j]])
			{
				temp = itfomt_dis->peak_list[i];
				itfomt_dis->peak_list[i] = itfomt_dis->peak_list[j];
				itfomt_dis->peak_list[j] = temp;
			}
		}
	}
//	for(i=0; i<pl_index; i++)
//	{
//		printf_str("peak_list[%d] = %d, amp=%f\n",i , itfomt_dis->peak_list[i], x_array[itfomt_dis->peak_list[i]]);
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
					return (itfomt_dis->peak_list[l]);
				}
				for(k=0; k<4; k++)
				{
					if( itfomt_dis->mrk_onoff[k] == ON1 && itfomt_dis->mrk_xy[k].x == itfomt_dis->peak_list[l] && k != itfomt_dis->marker_cnt)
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
					return (itfomt_dis->peak_list[l]);
				}
			}
		}
		else
		{
			return (599);
		}
//		printf_str("return peak_list[%d] =%d\n",l,itfomt_dis->peak_list[l]);
		return (itfomt_dis->peak_list[l]);
	}
	else if(new_or_next_flag == 2)	//to next peak
	{
		for(k=0; k<pl_index; k++)
		{
			if(cur_mrk_amp == x_array[itfomt_dis->peak_list[k]])
			{
				if(itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x != itfomt_dis->peak_list[k])
				{
//					printf_str("return peak_list[%d] =%d\n",k,itfomt_dis->peak_list[k]);
					return (itfomt_dis->peak_list[k]);
					}
			}
			else if(cur_mrk_amp > x_array[itfomt_dis->peak_list[k]])
			{
//				printf_str("return peak_list[%d] =%d\n",k,itfomt_dis->peak_list[k]);
				return (itfomt_dis->peak_list[k]);
			}
		}
	}
	else if(new_or_next_flag == 3)	//turn on the new marker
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
//					printf_str("return peak_list[%d] =%d\n",l,itfomt_dis->peak_list[l]);
					return (itfomt_dis->peak_list[l]);
				}
				for(k=0; k<4; k++)
				{
					if(itfomt_dis->mrk_onoff[k] == ON1 && itfomt_dis->mrkAutoOnOff[k] == ON1)
					{
						mrk_cnt = mrk_cnt + 1;
					}
					if( itfomt_dis->mrk_onoff[k] == ON1 && itfomt_dis->mrk_xy[k].x != itfomt_dis->peak_list[l]
						 && itfomt_dis->mrkAutoOnOff[k] == ON1)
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
//					printf_str("return peak_list[%d] =%d\n",l,itfomt_dis->peak_list[l]);
					return (itfomt_dis->peak_list[l]);
				}
			}
		}
		else
		{
//			printf_str("return peak_list[%d] =%d\n",l,itfomt_dis->peak_list[l]);
			return (599);
		}
//		printf_str("return peak_list[%d] =%d\n",l,itfomt_dis->peak_list[l]);
		return (itfomt_dis->peak_list[l]);
	}
	return  0;
}

/**
 * @brief	search a Auto maximum value on a array.
 * @param	x_array:array
 * @param	cur_mrk_amp:current marker amplitude value;
 * @param	new_or_next_flag: =1: turn on a marker, =2:search the next peak; = 3 在自动峰值的时候查找最大值（与1类似，只是多了一个判断条件）。
 * @return	the position on array.
 */
//#include "stdlib.h"
uint16_t itfomt_search_Auto_maxamp(float * x_array,float cur_mrk_amp,uint8_t num_mrk)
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
	for(index = 1; index < ITFOMTDISLEN; index++)
	{
		if(x_array[(index-1)] > x_array[index] && x_array[index] < x_array[(index+1)])	//judge valley
		{//crest_index < valley_index
			valley_index = index;
			found_valley_flag = 1;
			if(found_crest_flag == 1)
			{
				if(x_array[crest_index] - x_array[valley_index] > 1.0)
				{
					itfomt_dis->peak_list[pl_index++] = crest_index;	//crest valid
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
					itfomt_dis->peak_list[pl_index++] = crest_index;	//crest valid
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

			if(x_array[itfomt_dis->peak_list[i]] < x_array[itfomt_dis->peak_list[j]])
			{
				temp = itfomt_dis->peak_list[i];
				itfomt_dis->peak_list[i] = itfomt_dis->peak_list[j];
				itfomt_dis->peak_list[j] = temp;
			}
		}
	}
//	printf_str("list_mark0 = %d;num_mrk =%d \n",itfomt_dis->mrk_on_list[0],num_mrk);
//	printf_str("list_mark1 = %d;num_mrk =%d \n",itfomt_dis->mrk_on_list[1],num_mrk);
//	printf_str("list_mark2 = %d;num_mrk =%d \n",itfomt_dis->mrk_on_list[2],num_mrk);
//	printf_str("list_mark3 = %d;num_mrk =%d \n",itfomt_dis->mrk_on_list[3],num_mrk);
//	printf_str("itfomt_dis->peak_list[0] =%d \n",itfomt_dis->peak_list[0]);
//	printf_str("itfomt_dis->peak_list[1] =%d \n",itfomt_dis->peak_list[1]);
//	printf_str("itfomt_dis->peak_list[2] =%d \n",itfomt_dis->peak_list[2]);
//	printf_str("itfomt_dis->peak_list[3] =%d \n",itfomt_dis->peak_list[3]);
//	return (itfomt_dis->peak_list[num_mrk-1]);
//	if(num_mrk == itfomt_dis->mrk_on_list[0])
//	{
//		return (itfomt_dis->peak_list[0]);
//	}
//	else if(num_mrk == itfomt_dis->mrk_on_list[1])
//	{
//		return (itfomt_dis->peak_list[1]);
//	}
//	else if(num_mrk == itfomt_dis->mrk_on_list[2])
//	{
//		return (itfomt_dis->peak_list[2]);
//	}
//	else if(num_mrk == itfomt_dis->mrk_on_list[3])
//	{
//		return (itfomt_dis->peak_list[3]);
//	}
//	else
//	{
//		return 0;
//	}
	return itfomt_dis->peak_list[num_mrk];
//	switch(num_mrk)
//	{
//		case 0:return (itfomt_dis->peak_list[0]);break;
//		case 1:return (itfomt_dis->peak_list[1]);break;
//		case 2:return (itfomt_dis->peak_list[2]);break;
//		case 3:return (itfomt_dis->peak_list[3]);break;
//		default:return 0;break;
//	}

//	return  0;
}

/**
 * @brief  get y coordinate by y_amplitude
 * @param  y_amp:amplitude, chart:current chart object.
 */
static int16_t get_coordt_y(lv_obj_t * chart,float y_amp)
{
	int16_t coord_y;
	float y_tmp;

	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
//    lv_coord_t y1_ofs = chart->coords.y1;
//    lv_coord_t y2_ofs = chart->coords.y2;

	y_tmp = ( y_amp - ext->ymin) * ITFOMT_CHART_HEIGHT;
	y_tmp = y_tmp / (ext->ymax - ext->ymin);
	coord_y = (int16_t)(ITFOMT_CHART_HEIGHT - y_tmp + 0.5);// +0.5:rounding off

	if(coord_y < 1)
	{
		coord_y = 0;
	}
	else if(coord_y > ITFOMT_CHART_HEIGHT)
	{
		coord_y = ITFOMT_CHART_HEIGHT;
	}

	return coord_y;
}


/**
 * @brief 	display a marker on the coordinate(hollow triangle)
 * @param 	xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 * @param	mx_cnt:which one the marker
 */
static void dis_hollow_marker(lv_point_t xy,float now_amp,float now_amp2, uint8_t mx_cnt,lv_obj_t *now_chart,lv_obj_t *now_chart2)
{
	if(itfomt_dis->marker_cnt > 3)
	{
		return;
	}
	xy.y = get_coordt_y(now_chart,now_amp);
//	int16_t  xyy2 = get_coordt_y(now_chart,now_amp2);
//	debug("xy.y=%d\n",xy.y);

	if(xy.y > 18)
	{
		xy.y = xy.y - 2;
		lv_obj_set_pos(itfomt_dis->spec_mk_lab[0][mx_cnt], xy.x-3, xy.y - 13 - SPEC_MK_H_PX);	//lab:'1','2',...
		// initial hollow triangle coordinate
		itfomt_dis->marker_points[0][mx_cnt][0].x = xy.x-SPEC_MK_W_PX;
		itfomt_dis->marker_points[0][mx_cnt][0].y = xy.y-SPEC_MK_H_PX;
		itfomt_dis->marker_points[0][mx_cnt][1].x = xy.x;
		itfomt_dis->marker_points[0][mx_cnt][1].y = xy.y;
		itfomt_dis->marker_points[0][mx_cnt][2].x = xy.x+SPEC_MK_W_PX;
		itfomt_dis->marker_points[0][mx_cnt][2].y = xy.y-SPEC_MK_H_PX;
		itfomt_dis->marker_points[0][mx_cnt][3].x = xy.x-SPEC_MK_W_PX;
		itfomt_dis->marker_points[0][mx_cnt][3].y = xy.y-SPEC_MK_H_PX;
	}
	else
	{
		xy.y = xy.y + 2;
		lv_obj_set_pos(itfomt_dis->spec_mk_lab[0][mx_cnt], xy.x-3, xy.y + SPEC_MK_H_PX);	//lab:'1','2',...
		// initial hollow triangle coordinate
		itfomt_dis->marker_points[0][mx_cnt][0].x = xy.x-SPEC_MK_W_PX;
		itfomt_dis->marker_points[0][mx_cnt][0].y = xy.y+SPEC_MK_H_PX;
		itfomt_dis->marker_points[0][mx_cnt][1].x = xy.x;
		itfomt_dis->marker_points[0][mx_cnt][1].y = xy.y;
		itfomt_dis->marker_points[0][mx_cnt][2].x = xy.x+SPEC_MK_W_PX;
		itfomt_dis->marker_points[0][mx_cnt][2].y = xy.y+SPEC_MK_H_PX;
		itfomt_dis->marker_points[0][mx_cnt][3].x = xy.x-SPEC_MK_W_PX;
		itfomt_dis->marker_points[0][mx_cnt][3].y = xy.y+SPEC_MK_H_PX;
	}
	// draw triangle
	lv_line_set_points(itfomt_dis->spec_marker[0][mx_cnt], itfomt_dis->marker_points[0][mx_cnt], 4);

	int16_t  xyy2 = get_coordt_y(now_chart2,now_amp2);
//	debug("xy.y=%d\n",xy.y);

	if(xyy2 > 18)
	{
		xyy2 = xyy2 - 2;
		lv_obj_set_pos(itfomt_dis->spec_mk_lab[1][mx_cnt], xy.x-3, xyy2 - 13 - SPEC_MK_H_PX);	//lab:'1','2',...
		// initial hollow triangle coordinate
		itfomt_dis->marker_points[1][mx_cnt][0].x = xy.x-SPEC_MK_W_PX;
		itfomt_dis->marker_points[1][mx_cnt][0].y = xyy2-SPEC_MK_H_PX;
		itfomt_dis->marker_points[1][mx_cnt][1].x = xy.x;
		itfomt_dis->marker_points[1][mx_cnt][1].y = xyy2;
		itfomt_dis->marker_points[1][mx_cnt][2].x = xy.x+SPEC_MK_W_PX;
		itfomt_dis->marker_points[1][mx_cnt][2].y = xyy2-SPEC_MK_H_PX;
		itfomt_dis->marker_points[1][mx_cnt][3].x = xy.x-SPEC_MK_W_PX;
		itfomt_dis->marker_points[1][mx_cnt][3].y = xyy2-SPEC_MK_H_PX;
	}
	else
	{
		xyy2 = xyy2 + 2;
		lv_obj_set_pos(itfomt_dis->spec_mk_lab[1][mx_cnt], xy.x-3, xyy2 + SPEC_MK_H_PX);	//lab:'1','2',...
		// initial hollow triangle coordinate
		itfomt_dis->marker_points[1][mx_cnt][0].x = xy.x-SPEC_MK_W_PX;
		itfomt_dis->marker_points[1][mx_cnt][0].y = xyy2+SPEC_MK_H_PX;
		itfomt_dis->marker_points[1][mx_cnt][1].x = xy.x;
		itfomt_dis->marker_points[1][mx_cnt][1].y = xyy2;
		itfomt_dis->marker_points[1][mx_cnt][2].x = xy.x+SPEC_MK_W_PX;
		itfomt_dis->marker_points[1][mx_cnt][2].y = xyy2+SPEC_MK_H_PX;
		itfomt_dis->marker_points[1][mx_cnt][3].x = xy.x-SPEC_MK_W_PX;
		itfomt_dis->marker_points[1][mx_cnt][3].y = xyy2+SPEC_MK_H_PX;
	}
	// draw triangle
	lv_line_set_points(itfomt_dis->spec_marker[1][mx_cnt], itfomt_dis->marker_points[1][mx_cnt], 4);
}

/**
 * @brief 	display a solid marker on the coordinate(fill triangle)
 * @param 	xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 * @param	mx_cnt:which one the marker
 */
static void dis_solid_marker(lv_point_t xy,float now_amp,float now_amp2, uint8_t mx_cnt,lv_obj_t *now_chart,lv_obj_t *now_chart2)
{
	if(itfomt_dis->marker_cnt > 3)
	{
		return;
	}
	xy.y = get_coordt_y(now_chart,now_amp);

//	debug("xy.y=%d\n",xy.y);
	uint8_t temp_px;
	if(xy.y > 18)
	{
		xy.y = xy.y - 2;
		lv_obj_set_pos(itfomt_dis->spec_mk_lab[0][mx_cnt], xy.x-3, xy.y - 13 - SPEC_MK_H_PX);	//lab:'1','2',...
		for(temp_px=0; temp_px<SPEC_MK_H_PX; temp_px++)
		{
			// initial triangle coordinate, down triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			itfomt_dis->marker_points_fill[0][mx_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_W_PX - temp_px);
			itfomt_dis->marker_points_fill[0][mx_cnt][temp_px*2+0].y = xy.y-(SPEC_MK_H_PX - temp_px);
			itfomt_dis->marker_points_fill[0][mx_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_W_PX - temp_px);
			itfomt_dis->marker_points_fill[0][mx_cnt][temp_px*2+1].y = xy.y-(SPEC_MK_H_PX - temp_px);
		}
		itfomt_dis->marker_points_fill[0][mx_cnt][16].x = xy.x;
		itfomt_dis->marker_points_fill[0][mx_cnt][16].y = xy.y;
		// draw triangle
		lv_line_set_points(itfomt_dis->spec_marker[0][mx_cnt], itfomt_dis->marker_points_fill[0][mx_cnt], 17);
	}
	else
	{
		xy.y = xy.y + 2;
		lv_obj_set_pos(itfomt_dis->spec_mk_lab[0][mx_cnt], xy.x-3, xy.y + SPEC_MK_H_PX);	//lab:'1','2',...
		for(temp_px=0; temp_px<SPEC_MK_H_PX; temp_px++)
		{
			// initial triangle coordinate ,up triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			itfomt_dis->marker_points_fill[0][mx_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_W_PX - temp_px);
			itfomt_dis->marker_points_fill[0][mx_cnt][temp_px*2+0].y = xy.y+(SPEC_MK_H_PX - temp_px);
			itfomt_dis->marker_points_fill[0][mx_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_W_PX - temp_px);
			itfomt_dis->marker_points_fill[0][mx_cnt][temp_px*2+1].y = xy.y+(SPEC_MK_H_PX - temp_px);
		}
		itfomt_dis->marker_points_fill[0][mx_cnt][16].x = xy.x;
		itfomt_dis->marker_points_fill[0][mx_cnt][16].y = xy.y;
		// draw triangle
		lv_line_set_points(itfomt_dis->spec_marker[0][mx_cnt], itfomt_dis->marker_points_fill[0][mx_cnt], 17);
	}

	int16_t xyy2 = get_coordt_y(now_chart2,now_amp2);

	if(xyy2 > 18)
		{
			xyy2 = xyy2 -2;
			lv_obj_set_pos(itfomt_dis->spec_mk_lab[1][mx_cnt], xy.x-3, xyy2 - 13 - SPEC_MK_H_PX);	//lab:'1','2',...
			for(temp_px=0; temp_px<SPEC_MK_H_PX; temp_px++)
			{
				// initial triangle coordinate, down triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
				itfomt_dis->marker_points_fill[1][mx_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_W_PX - temp_px);
				itfomt_dis->marker_points_fill[1][mx_cnt][temp_px*2+0].y = xyy2-(SPEC_MK_H_PX - temp_px);
				itfomt_dis->marker_points_fill[1][mx_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_W_PX - temp_px);
				itfomt_dis->marker_points_fill[1][mx_cnt][temp_px*2+1].y = xyy2-(SPEC_MK_H_PX - temp_px);
			}

			itfomt_dis->marker_points_fill[1][mx_cnt][16].x = xy.x;
			itfomt_dis->marker_points_fill[1][mx_cnt][16].y = xyy2;
			// draw triangle
			lv_line_set_points(itfomt_dis->spec_marker[1][mx_cnt], itfomt_dis->marker_points_fill[1][mx_cnt], 17);
		}
		else
		{
			xyy2 = xyy2 + 2;
			lv_obj_set_pos(itfomt_dis->spec_mk_lab[1][mx_cnt], xy.x-3, xyy2 + SPEC_MK_H_PX);	//lab:'1','2',...
			for(temp_px=0; temp_px<SPEC_MK_H_PX; temp_px++)
			{
				// initial triangle coordinate ,up triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
				itfomt_dis->marker_points_fill[1][mx_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_W_PX - temp_px);
				itfomt_dis->marker_points_fill[1][mx_cnt][temp_px*2+0].y = xyy2+(SPEC_MK_H_PX - temp_px);
				itfomt_dis->marker_points_fill[1][mx_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_W_PX - temp_px);
				itfomt_dis->marker_points_fill[1][mx_cnt][temp_px*2+1].y = xyy2+(SPEC_MK_H_PX - temp_px);
			}

			itfomt_dis->marker_points_fill[1][mx_cnt][16].x = xy.x;
			itfomt_dis->marker_points_fill[1][mx_cnt][16].y = xyy2;
			// draw triangle
			lv_line_set_points(itfomt_dis->spec_marker[1][mx_cnt], itfomt_dis->marker_points_fill[1][mx_cnt], 17);
		}
}



/**
 * @brief add a marker(hollow triangle)
 * @param xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 */
void add_solid_marker(lv_point_t xy,float now_amp,lv_obj_t * now_chart,float now_amp2,lv_obj_t * now_chart2)
{
	uint8_t temp_px = 0;
	if(itfomt_dis->marker_cnt > 3)
	{
		return;
	}
	itfomt_dis->mrk_yamp[0][itfomt_dis->marker_cnt] = now_amp;
	itfomt_dis->mrk_yamp[1][itfomt_dis->marker_cnt] = now_amp2;
	xy.y = get_coordt_y(now_chart,now_amp);

	// init display a marker label "1",...
	itfomt_dis->spec_mk_lab[0][itfomt_dis->marker_cnt] = lv_label_create(now_chart,NULL);
	lv_style_copy(&itfomt_dis->style_marker_lab[itfomt_dis->marker_cnt], &lv_style_plain);
	switch(itfomt_dis->marker_cnt)
	{
		case 0:	itfomt_dis->style_marker_lab[itfomt_dis->marker_cnt].text.color = LV_COLOR_MRK1; break;	//marker1 color
		case 1:	itfomt_dis->style_marker_lab[itfomt_dis->marker_cnt].text.color = LV_COLOR_MRK2;	break; //marker2 color
		case 2:	itfomt_dis->style_marker_lab[itfomt_dis->marker_cnt].text.color = LV_COLOR_MRK3;	break; //marker3 color
		case 3:	itfomt_dis->style_marker_lab[itfomt_dis->marker_cnt].text.color = LV_COLOR_MRK4;	break; //marker4 color
		default:break;	//marker1 color
	}
	itfomt_dis->style_marker_lab[itfomt_dis->marker_cnt].text.font = &lv_font16;
//	itfomt_dis->style_marker_lab[itfomt_dis->marker_cnt].text.font = &arial_18;
	itfomt_dis->style_marker_lab[itfomt_dis->marker_cnt].text.letter_space = 1;
	itfomt_dis->style_marker_lab[itfomt_dis->marker_cnt].text.line_space = 1;
	lv_obj_set_style(itfomt_dis->spec_mk_lab[0][itfomt_dis->marker_cnt], &itfomt_dis->style_marker_lab[itfomt_dis->marker_cnt]);

	snprintf(spec_mk_lab_text[itfomt_dis->marker_cnt],2,"%d",itfomt_dis->marker_cnt+1);

	lv_label_set_text(itfomt_dis->spec_mk_lab[0][itfomt_dis->marker_cnt],spec_mk_lab_text[itfomt_dis->marker_cnt]);

	if(xy.y > 18)
	{
		xy.y = xy.y - 2;
		lv_obj_set_pos(itfomt_dis->spec_mk_lab[0][itfomt_dis->marker_cnt],xy.x-3,xy.y - 13 - SPEC_MK_H_PX);	//lab:'1','2',...

		if(itfomt_dis->marker_points[0][itfomt_dis->marker_cnt] == NULL)
		{
			itfomt_dis->marker_points[0][itfomt_dis->marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t)*4);//lv_point_t = 4 points,hollow triangle
			itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t)*17);//lv_point_t = 12 points,solid triangle
		}
		// init draw a solid triangle, down triangle
		for(temp_px=0; temp_px<SPEC_MK_H_PX; temp_px++)
		{
			// initial triangle coordinate, down triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_W_PX - temp_px);
			itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt][temp_px*2+0].y = xy.y-(SPEC_MK_H_PX - temp_px);
			itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_W_PX - temp_px);
			itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt][temp_px*2+1].y = xy.y-(SPEC_MK_H_PX - temp_px);
		}
		itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt][16].x = xy.x;
		itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt][16].y = xy.y;
	}
	else
	{
		xy.y = xy.y + 2;
		lv_obj_set_pos(itfomt_dis->spec_mk_lab[0][itfomt_dis->marker_cnt],xy.x-3,xy.y + SPEC_MK_H_PX);	//lab:'1','2',...

		if(itfomt_dis->marker_points[0][itfomt_dis->marker_cnt] == NULL)
		{
			itfomt_dis->marker_points[0][itfomt_dis->marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t)*4);//lv_point_t = 4 points,hollow triangle
			itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t)*17);//lv_point_t = 12 points,solid triangle
		}
		// init draw a holow triangle,up triangle
		// init draw a solid triangle, down triangle
		for(temp_px=0; temp_px<SPEC_MK_H_PX; temp_px++)
		{
			// initial triangle coordinate ,up triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_W_PX - temp_px);
			itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt][temp_px*2+0].y = xy.y+(SPEC_MK_H_PX - temp_px);
			itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_W_PX - temp_px);
			itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt][temp_px*2+1].y = xy.y+(SPEC_MK_H_PX - temp_px);
		}
		itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt][16].x = xy.x;
		itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt][16].y = xy.y;
	}

	itfomt_dis->spec_marker[0][itfomt_dis->marker_cnt] = lv_line_create(now_chart,NULL);

	lv_style_copy(&itfomt_dis->style_marker[itfomt_dis->marker_cnt], &lv_style_plain);
	switch(itfomt_dis->marker_cnt)
	{
		case 0:	itfomt_dis->style_marker[itfomt_dis->marker_cnt].line.color = LV_COLOR_MRK1; break;	//marker1 color
		case 1:	itfomt_dis->style_marker[itfomt_dis->marker_cnt].line.color = LV_COLOR_MRK2;	break; //marker2 color
		case 2:	itfomt_dis->style_marker[itfomt_dis->marker_cnt].line.color = LV_COLOR_MRK3;	break; //marker3 color
		case 3:	itfomt_dis->style_marker[itfomt_dis->marker_cnt].line.color = LV_COLOR_MRK4;	break; //marker4 color
		default:break;	//marker1 color
	}
	itfomt_dis->style_marker[itfomt_dis->marker_cnt].line.width = 1;
	lv_obj_set_style(itfomt_dis->spec_marker[0][itfomt_dis->marker_cnt], &itfomt_dis->style_marker[itfomt_dis->marker_cnt]);
	// draw hollow triangle
//	lv_line_set_points(spec_marker[marker_cnt], marker_points[marker_cnt], 4);
	// draw solid triangle
	lv_line_set_points(itfomt_dis->spec_marker[0][itfomt_dis->marker_cnt], itfomt_dis->marker_points_fill[0][itfomt_dis->marker_cnt], 17);

	int16_t xyy2 = get_coordt_y(now_chart2,now_amp2);

// init display a marker label "1",...
	itfomt_dis->spec_mk_lab[1][itfomt_dis->marker_cnt] = lv_label_create(now_chart2,NULL);

	lv_obj_set_style(itfomt_dis->spec_mk_lab[1][itfomt_dis->marker_cnt], &itfomt_dis->style_marker_lab[itfomt_dis->marker_cnt]);

	snprintf(spec_mk_lab_text[itfomt_dis->marker_cnt],2,"%d",itfomt_dis->marker_cnt+1);

	lv_label_set_text(itfomt_dis->spec_mk_lab[1][itfomt_dis->marker_cnt],spec_mk_lab_text[itfomt_dis->marker_cnt]);

	if(xyy2 > 18)
	{
		xyy2 = xyy2 - 2;
		lv_obj_set_pos(itfomt_dis->spec_mk_lab[1][itfomt_dis->marker_cnt],xy.x-3,xyy2 - 13 - SPEC_MK_H_PX);	//lab:'1','2',...

		if(itfomt_dis->marker_points[1][itfomt_dis->marker_cnt] == NULL)
		{
			itfomt_dis->marker_points[1][itfomt_dis->marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t )*4);//lv_point_t = 4 points,hollow triangle
			itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t )*17);//lv_point_t = 12 points,solid triangle
		}
		// init draw a solid triangle, down triangle
		for(temp_px=0; temp_px<SPEC_MK_H_PX; temp_px++)
		{
			// initial triangle coordinate, down triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_W_PX - temp_px);
			itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt][temp_px*2+0].y = xyy2-(SPEC_MK_H_PX - temp_px);
			itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_W_PX - temp_px);
			itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt][temp_px*2+1].y = xyy2-(SPEC_MK_H_PX - temp_px);
		}
		itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt][16].x = xy.x;
		itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt][16].y = xyy2;
	}
	else
	{
		xyy2 = xyy2 + 2;
		lv_obj_set_pos(itfomt_dis->spec_mk_lab[1][itfomt_dis->marker_cnt],xy.x-3,xyy2 + SPEC_MK_H_PX);	//lab:'1','2',...

		if(itfomt_dis->marker_points[1][itfomt_dis->marker_cnt] == NULL)
		{
			itfomt_dis->marker_points[1][itfomt_dis->marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t )*4);//lv_point_t = 4 points,hollow triangle
			itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt] = (lv_point_t *)malloc(sizeof(lv_point_t )*17);//lv_point_t = 12 points,solid triangle
		}
		// init draw a holow triangle,up triangle
		// init draw a solid triangle, down triangle
		for(temp_px=0; temp_px<SPEC_MK_H_PX; temp_px++)
		{
			// initial triangle coordinate ,up triangle(just for isosceles triangle:SPEC_MK_WIDTH_PX == SPEC_MK_HEIGHT_PX;points=SPEC_MK_HEIGHT_PX*2+1)
			itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt][temp_px*2+0].x = xy.x-(SPEC_MK_W_PX - temp_px);
			itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt][temp_px*2+0].y = xyy2+(SPEC_MK_H_PX - temp_px);
			itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt][temp_px*2+1].x = xy.x+(SPEC_MK_W_PX - temp_px);
			itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt][temp_px*2+1].y = xyy2+(SPEC_MK_H_PX - temp_px);
		}
		itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt][16].x = xy.x;
		itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt][16].y = xyy2;
	}

	itfomt_dis->spec_marker[1][itfomt_dis->marker_cnt] = lv_line_create(now_chart2,NULL);
	lv_obj_set_style(itfomt_dis->spec_marker[1][itfomt_dis->marker_cnt], &itfomt_dis->style_marker[itfomt_dis->marker_cnt]);
	// draw hollow triangle
//	lv_line_set_points(spec_marker[marker_cnt], marker_points[marker_cnt], 4);
	// draw solid triangle
	lv_line_set_points(itfomt_dis->spec_marker[1][itfomt_dis->marker_cnt], itfomt_dis->marker_points_fill[1][itfomt_dis->marker_cnt], 17);

}
/*drawing_phase_spec 根据相位画箭头
 *phase ,当前的相位偏差，
 *line_obj，当前的对象，
 *style 选择风格，是显示相位还是显示方向，显示方向的话，方向刚好取反，0-》正常相位。1-》去反，
 *x:当前marker
 */
static void drawing_phase_spec(float phase,lv_obj_t * line_obj ,uint8_t style,uint8_t x)
{
	if(phase > 360  || phase < -360)
	{
		phase = -90;
	}
	float new_phase = 0.0;
	if(style == 0)
	{
		if(itfomt_dis->dir_flag == true)
			new_phase = phase;
		else
			new_phase = phase - 90;
	}
	else
	{
		new_phase = -phase;
	}
	uint16_t x0 = 701,x1 = 435;
	uint16_t y0 = 298,y1 = 288;

	uint16_t x2 = 435,x3 = 435;
	uint16_t y2 = 288,y3 = 288;
	uint16_t deart = 7;
	uint16_t r = 75,r1 = r-deart;
	x1 = (uint16_t)(x0 + r * cos(new_phase * 3.14159265 /180));
	y1 = (uint16_t)(y0 + r * sin(new_phase * 3.14159265 /180));

	x2 = (uint16_t)(x0 + r1 * cos((new_phase+6) * 3.14159265 /180));
	y2 = (uint16_t)(y0 + r1 * sin((new_phase+6) * 3.14159265 /180));

	x3 = (uint16_t)(x0 + r1 * cos((new_phase-6) * 3.14159265 /180));
	y3 = (uint16_t)(y0 + r1 * sin((new_phase-6) * 3.14159265 /180));

	itfomt_dis->phase_line_points[style][x][0].x = x0;itfomt_dis->phase_line_points[style][x][0].y = y0;
	itfomt_dis->phase_line_points[style][x][1].x = x1;itfomt_dis->phase_line_points[style][x][1].y = y1;
	itfomt_dis->phase_line_points[style][x][2].x = x2;itfomt_dis->phase_line_points[style][x][2].y = y2;
	itfomt_dis->phase_line_points[style][x][3].x = x1;itfomt_dis->phase_line_points[style][x][3].y = y1;
	itfomt_dis->phase_line_points[style][x][4].x = x3;itfomt_dis->phase_line_points[style][x][4].y = y3;
	lv_line_set_points(line_obj , itfomt_dis->phase_line_points[style][x], 5);
}
/**
 * @brief  initial marker x lab
 * @param
 */
static void itfomt_mrkx_lab_amp_unit_refresh(void);
//extern lv_font_t arial_18;
void itfomt_init_mrkx_lab(float now_amp,lv_obj_t * chart,float now_amp2,lv_obj_t * chart2)
{
	uint8_t i,j=0;
	char str_mrk_amp[20];	//[7]='\0'
	itfomt_dis->spec_mrkx_lab[0][itfomt_dis->marker_cnt] = lv_label_create(chart, NULL);
	itfomt_dis->spec_mrkx_Hz_lab[0][itfomt_dis->marker_cnt] = lv_label_create(chart, NULL);
	itfomt_dis->spec_mrkx_amp_lab[0][itfomt_dis->marker_cnt] = lv_label_create(chart, NULL);
	itfomt_dis->spec_mrkx_dBm_lab[0][itfomt_dis->marker_cnt] = lv_label_create(chart, NULL);

	itfomt_dis->specMrkDifPhaseLab[itfomt_dis->marker_cnt] = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[0], NULL);
	itfomt_dis->specMrkDifPhaseNum[itfomt_dis->marker_cnt] = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[0], NULL);
	itfomt_dis->specMrkDifPhaseUnit[itfomt_dis->marker_cnt] = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[0], NULL);

	itfomt_dis->specMrkDifPhaseCLab[itfomt_dis->marker_cnt] = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[0], NULL);
	itfomt_dis->specMrkDifPhaseCNumBck[itfomt_dis->marker_cnt] = lv_obj_create(itfomt_spec_bsc->bsc_massage_bck[0], NULL);
	lv_obj_set_size(itfomt_dis->specMrkDifPhaseCNumBck[itfomt_dis->marker_cnt],70,22);
	itfomt_dis->specMrkDifPhaseCNum[itfomt_dis->marker_cnt] = lv_label_create(itfomt_dis->specMrkDifPhaseCNumBck[itfomt_dis->marker_cnt], NULL);
	itfomt_dis->specMrkDifPhaseCUnit[itfomt_dis->marker_cnt] = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[0], NULL);

	itfomt_dis->specMrkDifLevLab[itfomt_dis->marker_cnt] = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[1], NULL);
	itfomt_dis->specMrkDifLevNum[itfomt_dis->marker_cnt] = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[1], NULL);
	itfomt_dis->specMrkDifLevUnit[itfomt_dis->marker_cnt] = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[1], NULL);

	itfomt_dis->specMrkDifLevCLab[itfomt_dis->marker_cnt] = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[1], NULL);
	itfomt_dis->specMrkDifLevCNumBck[itfomt_dis->marker_cnt] = lv_obj_create(itfomt_spec_bsc->bsc_massage_bck[1], NULL);
	lv_obj_set_size(itfomt_dis->specMrkDifLevCNumBck[itfomt_dis->marker_cnt],70,22);
	itfomt_dis->specMrkDifLevCNum[itfomt_dis->marker_cnt] = lv_label_create(itfomt_dis->specMrkDifLevCNumBck[itfomt_dis->marker_cnt], NULL);
//	itfomt_dis->specMrkDifLevCUnit[itfomt_dis->marker_cnt] = lv_label_create(itfomt_spec_bsc->bsc_massage_bck1, NULL);
	/****************/
	itfomt_dis->itfomtdir_line[itfomt_dis->marker_cnt] = lv_line_create(itfomt_init_str->app_itfomt_father_obj, NULL);
	itfomt_dis->itfomtdir_line_mirror[itfomt_dis->marker_cnt] = lv_line_create(itfomt_init_str->app_itfomt_father_obj, NULL);

	/****************/
	for(i=0; i<4; i++)
	{
		lv_style_copy(&itfomt_dis->style_Mx_lab[i], &lv_style_plain);
		itfomt_dis->style_Mx_lab[i].text.font = &kcfont24equaldgt;
		itfomt_dis->style_Mx_lab[i].text.letter_space = 1;
		itfomt_dis->style_Mx_lab[i].text.line_space = 1;
		switch(i)
		{
			case 0:	itfomt_dis->style_Mx_lab[i].text.color = LV_COLOR_MRK1;	break;
			case 1:	itfomt_dis->style_Mx_lab[i].text.color = LV_COLOR_MRK2;	break;
			case 2:	itfomt_dis->style_Mx_lab[i].text.color = LV_COLOR_MRK3;break;
			case 3:	itfomt_dis->style_Mx_lab[i].text.color = LV_COLOR_MRK4;	break;
			default:break;
		}
	}

	for(i=0; i<4; i++)
		{
			lv_style_copy(&itfomt_dis->style_MxLabPhase[i], &lv_style_plain);
			itfomt_dis->style_MxLabPhase[i].text.font = LV_FONT_DEFAULT;
			itfomt_dis->style_MxLabPhase[i].text.letter_space = 0;
			itfomt_dis->style_MxLabPhase[i].text.line_space = 1;
			itfomt_dis->style_MxLabPhase[i].body.grad_color = LV_COLOR_BLACK;
			itfomt_dis->style_MxLabPhase[i].body.main_color = LV_COLOR_BLACK;
			switch(i)
			{
				case 0:	itfomt_dis->style_MxLabPhase[i].text.color = LV_COLOR_MRK1;	break;
				case 1:	itfomt_dis->style_MxLabPhase[i].text.color = LV_COLOR_MRK2;	break;
				case 2:	itfomt_dis->style_MxLabPhase[i].text.color = LV_COLOR_MRK3;break;
				case 3:	itfomt_dis->style_MxLabPhase[i].text.color = LV_COLOR_MRK4;	break;
				default:break;
			}
			switch(i)
			{
				case 0:	itfomt_dis->style_MxLabPhase[i].line.color = LV_COLOR_MRK1;	break;
				case 1:	itfomt_dis->style_MxLabPhase[i].line.color = LV_COLOR_MRK2;	break;
				case 2:	itfomt_dis->style_MxLabPhase[i].line.color = LV_COLOR_MRK3;break;
				case 3:	itfomt_dis->style_MxLabPhase[i].line.color = LV_COLOR_MRK4;	break;
				default:break;
			}
		}
	for(i=0; i<4; i++)
		{
			lv_style_copy(&itfomt_dis->style_MxLabPhase_t[i], &lv_style_plain);
			itfomt_dis->style_MxLabPhase_t[i].text.font = LV_FONT_DEFAULT;
			itfomt_dis->style_MxLabPhase_t[i].text.letter_space = 0;
			itfomt_dis->style_MxLabPhase_t[i].text.line_space = 1;
			itfomt_dis->style_MxLabPhase_t[i].body.grad_color = LV_COLOR_BLACK;
			itfomt_dis->style_MxLabPhase_t[i].body.main_color = LV_COLOR_BLACK;
			itfomt_dis->style_MxLabPhase_t[i].text.color = LV_COLOR_WHITEa;
			itfomt_dis->style_MxLabPhase_t[i].line.color = LV_COLOR_WHITEa;
		}
	lv_obj_set_style(itfomt_dis->spec_mrkx_lab[0][itfomt_dis->marker_cnt], &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->spec_mrkx_Hz_lab[0][itfomt_dis->marker_cnt], &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->spec_mrkx_amp_lab[0][itfomt_dis->marker_cnt], &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->spec_mrkx_dBm_lab[0][itfomt_dis->marker_cnt], &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);

	lv_obj_set_style(itfomt_dis->specMrkDifPhaseLab[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase_t[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->specMrkDifPhaseNum[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->specMrkDifPhaseUnit[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase_t[itfomt_dis->marker_cnt]);

	lv_obj_set_style(itfomt_dis->specMrkDifPhaseCLab[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase_t[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->specMrkDifPhaseCNumBck[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase_t[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->specMrkDifPhaseCNum[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase_t[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->specMrkDifPhaseCUnit[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase_t[itfomt_dis->marker_cnt]);

	lv_obj_set_style(itfomt_dis->specMrkDifLevLab[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase_t[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->specMrkDifLevNum[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->specMrkDifLevUnit[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase_t[itfomt_dis->marker_cnt]);

	lv_obj_set_style(itfomt_dis->specMrkDifLevCLab[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase_t[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->specMrkDifLevCNumBck[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase_t[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->specMrkDifLevCNum[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase_t[itfomt_dis->marker_cnt]);
//	lv_obj_set_style(itfomt_dis->specMrkDifLevCUnit[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase[itfomt_dis->marker_cnt]);
	/****************/
	lv_obj_set_style(itfomt_dis->itfomtdir_line_mirror[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->itfomtdir_line[itfomt_dis->marker_cnt], &itfomt_dis->style_MxLabPhase[itfomt_dis->marker_cnt]);
	/****************/
	switch(itfomt_dis->marker_cnt)
	{
		case 0:	lv_label_set_text(itfomt_dis->spec_mrkx_lab[0][itfomt_dis->marker_cnt], "M1");	break;
		case 1:	lv_label_set_text(itfomt_dis->spec_mrkx_lab[0][itfomt_dis->marker_cnt], "M2");	break;
		case 2:	lv_label_set_text(itfomt_dis->spec_mrkx_lab[0][itfomt_dis->marker_cnt], "M3");	break;
		case 3:	lv_label_set_text(itfomt_dis->spec_mrkx_lab[0][itfomt_dis->marker_cnt], "M4");	break;
		default:break;
	}

	switch(itfomt_dis->marker_cnt)
	{
		case 0:	lv_label_set_text(itfomt_dis->specMrkDifPhaseLab[itfomt_dis->marker_cnt], "M1:");	break;
		case 1:	lv_label_set_text(itfomt_dis->specMrkDifPhaseLab[itfomt_dis->marker_cnt], "M2:");	break;
		case 2:	lv_label_set_text(itfomt_dis->specMrkDifPhaseLab[itfomt_dis->marker_cnt], "M3:");	break;
		case 3:	lv_label_set_text(itfomt_dis->specMrkDifPhaseLab[itfomt_dis->marker_cnt], "M4:");	break;
		default:break;
	}

	switch(itfomt_dis->marker_cnt)
	{
		case 0:	lv_label_set_text(itfomt_dis->specMrkDifLevLab[itfomt_dis->marker_cnt], "M1:");	break;
		case 1:	lv_label_set_text(itfomt_dis->specMrkDifLevLab[itfomt_dis->marker_cnt], "M2:");	break;
		case 2:	lv_label_set_text(itfomt_dis->specMrkDifLevLab[itfomt_dis->marker_cnt], "M3:");	break;
		case 3:	lv_label_set_text(itfomt_dis->specMrkDifLevLab[itfomt_dis->marker_cnt], "M4:");	break;
		default:break;
	}

	lv_label_set_text(itfomt_dis->spec_mrkx_Hz_lab[0][itfomt_dis->marker_cnt], "Hz");

	lv_label_set_text(itfomt_dis->specMrkDifPhaseUnit[itfomt_dis->marker_cnt], "°");
	snprintf(str_mrk_amp,8,"%3.2f",itfomt_dis->mrk_diffPhase[itfomt_dis->marker_cnt]);
	lv_label_set_text(itfomt_dis->specMrkDifPhaseNum[itfomt_dis->marker_cnt], str_mrk_amp);
	snprintf(str_mrk_amp,8,"%3.2f",itfomt_dis->mrk_diffCpstPhase[itfomt_dis->marker_cnt]);
	lv_label_set_text(itfomt_dis->specMrkDifPhaseCNum[itfomt_dis->marker_cnt], str_mrk_amp);
	lv_label_set_text(itfomt_dis->specMrkDifPhaseCLab[itfomt_dis->marker_cnt], " ");
	lv_label_set_text(itfomt_dis->specMrkDifPhaseCUnit[itfomt_dis->marker_cnt], "°");

	lv_label_set_text(itfomt_dis->specMrkDifLevUnit[itfomt_dis->marker_cnt], "dB");
	snprintf(str_mrk_amp,8,"%3.2f",itfomt_dis->mrk_diffLev[itfomt_dis->marker_cnt]);
	lv_label_set_text(itfomt_dis->specMrkDifLevNum[itfomt_dis->marker_cnt], str_mrk_amp);
	snprintf(str_mrk_amp,8,"%3.2f",itfomt_dis->mrk_diffCpstLev[itfomt_dis->marker_cnt]);
	lv_label_set_text(itfomt_dis->specMrkDifLevCNum[itfomt_dis->marker_cnt], str_mrk_amp);
	lv_label_set_text(itfomt_dis->specMrkDifLevCLab[itfomt_dis->marker_cnt], " ");
//	lv_label_set_text(itfomt_dis->specMrkDifLevCUnit[itfomt_dis->marker_cnt], "");

	snprintf(str_mrk_amp,8,"%7.2f",now_amp);
	lv_label_set_text(itfomt_dis->spec_mrkx_amp_lab[0][itfomt_dis->marker_cnt], str_mrk_amp);
	lv_label_set_text(itfomt_dis->spec_mrkx_dBm_lab[0][itfomt_dis->marker_cnt], "dBm");


	j=0;
	uint8_t base_p_x = 7;
	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			lv_obj_set_pos(itfomt_dis->spec_mrkx_lab[0][i],ITFOMTDISLEN-ITFMRK_X_M_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_pos(itfomt_dis->spec_mrkx_Hz_lab[0][i],ITFOMTDISLEN-ITFMRK_X_HZ_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_pos(itfomt_dis->spec_mrkx_amp_lab[0][i],ITFOMTDISLEN-ITFMRK_X_AMP_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_pos(itfomt_dis->spec_mrkx_dBm_lab[0][i],ITFOMTDISLEN-ITFMRK_X_DBM_POS,1+j*ITFMRK_Y_AD_POS);

			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseLab[i],base_p_x+2,1+j*21);
			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseNum[i],base_p_x+30,1+j*21);
//			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseUnit[i],base_p_x+91,1+j*20);
			lv_obj_align(itfomt_dis->specMrkDifPhaseUnit[i],itfomt_dis->specMrkDifPhaseNum[i],LV_ALIGN_OUT_RIGHT_MID,0,0);

			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseCLab[i],base_p_x+108,1+j*21);
			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseCNumBck[i],base_p_x+113,1+j*21);
			lv_obj_align(itfomt_dis->specMrkDifPhaseCNum[i],itfomt_dis->specMrkDifPhaseCNumBck[i],LV_ALIGN_IN_RIGHT_MID,0,0);
//			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseCNum[i],2,0);
			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseCUnit[i],base_p_x+184,1+j*21);

			lv_obj_set_pos(itfomt_dis->specMrkDifLevLab[i],base_p_x+2,1+j*21);
			lv_obj_set_pos(itfomt_dis->specMrkDifLevNum[i],base_p_x+30,1+j*21);
//			lv_obj_set_pos(itfomt_dis->specMrkDifLevUnit[i],base_p_x+91,1+j*21);
			lv_obj_align(itfomt_dis->specMrkDifLevUnit[i],itfomt_dis->specMrkDifLevNum[i],LV_ALIGN_OUT_RIGHT_MID,0,0);

			lv_obj_set_pos(itfomt_dis->specMrkDifLevCLab[i],base_p_x+108+7,1+j*21);
			lv_obj_set_pos(itfomt_dis->specMrkDifLevCNumBck[i],base_p_x+119,1+j*21);
//			lv_obj_set_pos(itfomt_dis->specMrkDifLevCNum[i],2,0);
			lv_obj_align(itfomt_dis->specMrkDifLevCNum[i],itfomt_dis->specMrkDifLevCNumBck[i],LV_ALIGN_IN_RIGHT_MID,0,0);
//			lv_obj_set_pos(itfomt_dis->specMrkDifLevCUnit[i],base_p_x+184+7,1+j*21);
			j++;
		}
	}
	drawing_phase_spec(itfomt_dis->mrk_diffPhase[itfomt_dis->marker_cnt],itfomt_dis->itfomtdir_line[itfomt_dis->marker_cnt],0,itfomt_dis->marker_cnt);
	drawing_phase_spec(itfomt_dis->mrk_diffPhase[itfomt_dis->marker_cnt],
					itfomt_dis->itfomtdir_line_mirror[itfomt_dis->marker_cnt],1,itfomt_dis->marker_cnt);
	if(itfomt_dis->dir_flag == false)
	{
		lv_obj_set_hidden(itfomt_dis->itfomtdir_line_mirror[itfomt_dis->marker_cnt],true);
	}
	/********************************************************/
	itfomt_dis->spec_mrkx_lab[1][itfomt_dis->marker_cnt] = lv_label_create(chart2, NULL);
	itfomt_dis->spec_mrkx_Hz_lab[1][itfomt_dis->marker_cnt] = lv_label_create(chart2, NULL);
	itfomt_dis->spec_mrkx_amp_lab[1][itfomt_dis->marker_cnt] = lv_label_create(chart2, NULL);
	itfomt_dis->spec_mrkx_dBm_lab[1][itfomt_dis->marker_cnt] = lv_label_create(chart2, NULL);

	for(i=0; i<4; i++)
	{
		lv_style_copy(&itfomt_dis->style_Mx_lab[i], &lv_style_plain);
		itfomt_dis->style_Mx_lab[i].text.font = &kcfont24equaldgt;
		itfomt_dis->style_Mx_lab[i].text.letter_space = 1;
		itfomt_dis->style_Mx_lab[i].text.line_space = 1;
		switch(i)
		{
			case 0:	itfomt_dis->style_Mx_lab[i].text.color = LV_COLOR_MRK1;	break;
			case 1:	itfomt_dis->style_Mx_lab[i].text.color = LV_COLOR_MRK2;	break;
			case 2:	itfomt_dis->style_Mx_lab[i].text.color = LV_COLOR_MRK3;break;
			case 3:	itfomt_dis->style_Mx_lab[i].text.color = LV_COLOR_MRK4;	break;
			default:break;
		}
	}
	lv_obj_set_style(itfomt_dis->spec_mrkx_lab[1][itfomt_dis->marker_cnt], &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->spec_mrkx_Hz_lab[1][itfomt_dis->marker_cnt], &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->spec_mrkx_amp_lab[1][itfomt_dis->marker_cnt], &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);
	lv_obj_set_style(itfomt_dis->spec_mrkx_dBm_lab[1][itfomt_dis->marker_cnt], &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);



	j=0;
	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			lv_obj_set_pos(itfomt_dis->spec_mrkx_lab[1][i],ITFOMTDISLEN-ITFMRK_X_M_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_pos(itfomt_dis->spec_mrkx_Hz_lab[1][i],ITFOMTDISLEN-ITFMRK_X_HZ_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_pos(itfomt_dis->spec_mrkx_amp_lab[1][i],ITFOMTDISLEN-ITFMRK_X_AMP_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_pos(itfomt_dis->spec_mrkx_dBm_lab[1][i],ITFOMTDISLEN-ITFMRK_X_DBM_POS,1+j*ITFMRK_Y_AD_POS);
			j++;
		}
	}
	switch(itfomt_dis->marker_cnt)
	{
		case 0:	lv_label_set_text(itfomt_dis->spec_mrkx_lab[1][itfomt_dis->marker_cnt], "M1");	break;
		case 1:	lv_label_set_text(itfomt_dis->spec_mrkx_lab[1][itfomt_dis->marker_cnt], "M2");	break;
		case 2:	lv_label_set_text(itfomt_dis->spec_mrkx_lab[1][itfomt_dis->marker_cnt], "M3");	break;
		case 3:	lv_label_set_text(itfomt_dis->spec_mrkx_lab[1][itfomt_dis->marker_cnt], "M4");	break;
		default:break;
	}
	lv_label_set_text(itfomt_dis->spec_mrkx_Hz_lab[1][itfomt_dis->marker_cnt], "Hz");
	snprintf(str_mrk_amp,20,"%7.2f",now_amp2);
	lv_label_set_text(itfomt_dis->spec_mrkx_amp_lab[1][itfomt_dis->marker_cnt], str_mrk_amp);
	lv_label_set_text(itfomt_dis->spec_mrkx_dBm_lab[1][itfomt_dis->marker_cnt], "dBm");

	itfomt_mrkx_lab_amp_unit_refresh();
}

/**
 * @brief  initial mrkx text area style
 * @param
 */
static void init_mrkx_ta_style(void)
{
	lv_style_copy(&itfomt_dis->style_ta_mrkx[itfomt_dis->marker_cnt], &lv_style_plain);
	itfomt_dis->style_ta_mrkx[itfomt_dis->marker_cnt].body.empty = true;
	itfomt_dis->style_ta_mrkx[itfomt_dis->marker_cnt].body.main_color = LV_COLOR_WHITE;
	itfomt_dis->style_ta_mrkx[itfomt_dis->marker_cnt].body.grad_color = LV_COLOR_WHITE;
	itfomt_dis->style_ta_mrkx[itfomt_dis->marker_cnt].body.opa = LV_OPA_100;
	itfomt_dis->style_ta_mrkx[itfomt_dis->marker_cnt].text.font = &kcfont24equaldgt;

	switch(itfomt_dis->marker_cnt)
	{
		case 0:	itfomt_dis->style_ta_mrkx[0].text.color = LV_COLOR_MRK1;	break;
		case 1:	itfomt_dis->style_ta_mrkx[1].text.color = LV_COLOR_MRK2;	break;
		case 2:	itfomt_dis->style_ta_mrkx[2].text.color = LV_COLOR_MRK3;break;

		case 3:	itfomt_dis->style_ta_mrkx[3].text.color = LV_COLOR_MRK4;	break;
		default:break;
	}

	itfomt_dis->style_ta_mrkx[itfomt_dis->marker_cnt].body.padding.hor = 1;
	itfomt_dis->style_ta_mrkx[itfomt_dis->marker_cnt].body.padding.ver = 1;
}
/**
 * @brief  initial mrkx text area (freq)
 * @param
 */
static void insert_comma_symbol(char *str, int64_t freq);
void itfomt_init_mrkx_ta_text(int64_t freq,lv_obj_t * chart,int64_t freq2,lv_obj_t * chart2)
{
	uint8_t i;
	char str_mrk_freq[30];	//[17]='\0'
	init_mrkx_ta_style();
	itfomt_dis->ta_mrkx[0][itfomt_dis->marker_cnt] = lv_ta_create(chart, NULL);
	lv_obj_set_size(itfomt_dis->ta_mrkx[0][itfomt_dis->marker_cnt], ITFMRK_TA_WIDTH, 16);
	lv_obj_set_x(itfomt_dis->ta_mrkx[0][itfomt_dis->marker_cnt],ITFOMTDISLEN-ITFMRK_X_HZ_POS-ITFMRK_TA_WIDTH-1);

	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
			lv_obj_set_y(itfomt_dis->ta_mrkx[0][i],lv_obj_get_y(itfomt_dis->spec_mrkx_lab[0][i]));
	}

	lv_ta_set_one_line(itfomt_dis->ta_mrkx[0][itfomt_dis->marker_cnt], true);
	lv_ta_set_style(itfomt_dis->ta_mrkx[0][itfomt_dis->marker_cnt],LV_TA_STYLE_BG, &itfomt_dis->style_ta_mrkx[itfomt_dis->marker_cnt]);                   /*set style*/
	lv_ta_set_cursor_type(itfomt_dis->ta_mrkx[0][itfomt_dis->marker_cnt], LV_CURSOR_UNDERLINE);
	snprintf(str_mrk_freq,30,"%17lld",(long long)freq);
//	debug("mrk_freq=%s\n",str_mrk_freq);
	insert_comma_symbol(str_mrk_freq,freq);
	lv_ta_set_text(itfomt_dis->ta_mrkx[0][itfomt_dis->marker_cnt], str_mrk_freq);
	lv_ta_set_cursor_type(itfomt_dis->ta_mrkx[0][itfomt_dis->marker_cnt],LV_CURSOR_HIDDEN);
	/******************************************************/
	itfomt_dis->ta_mrkx[1][itfomt_dis->marker_cnt] = lv_ta_create(chart2, NULL);
	lv_obj_set_size(itfomt_dis->ta_mrkx[1][itfomt_dis->marker_cnt], ITFMRK_TA_WIDTH, 16);
	lv_obj_set_x(itfomt_dis->ta_mrkx[1][itfomt_dis->marker_cnt],ITFOMTDISLEN-ITFMRK_X_HZ_POS-ITFMRK_TA_WIDTH-1);

	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
			lv_obj_set_y(itfomt_dis->ta_mrkx[1][i],lv_obj_get_y(itfomt_dis->spec_mrkx_lab[1][i]));
	}

	lv_ta_set_one_line(itfomt_dis->ta_mrkx[1][itfomt_dis->marker_cnt], true);
	lv_ta_set_style(itfomt_dis->ta_mrkx[1][itfomt_dis->marker_cnt],LV_TA_STYLE_BG, &itfomt_dis->style_ta_mrkx[itfomt_dis->marker_cnt]);                   /*set style*/
	lv_ta_set_cursor_type(itfomt_dis->ta_mrkx[1][itfomt_dis->marker_cnt], LV_CURSOR_UNDERLINE);
	snprintf(str_mrk_freq,30,"%17lld",(long long)freq2);
	insert_comma_symbol(str_mrk_freq,freq2);
	lv_ta_set_text(itfomt_dis->ta_mrkx[1][itfomt_dis->marker_cnt], str_mrk_freq);
	lv_ta_set_cursor_type(itfomt_dis->ta_mrkx[1][itfomt_dis->marker_cnt],LV_CURSOR_HIDDEN);
}

void itfomt_mrk_taStyle_return(uint8_t style)
{
	for(int i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			lv_obj_set_size(itfomt_dis->ta_mrkx[0][i], ITFMRK_TA_WIDTH, 16);
			lv_ta_set_style(itfomt_dis->ta_mrkx[0][i],LV_TA_STYLE_BG, &itfomt_dis->style_ta_mrkx[i]);
			lv_obj_align(itfomt_dis->ta_mrkx[0][i] ,itfomt_dis->spec_mrkx_Hz_lab[0][i],LV_ALIGN_OUT_LEFT_MID,-1,0);
		}
	}
}
void itfomt_Mrk_MHz_set(void)
{
	lv_label_set_text(itfomt_dis->spec_mrkx_Hz_lab[0][itfomt_dis->marker_cnt], "MHz");
}
/**
 * @brief  insert comma symbol in the string
 * @param
 */
static void insert_comma_symbol(char *str, int64_t freq)
{
	if(freq > 999999999)
	{
		str[3] = str[6];	str[4] = str[7];
		str[5] = ',';
		str[6] = str[8];	str[7] = str[9];	str[8] = str[10];
		str[9] = ',';
		str[10] = str[11];	str[11] = str[12];	str[12] = str[13];
		str[13] = ',';
	}
	else if(freq > 999999)
	{
		str[6] = str[8];	str[7] = str[9];	str[8] = str[10];
		str[9] = ',';
		str[10] = str[11];	str[11] = str[12];	str[12] = str[13];
		str[13] = ',';
	}
	else if(freq > 999)
	{
		str[10] = str[11];	str[11] = str[12];	str[12] = str[13];
		str[13] = ',';
	}
}
static void itfomt_auto_unit_judge(lv_obj_t * ta, int64_t i_freq,char *a ,uint8_t x,uint8_t id)
{
	double f_temp;
	int len = 18;
	if(i_freq >= 1000000000   ||  i_freq <= -1000000000)
	{
		f_temp = (double)i_freq/1000000000;
		if(i_freq%1000000000 == 0)
			snprintf(a,len,"%17.9f",f_temp);
		else if(i_freq%100000000 == 0)
			snprintf(a,len,"%17.9f",f_temp);
		else if(i_freq%10000000 == 0)
			snprintf(a,len,"%17.9f",f_temp);
		else if(i_freq%1000000 == 0)
			snprintf(a,len,"%17.9f",f_temp);
		else if(i_freq%100000 == 0)
			snprintf(a,len,"%17.9f",f_temp);
		else if(i_freq%10000 == 0)
			snprintf(a,len,"%17.9f",f_temp);
		else if(i_freq%1000 == 0)
			snprintf(a,len,"%17.9f",f_temp);
		else if(i_freq%100 == 0)
			snprintf(a,len,"%17.9f",f_temp);
		else if(i_freq%10 == 0)
			snprintf(a,len,"%17.9f",f_temp);
		else
			snprintf(a,len,"%17.9f",f_temp);
		lv_obj_set_x(itfomt_dis->spec_mrkx_Hz_lab[id][x],ITFOMTDISLEN-ITFMRK_X_HZ_POS);
		lv_label_set_text(itfomt_dis->spec_mrkx_Hz_lab[id][x], "GHz");
	}
	else if(i_freq >= 1000000  || i_freq <= -1000000)
	{
		f_temp = (double)i_freq/1000000;
		if(i_freq%1000000 == 0)
			snprintf(a,len,"%17.6f",f_temp);
		else if(i_freq%100000 == 0)
			snprintf(a,len,"%17.6f",f_temp);
		else if(i_freq%10000 == 0)
			snprintf(a,len,"%17.6f",f_temp);
		else if(i_freq%1000 == 0)
			snprintf(a,len,"%17.6f",f_temp);
		else if(i_freq%100 == 0)
			snprintf(a,len,"%17.6f",f_temp);
		else if(i_freq%10 == 0)
			snprintf(a,len,"%17.6f",f_temp);
		else
			snprintf(a,len,"%17.6f",f_temp);
		lv_obj_set_x(itfomt_dis->spec_mrkx_Hz_lab[id][x],ITFOMTDISLEN-ITFMRK_X_HZ_POS);
		lv_label_set_text(itfomt_dis->spec_mrkx_Hz_lab[id][x], "MHz");
	}
	else
	{
		f_temp = (double)i_freq/1000;

		if(i_freq%1000 == 0)
			snprintf(a,len,"%17.3f",f_temp);
		else if(i_freq%100 == 0)
			snprintf(a,len,"%17.3f",f_temp);
		else if(i_freq%10 == 0)
			snprintf(a,len,"%17.3f",f_temp);
		else
			snprintf(a,len,"%17.3f",f_temp);

		lv_obj_set_x(itfomt_dis->spec_mrkx_Hz_lab[id][x],ITFOMTDISLEN-ITFMRK_X_HZ_POS);
		lv_label_set_text(itfomt_dis->spec_mrkx_Hz_lab[id][x], "kHz");
	}
	lv_ta_set_text(ta,a);
}
/**
 * @brief  spec display marker's frequency and amplitude
 * @param
 */
static void spec_dis_mrk_freq_amp(uint8_t x, int64_t freq, float amp,int64_t freq2, float amp2)
{
	char str_mrk_freq[18];	//[17]='\0'

#if __SIZEOF_POINTER__  == 8
	snprintf(str_mrk_freq,18,"%17ld",freq);
#else
	snprintf(str_mrk_freq,18,"%17lld",freq);
#endif
	if(1)
	{
		if(itfomt_dis->edit_mrk_flag[x] == false)
		itfomt_auto_unit_judge(itfomt_dis->ta_mrkx[0][x], freq, str_mrk_freq, x,0);
	}
	else
	{
		insert_comma_symbol(str_mrk_freq,freq);
		lv_ta_set_text(itfomt_dis->ta_mrkx[0][x], str_mrk_freq);
	}


	char str_mrk_amp[30];	//[7]='\0'
	snprintf(str_mrk_amp,30,"%7.2f",amp);
	lv_label_set_text(itfomt_dis->spec_mrkx_amp_lab[0][x], str_mrk_amp);
	lv_obj_align(itfomt_dis->ta_mrkx[0][x],itfomt_dis->spec_mrkx_Hz_lab[0][x],LV_ALIGN_OUT_LEFT_MID,-1,0);
	/*******************************************/
#if __SIZEOF_POINTER__  == 8
	snprintf(str_mrk_freq,18,"%17ld",freq2);
#else
	snprintf(str_mrk_freq,18,"%17lld",freq2);
#endif
	if(1)
	{

		itfomt_auto_unit_judge(itfomt_dis->ta_mrkx[1][x], freq2, str_mrk_freq, x,1);
	}
	else
	{
		insert_comma_symbol(str_mrk_freq,freq2);
		lv_ta_set_text(itfomt_dis->ta_mrkx[1][x], str_mrk_freq);
	}
	snprintf(str_mrk_amp,30,"%7.2f",amp2);
	lv_label_set_text(itfomt_dis->spec_mrkx_amp_lab[1][x], str_mrk_amp);
	lv_obj_align(itfomt_dis->ta_mrkx[1][x],itfomt_dis->spec_mrkx_Hz_lab[1][x],LV_ALIGN_OUT_LEFT_MID,-1,0);

}
static void spec_dis_mrk_diff(uint8_t x,float diffPhase,float cpstPhase,float diffLev,float cpstLev)
{
	char str_buf[18];
	snprintf(str_buf,8,"%3.2f",itfomt_dis->mrk_diffPhase[x]);
	lv_label_set_text(itfomt_dis->specMrkDifPhaseNum[x], str_buf);
//	snprintf(str_buf,8,"%3.2f",itfomt_dis->mrk_diffCpstPhase[x]);
//	lv_label_set_text(itfomt_dis->specMrkDifPhaseCNum[x], str_buf);

	snprintf(str_buf,8,"%3.2f",itfomt_dis->mrk_diffLev[x]);
	lv_label_set_text(itfomt_dis->specMrkDifLevNum[x], str_buf);
//	snprintf(str_buf,8,"%3.2f",itfomt_dis->mrk_diffCpstLev[x]);
//	lv_label_set_text(itfomt_dis->specMrkDifLevCNum[x], str_buf);
	lv_obj_align(itfomt_dis->specMrkDifPhaseUnit[x],itfomt_dis->specMrkDifPhaseNum[x],LV_ALIGN_OUT_RIGHT_MID,0,0);
	lv_obj_align(itfomt_dis->specMrkDifLevUnit[x],itfomt_dis->specMrkDifLevNum[x],LV_ALIGN_OUT_RIGHT_MID,0,0);
}

/**
 * @brief  initial current marker arrow lab symbol
 * @param
 */
void itfomt_init_mrkx_arrow_lab(lv_obj_t *chart,lv_obj_t *chart2)
{
	if(itfomt_dis->spec_mrkx_arrow_lab[0] == NULL)
	{
		itfomt_dis->spec_mrkx_arrow_lab[0] = lv_label_create(chart, NULL);
//		debug("create arrow\n");
	}
	else
	{
		lv_obj_set_hidden(itfomt_dis->spec_mrkx_arrow_lab[0], false);
	}
	lv_obj_set_style(itfomt_dis->spec_mrkx_arrow_lab[0], &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);

	lv_obj_set_pos(itfomt_dis->spec_mrkx_arrow_lab[0],ITFOMTDISLEN-ITFMRK_X_ARRO_POS,lv_obj_get_y(itfomt_dis->spec_mrkx_lab[0][itfomt_dis->marker_cnt]));

	lv_label_set_text(itfomt_dis->spec_mrkx_arrow_lab[0], "*");
	/*********************************************/
	if(itfomt_dis->spec_mrkx_arrow_lab[1] == NULL)
	{
		itfomt_dis->spec_mrkx_arrow_lab[1] = lv_label_create(chart2, NULL);
//		debug("create arrow\n");
	}
	else
	{
		lv_obj_set_hidden(itfomt_dis->spec_mrkx_arrow_lab[1], false);
	}
	lv_obj_set_style(itfomt_dis->spec_mrkx_arrow_lab[1], &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);

	lv_obj_set_pos(itfomt_dis->spec_mrkx_arrow_lab[1],ITFOMTDISLEN-ITFMRK_X_ARRO_POS,lv_obj_get_y(itfomt_dis->spec_mrkx_lab[1][itfomt_dis->marker_cnt]));

	lv_label_set_text(itfomt_dis->spec_mrkx_arrow_lab[1], "*");
/***********************************/
	if(itfomt_dis->specMrkxArrowLab == NULL)
	{
	itfomt_dis->specMrkxArrowLab = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[0], NULL);
	}
	else
	{
		lv_obj_set_hidden(itfomt_dis->specMrkxArrowLab, false);
	}
	lv_obj_set_style(itfomt_dis->specMrkxArrowLab, &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);

	lv_obj_set_pos(itfomt_dis->specMrkxArrowLab,0,lv_obj_get_y(itfomt_dis->specMrkDifPhaseLab[itfomt_dis->marker_cnt]));

	lv_label_set_text(itfomt_dis->specMrkxArrowLab, "*");

	if(itfomt_dis->specMrkxArrowLevLab == NULL)
	{
	itfomt_dis->specMrkxArrowLevLab = lv_label_create(itfomt_spec_bsc->bsc_massage_bck[1], NULL);
	}
	else
	{
		lv_obj_set_hidden(itfomt_dis->specMrkxArrowLevLab, false);
	}
	lv_obj_set_style(itfomt_dis->specMrkxArrowLevLab, &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);

	lv_obj_set_pos(itfomt_dis->specMrkxArrowLevLab,0,lv_obj_get_y(itfomt_dis->specMrkDifLevLab[itfomt_dis->marker_cnt]));

	lv_label_set_text(itfomt_dis->specMrkxArrowLevLab, "*");

}

static void itfomt_move_mrkx_delta(void)
{
	for(uint8_t i = 1;i < 4;i++)
	{
		if(itfomt_dis->mrk_delta_lab[0][i-1] != NULL)
		lv_obj_set_pos(itfomt_dis->mrk_delta_lab[0][i-1], ITFMRK_X_DELTA_POS - 200, lv_obj_get_y(itfomt_dis->spec_mrkx_lab[0][i]) + ITFMRK_X_DELTA_POS_Y_OFFSET);

		if(itfomt_dis->mrk_delta_lab[1][i-1] != NULL)
		lv_obj_set_pos(itfomt_dis->mrk_delta_lab[1][i-1], ITFMRK_X_DELTA_POS - 200, lv_obj_get_y(itfomt_dis->spec_mrkx_lab[1][i]) + ITFMRK_X_DELTA_POS_Y_OFFSET);
	}
}
/**
 * @brief  move current marker arrow lab symbol
 * @param
 */
void itfomt_move_mrkx_arrow_lab(void)
{
	if(lv_obj_get_hidden(itfomt_dis->spec_mrkx_arrow_lab[0]) == true)
	{
		lv_obj_set_hidden(itfomt_dis->spec_mrkx_arrow_lab[0],false);
	}
	lv_obj_set_style(itfomt_dis->spec_mrkx_arrow_lab[0], &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);
	lv_obj_set_pos(itfomt_dis->spec_mrkx_arrow_lab[0],ITFOMTDISLEN-ITFMRK_X_ARRO_POS,lv_obj_get_y(itfomt_dis->spec_mrkx_lab[0][itfomt_dis->marker_cnt]));
	/***************************************************/
	if(lv_obj_get_hidden(itfomt_dis->spec_mrkx_arrow_lab[1]) == true)
	{
		lv_obj_set_hidden(itfomt_dis->spec_mrkx_arrow_lab[1],false);
	}
	lv_obj_set_style(itfomt_dis->spec_mrkx_arrow_lab[1], &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);
	lv_obj_set_pos(itfomt_dis->spec_mrkx_arrow_lab[1],ITFOMTDISLEN-ITFMRK_X_ARRO_POS,lv_obj_get_y(itfomt_dis->spec_mrkx_lab[1][itfomt_dis->marker_cnt]));

	/***************************************************/
	if(lv_obj_get_hidden(itfomt_dis->specMrkxArrowLab) == true)
	{
		lv_obj_set_hidden(itfomt_dis->specMrkxArrowLab,false);
	}
	lv_obj_set_style(itfomt_dis->specMrkxArrowLab, &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);
	lv_obj_set_pos(itfomt_dis->specMrkxArrowLab,0,lv_obj_get_y(itfomt_dis->specMrkDifPhaseLab[itfomt_dis->marker_cnt]));
	/***************************************************/
	if(lv_obj_get_hidden(itfomt_dis->specMrkxArrowLevLab) == true)
	{
		lv_obj_set_hidden(itfomt_dis->specMrkxArrowLevLab,false);
	}
	lv_obj_set_style(itfomt_dis->specMrkxArrowLevLab, &itfomt_dis->style_Mx_lab[itfomt_dis->marker_cnt]);
	lv_obj_set_pos(itfomt_dis->specMrkxArrowLevLab,0,lv_obj_get_y(itfomt_dis->specMrkDifLevLab[itfomt_dis->marker_cnt]));
}
static float cal_dir_phase(float diff_phase,double freq,float ablen,uint8_t base_port)
{
//	printf_str("old_phase = %f----/n",diff_phase);
//	printf_str("freq = %f --ablen=%f--",freq,ablen);
	bool sign = true;
	if(diff_phase >= 0)
	{
		if(base_port == 1)//1-2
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
//	double temp = abs(diff_phase) / freq / ablen * 0.01453434851;
	double temp = abs(diff_phase) / freq / ablen * 83.275682778;
	if(temp >= 0.998)
	temp = 0.9998;
//	uint32_t c = 299792458;
//	double phase = asin(abs(diff_phase) * c / 360 /1e6/freq / ablen) / 3.1415926 * 180;
	float phase = asin(temp) * 57.29577951;
	if(phase > 180 || phase < -180)
	{
		phase = 180;
//		printf_str("phase Error !!!!!!!!!!!!!!!!!!!\n");
	}
	float new_phase = 0.0;
	if(sign == true)
	{
		new_phase = phase - 90;
	}
	else
	{
		new_phase = -phase - 90;
	}
	return new_phase;
}
static float calDirPhaseArrow(float phase,uint8_t now_mrk)
{
//	printf_str("old_phase = %f----",phase);
	double freq = 0.0;
	if(itfomtSaveValue.base_port == PORT1)
	{
		freq = (double)itfomt_dis->mrk_xfreq[0][now_mrk]/1e6;
	}
	else
	{
		freq = (double)itfomt_dis->mrk_xfreq[1][now_mrk]/1e6;
	}
	float now_phase = cal_dir_phase(phase,freq,itfomtSaveValue.ABlen_spec,itfomtSaveValue.base_port);
//	printf_str("now_phase = %f----\n",now_phase);
	return now_phase;
}
static void itfomt_arrow_phase_refresh(uint8_t now_mrk)
{
	float now_phase = 0.0;
	if(itfomt_dis->dir_flag == true)
	{
		now_phase = calDirPhaseArrow(itfomt_dis->mrk_diffPhase[now_mrk],now_mrk);
		drawing_phase_spec(now_phase,itfomt_dis->itfomtdir_line[now_mrk],0,now_mrk);
		drawing_phase_spec(now_phase,
							itfomt_dis->itfomtdir_line_mirror[now_mrk],1,now_mrk);
	}
	else
	{
		drawing_phase_spec(itfomt_dis->mrk_diffPhase[now_mrk],itfomt_dis->itfomtdir_line[now_mrk],0,now_mrk);
	}
}
/**
 * @brief  hidden current marker arrow lab symbol
 * @param
 */
void itfomt_hidden_mrkx_arrow_lab(void)
{
	lv_obj_set_hidden(itfomt_dis->spec_mrkx_arrow_lab[0],true);
	lv_obj_set_hidden(itfomt_dis->spec_mrkx_arrow_lab[1],true);
	lv_obj_set_hidden(itfomt_dis->specMrkxArrowLab,true);
	lv_obj_set_hidden(itfomt_dis->specMrkxArrowLevLab,true);
}
/**
 * @brief  marker refresh display
 * @param
 */
void itfomt_marker_refresh(lv_obj_t * chart,lv_obj_t * chart2)
{
	uint8_t i=0;
	int64_t delta_freqA = 0;
	float delta_ampA = 0.0;

	int64_t delta_freqB = 0;
	float delta_ampB = 0.0;
//	debug("marker_reflesh\n");
	uint8_t temp = 0;
	if(itfomtSaveValue.mrk_delta_ref > 0)
	{
		temp = itfomtSaveValue.mrk_delta_ref - 1;
	}
	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			if(i == itfomt_dis->marker_cnt)
			{
				dis_solid_marker(itfomt_dis->mrk_xy[i],itfomt_dis->mrk_yamp[0][i],itfomt_dis->mrk_yamp[1][i],i,chart,chart2);
			}
			else
			{
				dis_hollow_marker(itfomt_dis->mrk_xy[i],itfomt_dis->mrk_yamp[0][i],itfomt_dis->mrk_yamp[1][i],i,chart,chart2);
			}
//			spec_dis_mrk_freq_amp(i,itfomt_dis->mrk_xfreq[0][i],itfomt_dis->mrk_yamp[0][i],itfomt_dis->mrk_xfreq[1][i],itfomt_dis->mrk_yamp[1][i]);



			if(itfomt_dis->mrk_delta_mode == false || (itfomt_dis->mrk_delta_mode == true && i == temp))
				spec_dis_mrk_freq_amp(i,itfomt_dis->mrk_xfreq[0][i],itfomt_dis->mrk_yamp[0][i],itfomt_dis->mrk_xfreq[1][i],itfomt_dis->mrk_yamp[1][i]);
			else
			{
//				if(itfomt_dis->mrk_xy[0].x > itfomt_dis->mrk_xy[i].x)
//				{
//					delta_freqA = itfomt_dis->mrk_xfreq[0][0] - itfomt_dis->mrk_xfreq[0][i];
//					delta_freqB = itfomt_dis->mrk_xfreq[1][0] - itfomt_dis->mrk_xfreq[1][i];
//				}
//				else
//				{
//					delta_freqA = itfomt_dis->mrk_xfreq[0][i] - itfomt_dis->mrk_xfreq[0][0];
//					delta_freqB = itfomt_dis->mrk_xfreq[1][i] - itfomt_dis->mrk_xfreq[1][0];
//				}

				delta_freqA = itfomt_dis->mrk_xfreq[0][i] - itfomt_dis->mrk_xfreq[0][temp];
				delta_freqB = itfomt_dis->mrk_xfreq[1][i] - itfomt_dis->mrk_xfreq[1][temp];

				delta_ampA = itfomt_dis->mrk_yamp[0][temp] - itfomt_dis->mrk_yamp[0][i];
				delta_ampB = itfomt_dis->mrk_yamp[1][temp] - itfomt_dis->mrk_yamp[1][i];

				spec_dis_mrk_freq_amp(i,delta_freqA,delta_ampA,delta_freqB,delta_ampB);
			}

			itfomtGetDifPhaseLev_param(i);
			spec_dis_mrk_diff(i,itfomt_dis->mrk_diffPhase[i],itfomt_dis->mrk_diffCpstPhase[i],itfomt_dis->mrk_diffLev[i],itfomt_dis->mrk_diffCpstLev[i]);
			itfomt_arrow_phase_refresh(i);
		}
	}
}
static void itfomt_mrkx_lab_amp_unit_refresh(void)
{
	uint8_t i;
	uint8_t temp = 0;
	if(itfomtSaveValue.mrk_delta_ref > 0)
	{
		temp = itfomtSaveValue.mrk_delta_ref - 1;
	}

	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			if(itfomt_dis->mrk_delta_mode == false || i == temp)
			{
				lv_label_set_text(itfomt_dis->spec_mrkx_dBm_lab[0][i], "dBm");
				lv_label_set_text(itfomt_dis->spec_mrkx_dBm_lab[1][i], "dBm");
			}
			else
			{
				lv_label_set_text(itfomt_dis->spec_mrkx_dBm_lab[0][i], "dB");
				lv_label_set_text(itfomt_dis->spec_mrkx_dBm_lab[1][i], "dB");
			}
		}
	}
}
static void itfomt_refresh_mrk_delta_symbol(void)
{
	uint8_t i;
	if(itfomt_dis->mrk_delta_mode == true)
	{
		for(i=0; i<4; i++)
		{
//			if(itfomt_dis->mrk_onoff[i+1] == ON1 && itfomt_dis->mrk_delta_lab[0][i] != NULL)
			if(itfomt_dis->mrk_onoff[i] == ON1 && itfomt_dis->mrk_delta_lab[0][i] != NULL)
			{
				lv_obj_set_pos(itfomt_dis->mrk_delta_lab[0][i], ITFMRK_X_DELTA_POS, lv_obj_get_y(itfomt_dis->spec_mrkx_lab[0][i]) + ITFMRK_X_DELTA_POS_Y_OFFSET);
				lv_label_set_text(itfomt_dis->mrk_delta_lab[0][i], SYMBOL_VIDEO);
			}

//			if(itfomt_dis->mrk_onoff[i+1] == ON1 && itfomt_dis->mrk_delta_lab[1][i] != NULL)
			if(itfomt_dis->mrk_onoff[i] == ON1 && itfomt_dis->mrk_delta_lab[1][i] != NULL)
			{
				lv_obj_set_pos(itfomt_dis->mrk_delta_lab[1][i], ITFMRK_X_DELTA_POS, lv_obj_get_y(itfomt_dis->spec_mrkx_lab[1][i]) + ITFMRK_X_DELTA_POS_Y_OFFSET);
				lv_label_set_text(itfomt_dis->mrk_delta_lab[1][i], SYMBOL_VIDEO);
			}
		}
	}
}
static void itfomt_mrk_delta_init_other(uint8_t refAB,uint8_t marker_cnt,float *arrayA,lv_obj_t*chartA,
		float *arrayB,lv_obj_t*chartB)
{//refAB --0为A  1为B

	itfomt_dis->mrk_onoff[marker_cnt] = ON1;
	if(itfomtSaveValue.base_port == PORT2)//B
	{
		itfomt_dis->mrk_xy[marker_cnt].x = itfomt_search_next_maxamp(arrayB, 0, 1);
		itfomt_dis->mrk_xy[marker_cnt].y = get_coordt_y(chartB,*(arrayB+itfomt_dis->mrk_xy[marker_cnt].x));
	}
	else //A
	{
		itfomt_dis->mrk_xy[marker_cnt].x = itfomt_search_next_maxamp(arrayA,0, 1);
		itfomt_dis->mrk_xy[marker_cnt].y = get_coordt_y(chartA,*(arrayA+itfomt_dis->mrk_xy[marker_cnt].x));
	}

	add_solid_marker(itfomt_dis->mrk_xy[marker_cnt],
								*(arrayA + itfomt_dis->mrk_xy[marker_cnt].x),chartA,
								*(arrayB + itfomt_dis->mrk_xy[marker_cnt].x),chartB);

	itfomt_init_mrkx_lab(*(arrayA + itfomt_dis->mrk_xy[marker_cnt].x),chartA,
						 *(arrayB + itfomt_dis->mrk_xy[marker_cnt].x),chartB);
	itfomt_init_mrkx_ta_text(itfomt_dis->mrk_xfreq[refAB][marker_cnt],chartA,
							 itfomt_dis->mrk_xfreq[refAB][marker_cnt],chartB);
	itfomt_init_mrkx_arrow_lab(chartA,chartB);
}
/**
 * @brief add a marker(hollow triangle)
 * @param xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 */
static void itfomt_init_mrk_delta_symbol(uint8_t mrk_x,lv_obj_t * chartA,lv_obj_t * chartB);
void itfomt_mrk_delta(float *arrayA,lv_obj_t*chartA,float *arrayB,lv_obj_t*chartB,uint8_t page)
{
	uint8_t i;
	if(itfomtSaveValue.mrk_delta_ref >= 1 && itfomtSaveValue.mrk_delta_ref <= 4)
	{
		itfomt_dis->mrk_delta_mode = true;
	}
	else
	{
		itfomt_dis->mrk_delta_mode = false;
	}

//	itfomt_dis->mrk_delta_mode = !itfomt_dis->mrk_delta_mode;
	if(itfomt_dis->mrk_delta_mode == true)
	{

		uint8_t marker_cnt = itfomtSaveValue.mrk_delta_ref - 1;

		if(itfomt_dis->mrk_onoff[marker_cnt] == OFF0)	//ensure marker 1 is on
		{
			itfomt_dis->marker_cnt = marker_cnt;
			itfomt_mrk_delta_init_other(0,marker_cnt,arrayA,chartA,arrayB,chartB);
		}

		bool mrk_onoff_flag = false;
		for(i = 0;i < 4;i++)
		{
			if(i != marker_cnt)
			{
				if(itfomt_dis->mrk_onoff[i] != OFF0)
				{
					mrk_onoff_flag = true;
				}
			}
		}

		if(mrk_onoff_flag == false)
		{
			if(marker_cnt == 0)
			{
				itfomt_dis->marker_cnt = 1;
			}
			else
			{
				itfomt_dis->marker_cnt = 0;
			}
			itfomt_mrk_delta_init_other(0,itfomt_dis->marker_cnt,arrayA,chartA,arrayB,chartB);
		}

		for(i=0; i<4; i++)
		{
			for(i=0; i<4; i++)
			{
				if(itfomt_dis->mrk_delta_lab[0][i] != NULL)
				{
					lv_obj_del(itfomt_dis->mrk_delta_lab[0][i]);
					itfomt_dis->mrk_delta_lab[0][i] = NULL;
				}

				if(itfomt_dis->mrk_delta_lab[1][i] != NULL)
				{
					lv_obj_del(itfomt_dis->mrk_delta_lab[1][i]);
					itfomt_dis->mrk_delta_lab[1][i] = NULL;
				}
			}
		}

		for(i=0; i<4; i++)
		{
			if(i != itfomtSaveValue.mrk_delta_ref - 1)
			{
				if(itfomt_dis->mrk_onoff[i] == ON1)
					itfomt_init_mrk_delta_symbol(i,chartA,chartB);
			}
		}
	}
	else	//spec_mrk_delta_mode == false
	{
		for(i=0; i<4; i++)
		{
			if(itfomt_dis->mrk_delta_lab[0][i] != NULL)
			{
				lv_obj_del(itfomt_dis->mrk_delta_lab[0][i]);
				itfomt_dis->mrk_delta_lab[0][i] = NULL;
			}

			if(itfomt_dis->mrk_delta_lab[1][i] != NULL)
			{
				lv_obj_del(itfomt_dis->mrk_delta_lab[1][i]);
				itfomt_dis->mrk_delta_lab[1][i] = NULL;
			}
		}
	}

	itfomt_mrkx_lab_amp_unit_refresh();
	itfomt_move_mrkx_arrow_lab();
	itfomt_marker_refresh(chartA,chartB);
}
static void itfomt_init_mrk_delta_symbol(uint8_t mrk_x,lv_obj_t * chartA,lv_obj_t * chartB)
{
	if(itfomt_dis->mrk_delta_mode == true)
	{
		if(itfomt_dis->mrk_delta_lab[0][mrk_x] == NULL)
		{
			uint8_t mrk_t = mrk_x;
			itfomt_dis->mrk_delta_lab[0][mrk_t] = lv_label_create(chartA, NULL);
//			debug("create delta symbol\n");
			lv_style_copy(&itfomt_dis->style_mrk_delta_sym[mrk_t], &lv_style_plain);
			itfomt_dis->style_mrk_delta_sym[mrk_t].text.font = &lv_font_dejavu_20;
			switch(mrk_t)
			{
				case 0:	itfomt_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK1; break;
				case 1:	itfomt_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK2; break;
				case 2:	itfomt_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK3; break;
				case 3:	itfomt_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK4; break;
				default: break;
			}
			lv_obj_set_style(itfomt_dis->mrk_delta_lab[0][mrk_t], &itfomt_dis->style_mrk_delta_sym[mrk_t]);
			lv_obj_set_pos(itfomt_dis->mrk_delta_lab[0][mrk_t], ITFMRK_X_DELTA_POS, lv_obj_get_y(itfomt_dis->spec_mrkx_lab[0][mrk_x]) + ITFMRK_X_DELTA_POS_Y_OFFSET);
			lv_label_set_text(itfomt_dis->mrk_delta_lab[0][mrk_t], SYMBOL_VIDEO);
		}

		if(itfomt_dis->mrk_delta_lab[1][mrk_x] == NULL)
		{
			uint8_t mrk_t = mrk_x;
			itfomt_dis->mrk_delta_lab[1][mrk_t] = lv_label_create(chartB, NULL);
//			debug("create delta symbol\n");
			lv_style_copy(&itfomt_dis->style_mrk_delta_sym[mrk_t], &lv_style_plain);
			itfomt_dis->style_mrk_delta_sym[mrk_t].text.font = &lv_font_dejavu_20;
			switch(mrk_t)
			{
				case 0:	itfomt_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK1; break;
				case 1:	itfomt_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK2; break;
				case 2:	itfomt_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK3; break;
				case 3:	itfomt_dis->style_mrk_delta_sym[mrk_t].text.color = LV_COLOR_MRK4; break;
				default: break;
			}
			lv_obj_set_style(itfomt_dis->mrk_delta_lab[1][mrk_t], &itfomt_dis->style_mrk_delta_sym[mrk_t]);
			lv_obj_set_pos(itfomt_dis->mrk_delta_lab[1][mrk_t], ITFMRK_X_DELTA_POS, lv_obj_get_y(itfomt_dis->spec_mrkx_lab[1][mrk_x]) + ITFMRK_X_DELTA_POS_Y_OFFSET);
			lv_label_set_text(itfomt_dis->mrk_delta_lab[1][mrk_t], SYMBOL_VIDEO);
		}
	}
	itfomt_refresh_mrk_delta_symbol();
}
/**
 *	@brief	function: markerx enter function
 *	@param	mx:1(m1),2(m2),3(m3),4(m4)...
 *	param :page = 0(m1,m2) page = 1(m3,m4)
 */
void itfomt_mx_enter_func(uint8_t mx,float *arrayA,lv_obj_t*chart,float *arrayB,lv_obj_t*chart2,uint8_t page,bool refresh_mrk_pos_x)
{

	uint8_t i;
	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			if(page)
			{
				switch(i)
				{
					case 2:	itfomtMainMenu.button1->background_color_index = 3;	break;
					case 3:	itfomtMainMenu.button2->background_color_index = 3;	break;
					default:break;
				}
			}
			else
			{
				switch(i)
				{
					case 0:	itfomtMainMenu.button1->background_color_index = 3;	break;
					case 1:	itfomtMainMenu.button2->background_color_index = 3;	break;
					default:break;
				}
			}

		}
	}

	itfomt_dis->marker_cnt = mx-1;
	if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == OFF0)
	{
		itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] = ON1;
		itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] = OFF0;
		itfomtSaveValue.mrk_OnOff_flag[itfomt_dis->marker_cnt] = 1;
		itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = (itfomt_dis->marker_cnt+1)*30;
		if(itfomtSaveValue.base_port == PORT2)//B
		{
			itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = itfomt_search_next_maxamp(arrayB, 0, 1);
		}
		else //A
		{
			itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x = itfomt_search_next_maxamp(arrayA, 0, 1);
		}
		if(refresh_mrk_pos_x == true)
			itfomtSaveValue.mrk_x[itfomt_dis->marker_cnt] = itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x;

		itfomtCalNowFreqSet(itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
//		printf_str("max x= %d;\n",itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x);
		itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].y = get_coordt_y(chart,*(arrayA+itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x));
		add_solid_marker(itfomt_dis->mrk_xy[itfomt_dis->marker_cnt],
				*(arrayA + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x),chart,
				*(arrayB + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x),chart2);
		itfomt_init_mrkx_lab(*(arrayA + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x),chart,
							 *(arrayB + itfomt_dis->mrk_xy[itfomt_dis->marker_cnt].x),chart2);
		itfomt_init_mrkx_ta_text(itfomt_dis->mrk_xfreq[0][itfomt_dis->marker_cnt],chart,
								 itfomt_dis->mrk_xfreq[0][itfomt_dis->marker_cnt],chart2);
		itfomt_init_mrkx_arrow_lab(chart,chart2);
		itfomt_init_mrk_delta_symbol(itfomt_dis->marker_cnt,chart,chart2);
	}
	if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == ON1)
	{
		itfomt_move_mrkx_arrow_lab();
		itfomt_marker_refresh(chart,chart2);
		if(page)
		{
			switch(itfomt_dis->marker_cnt)
		{
			case 2:	itfomtMainMenu.button1->background_color_index = 4;	break;
			case 3:	itfomtMainMenu.button2->background_color_index = 4;	break;
			default:break;
		}
		}
		else
		{
			switch(itfomt_dis->marker_cnt)
			{
				case 0:	itfomtMainMenu.button1->background_color_index = 4;	break;
				case 1:	itfomtMainMenu.button2->background_color_index = 4;	break;
				default:break;
			}
		}
	}
}
/**
 * @brief  marker label and text area position refresh
 * @param
 */
static void itfomt_spec_mrk_lab_pos_refresh(lv_obj_t * chart,lv_obj_t* chart2)
{
	uint8_t i,j=0;
	uint8_t base_p_x = 7;
	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			lv_obj_set_pos(itfomt_dis->spec_mrkx_lab[0][i],ITFOMTDISLEN-ITFMRK_X_M_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_pos(itfomt_dis->spec_mrkx_Hz_lab[0][i],ITFOMTDISLEN-ITFMRK_X_HZ_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_pos(itfomt_dis->spec_mrkx_amp_lab[0][i],ITFOMTDISLEN-ITFMRK_X_AMP_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_pos(itfomt_dis->spec_mrkx_dBm_lab[0][i],ITFOMTDISLEN-ITFMRK_X_DBM_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_y(itfomt_dis->ta_mrkx[0][i],1+j*ITFMRK_Y_AD_POS);

			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseLab[i],base_p_x+2,1+j*20);
			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseNum[i],base_p_x+30,1+j*20);
			lv_obj_align(itfomt_dis->specMrkDifPhaseUnit[i],itfomt_dis->specMrkDifPhaseNum[i],LV_ALIGN_OUT_RIGHT_MID,0,0);

			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseCLab[i],base_p_x+108,1+j*20);
			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseCNumBck[i],base_p_x+113,1+j*20);
			lv_obj_align(itfomt_dis->specMrkDifPhaseCNum[i],itfomt_dis->specMrkDifPhaseCNumBck[i],LV_ALIGN_IN_RIGHT_MID,0,0);
//			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseCNum[i],2,0);w
			lv_obj_set_pos(itfomt_dis->specMrkDifPhaseCUnit[i],base_p_x+184,1+j*20);

			lv_obj_set_pos(itfomt_dis->specMrkDifLevLab[i],base_p_x+2,1+j*20);
			lv_obj_set_pos(itfomt_dis->specMrkDifLevNum[i],base_p_x+30,1+j*20);
			lv_obj_align(itfomt_dis->specMrkDifLevUnit[i],itfomt_dis->specMrkDifLevNum[i],LV_ALIGN_OUT_RIGHT_MID,0,0);

			lv_obj_set_pos(itfomt_dis->specMrkDifLevCLab[i],base_p_x+108+7,1+j*20);
			lv_obj_set_pos(itfomt_dis->specMrkDifLevCNumBck[i],base_p_x+119,1+j*20);
			lv_obj_align(itfomt_dis->specMrkDifLevCNum[i],itfomt_dis->specMrkDifLevCNumBck[i],LV_ALIGN_IN_RIGHT_MID,0,0);
//			lv_obj_set_pos(itfomt_dis->specMrkDifLevCNum[i],2,0);w
			j++;
		}
	}
	/*******************************/
	j = 0;
	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			lv_obj_set_pos(itfomt_dis->spec_mrkx_lab[1][i],ITFOMTDISLEN-ITFMRK_X_M_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_pos(itfomt_dis->spec_mrkx_Hz_lab[1][i],ITFOMTDISLEN-ITFMRK_X_HZ_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_pos(itfomt_dis->spec_mrkx_amp_lab[1][i],ITFOMTDISLEN-ITFMRK_X_AMP_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_pos(itfomt_dis->spec_mrkx_dBm_lab[1][i],ITFOMTDISLEN-ITFMRK_X_DBM_POS,1+j*ITFMRK_Y_AD_POS);
			lv_obj_set_y(itfomt_dis->ta_mrkx[1][i],1+j*ITFMRK_Y_AD_POS);
			j++;
		}
	}
	itfomt_marker_refresh(chart,chart2);
}

/**
 * @brief  delete current marker delta lab symbol
 */
static void itfomt_delete_mrk_delta_symbol(uint8_t mrk_x)
{
	if(itfomt_dis->mrk_delta_mode == true)
	{
		if(mrk_x > 0 && itfomt_dis->mrk_delta_lab[0][mrk_x-1] != NULL)
		{
			lv_obj_del(itfomt_dis->mrk_delta_lab[0][mrk_x - 1]);
			itfomt_dis->mrk_delta_lab[0][mrk_x - 1] = NULL;
		}

		if(mrk_x > 0 && itfomt_dis->mrk_delta_lab[1][mrk_x-1] != NULL)
		{
			lv_obj_del(itfomt_dis->mrk_delta_lab[1][mrk_x - 1]);
			itfomt_dis->mrk_delta_lab[1][mrk_x - 1] = NULL;
		}
	}
}

void itfomt_spec_mrk_alloff_func(lv_obj_t * chart,lv_obj_t * chart2)
{
	uint8_t i;
	uint8_t j;
	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
			itfomtSaveValue.mrk_OnOff_flag[i] = 0;
			for(j = 0;j < 2; j ++)
			{
				lv_obj_del(itfomt_dis->spec_mk_lab[j][i]);
				lv_obj_del(itfomt_dis->spec_marker[j][i]);
				lv_obj_del(itfomt_dis->spec_mrkx_lab[j][i]);
				lv_obj_del(itfomt_dis->spec_mrkx_Hz_lab[j][i]);
				lv_obj_del(itfomt_dis->ta_mrkx[j][i]);
				lv_obj_del(itfomt_dis->spec_mrkx_amp_lab[j][i]);
				lv_obj_del(itfomt_dis->spec_mrkx_dBm_lab[j][i]);
			}
				lv_obj_del(itfomt_dis->specMrkDifPhaseLab[i]);
				lv_obj_del(itfomt_dis->specMrkDifPhaseNum[i]);
				lv_obj_del(itfomt_dis->specMrkDifPhaseUnit[i]);
				lv_obj_del(itfomt_dis->specMrkDifPhaseCLab[i]);
				lv_obj_del(itfomt_dis->specMrkDifPhaseCNumBck[i]);
				lv_obj_del(itfomt_dis->specMrkDifPhaseCUnit[i]);

				lv_obj_del(itfomt_dis->specMrkDifLevLab[i]);
				lv_obj_del(itfomt_dis->specMrkDifLevNum[i]);
				lv_obj_del(itfomt_dis->specMrkDifLevUnit[i]);
				lv_obj_del(itfomt_dis->specMrkDifLevCLab[i]);
				lv_obj_del(itfomt_dis->specMrkDifLevCNumBck[i]);
				lv_obj_del(itfomt_dis->itfomtdir_line[i]);
				lv_obj_del(itfomt_dis->itfomtdir_line_mirror[i]);
				itfomt_delete_mrk_delta_symbol(i+1);

			if(itfomt_dis->mrkAutoOnOff[i] == ON1)
			{
				itfomt_dis->mrk_on_list[i] = -1;
				itfomt_dis->mark_on_cnt = 0;
			}

			itfomt_dis->mrk_onoff[i] = OFF0;
			itfomt_dis->mrkAutoOnOff[i] = OFF0;
			if(itfomt_dis->mrk_onoff[0] == OFF0 && itfomt_dis->mrk_onoff[1] == OFF0 &&
							itfomt_dis->mrk_onoff[2] == OFF0 && itfomt_dis->mrk_onoff[3] == OFF0)
			{
				lv_obj_del(itfomt_dis->spec_mrkx_arrow_lab[0]);
				itfomt_dis->spec_mrkx_arrow_lab[0] = NULL;
				lv_obj_del(itfomt_dis->spec_mrkx_arrow_lab[1]);
				itfomt_dis->spec_mrkx_arrow_lab[1] = NULL;

				lv_obj_del(itfomt_dis->specMrkxArrowLab);
				itfomt_dis->specMrkxArrowLab = NULL;
				lv_obj_del(itfomt_dis->specMrkxArrowLevLab);
				itfomt_dis->specMrkxArrowLevLab = NULL;
			}
			else
			{
				lv_obj_set_hidden(itfomt_dis->spec_mrkx_arrow_lab[0],true);
				lv_obj_set_hidden(itfomt_dis->spec_mrkx_arrow_lab[1],true);

				lv_obj_set_hidden(itfomt_dis->specMrkxArrowLab,true);
				lv_obj_set_hidden(itfomt_dis->specMrkxArrowLevLab,true);

				itfomt_spec_mrk_lab_pos_refresh(chart,chart2);
			}

			switch(i)
			{
				case 0:	itfomtMainMenu.button1->background_color_index = 0;	break;
				case 1:	itfomtMainMenu.button2->background_color_index = 0;	break;
				case 2:	itfomtMainMenu.button1->background_color_index = 0;	break;
				case 3:	itfomtMainMenu.button2->background_color_index = 0;	break;
				default:break;
			}
		}
	}

	if(itfomt_dis->mrk_delta_mode == true)
	{
		itfomt_dis->mrk_delta_mode = false;
		itfomtSaveValue.mrk_delta_ref = 0;
		itfomtMainMenu.button4->background_color_index = 0;
	}

	itfomt_dis->marker_cnt = 0x04;
}

/**
 * @brief on/off marker x (current_mrk)(hollow triangle)
 * @param xy:the start location point(x:0~CHART_WIDTH-1;y:0~359), strat point:left-up(0,0)
 */
void itfomt_on_off_current_mrk(lv_obj_t * chart,lv_obj_t* chart2,uint8_t page)
{
	uint8_t i = 0;
	if(itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] == ON1)
	{
		for(i = 0; i < 2; i++)
		{
			lv_obj_del(itfomt_dis->spec_mk_lab[i][itfomt_dis->marker_cnt]);
			lv_obj_del(itfomt_dis->spec_marker[i][itfomt_dis->marker_cnt]);
			lv_obj_del(itfomt_dis->spec_mrkx_lab[i][itfomt_dis->marker_cnt]);
			lv_obj_del(itfomt_dis->spec_mrkx_Hz_lab[i][itfomt_dis->marker_cnt]);
			lv_obj_del(itfomt_dis->ta_mrkx[i][itfomt_dis->marker_cnt]);
			lv_obj_del(itfomt_dis->spec_mrkx_amp_lab[i][itfomt_dis->marker_cnt]);
			lv_obj_del(itfomt_dis->spec_mrkx_dBm_lab[i][itfomt_dis->marker_cnt]);
		}
		lv_obj_del(itfomt_dis->specMrkDifPhaseLab[itfomt_dis->marker_cnt]);
		lv_obj_del(itfomt_dis->specMrkDifPhaseNum[itfomt_dis->marker_cnt]);
		lv_obj_del(itfomt_dis->specMrkDifPhaseUnit[itfomt_dis->marker_cnt]);
		lv_obj_del(itfomt_dis->specMrkDifPhaseCLab[itfomt_dis->marker_cnt]);
		lv_obj_del(itfomt_dis->specMrkDifPhaseCNumBck[itfomt_dis->marker_cnt]);
		lv_obj_del(itfomt_dis->specMrkDifPhaseCUnit[itfomt_dis->marker_cnt]);

		lv_obj_del(itfomt_dis->specMrkDifLevLab[itfomt_dis->marker_cnt]);
		lv_obj_del(itfomt_dis->specMrkDifLevNum[itfomt_dis->marker_cnt]);
		lv_obj_del(itfomt_dis->specMrkDifLevUnit[itfomt_dis->marker_cnt]);
		lv_obj_del(itfomt_dis->specMrkDifLevCLab[itfomt_dis->marker_cnt]);
		lv_obj_del(itfomt_dis->specMrkDifLevCNumBck[itfomt_dis->marker_cnt]);

		lv_obj_del(itfomt_dis->itfomtdir_line[itfomt_dis->marker_cnt]);
		lv_obj_del(itfomt_dis->itfomtdir_line_mirror[itfomt_dis->marker_cnt]);

		itfomt_dis->mrk_onoff[itfomt_dis->marker_cnt] = OFF0;
		itfomt_dis->mrkAutoOnOff[itfomt_dis->marker_cnt] = OFF0;
		itfomtSaveValue.mrk_OnOff_flag[itfomt_dis->marker_cnt] = 0;

		uint8_t temp = 0;
		if(itfomtSaveValue.mrk_delta_ref > 0)
		{
			temp = itfomtSaveValue.mrk_delta_ref - 1;
		}


		if(itfomt_dis->marker_cnt == temp)
		{
			for(int i = 0;i < 4;i++)
			{
				if(i != itfomt_dis->marker_cnt)
				{
					itfomt_delete_mrk_delta_symbol(i + 1);
				}
			}
			itfomt_dis->mrk_delta_mode = false;
			itfomtSaveValue.mrk_delta_ref = 0;
			itfomt_mrkx_lab_amp_unit_refresh();
		}
		else
		{
			itfomt_delete_mrk_delta_symbol(itfomt_dis->marker_cnt + 1);
		}


		if(itfomt_dis->mrk_onoff[0] == OFF0 && itfomt_dis->mrk_onoff[1] == OFF0 &&
				itfomt_dis->mrk_onoff[2] == OFF0 && itfomt_dis->mrk_onoff[3] == OFF0)
		{
			lv_obj_del(itfomt_dis->spec_mrkx_arrow_lab[0]);
			lv_obj_del(itfomt_dis->spec_mrkx_arrow_lab[1]);
			itfomt_dis->spec_mrkx_arrow_lab[0] = NULL;
			itfomt_dis->spec_mrkx_arrow_lab[1] = NULL;
			lv_obj_del(itfomt_dis->specMrkxArrowLab);
			itfomt_dis->specMrkxArrowLab = NULL;
			lv_obj_del(itfomt_dis->specMrkxArrowLevLab);
			itfomt_dis->specMrkxArrowLevLab = NULL;
		}
		else
		{
			lv_obj_set_hidden(itfomt_dis->spec_mrkx_arrow_lab[0],true);
			lv_obj_set_hidden(itfomt_dis->spec_mrkx_arrow_lab[1],true);
			lv_obj_set_hidden(itfomt_dis->specMrkxArrowLab,true);
			lv_obj_set_hidden(itfomt_dis->specMrkxArrowLevLab,true);

			itfomt_spec_mrk_lab_pos_refresh(chart,chart2);
		}
		if(page)
		{
			switch(itfomt_dis->marker_cnt)
			{
				case 2:	itfomtMainMenu.button1->background_color_index = 0;	break;
				case 3:	itfomtMainMenu.button2->background_color_index = 0;	break;
				default:break;
			}
		}
		else
		{
			switch(itfomt_dis->marker_cnt)
			{
				case 0:	itfomtMainMenu.button1->background_color_index = 0;	break;
				case 1:	itfomtMainMenu.button2->background_color_index = 0;	break;
				default:break;
			}
		}
	}
	itfomt_refresh_mrk_delta_symbol();
	for(i=0; i<4; i++)
	{
		if(itfomt_dis->mrk_onoff[i] == ON1)
		{
//			spec_edit_flag = 1;
			itfomt_dis->marker_cnt = i;
			if(page)
			{
				switch(itfomt_dis->marker_cnt)
				{
					case 2:	itfomtMainMenu.button1->background_color_index = 3;	break;
					case 3:	itfomtMainMenu.button2->background_color_index = 3;	break;
					default:break;
				}
			}
			else
			{
				switch(itfomt_dis->marker_cnt)
				{
					case 0:	itfomtMainMenu.button1->background_color_index = 3;	break;
					case 1:	itfomtMainMenu.button2->background_color_index = 3;	break;
					default:break;
				}
			}
			itfomt_move_mrkx_arrow_lab();
			return;
		}
		else
		{
			itfomt_dis->marker_cnt = 0x04;
		}
	}

}
