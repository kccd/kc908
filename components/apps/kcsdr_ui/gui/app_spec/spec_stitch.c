
#include <stdlib.h>
#include <math.h>
#include "../common/common.h"
#include "spec_display.h"
#include "spec_stitch.h"
#include "../app_interface/app_interface_spec.h"
#include "spec_queue.h"
#include "spec_peak_record.h"

#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

extern UI_STATUS CUR_UI_STATUS;
uint16_t cic_int_dot;
float cic_dec_dot;
double cic_decimals;
double cic_decimals_apeak;

//extern uint8_t spec_setting_flag;
uint8_t spec_setting_upt_flag;
uint8_t spec_invalid_data_flag;
uint8_t interpolation_flag;
uint8_t interpolation_flag_apeak;
extern uint16_t seg_N_set;
extern uint32_t ss_BW_set;
extern uint32_t one_frame_points_set;
extern uint16_t FFT_dot_set;

int64_t spec_start_upt;
int64_t spec_stop_upt;
//uint32_t max_BW = 10000000;	//maximum valid bandwidth
uint16_t FFT_dot;			//FFT_dot = spec_fft_set*7/16;

uint8_t add_times = 10;		//accumulation times of the average or root mean square,default:10 (frames), max:10
uint32_t one_frame_points;	//the points of one frame
uint16_t seg_N;	//the number of the stitching segment
uint32_t ss_BW;	//the bandwidth of the tail or the head_tail segment
//uint16_t seg_dec_dot;	//the save point of number after per segment decimation

float *	org_get_array;
float ** org_data_array;	//the original data arrays max:10
float * org_plot_array;

//int32_t seg_wr_cnt = 0;	//read:cnt--,write:cnt++
sem_t   seg_wr_cnt;
uint16_t seg_w_pos = 0;
uint16_t seg_r_pos = 0;
int8_t add_time_wr_cnt = 0;	//read:cnt--,write:cnt++
uint8_t writed_valid = 0;	//writed: =1; read:clear 0;
uint8_t add_time_r_pos = 0;
uint8_t add_time_w_pos = 0;
uint8_t overall_w_array_flag = 0;	//over write all array on the AVERAGE AND RMS MODE
uint16_t array_index = 0;
uint16_t cic_add_index = 0;
float cic_dec_sum = 0;	//decimals sum


 pthread_mutex_t mutex1,mutex2;
//static pthread_cond_t cond1,cond2;
uint8_t suspend_flag = 0;



void srpthread_init(void)
{
	pthread_mutex_init(&mutex1,NULL);
//	pthread_cond_init(&cond1,NULL);
	pthread_mutex_init(&mutex2,NULL);
//	pthread_cond_init(&cond2,NULL);
	if(sem_init(&seg_wr_cnt, 0, 0) != 0)
	{
		perror("thread sem init error");
	}
	queue_init();
}

void srpthread_suspend(void)
{
	pthread_mutex_lock(&mutex1);
	itf_set_spec_displaybuffer_onoff(false);
	suspend_flag = 1;
	pthread_mutex_unlock(&mutex1);
}


void srpthread_resume(void)
{
	pthread_mutex_lock(&mutex1);
	suspend_flag = 0;
//	pthread_cond_signal(&cond1);
	//pthread_cond_signal(&cond2);
	pthread_mutex_unlock(&mutex1);

}

/**
 * @brief	assign value to array on basic of unit
 * @param	value:dBm
 */
