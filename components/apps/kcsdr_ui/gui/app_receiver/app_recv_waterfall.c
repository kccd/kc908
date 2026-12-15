#include "app_recv_waterfall.h"
#include "app_recv_encode_down.h"
#if __SIZEOF_POINTER__ == 8
#include <SDL2/SDL.h>
#endif
/****************************
 * apprecvSaveValue[apprecv_base_chan].wf_div  50个像素为一格，默认秒为单位，也就是一秒得刷新50个像素点，，这个是可以被调节的，
 * 暂定： 0.5s 1s 2s 4s
 * 所以创建线程刷新任务对应的时间间隔为：
 *      5ms   10ms   20ms 40ms(一次执行刷新一帧)
 *      当可以执行一次刷2帧或者4帧时对应的创建任务时间为
 *      10ms  20ms   40ms  80ms
 *      20ms  40ms   80ms  160ms
 **************************/
static void *apprecv_wf_refresh_dis(void * arg);
static void recv_calculatebuf_wf(int * bufptr,int len,float * disdata,float *srcdata);
static bool WaterFallPeak_t(float* Mdata,float* Sdata,uint32_t len);
static void MoveWaterfall(void);
static void WaterfallColor24ToRGB(uint8_t* addr,lv_color_int_t color);
static void app_recvToningColorRefresh(void);

apprecv_wf_t * apprecv_wf = NULL;



static pthread_mutex_t getwf_lock = PTHREAD_MUTEX_INITIALIZER;

uint8_t recv_wf_img_map[WF_X * WF_Y * 4] = {0};//退出时保存瀑布图的缓存

uint8_t recv_wf_img_map_mini[WF_X * WF_Y * 4] = {0};//退出时保存瀑布图的缓存

void * apprecv_pthread_waterfallgetfunc(void *arg);
void * apprecv_pthread_waterfallgetSavefunc(void *arg);
/**
 * @brief  get fft data(write org_data_array), unit:segment/run_times
 *
 * @param
 */
bool appRecv_get_fft_data_wf(void)
{
	bool getflag = itfGetRecvFFTdata_wf(apprecv_wf->fft_AbsdataTemp);
	if(getflag == false)return false;
//	usleep(5000);
	pthread_mutex_lock(&getwf_lock);
	FFTDisextration_ys(apprecv_wf->fft_AbsPtr,apprecv_wf->fft_AbsdataTemp,RECV_GET_LEN,RECVDISLEN,0);
	recv_calculatebuf_wf(apprecv_wf->fft_AbsPtr,RECVDISLEN,apprecv_wf->fftwf_dataTemp,apprecv_wf->fft_AbsdataTemp);
//	pthread_mutex_unlock(&getwf_lock);
	return true;
}
void appRecv_dispBuf_to_miniDispBuf(void)
{

}
///*********************
// * apprecv_wf_refresh_init 创建刷新瀑布图的线程和刷新线程
// * if_init  是否为初始化
// * compress 压缩比例，1->无压缩，2->2帧压缩为1帧，3->3帧压缩为1帧，4->4帧压缩为1帧
// * div，表示一格50个像素所 需要的时间单位（ms）
// ***************/
/*************
 * 刷新瀑布图的线程间隔
 *
 *********/
static void *apprecv_wf_refresh_dis(void * arg)
{
//	printf_str("apprecv_wf_refresh_dis\n");
	recvThread_RS_flag.refreshwf_run = true;
	while(1)
	{
		if(apprecv_wf->runstop == false)
		{
			apprecv_wf->wf_refresh_ps_flag = false;
			break;
		}

//		tBeginTime = times(NULL);
		sem_wait(&apprecv_wf->sem_getWF);
//		uint16_t wait_cnt = 0;
//		clock_t start, end;
//	    start = clock();           /*记录起始时间*/
//
//	    uint32_t one_cyc_delay = (uint32_t)(apprecv_wf->sleep_time/4000);
//	    printf_str("sleep_time = %d",one_cyc_delay);
//		while(apprecv_wf->dataFrameID == 0)
//		{
//			usleep(one_cyc_delay);
//			wait_cnt++;
//			if(wait_cnt >= 100)
//			{
//				break;
//			}
//		}
////		pthread_mutex_lock(&getwf_lock);
//	    end = clock();           /*记录结束时间*/
//	    {
//	        double seconds  =(double)(end - start)/CLOCKS_PER_SEC;
//	        fprintf(stderr, "Use time is: %.8f\n", seconds);
//	    }


		pthread_mutex_lock(&getwf_lock);
		int frame_IDF = (int)(apprecv_wf->frameID - 1);
		if(apprecv_wf->frameID == 0)
		{
			frame_IDF = FIFO_FREAME - 1;
		}
		if(apprecv_wf->dataFrameID != 0)
		{
			memset(apprecv_wf->fft_calwfdata,0,sizeof(float) * RECVFFTBUF_LEN);
			while(apprecv_wf->dataFrameID > 0)
			{
				WaterFallPeak_t(apprecv_wf->fft_calwfdata,apprecv_wf->fftwf_dT[frame_IDF],RECVDISLEN);
				frame_IDF--;
				if(frame_IDF < 0)
				{
					frame_IDF = FIFO_FREAME - 1;
				}
				apprecv_wf->dataFrameID--;
			}
		}
//		printf_str("apprecv_wf->dataFrameID = %d\n",apprecv_wf->dataFrameID);
		MoveWaterfall();
		uint32_t RefreshWfLen = RECVDISLEN;
//		if(apprecv_wf->style > 3)
		{
			FFTDisextration_ys(apprecv_wf->wf_AbsPtr,apprecv_wf->fft_calwfdata,RECVDISLEN,RECVDISLENmini,0);
			recv_calculatebuf_wf(apprecv_wf->wf_AbsPtr,RECVDISLENmini,apprecv_wf->wf_AbsdataTemp,apprecv_wf->fft_calwfdata);
//			RefreshWfLen = RECVDISLENmini;
		}

		float doubletemp = 0;
		lv_color_int_t tempcolor = 0;
		for(uint32_t num = 0;num < RefreshWfLen;num++)
		{
//			if(apprecv_wf->style > 3)
//			{
//				doubletemp = *(apprecv_wf->wf_AbsdataTemp + num)/ (apprecv_wf->ref_scale * 8);//将量化后的数据计算为比例
//			}
//			else
//			{
				doubletemp = *(apprecv_wf->fft_calwfdata + num)/ (apprecv_wf->ref_scale * 8);//将量化后的数据计算为比例
//			}

			if(doubletemp > 1.0)
			{
				doubletemp = 1.0;

			}
			else if(doubletemp < 0.0)
			{
				doubletemp = 0.0;
			}
			tempcolor = *(apprecv_wf->colorcard + (uint32_t)((doubletemp) * (apprecv_wf->color_len - 1)+0.5));
			WaterfallColor24ToRGB((apprecv_wf->img_map_ptr + (num * 4)),tempcolor);
		}

		RefreshWfLen = RECVDISLENmini;

		for(uint32_t num = 0;num < RefreshWfLen;num++)
		{
//			if(apprecv_wf->style > 3)
//			{
				doubletemp = *(apprecv_wf->wf_AbsdataTemp + num)/ (apprecv_wf->ref_scale * 8);//将量化后的数据计算为比例
//			}
//			else
//			{
//				doubletemp = *(apprecv_wf->fft_calwfdata + num)/ (apprecv_wf->ref_scale * 8);//将量化后的数据计算为比例
//			}

			if(doubletemp > 1.0)
			{
				doubletemp = 1.0;
			}
			else if(doubletemp < 0.0)
			{
				doubletemp = 0.0;
			}
			tempcolor = *(apprecv_wf->colorcard + (uint32_t)((doubletemp) * (apprecv_wf->color_len - 1)+0.5));
			WaterfallColor24ToRGB((apprecv_wf->img_map_mini_ptr + (num * 4)),tempcolor);
		}
		pthread_mutex_unlock(&getwf_lock);
	}
	recvThread_RS_flag.refreshwf_run = false;
	return NULL;
}
void apprecv_refresh_wf_ui(void)
{
	pthread_mutex_lock(&getwf_lock);
	if(apprecv_wf->style > 3)
	{
		apprecv_wf->img->data = apprecv_wf->img_map_mini_ptr;
	}
	else
	{
		apprecv_wf->img->data = apprecv_wf->img_map_ptr;
	}
	lv_img_set_src(apprecv_wf->wf_obj,apprecv_wf->img);
	pthread_mutex_unlock(&getwf_lock);
}


 void apprecv_pthread_waterfall_init(void)
 {
	 	if(apprecv_wf == NULL)
		apprecv_wf = (apprecv_wf_t *)malloc(sizeof(apprecv_wf_t));
		memset(apprecv_wf,0,sizeof(apprecv_wf_t));
		apprecv_wf->compress = 1;//1帧压缩
		apprecv_wf->sleep_time = apprecvSaveValue[apprecv_base_chan].wf_div * 1000000/50;
		apprecv_wf->frameID = 0;
		apprecv_wf->dataFrameID=0;
		apprecv_wf->ui_read_flag = false;
		apprecv_wf->wf_obj = NULL;
		apprecv_wf->color_len= 1021;
		apprecv_wf->runstop = true;
		apprecv_wf->div_color = LV_COLOR_WHITE;

		memcpy(apprecv_wf->img_map + WF_X * WF_Y * 4,recv_wf_img_map,WF_X * WF_Y *4);
		memcpy(apprecv_wf->img_map_mini + WF_X * WF_Y * 4,recv_wf_img_map_mini,WF_X * WF_Y *4);

		apprecv_wf->img_map_ptr = apprecv_wf->img_map + WF_X * WF_Y * 4;
		apprecv_wf->img_map_mini_ptr = apprecv_wf->img_map_mini + WF_X * WF_Y * 4;


		memset(apprecv_wf->fft_calwfdata,0,sizeof(float) * RECVFFTBUF_LEN);

	   if(apprecv_wf->img != NULL) free(apprecv_wf->img);
	   apprecv_wf->img = (lv_img_dsc_t*)malloc(sizeof(lv_img_dsc_t));
	   memset(apprecv_wf->img,0,sizeof(lv_img_dsc_t));
	   apprecv_wf->img->data = apprecv_wf->img_map_ptr;
	   apprecv_wf->img->header.w = WF_X;    /*Image width in pixel count*/
	   apprecv_wf->img->header.h = WF_Y;    /*Image height in pixel count*/

//	   apprecv_wf->img->header.always_zero = 0;
//	   apprecv_wf->img->data_size = WF_X * WF_Y * LV_COLOR_SIZE / 8;
//	   apprecv_wf->img->header.cf = LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED;

	   apprecv_wf->img->header.always_zero = 0;
	   apprecv_wf->img->data_size = WF_X * WF_Y * LV_COLOR_SIZE / 8;
	   apprecv_wf->img->header.cf = LV_IMG_CF_TRUE_COLOR;

	   lv_style_copy(&apprecv_wf->wf_img_style, &lv_style_plain);
	   apprecv_wf->wf_img_style.body.opa = LV_OPA_COVER;


	   if(apprecv_wf->wf_obj == NULL) apprecv_wf->wf_obj = lv_img_create(apprecv_bsc->bsc_massage_bck[4],NULL);
	   lv_obj_set_pos(apprecv_wf->wf_obj,0,0);
	   lv_obj_set_size(apprecv_wf->wf_obj,WF_X,WF_Y);
	   lv_img_set_src(apprecv_wf->wf_obj,apprecv_wf->img);
	   lv_img_set_style(apprecv_wf->wf_obj, &apprecv_wf->wf_img_style);

	   app_recvToningColorRefresh();

	   apprecv_wf_change_style();
	   apprecv_wf_reflev_recover();
	   itf_wf_speed_set(10);


	   sem_init(&apprecv_wf->sem_getWF, 0, 0);
	  //sem_init(&apprecv_wf->sem_ui_readWF, 0, 0);
	   if(recvThread_RS_flag.getwf_run == false)
	   {
		   pthread_create(&apprecv_wf->getwf_ps,NULL,apprecv_pthread_waterfallgetfunc,NULL);
	   }
//	   pthread_detach(apprecv_wf->getwf_ps);
	   if(recvThread_RS_flag.savewf_run == false)
	   {
		   pthread_create(&apprecv_wf->getSavewf_ps,NULL,apprecv_pthread_waterfallgetSavefunc,NULL);
		   pthread_detach(apprecv_wf->getSavewf_ps);
	   }
	   if(recvThread_RS_flag.refreshwf_run == false)
	   {
		   pthread_create(&apprecv_wf->wf_refresh_ps,NULL,apprecv_wf_refresh_dis,NULL);
	   }
//	   pthread_detach(apprecv_wf->wf_refresh_ps);
	   apprecv_wf->wf_refresh_ps_flag = true;
	   apprecv_wf->getwf_ps_flag = true;
	   apprecv_wf->getSavewf_ps_flag = true;

 }
 void apprecv_pthread_waterfall_exit(void)
 {
	apprecv_wf_thread_runStop(false);
	while(!(apprecv_wf->wf_refresh_ps_flag == false && apprecv_wf->getwf_ps_flag == false && apprecv_wf->getSavewf_ps_flag == false)){usleep(10000);};
	free(apprecv_wf->img);
	apprecv_wf->img = NULL;
	free(apprecv_wf);
	apprecv_wf = NULL;
 }