static void assign_to_org_plot_array_basic_unit(uint32_t index, float value)
{
	switch(spec_unit)
	{
		case SPEC_dBm:	org_plot_array[index] = value + spec_ref_offset_dB; break;
		case SPEC_dBuV:	org_plot_array[index] = value + 107 + spec_ref_offset_dB; break;
		case SPEC_dBuA:	org_plot_array[index] = value +73 + spec_ref_offset_dB; break;
		case SPEC_VOLT:	{
							if(spec_ref_offset_dB > 0)
								org_plot_array[index] = pow(10,(value + 107)/20) * spec_ref_offset_volt;	//dBm to uV
							else
								org_plot_array[index] = pow(10,(value + 107)/20) / spec_ref_offset_volt;	//dBm to uV
							switch(reflev_volt_unit_flag)
							{
								case 0:	org_plot_array[index] = org_plot_array[index] / 1000000;	break;	//V
								case 1:	org_plot_array[index] = org_plot_array[index] / 1000; break;		//mV
								case 2:	 break;		//uV
								case 3:	org_plot_array[index] = org_plot_array[index] * 1000;break;	//nV
								case 4:	org_plot_array[index] = org_plot_array[index] / 1000000000;break;	//kV
								default:break;
							}
						}; break;
		case SPEC_WATT:	{
							if(spec_ref_offset_dB > 0)
								org_plot_array[index] = pow(10,(value)/10) * spec_ref_offset_watt;
							else
								org_plot_array[index] = pow(10,(value)/10) / spec_ref_offset_watt;
							switch(reflev_watt_unit_flag)
							{
								case 0:	break;	//mW
								case 1:	org_plot_array[index] = org_plot_array[index] * 1000; break;		//uW
								case 2:	org_plot_array[index] = org_plot_array[index] * 1000000; break;		//nW
								case 3:	org_plot_array[index] = org_plot_array[index] * 1000000000; break;	//pW
								case 4: org_plot_array[index] = org_plot_array[index] * 1000000000000; break;	//fW
								case 5: org_plot_array[index] = org_plot_array[index] / 1000; break;	//W
								case 6: org_plot_array[index] = org_plot_array[index] / 1000000; break;	//kW
								case 7: org_plot_array[index] = org_plot_array[index] / 1000000000; break;	//MW
								case 8: org_plot_array[index] = org_plot_array[index] / 1000000000000; break;	//GW
								default:break;
							}
						}break;
		case SPEC_dBuV_m:	org_plot_array[index] = value + spec_ref_offset_dB + 77.2 + 20*log10((double)(spec_start_upt + (double)spec_bw/FFT_dot*index)/1000000) - spec_GantdB;	break;
		case SPEC_dBW_mm:	org_plot_array[index] = value + spec_ref_offset_dB - 68.6 + 20*log10((double)(spec_start_upt + (double)spec_bw/FFT_dot*index)/1000000) - spec_GantdB;	break;	// -68.6 =77.2-145.8
		default:break;
	}
}

/**
 * @brief  decimation from org data array to plot data array;be use for apeak,average,rms
 * @param
 */
static void dec_maxmin_org_to_plot(uint16_t i,uint16_t r_pos)
{
	static uint32_t n=0;
	static uint16_t history_index;
	static uint16_t next_index;

	if(interpolation_flag_apeak == 0)	//autopeak:points >=1600;
	{
		n = r_pos*FFT_dot + i;
		array_index = (uint16_t)((double)(n>>1)/cic_decimals_apeak);
		if((n) < one_frame_points)
		{
			if(n == 0 || (history_index + 1) == array_index)
			{
				str_plot_array->amp[array_index<<1] = org_plot_array[n];		//max_val
				str_plot_array->freq[array_index] = spec_start_upt + (double)spec_bw/FFT_dot*n;
				str_plot_array->amp[(array_index<<1) + 1] = org_plot_array[n+1];	//min_val
			}
			else
			{

				if(org_plot_array[n] > str_plot_array->amp[array_index<<1])
				{
					str_plot_array->amp[array_index<<1] = org_plot_array[n];		//max_val
					str_plot_array->freq[array_index] = spec_start_upt + (double)spec_bw/FFT_dot*n;
				}
				if(org_plot_array[n+1] < str_plot_array->amp[(array_index<<1) + 1])
				{
					str_plot_array->amp[(array_index<<1) + 1] = org_plot_array[n+1];	//min_val
				}
			}
			history_index = array_index;
		}
		else
		{	return;	}
	}
	else		//autopeak:800 < points < 1600; arithmetic is only for interpolate 1 point.
	{
		n = i;
		array_index = (uint16_t)((double)(n>>1) * cic_decimals_apeak);
		next_index =  (uint16_t)((double)((n>>1)+1) * cic_decimals_apeak);
		if((n) < one_frame_points && next_index < (CHART_WIDTH+1))
		{
			str_plot_array->amp[array_index<<1] = org_plot_array[n];
			str_plot_array->freq[array_index] = spec_start_upt + (double)spec_bw/FFT_dot*n;
			str_plot_array->amp[(array_index<<1) + 1] = org_plot_array[n+1];

			if(next_index - array_index == 2 || array_index == 798)	//interpolation 1 point
			{
				float inter_amp_max;
				float inter_amp_min;
				if(n < one_frame_points-2)
				{
					assign_to_org_plot_array_basic_unit(seg_r_pos*FFT_dot + n+2, org_data_array[add_time_r_pos][seg_r_pos*FFT_dot + n+2]);	//this is max of the next point
					assign_to_org_plot_array_basic_unit(seg_r_pos*FFT_dot + n+3, org_data_array[add_time_r_pos][seg_r_pos*FFT_dot + n+3]);	//this is min of the next point

					if(org_plot_array[n+2] > org_plot_array[n])
						inter_amp_max = org_plot_array[n+2] - (org_plot_array[n+2]-org_plot_array[n])/2;
					else
						inter_amp_max = org_plot_array[n+2] + (org_plot_array[n]-org_plot_array[n+2])/2;
					if(org_plot_array[n+3] > org_plot_array[n+1])
						inter_amp_min = org_plot_array[n+3] - (org_plot_array[n+3]-org_plot_array[n+1])/2;
					else
						inter_amp_min = org_plot_array[n+3] + (org_plot_array[n+1]-org_plot_array[n+3])/2;
				}
				else
				{
					inter_amp_max = org_plot_array[n];
					inter_amp_min = org_plot_array[n+1];
				}
				str_plot_array->amp[(array_index+1)<<1] = inter_amp_max;
				str_plot_array->freq[array_index+1] = spec_start_upt + (double)spec_bw/FFT_dot*(n+1);
				str_plot_array->amp[((array_index+1)<<1) + 1] = inter_amp_min;
			}
		}
		else
		{	return;	}
	}
}
/**
 * @brief  decimation from org data array to plot data array;be use for peak and npeak
 * @param
 */