/**
 * @brief  pthread:get fft data 10ms获取一次数据
 * @param
 */
void *apprecv_pthread_waterfallgetfunc(void *arg)
{
	recvThread_RS_flag.getwf_run = true;
	bool getdata_flag = true;
//	printf_str("apprecv_pthread_waterfallgetfunc\n");
	while(1)
	{
		if(apprecv_wf->runstop == false)
		{
			apprecv_wf->getwf_ps_flag = false;
			break;
		}
		getdata_flag = appRecv_get_fft_data_wf();
		if(getdata_flag == false)continue;
		//do something....
//		apprecv_wf->frameID = 1;
//		apprecv_wf->dataFrameID = 1;
//		WaterFallPeak_t(apprecv_wf->fftwf_dT[1],apprecv_wf->fftwf_dataTemp,RECVDISLEN);
		memcpy(apprecv_wf->fftwf_dT[apprecv_wf->frameID],apprecv_wf->fftwf_dataTemp,sizeof(float) * RECVDISLEN);
//		printf_str("apprecv_wf->frameID = %d \n",apprecv_wf->frameID);
//		printf_str("now temp data = %f",apprecv_wf->fftwf_dT[apprecv_wf->frameID][100]);
		apprecv_wf->frameID++;
		apprecv_wf->dataFrameID++;
		if(apprecv_wf->frameID >= FIFO_FREAME)
		{
			apprecv_wf->frameID = 0;
//			printf_str("fifo full...\n");
		}
		if(apprecv_wf->dataFrameID >= FIFO_FREAME)
		{
			apprecv_wf->dataFrameID = 0;
//			printf_str("fifo full...\n");
		}
		pthread_mutex_unlock(&getwf_lock);
	}
	recvThread_RS_flag.getwf_run = false;
	return NULL;
}
/*
 * runstop
 * true ->run
 * false ->stop
 */
void apprecv_wf_thread_runStop(bool  runstop)
{
	if(runstop == true)
	{
		if(apprecv_wf->runstop == true)
		{
			return;
		}
		apprecv_wf->runstop = true;
//		pthread_create(&apprecv_wf->getwf_ps,NULL,apprecv_pthread_waterfallgetfunc,NULL);
//		pthread_create(&apprecv_wf->getSavewf_ps,NULL,apprecv_pthread_waterfallgetSavefunc,NULL);
//		pthread_detach(apprecv_wf->getSavewf_ps);
//		pthread_create(&apprecv_wf->wf_refresh_ps,NULL,apprecv_wf_refresh_dis,NULL);
	   if(recvThread_RS_flag.getwf_run == false)
	   {
		   pthread_create(&apprecv_wf->getwf_ps,NULL,apprecv_pthread_waterfallgetfunc,NULL);
	   }
	   if(recvThread_RS_flag.savewf_run == false)
	   {
		   pthread_create(&apprecv_wf->getSavewf_ps,NULL,apprecv_pthread_waterfallgetSavefunc,NULL);
		   pthread_detach(apprecv_wf->getSavewf_ps);
	   }
	   if(recvThread_RS_flag.refreshwf_run == false)
	   {
		   pthread_create(&apprecv_wf->wf_refresh_ps,NULL,apprecv_wf_refresh_dis,NULL);
	   }
//		pthread_detach(apprecv_wf->wf_refresh_ps);
		apprecv_wf->wf_refresh_ps_flag = true;
		apprecv_wf->getwf_ps_flag = true;
		apprecv_wf->getSavewf_ps_flag = true;
	}
	else
	{
		if(apprecv_wf->runstop == false)
		{
			return;
		}
		apprecv_wf->runstop = false;
		void * par;
		pthread_cancel(apprecv_wf->wf_refresh_ps);
		pthread_join(apprecv_wf->wf_refresh_ps,&par);

		recvThread_RS_flag.refreshwf_run = false;

		pthread_cancel(apprecv_wf->getwf_ps);
		pthread_join(apprecv_wf->getwf_ps,&par);

		recvThread_RS_flag.getwf_run = false;

		pthread_mutex_trylock(&getwf_lock);
		pthread_mutex_unlock(&getwf_lock);

		apprecv_wf->wf_refresh_ps_flag = false;
		apprecv_wf->getwf_ps_flag = false;
	}

}
/**
 * @brief  pthread:get fft data 获取一次数据
 * @param
 */
void * apprecv_pthread_waterfallgetSavefunc(void *arg)
{
//	printf_str("apprecv_pthread_waterfallgetSavefunc\n");
	recvThread_RS_flag.savewf_run = true;
	while(1)
	{
		if(apprecv_wf->runstop == false)
		{
			apprecv_wf->getSavewf_ps_flag = false;
			break;
		}
//		tBeginTime = times(NULL);
		pthread_mutex_lock(&getwf_lock);
		apprecv_wf->sleep_time = apprecvSaveValue[apprecv_base_chan].wf_div * 1000000/50;
		pthread_mutex_unlock(&getwf_lock);
		usleep((uint32_t)(apprecv_wf->sleep_time));
		sem_post(&apprecv_wf->sem_getWF);
//		tEndTime = times(NULL);
//		double fCostTime = (double)(tEndTime - tBeginTime)/sysconf(_SC_CLK_TCK);
//		printf_str("[times]Cost Time = %fSec\n", fCostTime);
	}
	recvThread_RS_flag.savewf_run = false;
	return NULL;
}





/*
 *根据当前地址映射访问映射中数组的值
 *bufptr -》地址映射表,存储数据的标号
 *len -》当前数据源的总长度
 *disdata -》目标数组,将获取到的值存入该数组
 *srcdata -》源数组,数据就是从该数组中获取
 */
static void recv_calculatebuf_wf(int * bufptr,int len,float * disdata,float *srcdata)
{
	int i = 0;
	for (i =0;i < len;i ++)
	{
		*(disdata+i) = *(srcdata + bufptr[i]);
//				uint32_t tempcolor=  *(disdata+i);
//				printf_str("tempcolor =  %d \n",tempcolor);
	}
}
/**
 * 函数名： WaterFallFir
 * 描述  ： 对两帧数据进行峰值检波
 * 参数  ： Mdata 存储地址
 * 参数  ： Sdata 数据源地址
 * 参数  ： len 数据长度
 * 返回值： 操作成功返回真，否则返回假
 */
static bool WaterFallPeak_t(float* Mdata,float* Sdata,uint32_t len)
{
	bool flag = true;
	if(Sdata == NULL && Mdata == NULL && len == 0)
	{
		flag = false;
	}
	else
	{
		float doubletemp = 0;
		uint32_t num = 0;
		for(num = 0;num < len;num++)
		{
			doubletemp = *(Sdata + num) - (apprecv_wf->ref_lev - apprecv_wf->ref_scale * 8);

			if(doubletemp >= apprecv_wf->ref_scale * 8)
			{
				doubletemp = apprecv_wf->ref_scale * 8;
			}
			else if(doubletemp < 0)
			{
				doubletemp = 0;
			}
//			printf_str("a = %f,b= %f\n",doubletemp,*(Mdata + num));
			if(doubletemp > *(Mdata + num))
			{
				*(Mdata + num) = doubletemp;
			}
		}
	}
	return flag;
}
/**
 * 函数名： WaterfallColor24ToRGB
 * 描述  ： 将 24 位 RGB 颜色值拆分成8位并存储到相应的位置中
 * 参数  ： addr 待写入的首地址
 * 参数  :  color 待拆分的 24 位 RGB 颜色值
 * 返回值： 无返回值
**/
static void WaterfallColor24ToRGB(uint8_t* addr,lv_color_int_t color)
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

/**
 * 函数名： MoveWaterafll
 * 描述  ： 将瀑布图向后移动一行
 * 实际建立的是两个瀑布图的空间,指针初始值指向中间,这样刷满一次瀑布图后,才更新一次内存
 * 返回值： 无返回值
**/
static void MoveWaterfall(void)
{
	if(apprecv_wf->img_map_ptr != apprecv_wf->img_map)
	{
		apprecv_wf->img_map_ptr = apprecv_wf->img_map_ptr - WF_X * 4;
		apprecv_wf->img_map_mini_ptr = apprecv_wf->img_map_mini_ptr - WF_X*4;
	}
	else
	{
		apprecv_wf->img_map_ptr = apprecv_wf->img_map + WF_X * WF_Y *4;
		memcpy(apprecv_wf->img_map_ptr,apprecv_wf->img_map,WF_X * WF_Y *4);

		apprecv_wf->img_map_mini_ptr = apprecv_wf->img_map_mini + WF_X * WF_Y*4;
		memcpy(apprecv_wf->img_map_mini_ptr,apprecv_wf->img_map_mini,WF_X * WF_Y*4);
//		printf_str("data move\n");
	}
//	printf_str("img_map = 0x%p\n",apprecv_wf->img_map);
//	printf_str("img_map_ptr = 0x%p\n",apprecv_wf->img_map_ptr);
}