static void dec_maxmax_org_to_plot(uint16_t i, uint16_t r_pos)
{
	static uint32_t n=0;
	static uint16_t history_index;
	static uint16_t next_index;

	if(interpolation_flag == 0)	//points >=800
	{
		n = r_pos*FFT_dot + i;
		array_index = (uint16_t)((double)n/cic_decimals);
		if((n) < one_frame_points)
		{
			if(n == 0 || (history_index + 1) == array_index)
			{
				str_plot_array->amp[array_index<<1] = org_plot_array[n];
				if(b_spec_zero_span_enable == false)
					str_plot_array->freq[array_index] = spec_start_upt + (double)spec_bw/FFT_dot*n;
				else
					str_plot_array->freq[array_index] = array_index * spec_sweeptime*1000 / (CHART_WIDTH);	//uint:us
				str_plot_array->amp[(array_index<<1) + 1] = org_plot_array[n];
			}
			else if(org_plot_array[n] > str_plot_array->amp[array_index<<1])
			{
				str_plot_array->amp[array_index<<1] = org_plot_array[n];
				if(b_spec_zero_span_enable == false)
					str_plot_array->freq[array_index] = spec_start_upt + (double)spec_bw/FFT_dot*n;
				else
					str_plot_array->freq[array_index] = array_index * spec_sweeptime * 1000 / (CHART_WIDTH);	//uint:us
				str_plot_array->amp[(array_index<<1) + 1] = org_plot_array[n];
			}

			history_index = array_index;
		}
		else
		{
			return;
		}
	}
	else		//400 < points < 800; arithmetic is only for interpolate 1 point.
	{
		n = i;
		array_index = (uint16_t)((double)n * cic_decimals);
		next_index =  (uint16_t)((double)(n+1) * cic_decimals);
		if((n) < one_frame_points && next_index < (CHART_WIDTH+1))
		{
			str_plot_array->amp[array_index<<1] = org_plot_array[n];
			str_plot_array->freq[array_index] = spec_start_upt + (double)spec_bw/FFT_dot*n;
			str_plot_array->amp[(array_index<<1) + 1] = org_plot_array[n];

			if(next_index - array_index == 2 || array_index == 798)	//interpolation
			{
				float inter_amp_max;
				if(n < one_frame_points-2)
				{
					assign_to_org_plot_array_basic_unit(seg_r_pos*FFT_dot + n+1, org_data_array[add_time_r_pos][seg_r_pos*FFT_dot + n+1]);	//this is max of the next point

					if(org_plot_array[n+1] > org_plot_array[n])
						inter_amp_max = org_plot_array[n+1] - (org_plot_array[n+1]-org_plot_array[n])/2;
					else
						inter_amp_max = org_plot_array[n+1] + (org_plot_array[n]-org_plot_array[n+1])/2;
				}
				else
				{
					inter_amp_max = org_plot_array[n];
				}
				str_plot_array->amp[(array_index+1)<<1] = inter_amp_max;
				str_plot_array->freq[array_index+1] = spec_start_upt + (double)spec_bw/FFT_dot*n + (double)spec_bw/(FFT_dot<<1);
				str_plot_array->amp[((array_index+1)<<1) + 1] = inter_amp_max;
			}
		}
		else
		{	return;	}
	}
}
/**
 * @brief  decimation from org data array to plot data array;be use for peak and npeak
 * @param
 */
//static void dec_minmin_org_to_plot(uint16_t i, uint16_t r_pos)
//{
//	static uint32_t n=0;
//	static uint16_t history_index;
//	static uint16_t next_index;
//
//	if(interpolation_flag == 0)	//points >=800
//	{
//		n = r_pos*FFT_dot + i;
//		array_index = (uint16_t)((double)n/cic_decimals);
//		if((n) < one_frame_points)
//		{
//			if(n == 0 || (history_index + 1) == array_index)
//			{
//				str_plot_array->amp[array_index<<1] = org_plot_array[n];
//				str_plot_array->freq[array_index] = spec_start_upt + (double)spec_bw/FFT_dot*n;
//				str_plot_array->amp[(array_index<<1) + 1] = org_plot_array[n];
//			}
//			else if(org_plot_array[n] < str_plot_array->amp[array_index<<1])
//			{
//				str_plot_array->amp[array_index<<1] = org_plot_array[n];
//				str_plot_array->freq[array_index] = spec_start_upt + (double)spec_bw/FFT_dot*n;
//				str_plot_array->amp[(array_index<<1) + 1] = org_plot_array[n];
//			}
//
//			history_index = array_index;
//		}
//		else
//		{
//			return;
//		}
//	}
//	else		//400 < points < 800
//	{
//		n = i;
//		array_index = (uint16_t)((double)n * cic_decimals);
//		next_index =  (uint16_t)((double)(n+1) * cic_decimals);
//		if((n) < one_frame_points && next_index < (CHART_WIDTH+1))
//		{
//			str_plot_array->amp[array_index<<1] = org_plot_array[n];
//			str_plot_array->freq[array_index] = spec_start_upt + (double)spec_bw/FFT_dot*n;
//			str_plot_array->amp[(array_index<<1) + 1] = org_plot_array[n];
//
//			if(next_index - array_index == 2 || array_index == 798)	//interpolation
//			{
//				str_plot_array->amp[(array_index+1)<<1] = org_plot_array[n];
//				str_plot_array->freq[array_index+1] = spec_start_upt + (double)spec_bw/FFT_dot*n;
//				str_plot_array->amp[((array_index+1)<<1) + 1] = org_plot_array[n];
//			}
//		}
//		else
//		{	return;	}
//	}
//}

/**
 * @brief  detect calculate, unit:segment/run_times, the function need new create pthread
 * @param	dtc_m detect method
 */
void spec_detect_cal_func(SPEC_DETECT dtc_m)
{
	uint16_t i;

	if(del_queue(&add_time_r_pos, &seg_r_pos) == false)
	{
		debug("queue empty\n");
		return;
	}
//	else
//	{
//		debug("add_time_r_pos=%d, seg_r_pos=%d\n",add_time_r_pos,seg_r_pos);
//	}

	switch(dtc_m)
	{
	case SPEC_APEAK:
		for(i=0; i<FFT_dot; i++,i++)
		{
			assign_to_org_plot_array_basic_unit(seg_r_pos*FFT_dot + i, org_data_array[add_time_r_pos][seg_r_pos*FFT_dot + i]);
			assign_to_org_plot_array_basic_unit(seg_r_pos*FFT_dot + i+1, org_data_array[add_time_r_pos][seg_r_pos*FFT_dot + i+1]);
			dec_maxmin_org_to_plot(i,seg_r_pos);
		}
		if((seg_r_pos + 1) == seg_N)
		{
			add_time_wr_cnt--;
			cic_dec_sum = 0;
			array_index = 0;
		}
		break;
	case SPEC_PEAK:
		for(i=0; i<FFT_dot; i++)
		{
			assign_to_org_plot_array_basic_unit(seg_r_pos*FFT_dot + i, org_data_array[add_time_r_pos][seg_r_pos*FFT_dot + i]);
			dec_maxmax_org_to_plot(i,seg_r_pos);
		}
		if((seg_r_pos + 1) == seg_N)
		{
			add_time_wr_cnt--;
			cic_dec_sum = 0;
			array_index = 0;
		}
		break;
	case SPEC_NPEAK:
		for(i=0; i<FFT_dot; i++)
		{
			assign_to_org_plot_array_basic_unit(seg_r_pos*FFT_dot + i, org_data_array[add_time_r_pos][seg_r_pos*FFT_dot + i]);
			dec_maxmax_org_to_plot(i,seg_r_pos);
		}
		if((seg_r_pos + 1) == seg_N)
		{
			add_time_wr_cnt--;
			cic_dec_sum = 0;
			array_index = 0;
		}
		break;
	case SPEC_AVERAGE:
		for(i=0; i<FFT_dot; i++)
		{
			assign_to_org_plot_array_basic_unit(seg_r_pos*FFT_dot + i, org_data_array[add_time_r_pos][seg_r_pos*FFT_dot + i]);
			dec_maxmax_org_to_plot(i,seg_r_pos);
		}
		if((seg_r_pos + 1) == seg_N)
		{
			add_time_wr_cnt--;
			cic_dec_sum = 0;
			array_index = 0;
		}
		break;
	case SPEC_RMS:
		for(i=0; i<FFT_dot; i++)
		{
			assign_to_org_plot_array_basic_unit(seg_r_pos*FFT_dot + i, org_data_array[add_time_r_pos][seg_r_pos*FFT_dot + i]);
			dec_maxmax_org_to_plot(i,seg_r_pos);
		}
		if((seg_r_pos + 1) == seg_N)
		{
			add_time_wr_cnt--;
			cic_dec_sum = 0;
			array_index = 0;
		}
		break;
	case SPEC_SAMPLE:
		for(i=0; i<FFT_dot; i++)
		{
			assign_to_org_plot_array_basic_unit(seg_r_pos*FFT_dot + i, org_data_array[add_time_r_pos][seg_r_pos*FFT_dot + i]);
			dec_maxmax_org_to_plot(i,seg_r_pos);
		}
		if((seg_r_pos + 1) == seg_N)
		{
			add_time_wr_cnt--;
			cic_dec_sum = 0;
			array_index = 0;
		}
		break;
	default:break;
	}
}
/**
 * @brief  detect calculate, unit:segment/run_times, the function need new create pthread
 * @param	dtc_m detect method
 */