//#define USER_DEFINE_COLOR
#ifdef USER_DEFINE_COLOR
/**
 * 函数名： 自定义
 * 描述  ： 自定义
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void userColorInit(lv_color_int_t color_top,lv_color_int_t color_buttom)
{
//	uint8_t r,g,b;
	apprecv_wf->color_len= 1000;
	for(uint32_t num = 0;num < apprecv_wf->color_len;num++)
	{

		*(apprecv_wf->colorcard + num) = CalcLinearGradientColor(color_top,color_buttom,5,1000,1,num,0);
	}
}

static uint8_t  GetRValue(lv_color_int_t color)
{
	return (uint8_t)((color & 0x00ff0000)>>16);
}
static uint8_t  GetGValue(lv_color_int_t color)
{
	return (uint8_t)((color & 0x0000ff00)>>8);
}
static uint8_t  GetBValue(lv_color_int_t color)
{
	return (uint8_t)(color & 0x000000ff);
}
static lv_color_int_t RGB(uint8_t R,uint8_t G,uint8_t B)
{
	return (lv_color_int_t)((R<<16 &0x00ff0000)|(G<<8 &0x0000ff00)|(B &0x000000ff));
}
/**
* 计算线性渐变色
* @param crBegin 前景色
* @param crEnd 渐变色
* @param degree 渐变角度，以垂直向上为0度，顺时针增加到360度
* @param width 矩形区域的宽度
* @param height 矩形区域的高度
* @param x 横坐标，在矩形区域中起点为0，向右递增
* @param y 纵坐标，在矩形区域中起点为0，向下递增
* @return 计算后的线性渐变色
*/
static lv_color_int_t CalcLinearGradientColor(lv_color_int_t crBegin, lv_color_int_t crEnd, int degree, int width, int height, int x, int y)
{
    /// 渐变高宽值
    float fwdith = (float)width;
    float fheight = (float)height;

    /// 坐标值
    int posx = x;
    int posy = y;

    int gradientDegree = 0; ///< 渐变角度，以垂直向上为0度，顺时针增加到360度

    /// 对不同角度使用了对称变换和平移变换。颜色出现分割是角度不对；颜色渐变方向错误是坐标不对
    if( degree>=0 && degree<90 )
        gradientDegree = degree;
    else if( degree>90 && degree<=180 )
        gradientDegree = degree-90;
    else if( degree>180 && degree<=270 )
        gradientDegree = degree-180;
    else // if( degree>270 && degree<=360 )
        gradientDegree = degree-270;

    /// 当前坐标值加1；若坐标值=0，则在边界上会出现纯色
    //posx += 1;
    //posy += 1;

    /// 角度转为弧度
    float radian = gradientDegree*YY_PI/180;

    /// 根据渐变角度重新计算高宽，以便能容纳下整个图像。
    float newWdith = fwdith*(cos(radian)) + fheight*(sin(radian));
    float newHeight = fwdith*(sin(radian)) + fheight*(cos(radian));

    /// 将当前坐标点转换为新的矩形下的坐标点；此例只需纵坐标。注意当角度偏转为反斜线时，须互换高宽
    float newY = 0.0;
    if(degree>=0&&degree<90)
        newY = posy*cos(radian) + (fwdith-posx)*sin(radian);
    else if(degree>=90&&degree<=180) {
        float temp = newWdith;
        newWdith = newHeight;
        newHeight = temp;
        newY = newHeight-(posx*cos(radian)+posy*sin(radian));
    } else if(degree>180&&degree<=270)
        newY = (fheight-posy)*cos(radian) + posx*sin(radian);
    else { //if( degree>270 && degree<=360 )
        float temp = newWdith;
        newWdith = newHeight;
        newHeight = temp;
        newY = posx*cos(radian) + posy*sin(radian);
    }

    /// 计算渐变后的颜色
    float fbegin=0.0; float fend = 0.0; // 起止颜色，须以float参与运算
    float step = 0.0; // 渐变步长，以各种颜色分量进行计算

    /// 计算渐变色
    unsigned char rRed, rGreen, rBlue;

    /// 红
    fbegin = (float)GetRValue(crBegin); fend = (float)GetRValue(crEnd);
    step = (fend-fbegin)/newHeight;
    rRed = (int)( fbegin+step*newY );

    /// 绿
    fbegin = (float)GetGValue(crBegin); fend = (float)GetGValue(crEnd);
    step = (fend-fbegin)/newHeight;
    rGreen = (int)( fbegin+step*newY );

    /// 蓝
    fbegin = (float)GetBValue(crBegin); fend = (float)GetBValue(crEnd);
    step = (fend-fbegin)/newHeight;
    rBlue = (int)( fbegin+step*newY );

    ///// 透明度
    //fbegin = (float)bAlpha; fend = (float)eAlpha;
    //step = (fend-fbegin)/newHeight;
    //rAlpha = (int)( fbegin+step*newY );

    return RGB(rRed, rGreen, rBlue);
}
#endif

void apprecv_wf_reflev_recover(void)
{
	pthread_mutex_lock(&getwf_lock);
	switch(apprecvSaveValue[apprecv_base_chan].levUnit_mode)
	{
		case 0: apprecv_wf->ref_lev = apprecvSaveValue[apprecv_base_chan].RefLev - 0 - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		case 1:	apprecv_wf->ref_lev = apprecvSaveValue[apprecv_base_chan].RefLev - 107.0 - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		case 2:	apprecv_wf->ref_lev = apprecvSaveValue[apprecv_base_chan].RefLev - 73.0 - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		case 3: apprecv_wf->ref_lev = apprecvSaveValue[apprecv_base_chan].RefLev - UNIT_ADD_DBUV_M1() - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		case 4: apprecv_wf->ref_lev = apprecvSaveValue[apprecv_base_chan].RefLev - UNIT_ADD_DBW_M2() - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
		default:apprecv_wf->ref_lev = apprecvSaveValue[apprecv_base_chan].RefLev - apprecvSaveValue[apprecv_base_chan].LevOffset;break;
	}
//	apprecv_wf->ref_lev = apprecvSaveValue[apprecv_base_chan].RefLev;
	apprecv_wf->ref_scale = apprecvSaveValue[apprecv_base_chan].Ref_scale;
	pthread_mutex_unlock(&getwf_lock);
}
void apprecv_wf_change_style(void)
{
	pthread_mutex_lock(&getwf_lock);
	apprecv_wf->style = appRecv_WinStyle;
	pthread_mutex_unlock(&getwf_lock);
}

/***********************************
 * 和瀑布图有关的按键设置
 *
 *
 ************************************/

/************************************************************
* 瀑布图选择色卡的界面****
* *
*
* **********************/
/**

 * 描述  ： 初始化渲染的色卡
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void multicolor_w_dis(bool is_dis)
{
	uint8_t r,g,b;
	uint32_t temp = 0;
	uint16_t len_temp = 0;
	if(is_dis == true)
	{
		apprecv_wf->color_dislen= 1824;
		len_temp = apprecv_wf->color_dislen;
	}
	else
	{
		apprecv_wf->color_len= 1824;
		len_temp = apprecv_wf->color_len;
	}
	for(uint32_t num = 0;num < len_temp;num++)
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
		if(is_dis == true)
		{
			*(apprecv_wf->colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		}
		else
		{
			*(apprecv_wf->colorcard + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		}
//		printf_str("num -> = %d,data = %x\n",num,*(apprecv_wf->colordis + num));
	}
}

/**
 * 函数名: MonochromecardInit
 * 描述  ： 初始化单色色卡
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void MonochromecardInit_dis(bool is_dis)
{
	uint8_t r,g,b;
	uint16_t len_temp = 0;
	if(is_dis == true)
	{
		apprecv_wf->color_dislen = 511;
		len_temp = apprecv_wf->color_dislen;
	}
	else
	{
		apprecv_wf->color_len= 511;
		len_temp = apprecv_wf->color_len;
	}
	for(uint32_t num = 0;num < len_temp;num++)
	{
		if(num < 256)
		{
			r = 0;
			g = num;
			b = num;
		}
		else
		{
			r = num - 255;
			g = 255;
			b = 255;
		}
		if(is_dis == true)
		{
			*(apprecv_wf->colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		}
		else
		{
			*(apprecv_wf->colorcard + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		}
	}
}
/**
 * 函数名: CoolColor_dis
 * 描述  ： 初始化单色色卡
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void CoolColor_dis(bool is_dis)
{
	uint8_t r,g,b;

	uint16_t temp = 0;
	uint16_t len_temp = 0;
	if(is_dis == true)
	{
		apprecv_wf->color_dislen= 511;
		len_temp = apprecv_wf->color_dislen;
	}
	else
	{
		apprecv_wf->color_len= 511;
		len_temp = apprecv_wf->color_len;
	}
	for(uint32_t num = 0;num < len_temp;num++)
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

		if(is_dis == true)
		{
//		*(apprecv_wf->colordis + (apprecv_wf->color_dislen -1 - num)) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
			*(apprecv_wf->colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		}

		else
		{
//		*(apprecv_wf->colorcard + (apprecv_wf->color_dislen - 1 - num)) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
			*(apprecv_wf->colorcard + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		}
	}
}


/**
 * 函数名： GraycardwhiteHot
 * 描述  ： 初始化灰度色卡
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void GraycardwhiteHot_dis(bool is_dis)
{
	uint8_t r,g,b;
	uint16_t len_temp = 0;
	if(is_dis == true)
	{
		apprecv_wf->color_dislen = 256;
		len_temp = apprecv_wf->color_dislen;
	}
	else
	{
		apprecv_wf->color_len= 256;
		len_temp = apprecv_wf->color_len;
	}

	for(uint32_t num = 0;num < len_temp;num++)
	{
		r = num;
		g = num;
		b = num;
		if(is_dis == true)
		{
			*(apprecv_wf->colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		}
		else
		{
			*(apprecv_wf->colorcard + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		}
	}
}
/**
 * 函数名： GraycardBlackHot
 * 描述  ： 初始化灰度色卡
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void GraycardBlackHot_dis(bool is_dis)
{
	uint8_t r,g,b;
	uint16_t len_temp = 0;
	if(is_dis == true)
	{
		apprecv_wf->color_dislen= 256;
		len_temp = apprecv_wf->color_dislen;
	}
	else
	{
		apprecv_wf->color_len= 256;
		len_temp = apprecv_wf->color_len;
	}
	for(uint32_t num = 0;num < len_temp;num++)
	{
		r = 255 - num;
		g = 255 - num;
		b = 255 - num;
		if(is_dis == true)
		{
			*(apprecv_wf->colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		}
		else
		{
			*(apprecv_wf->colorcard + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		}
	}
}
/**
 * 描述  ： 初始化渲染的色卡
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
static void multicolor_defualt_dis(bool is_dis)
{
	uint8_t r,g,b;
	uint16_t len_temp = 0;
	if(is_dis == true)
	{
		apprecv_wf->color_dislen= 1916;
		len_temp = apprecv_wf->color_dislen;
	}
	else
	{
		apprecv_wf->color_len= 1916;
		len_temp = apprecv_wf->color_len;
	}
	uint16_t temp = 0;
	for(uint32_t num = 0;num < len_temp;num++)
	{
		if(num < 255)
		{
			r = 0;
			g = 0;
			b = num;
		}
		else if(num < 765)
		{
			if(num == 255)temp = 0;
			r = 0;
			g = temp/2;
			b = 255;
			temp++;
		}
		else if(num < 1277)
		{
			if(num == 765)temp = 0;
			r = temp/2;
			g = 255;
			b = 255 - temp/2;
			temp++;
		}
		else if(num < 1788)
		{
			if(num == 1277)temp = 0;
			r = 255;
			g = 255 - temp/2;
			b = 0;
			temp++;
		}
		else if(num < 1916)
		{
			if(num == 1788)temp = 0;
			r = 255 - temp;
			g = 0;
			b = 0;
			temp++;
		}
		if(is_dis == true)
		{
			*(apprecv_wf->colordis + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		}
		else
		{
			*(apprecv_wf->colorcard + num) = (lv_color_int_t)((uint32_t)(r) << 16 | (uint32_t)(g) << 8 | (uint32_t)(b));
		}
//		printf_str("i = %d,r=%d,g=%d,b=%d\n",num,r,g,b);
	}
}
static void app_recvToningColorRefreshDis(uint8_t num)
{
	switch(num)
	{
		case 0://1:1
			multicolor_defualt_dis(true);break;
		case 1:
			multicolor_w_dis(true);break;
		case 2:
			MonochromecardInit_dis(true);break;
		case 3:
			GraycardwhiteHot_dis(true);break;
		case 4:
			GraycardBlackHot_dis(true);break;
		case 5:
			CoolColor_dis(true);break;
		default:break;
	}
}
static void appRecvColorModeDisInit(void)
{
	int i = 0;
	int x =0,y = 0;
	lv_color_int_t tempcolor = 0;
	float doubletemp = 0.0;
	for(i = 0;i< COLOR_NUM;i++)
	{
	   apprecv_wf->color_img[i].data = apprecv_wf->color_img_map[i];
	   apprecv_wf->color_img[i].header.w = COLOR_DIS_X;    /*Image width in pixel count*/
	   apprecv_wf->color_img[i].header.h = COLOR_DIS_Y;    /*Image height in pixel count*/
	   apprecv_wf->color_img[i].header.always_zero = 0;
	   apprecv_wf->color_img[i].data_size = COLOR_DIS_X * COLOR_DIS_Y * LV_COLOR_SIZE / 8;
	   apprecv_wf->color_img[i].header.cf = LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED;

	   apprecv_wf->color_wf_obj[i] = lv_img_create(apprecv_bsc->newMsgWinObj,NULL);
	   lv_obj_set_size(apprecv_wf->color_wf_obj[i],COLOR_DIS_X,COLOR_DIS_Y);
	   app_recvToningColorRefreshDis(i);
	   for(y = 0;y<COLOR_DIS_Y;y++)
	   {
		   for(x = 0; x<COLOR_DIS_X; x++)
		   {
			   doubletemp = (float)x/COLOR_DIS_X;
			   tempcolor = *(apprecv_wf->colordis + (uint32_t)((doubletemp) * (apprecv_wf->color_dislen - 1)+0.5));
//			   printf_str("c : %d-> %x\n", x, tempcolor);
			   WaterfallColor24ToRGB((apprecv_wf->color_img_map[i] + (x * 4) + (y) * (COLOR_DIS_X) * 4),tempcolor);
		   }
	   }
	   lv_img_set_src(apprecv_wf->color_wf_obj[i],&apprecv_wf->color_img[i]);
	   lv_obj_set_pos(apprecv_wf->color_wf_obj[i],150,20 + 40*i);
	}
}