void spec_detect_cal_func_onstop(SPEC_DETECT dtc_m)
{
	uint16_t i;
	uint16_t seg_r_pos_1=0;
	uint32_t add_time_r_pos_1=add_time_r_pos;
	int8_t add_time_wr_cnt_1 = 10;
	double sum_temp=0;
	uint8_t a = 0;

	debug("add_time_r_pos = %d,seg_r_pos =%d",add_time_r_pos ,seg_r_pos);
	while(add_time_wr_cnt_1 > 0)
	{
		switch(dtc_m)
		{
			case SPEC_APEAK:
				if(seg_r_pos != 0 && seg_r_pos_1 >= seg_r_pos)
				{
					if(add_time_r_pos == 0)
						add_time_r_pos_1 = 9;
					else
						add_time_r_pos_1 = add_time_r_pos - 1;
				}
				for(i=0; i<FFT_dot; i++,i++)
				{
					assign_to_org_plot_array_basic_unit(seg_r_pos_1*FFT_dot + i, org_data_array[add_time_r_pos_1][seg_r_pos_1*FFT_dot + i]);
					assign_to_org_plot_array_basic_unit(seg_r_pos_1*FFT_dot + i+1, org_data_array[add_time_r_pos_1][seg_r_pos_1*FFT_dot + i+1]);
					dec_maxmin_org_to_plot(i,seg_r_pos_1);
				}
				if((seg_r_pos_1 + 1) == seg_N)
				{
					return;
				}
				seg_r_pos_1 = (seg_r_pos_1 + 1) % seg_N;
				break;
			case SPEC_PEAK:
				if(seg_r_pos != 0 && seg_r_pos_1 >= seg_r_pos)
				{
					if(add_time_r_pos == 0)
						add_time_r_pos_1 = 9;
					else
						add_time_r_pos_1 = add_time_r_pos - 1;
				}
				for(i=0; i<FFT_dot; i++)
				{
					assign_to_org_plot_array_basic_unit(seg_r_pos_1*FFT_dot + i, org_data_array[add_time_r_pos_1][seg_r_pos_1*FFT_dot + i]);
					dec_maxmax_org_to_plot(i,seg_r_pos_1);
				}
				if((seg_r_pos_1 + 1) == seg_N)
				{
					return;
				}
				seg_r_pos_1 = (seg_r_pos_1 + 1) % seg_N;
				break;
			case SPEC_NPEAK:
				if(seg_r_pos != 0 && seg_r_pos_1 >= seg_r_pos)
				{
					if(add_time_r_pos == 0)
						add_time_r_pos_1 = 9;
					else
						add_time_r_pos_1 = add_time_r_pos - 1;
				}
				for(i=0; i<FFT_dot; i++)
				{
					assign_to_org_plot_array_basic_unit(seg_r_pos_1*FFT_dot + i, org_data_array[add_time_r_pos_1][seg_r_pos_1*FFT_dot + i]);
					dec_maxmax_org_to_plot(i,seg_r_pos_1);
				}
				if((seg_r_pos_1 + 1) == seg_N)
				{
					return;
				}
				seg_r_pos_1 = (seg_r_pos_1 + 1) % seg_N;
				break;
			case SPEC_AVERAGE:
//				if(overall_w_array_flag == 0)
//				{
//					debug("overall_w_array_flag = %d\n",overall_w_array_flag);
//					return;
//				}
				if(seg_r_pos != 0 && seg_r_pos_1 >= seg_r_pos)
				{
					if(add_time_r_pos == 0)
						add_time_r_pos_1 = 9;
					else
						add_time_r_pos_1 = add_time_r_pos - 1;
				}
				for(i=0; i<FFT_dot; i++)
				{
					assign_to_org_plot_array_basic_unit(seg_r_pos_1*FFT_dot + i, org_data_array[add_time_r_pos_1][seg_r_pos_1*FFT_dot + i]);
					dec_maxmax_org_to_plot(i,seg_r_pos_1);
				}
				if((seg_r_pos_1 + 1) == seg_N)
				{
					return;
				}
				seg_r_pos_1 = (seg_r_pos_1 + 1) % seg_N;
				break;
			case SPEC_RMS:
//				if(overall_w_array_flag == 0)
//				{
//					debug("overall_w_array_flag = %d\n",overall_w_array_flag);
//					return;
//				}
				if(seg_r_pos != 0 && seg_r_pos_1 >= seg_r_pos)
				{
					if(add_time_r_pos == 0)
						add_time_r_pos_1 = 9;
					else
						add_time_r_pos_1 = add_time_r_pos - 1;
				}
				for(i=0; i<FFT_dot; i++)
				{
					assign_to_org_plot_array_basic_unit(seg_r_pos_1*FFT_dot + i, org_data_array[add_time_r_pos_1][seg_r_pos_1*FFT_dot + i]);
					dec_maxmax_org_to_plot(i,seg_r_pos_1);
				}
				if((seg_r_pos_1 + 1) == seg_N)
				{
					return;
				}
				seg_r_pos_1 = (seg_r_pos_1 + 1) % seg_N;
				break;
			case SPEC_SAMPLE:
//				if(overall_w_array_flag == 0)
//				{
//					debug("overall_w_array_flag = %d\n",overall_w_array_flag);
//					return;
//				}
				if(seg_r_pos != 0 && seg_r_pos_1 >= seg_r_pos)
				{
					if(add_time_r_pos == 0)
						add_time_r_pos_1 = 9;
					else
						add_time_r_pos_1 = add_time_r_pos - 1;
				}
				for(i=0; i<FFT_dot; i++)
				{
					assign_to_org_plot_array_basic_unit(seg_r_pos_1*FFT_dot + i, org_data_array[add_time_r_pos_1][seg_r_pos_1*FFT_dot + i]);
					dec_maxmax_org_to_plot(i,seg_r_pos_1);
				}
				if((seg_r_pos_1 + 1) == seg_N)
				{
					return;
				}
				seg_r_pos_1 = (seg_r_pos_1 + 1) % seg_N;
				break;
			case SPEC_TRACE_AVER:
			{
				if(overall_w_array_flag == 0)
				{
					debug("overall_w_array_flag = %d\n",overall_w_array_flag);
							return;
				}
				//		debug("--spec_average--\n");
						for(i=0; i<FFT_dot; i++)
						{
							for(a=0; a<add_times; a++)
							{
				#ifdef	USE_SIMULATION_PARAM
								sum_temp += powf(10,( org_data_array[a][seg_r_pos*FFT_dot + i]) / 10);	//dBm --> mW;must be linear value(mW) summation
				//				sum_temp += powf(10,(org_data_array[a][seg_r_pos*FFT_dot + i] + 107) / 20);	//dBm -- uV;higher precision at lower power;
				#else
								sum_temp += powf(10,( org_data_array[a][seg_r_pos*FFT_dot + i]) / 10);	//dBm --> mW;must be linear value(mW) summation
				#endif
							}
							sum_temp = sum_temp / add_times;
							sum_temp = 10 * log10f(sum_temp);	//linear(mW) to logarithm(dBm)
				//			sum_temp = 20 * log10f(sum_temp) - 107;	//linear(uV) to logarithm(dBm)
							assign_to_org_plot_array_basic_unit(seg_r_pos*FFT_dot + i, sum_temp);
							sum_temp = 0;
							dec_maxmin_org_to_plot(i,seg_r_pos);
							dec_maxmax_org_to_plot(i,seg_r_pos);
						}
						if((seg_r_pos + 1) == seg_N)
						{
				//			add_time_r_pos = (add_time_r_pos + 1) % add_times;
							add_time_wr_cnt--;
							cic_dec_sum = 0;
							array_index = 0;
						}
				//		seg_r_pos = (seg_r_pos + 1) % seg_N;
				break;
			}
			case SPEC_TRACE_RMS:
			{
				if(overall_w_array_flag == 0)
				{
					debug("overall_w_array_flag = %d\n",overall_w_array_flag);
					return;
				}
				for(i=0; i<FFT_dot; i++)
				{
					for(a=0; a<add_times; a++)
					{
						double linear_temp;
		#ifdef	USE_SIMULATION_PARAM
						linear_temp = powf(10,( org_data_array[a][seg_r_pos*FFT_dot + i]) / 10);	//dBm --> mW;must be linear value(mW) summation
						sum_temp += linear_temp * linear_temp;
		#else
						linear_temp = powf(10,( org_data_array[a][seg_r_pos*FFT_dot + i]) / 10);	//dBm --> mW;must be linear value(mW) summation
						sum_temp += linear_temp * linear_temp;
		#endif
					}
					sum_temp = sum_temp / add_times;
					sum_temp = sqrt(sum_temp);
					sum_temp = 10 * log10f(sum_temp);	//linear(mW) to logarithm(dBm)
					assign_to_org_plot_array_basic_unit(seg_r_pos*FFT_dot + i, sum_temp);
					sum_temp = 0;
					dec_maxmin_org_to_plot(i,seg_r_pos);
					dec_maxmax_org_to_plot(i,seg_r_pos);
				}
				if((seg_r_pos + 1) == seg_N)
				{
		//			add_time_r_pos = (add_time_r_pos + 1) % add_times;
					add_time_wr_cnt--;
					cic_dec_sum = 0;
					array_index = 0;
				}
		//		seg_r_pos = (seg_r_pos + 1) % seg_N;
				break;
			}
			default:break;
		}
	}

}

void spec_wr_cnt_clear(void)
{
	int sem_value = 0;
	if(sem_getvalue(&seg_wr_cnt, &sem_value))
	{
		debug("sem get value error\n");
	}
	else
	{
		debug("clear:sem_value=%d\n",sem_value);
	}
	for(uint16_t i = 0; i < sem_value - 1; i++)
	{
		debug("clear seg wr cnt\n");
		sem_trywait(&seg_wr_cnt);
	}
}

/**
 * @brief  get fft data(write org_data_array), unit:segment/run_times
 * @param
 */
bool spec_check_ref_is_stable(void);
bool spec_is_check_rssi = false;
extern bool spec_autoSet_flag;
extern bool spec_autoSet_stop_temp ;
uint8_t spec_autoSet_cnt = 0;

bool spec_is_rssi_high = false;
//extern bool spec_is_check_rssi;



extern bool spec_get_ini_success_flag(void);
void spec_get_fft_data(void)
{
	if(spec_get_ini_success_flag() == false)return;
	itf_spec_get_fft_data(org_get_array, FFT_dot + 8 );
	pthread_mutex_lock(&mutex1);
	int sem_value = 0;
	writed_valid = 1;
	sweep_str *get_sweep_str_overload = (sweep_str *)&org_get_array[FFT_dot];
	if(spec_autoSet_flag == true)
	{
		if(get_sweep_str_overload->is_overload == true)
		{
			spec_is_rssi_high = true;
		}
	}

	if(sem_value == seg_N*add_times)
	{
		overall_w_array_flag = 1;
//		debug("the array is all full sem =%d,seg_N=%d,add_times=%d\n",sem_value,seg_N,add_times);
		pthread_mutex_unlock(&mutex1);
		return;
	}
	if(suspend_flag == 1)
	{
		pthread_mutex_unlock(&mutex1);
		return;
	}

	if(b_spec_one_frame_end == true)
	{

//		if(peak_start_jump_flag > 0)
//			peak_start_jump_flag --;
		if(b_spec_sweep_single == true)
		{
			if(GetRunflag() == RUN)
			{
				int run = 0;
				runstopfun(&run);
			}
			pthread_mutex_unlock(&mutex1);
			return;
		}
	}

//	printf_str("zero span = %d\n",b_spec_zero_span_enable);

	if(b_spec_zero_span_enable == true)
	{
		if(spec_autoSet_flag == true)
		{
			spec_check_ref_is_stable();
		}
	}

	sweep_str *get_sweep_str = (sweep_str *)&org_get_array[FFT_dot];
	if(get_sweep_str->start == spec_start_upt && get_sweep_str->stop == spec_stop_upt)
	{
		if(b_spec_zero_span_enable == false)

			seg_w_pos = (get_sweep_str->current - spec_start_upt)/spec_bw;
		else
			seg_w_pos = 0;
		memcpy(&org_data_array[add_time_w_pos][seg_w_pos*FFT_dot],org_get_array,FFT_dot * 4);

		if(add_queue(add_time_w_pos, seg_w_pos) == true)
		{
//			debug("add_time_w_pos=%d, seg_w_pos=%d\n",add_time_w_pos,seg_w_pos);
			if(sem_post(&seg_wr_cnt) != 0)
			{
				debug("sem post error!\n");
			}
		}
		else
		{
			debug("queue full\n");
			pthread_mutex_unlock(&mutex1);
			return;
		}

		if((seg_w_pos + 1) == seg_N)

		{
			add_time_w_pos = (add_time_w_pos + 1) % add_times;
			add_time_wr_cnt++;
		}

		if(get_sweep_str->current + (spec_bw>>1) >= spec_stop_upt)
		{
			b_spec_one_frame_end = true;
//			printf_str("end\n");

			if(spec_autoSet_flag == true)
			{
				bool stable = spec_check_ref_is_stable();

				if(stable == true)
				{
					if(spec_autoSet_stop_temp == true){
						int run = 0;
						spec_run_flag = TIMEOUT;
						runstopfun(&run);
						pthread_mutex_unlock(&mutex1);
						return;
					};
				}

			}

		}
		if(add_time_w_pos == (add_times-1) && seg_w_pos == (seg_N -1))
		{
			overall_w_array_flag = 1;
		}
	}

	pthread_mutex_unlock(&mutex1);
}