static void app_recvToningColorRefresh(void)
{
	recvReturnButtonColor();
	pthread_mutex_lock(&getwf_lock);
	switch(apprecvSaveValue[apprecv_base_chan].default_color)
	{
		case 0://1:1
			multicolor_defualt_dis(false);recvMainMenu.button1->background_color_index = 4;break;
		case 1:
			multicolor_w_dis(false);recvMainMenu.button2->background_color_index = 4;break;
		case 2:
			MonochromecardInit_dis(false);recvMainMenu.button3->background_color_index = 4;break;
		case 3:
			GraycardwhiteHot_dis(false);recvMainMenu.button4->background_color_index = 4;break;
		case 4:
			GraycardBlackHot_dis(false);break;
		case 5:
			CoolColor_dis(false);break;
		default:break;
	}
	pthread_mutex_unlock(&getwf_lock);
}
static int recvWFMenuToningAdd(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->notselMsgWinstyle);
	if(apprecvSaveValue[apprecv_base_chan].default_color < 5)
	{
		apprecvSaveValue[apprecv_base_chan].default_color++;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].default_color=0;
	}
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->selMsgWinstyle);
	app_recvToningColorRefresh();
	return 0;
}
static int recvWFMenuToningSub(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->notselMsgWinstyle);
	if(apprecvSaveValue[apprecv_base_chan].default_color > 0)
	{
		apprecvSaveValue[apprecv_base_chan].default_color--;
	}
	else
	{
		apprecvSaveValue[apprecv_base_chan].default_color=5;
	}
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->selMsgWinstyle);
	app_recvToningColorRefresh();
	return 0;
}

static int recvWFMenuToningExit(void * param)
{
	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		lv_obj_del(apprecv_bsc->newMsgWinObj);
		apprecv_bsc->newMsgWinObj = NULL;
		appRecv_win_mode_now_dis = 0;
	}
	recvWfMenu(param);
	return 0;
}
static int recvtoningDefault(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].default_color = 0;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->selMsgWinstyle);
	app_recvToningColorRefresh();
	return 0;
}
static int recvtoningDefault_w(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].default_color = 1;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->selMsgWinstyle);
	app_recvToningColorRefresh();
	return 0;
}
static int recvtoningMono(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].default_color = 2;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->selMsgWinstyle);
	app_recvToningColorRefresh();
	return 0;
}
static int recvtoningwhite(void * param)
{
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->notselMsgWinstyle);
	apprecvSaveValue[apprecv_base_chan].default_color = 3;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->selMsgWinstyle);
	app_recvToningColorRefresh();
	return 0;
}
void recvWfInitDis(void)
{
	apprecv_bsc->newMsgWinObj = lv_obj_create(recv_init_str->app_recv_father_obj,NULL);
	lv_obj_set_style(apprecv_bsc->newMsgWinObj,&apprecv_bsc->newMsgWinstyle);
	lv_obj_set_size(apprecv_bsc->newMsgWinObj ,380, 260);
//	lv_obj_set_pos(apprecv_bsc->newMsgWinObj,210,80);
	lv_obj_align(apprecv_bsc->newMsgWinObj,recv_init_str->app_recv_father_obj,LV_ALIGN_CENTER,4,0);

	appRecv_win_mode_now_dis = 4;
	int i = 0;
	for(i = 0; i < 6; i ++)
	{
		apprecv_bsc->butMsgWinObj[i] = lv_obj_create(apprecv_bsc->newMsgWinObj,NULL);
		lv_obj_set_size(apprecv_bsc->butMsgWinObj[i] ,120, 30);
		lv_obj_set_pos(apprecv_bsc->butMsgWinObj[i],20,10 + 40*i);
		lv_obj_set_style(apprecv_bsc->butMsgWinObj[i],&apprecv_bsc->notselMsgWinstyle);
		apprecv_bsc->labMsgWinObj[i] = lv_label_create(apprecv_bsc->butMsgWinObj[i],NULL);
	}
	if(apprecvSaveValue[apprecv_base_chan].default_color > 5) apprecvSaveValue[apprecv_base_chan].default_color = 0;
	lv_obj_set_style(apprecv_bsc->butMsgWinObj[apprecvSaveValue[apprecv_base_chan].default_color],&apprecv_bsc->selMsgWinstyle);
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
	appRecvColorModeDisInit();
}
//Mono
static int recvWFMenuToning(void * param)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvWFMenuToningExit);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_white_hot[str_recv.en_lan][APP_RECEIVER_NAME],recvtoningwhite);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_default[str_recv.en_lan][APP_RECEIVER_NAME],recvtoningDefault);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_default_w[str_recv.en_lan][APP_RECEIVER_NAME],recvtoningDefault_w);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_monochrome[str_recv.en_lan][APP_RECEIVER_NAME],recvtoningMono);

	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			recvWFMenuToningAdd,recvWFMenuToningAdd,recvWFMenuToningAdd,recvWFMenuToningAdd);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			recvWFMenuToningSub,recvWFMenuToningSub,recvWFMenuToningSub,recvWFMenuToningSub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,recvWFMenuToningExit);

	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,recvWFMenuToningSub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,  recvWFMenuToningAdd);


	if(apprecv_bsc->newMsgWinObj != NULL)
	{
		lv_obj_del(apprecv_bsc->newMsgWinObj);
		apprecv_bsc->newMsgWinObj = NULL;
		appRecv_win_mode_now_dis = 0;
	}
	recvWfInitDis();
	app_recvToningColorRefresh();
	return 0;
}
/*********************************
 *
 *
 ***********************************/