#if __SIZEOF_POINTER__ == 8
#include <SDL2/SDL.h>
#endif

/**
 * @brief  pthread:get fft data
 * @param
 */
#if __SIZEOF_POINTER__ == 8 //64位操作系统. 如果等于4->32位
bool exit_spec_pthread_getfunc_flag = false;
#endif
void * spec_pthread_getfunc(void *arg)
{
//	if(pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL) != 0)
//	{
//		debug("can not set canceltype!");
//	}

	debug("into spec_pthread get\n");
	while(1)
	{
		spec_get_fft_data();
//		usleep(1000);
#if __SIZEOF_POINTER__ == 8 //64位操作系统. 如果等于4->32位
		if(exit_spec_pthread_getfunc_flag == true)
		{
			break;
		}
#endif
	}
	return NULL;
}
extern float spec_get_max_value(void);
extern bool spec_is_rssi_high;
extern void spec_reflev_set_for_autoset(double reflev_dis);
extern void spec_autoSetMsg_exit(void);
static int spec_auto_clear_autoset = 0;
void spec_autoSet_exit(void)
{
	if(spec_autoSet_flag == true)
	{
		spec_auto_clear_autoset++;
		if(spec_auto_clear_autoset > 20*10)
		{
			spec_autoSetMsg_exit();
			spec_autoSet_flag = false;
			spec_is_rssi_high = false;
			spec_autoSet_cnt = 0;
			spec_auto_clear_autoset = 0;
		}
	}
	else
	{
		spec_auto_clear_autoset = 0;
	}


}

bool spec_check_ref_is_stable(void)
{
	spec_autoSet_cnt++;

	float ref = -10.0;
	static float old_max = -10.0;
	bool return_flag = true;

	uint8_t max_index = 5;
	if(spec_span <= 1e8)
	{
		max_index = 10;
	}

	if(spec_autoSet_cnt > max_index)
	{
		spec_autoSetMsg_exit();
		spec_autoSet_flag = false;
		spec_is_rssi_high = false;
		spec_autoSet_cnt = 0;
		return return_flag;
	}


	if(spec_span <= 1e8)
	{
		if(spec_autoSet_cnt % 2 == 0)
		{
			return_flag = false;
			spec_is_rssi_high = false;
			return return_flag;
		}
	}

	printf_str(" spec_is_rssi_high = %d\n",spec_is_rssi_high);
	printf_str(" spec_autoSet_cnt = %d\n",spec_autoSet_cnt);
	printf_str(" old_max = %f\n",old_max);
	if(spec_is_rssi_high == true)
	{
		if(spec_autoSet_cnt == 1)
		{
			ref = 20;
			spec_reflev_set_for_autoset(ref);
			spec_autoSetMsg_exit();
		}
		else
		{
			if(old_max < 10)
			{
				ref = old_max + 10;

				return_flag = false;
				spec_reflev_set_for_autoset(ref);
				old_max = ref;
			}

			else
			{
				ref = 20;

				spec_reflev_set_for_autoset(ref);
				spec_autoSetMsg_exit();
			}
		}
	}
	else
	{
		if(spec_autoSet_cnt == 1)
		{
			float max = spec_get_max_value();
	//		printf_str("new_ref == %f",max);
			uint8_t index = 20;
			if(max < - 60 - index)
			{
				ref = -60;
			}
			else if(max > -10)
			{
				ref = 20;
			}
			else
			{
				ref = ((int)(max/10))*10 + index;
	//			printf_str("new_ref == %f",ref);
			}
			old_max = ref;
			return_flag = false;

			spec_reflev_set_for_autoset(ref);
		}
		else
		{
			spec_autoSetMsg_exit();
		}
	}
	spec_is_rssi_high = false;

	printf_str(" return_flag = %d\n",return_flag);

	if(return_flag == true)
	{
		spec_autoSet_flag = false;
//		spec_is_check_rssi = false;
		spec_autoSet_cnt = 0;
	}
	return return_flag;
}
/**
 * @brief  pthread:calculate
 * @param
 */
void * spec_pthread_calfunc(void *arg)
{
	int sem_value1 = 0;
	debug("into spec_pthread cal\n");
	while(1)
	{
		pthread_mutex_lock(&mutex1);
		if(sem_trywait(&seg_wr_cnt) != 0)
		{
			pthread_mutex_unlock(&mutex1);
			usleep(5000);
			continue;
		}

		if(writed_valid == 1)
		{

			if(sem_getvalue(&seg_wr_cnt, &sem_value1))
			{
				debug("sem get value failed1\n");
			}
			else
			{
				if(sem_value1 == 0)
					writed_valid = 0;
			}
			spec_detect_cal_func(spec_detect);
		}
		pthread_mutex_unlock(&mutex1);
	}
	return NULL;
}