static void recvWfMecuButColorRfresh(void)
{
	recvReturnButtonColor();
	if(recv_init_str->wfScaleMore == 0)
	{
		if(apprecvSaveValue[apprecv_base_chan].wf_div == 0.5)
		{
			recvMainMenu.button1->background_color_index = 4;
		}
		else if(apprecvSaveValue[apprecv_base_chan].wf_div == 1)
		{
			recvMainMenu.button2->background_color_index = 4;
		}
		else if(apprecvSaveValue[apprecv_base_chan].wf_div == 2)
		{
			recvMainMenu.button3->background_color_index = 4;
		}
	}
	else if(recv_init_str->wfScaleMore == 1)
	{
		if(apprecvSaveValue[apprecv_base_chan].wf_div == 5)
		{
			recvMainMenu.button1->background_color_index = 4;
		}
		else if(apprecvSaveValue[apprecv_base_chan].wf_div == 10)
		{
			recvMainMenu.button2->background_color_index = 4;
		}
		else if(apprecvSaveValue[apprecv_base_chan].wf_div == 20)
		{
			recvMainMenu.button3->background_color_index = 4;
		}
	}
}
static int recvWfMecuScale05(void * param)
{
	pthread_mutex_lock(&getwf_lock);
	apprecvSaveValue[apprecv_base_chan].wf_div = 0.5;//1s
	recvWfMecuButColorRfresh();
	pthread_mutex_unlock(&getwf_lock);
	recv_wf_init_scale(false,apprecvSaveValue[apprecv_base_chan].wf_div,apprecv_wf->div_color);
	return 0;
}
static int recvWfMecuScale1(void * param)
{
	pthread_mutex_lock(&getwf_lock);
	apprecvSaveValue[apprecv_base_chan].wf_div = 1;//1s
	recvWfMecuButColorRfresh();
	pthread_mutex_unlock(&getwf_lock);
	recv_wf_init_scale(false,apprecvSaveValue[apprecv_base_chan].wf_div,apprecv_wf->div_color);
	return 0;
}
static int recvWfMecuScale2(void * param)
{
	pthread_mutex_lock(&getwf_lock);
	apprecvSaveValue[apprecv_base_chan].wf_div = 2;//1s
	recvWfMecuButColorRfresh();
	pthread_mutex_unlock(&getwf_lock);
	recv_wf_init_scale(false,apprecvSaveValue[apprecv_base_chan].wf_div,apprecv_wf->div_color);
	return 0;
}

static int recvWfMecuScale5(void * param)
{
	pthread_mutex_lock(&getwf_lock);
	apprecvSaveValue[apprecv_base_chan].wf_div = 5;//1s
	recvWfMecuButColorRfresh();
	pthread_mutex_unlock(&getwf_lock);
	recv_wf_init_scale(false,apprecvSaveValue[apprecv_base_chan].wf_div,apprecv_wf->div_color);
	return 0;
}

static int recvWfMecuScale10(void * param)
{
	pthread_mutex_lock(&getwf_lock);
	apprecvSaveValue[apprecv_base_chan].wf_div = 10;//1s
	recvWfMecuButColorRfresh();
	pthread_mutex_unlock(&getwf_lock);
	recv_wf_init_scale(false,apprecvSaveValue[apprecv_base_chan].wf_div,apprecv_wf->div_color);
	return 0;
}

static int recvWfMecuScale20(void * param)
{
	pthread_mutex_lock(&getwf_lock);
	apprecvSaveValue[apprecv_base_chan].wf_div = 20;//1s
	recvWfMecuButColorRfresh();
	pthread_mutex_unlock(&getwf_lock);
	recv_wf_init_scale(false,apprecvSaveValue[apprecv_base_chan].wf_div,apprecv_wf->div_color);
	return 0;
}

static int recvWFMenuScale(void * param);
static int recvWFMenuScale1(void * param);

static int recvWfScale_more(void *param)
{
	recv_init_str->wfScaleMore++;
	if(recv_init_str->wfScaleMore == 2)
	{
		recv_init_str->wfScaleMore = 0;
	}
	switch(recv_init_str->wfScaleMore)
	{
		case 0:recvWFMenuScale(param);break;
		case 1:recvWFMenuScale1(param);break;
		default:break;
	}
	recvWfMecuButColorRfresh();
	return 0;
}
static int recvWFMenuScale(void * param)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMenu);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_05sec[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMecuScale05);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_1sec[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMecuScale1);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_2sec[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMecuScale2);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_4sec[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMecuScale4);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore12[str_recv.en_lan][APP_RECEIVER_NAME],recvWfScale_more);
	recvWfMecuButColorRfresh();
	return 0;
}
static int recvWFMenuScale1(void * param)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMenu);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_5sec[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMecuScale5);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_10sec[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMecuScale10);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_20sec[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMecuScale20);
//	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_4sec[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMecuScale4);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore22[str_recv.en_lan][APP_RECEIVER_NAME],recvWfScale_more);
	recvWfMecuButColorRfresh();
	return 0;
}
static int recvWfMenu_Exit(void * param)
{
	recv_init_str->mainMenuMore = 0;
	recv_init_str->wfScaleMore = 0;
//	recvMenuMore2();
	recvHighMenu(NULL);
	return 0;
}
int  recvWfMenu(void * param)
{
	recvInitButton();
	recvReturnButtonColor();
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvWfMenu_Exit);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_Toning[str_recv.en_lan][APP_RECEIVER_NAME],recvWFMenuToning);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_wfScale[str_recv.en_lan][APP_RECEIVER_NAME],recvWFMenuScale);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_graphMode[str_recv.en_lan][APP_RECEIVER_NAME],recvChange_dis);
//	recvModifybutton(&recvMainMenuVFO.key3,"--",NULL);
	recvModifybutton(&recvMainMenuVFO.key4,"--",NULL);
	return 0;
}
void recvLeaveReturnWFToning(void)
{
	recvWFMenuToning(NULL);
}
