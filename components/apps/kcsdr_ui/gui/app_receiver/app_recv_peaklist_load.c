#include"app_recv_vfo.h"
//#include "../common/statusBar.h"
#include "dirent.h"
#include "../app_config/app_cfg_dcmt_basic.h"
#include <sys/stat.h>
#include <time.h>
#define MAX_LIST_NUM 1000
lv_obj_t * recv_peaklist_bck_obj = NULL;
static lv_obj_t * list_page_obj = NULL;
static lv_obj_t * list_page_bck_obj = NULL;
static lv_obj_t * list_page_cnt_obj = NULL;
static lv_obj_t * listNumBck_obj[MAX_LIST_NUM];
static lv_obj_t * listNum_index_obj[MAX_LIST_NUM];

static lv_obj_t * list_cntName[MAX_LIST_NUM];
static lv_obj_t * list_cntTime[MAX_LIST_NUM];

static char peaklist_nameBuf[500][200];//存储排序后的文件及文件名称
static char peaklist_nameBuf_Time[500][200];//存储排序后的文件及文件时间
static char now_path[200];

static int peaklist_loadNum = 0;

static void recvPeakListOpenFile_init(void);
static void recvPeakListLoad_refresh_oth(uint16_t it ,char * buf_index,uint16_t real_num);
static int appRecvPeakListLoadBut(void * param);
extern void appRecvPeakListLoad_backBut(void);
static void appRecvPeakListRestore(void);
static int appRecvPeakListLoad_index = 0;
void recv_peaklist_load_init(lv_obj_t * farther_obj)
{
	if(recv_peaklist_bck_obj != NULL)lv_obj_del(recv_peaklist_bck_obj);
	recv_peaklist_bck_obj = lv_obj_create(farther_obj, NULL);
	lv_obj_set_size(recv_peaklist_bck_obj, 780, 374);
	lv_obj_set_pos(recv_peaklist_bck_obj,10,37);
	lv_obj_set_style(recv_peaklist_bck_obj, &apprecv_ch->listbck_style);

	list_page_obj = lv_page_create(recv_peaklist_bck_obj, NULL);

	lv_obj_set_size(list_page_obj, 774, 341);
	lv_page_set_sb_mode(list_page_obj, LV_SB_MODE_HIDE);
	lv_page_set_style(list_page_obj, LV_PAGE_STYLE_BG, &apprecv_ch->pageBG_style);
	lv_page_set_style(list_page_obj, LV_PAGE_STYLE_SCRL, &apprecv_ch->pageSCRL_style);
	lv_obj_set_pos(list_page_obj, 3,30);

	//创建列表背景头
	list_page_bck_obj = lv_obj_create(recv_peaklist_bck_obj, NULL);
	lv_obj_set_size(list_page_bck_obj, 774, 27);
	lv_obj_set_pos(list_page_bck_obj,3,3);
	lv_obj_set_style(list_page_bck_obj, &apprecv_ch->ch_pageTop_style);

	list_page_cnt_obj= lv_label_create(list_page_bck_obj,NULL);
	lv_label_set_text(list_page_cnt_obj,cp_recv_memory_page_top_peakList_load[str_recv.en_lan][APP_CONFIG_NAME]);
	lv_obj_align(list_page_cnt_obj,list_page_bck_obj,LV_ALIGN_IN_LEFT_MID,5,0);

	int i = 0;
	int base_y_pos_add = 31;//对象偏移位置
	char buf_index[20];
	for(i = 0;i<11;i++)
	{
		listNumBck_obj[i] = lv_obj_create(list_page_obj, NULL);

		lv_obj_set_size(listNumBck_obj[i],774,30);

		lv_obj_set_style(listNumBck_obj[i], &apprecv_ch->selnot_style);
		lv_obj_set_pos(listNumBck_obj[i],0,i * base_y_pos_add);

		listNum_index_obj[i] = lv_label_create(listNumBck_obj[i], NULL);
		lv_obj_set_pos(listNum_index_obj[i],5,5);

		snprintf(buf_index,20,"%d",i);
		lv_label_set_text(listNum_index_obj[i],buf_index);


		list_cntName[i] = lv_label_create(listNumBck_obj[i], NULL);
		lv_obj_set_style(list_cntName[i], &apprecv_ch->selnot_style);
		list_cntTime[i] = lv_label_create(listNumBck_obj[i], NULL);
		lv_obj_set_style(list_cntTime[i], &apprecv_ch->selnot_style);

		lv_obj_set_hidden(list_cntName[i],true);
		lv_obj_set_hidden(list_cntTime[i],true);
	}
	recvPeakListOpenFile_init();
//	recvPeakListLoad_refresh_oth(0,buf_index,MAX_LIST_NUM);
	lv_obj_set_style(listNumBck_obj[0] , &apprecv_ch->selnow_style);
	appRecvPeakListLoadBut(NULL);
	if(peaklist_loadNum == 0)return;
	appRecvPeakListRestore();
}

static void recvPeakListOpenFile_init(void)
{
	char file_buf[200];//文件临时
	peaklist_loadNum = 0;
	itf_get_now_dcmt_path(&now_dcmt_str);
	snprintf(now_path,200,"%sSPECTRUM",now_dcmt_str.now_path);//./gui/app_config/
	struct dirent * now_dir;//当前dir
	struct stat sb_property;//属性结构体
	DIR *opendir_ptr = opendir(now_path);//打开文件
	if(opendir_ptr == NULL) {
		goto close_open;
	}
	//	buf_file_name_temp
	while((now_dir = readdir(opendir_ptr)) != NULL)//读取文件夹
	{
		printf_str("now_dir->d_name = %s;\n",now_dir->d_name);
		if((strcmp(now_dir->d_name,"..") == 0) || (strcmp(now_dir->d_name,".") == 0))
		{

		}
		else if(now_dir->d_type != FILE_TYPE_FOLDER)
		{
			char *ext=strrchr(now_dir->d_name,'.');
		    if (ext)
			{
				*ext='\0';
				ext++;
			}
		    if(ext != NULL)
		    {
		    	if(strcmp(ext,"csv") == 0)
		    	{

		    		snprintf(peaklist_nameBuf[peaklist_loadNum],200,"%s.csv",now_dir->d_name);
		    		snprintf(file_buf,200,"%s/%s",now_path,peaklist_nameBuf[peaklist_loadNum]);
		    		lstat(file_buf,&sb_property);//获取文件属性
//		    		struct tm *str_tm = localtime(&sb_property.st_mtime);//获取文件最后修改的时间
		    		localtime_r(&sb_property.st_mtime, &str_tm);
					snprintf(peaklist_nameBuf_Time[peaklist_loadNum],200,"%4d.%02d.%02d %02d:%02d:%02d",(str_tm.tm_year+1900),(str_tm.tm_mon+1),\
							str_tm.tm_mday,str_tm.tm_hour,str_tm.tm_min,str_tm.tm_sec);//将大小,时间一起打印出来
		    		peaklist_loadNum++;
		    	}
		    }
		}
	}
	close_open:
	closedir(opendir_ptr);//关闭文件
}

static void recvPeakListLoad_refresh_oth(uint16_t it ,char * buf_index,uint16_t real_num)
{
	int i = 0;
	int base = real_num - 6;
	for(i = 0; i < 11;i++)
	{
		if((it >= 5) && (it < base))
		{
			snprintf(buf_index,20,"%d",it - 5 + i);
			lv_label_set_text(listNum_index_obj[i],buf_index);

			lv_obj_set_style(listNumBck_obj[i] , &apprecv_ch->selnot_style);
			lv_obj_set_style(listNumBck_obj[5] , &apprecv_ch->selnow_style);

			lv_obj_set_hidden(list_cntName[i],false);
			lv_obj_set_hidden(list_cntTime[i],false);


			if((peaklist_loadNum > 0) && (i +1) <= peaklist_loadNum)
			{
//				snprintf(buf_index,20,"%s",peaklist_nameBuf[it - 5 + i]);
				lv_label_set_text(list_cntName[i],peaklist_nameBuf[it - 5 + i]);
				lv_obj_align(list_cntName[i],listNumBck_obj[i],LV_ALIGN_IN_LEFT_MID,75,0);

				lv_label_set_text(list_cntTime[i],peaklist_nameBuf_Time[it - 5 + i]);
				lv_obj_align(list_cntTime[i],listNumBck_obj[i],LV_ALIGN_IN_RIGHT_MID,-15,0);
			}
			else
			{
				snprintf(buf_index,20,"--.--");
				lv_label_set_text(list_cntName[i],buf_index);
				lv_obj_align(list_cntName[i],listNumBck_obj[i],LV_ALIGN_IN_LEFT_MID,75,0);

				snprintf(buf_index,20,"--");
				lv_label_set_text(list_cntTime[i],buf_index);
				lv_obj_align(list_cntTime[i],listNumBck_obj[i],LV_ALIGN_IN_RIGHT_MID,-15,0);
			}


		}
		else if(it < 5)
		{
			snprintf(buf_index,20,"%d",i);
			lv_label_set_text(listNum_index_obj[i],buf_index);

			lv_obj_set_style(listNumBck_obj[i] , &apprecv_ch->selnot_style);
			lv_obj_set_style(listNumBck_obj[it] , &apprecv_ch->selnow_style);

			lv_obj_set_hidden(list_cntName[i],false);
			lv_obj_set_hidden(list_cntTime[i],false);


			if((peaklist_loadNum > 0) && (i +1) <= peaklist_loadNum)
			{
//				snprintf(buf_index,20,"%s",peaklist_nameBuf[i]);
				lv_label_set_text(list_cntName[i],peaklist_nameBuf[i]);
				lv_obj_align(list_cntName[i],listNumBck_obj[i],LV_ALIGN_IN_LEFT_MID,75,0);

				lv_label_set_text(list_cntTime[i],peaklist_nameBuf_Time[i]);
				lv_obj_align(list_cntTime[i],listNumBck_obj[i],LV_ALIGN_IN_RIGHT_MID,-15,0);
			}
			else
			{
				snprintf(buf_index,20,"--.--");
				lv_label_set_text(list_cntName[i],buf_index);
				lv_obj_align(list_cntName[i],listNumBck_obj[i],LV_ALIGN_IN_LEFT_MID,75,0);

				snprintf(buf_index,20,"--");
				lv_label_set_text(list_cntTime[i],buf_index);
				lv_obj_align(list_cntTime[i],listNumBck_obj[i],LV_ALIGN_IN_RIGHT_MID,-15,0);
			}


		}
		else if(it >= base)
		{
			snprintf(buf_index,20,"%d",base - 5 + i);
			lv_label_set_text(listNum_index_obj[i],buf_index);

			lv_obj_set_style(listNumBck_obj[i] , &apprecv_ch->selnot_style);
			lv_obj_set_style(listNumBck_obj[it - base + 5] , &apprecv_ch->selnow_style);

			lv_obj_set_hidden(list_cntName[i],false);
			lv_obj_set_hidden(list_cntTime[i],false);


			if((peaklist_loadNum > 0) && (i +1) <= peaklist_loadNum)
			{
//				snprintf(buf_index,20,"%s",peaklist_nameBuf[base - 5 + i]);
				lv_label_set_text(list_cntName[i],peaklist_nameBuf[base - 5 + i]);
				lv_obj_align(list_cntName[i],listNumBck_obj[i],LV_ALIGN_IN_LEFT_MID,75,0);

				lv_label_set_text(list_cntTime[i],peaklist_nameBuf_Time[base - 5 + i]);
				lv_obj_align(list_cntTime[i],listNumBck_obj[i],LV_ALIGN_IN_RIGHT_MID,-15,0);
			}
			else
			{
				snprintf(buf_index,20,"--.--");
				lv_label_set_text(list_cntName[i],buf_index);
				lv_obj_align(list_cntName[i],listNumBck_obj[i],LV_ALIGN_IN_LEFT_MID,75,0);

				snprintf(buf_index,20,"--.--");
				lv_label_set_text(list_cntTime[i],buf_index);
				lv_obj_align(list_cntTime[i],listNumBck_obj[i],LV_ALIGN_IN_RIGHT_MID,-15,0);
			}
		}
	}
}

static int appRecvPeakListLoadBack(void * param)
{
	if(recv_peaklist_bck_obj != NULL)lv_obj_del(recv_peaklist_bck_obj);
	recv_peaklist_bck_obj = NULL;
	appRecvPeakListLoad_backBut();
	return 0;
}
#include "../common/statusBar.h"
bool recvpeak_file_load_to_table(const char *filename)
{
//	peak_record20Str peak_list50;		//temp data
	char f_buff[255];
	int i=0;
	FILE * file = NULL;
	dcmt_mag SD_spec_path;
	itf_get_now_dcmt_path(&SD_spec_path);
	strcat(SD_spec_path.now_path,"SPECTRUM/");
	char *file_path = SD_spec_path.now_path;
	char file_path_name[strlen(file_path) + 64 + 14];
	snprintf(file_path_name,sizeof(file_path_name),"%s%s", file_path, filename);
	file = fopen(file_path_name,"r");
//	printf_str("%s\n",file_path_name);
	if(file == NULL)
	{
//		printf_str("Open file failed!\n");
		extern warnStr spec_warn_error;
		extern void statueBar_spec_warn_Set_real(warnStr *pstr_warn, char * txt, int loop_times, int beep_type);
		statueBar_spec_warn_Set_real(&spec_warn_error, cp_recv_failed_to_open_the_file[str_recv.en_lan][APP_RECEIVER_NAME], 2, 1);
		return false;
	}
	float b = 0;
	int64_t freq = 0;
	while(fgets(f_buff,255,file) != NULL)
	{
		if(i != 0)
		{
			extern bool peaklist_string_extract_freqamp(char * buff, int64_t *freq, float *amp, float *PoO);
			if(peaklist_string_extract_freqamp(f_buff, &freq, &apprecv_peaklist[i - 1].lev, &b) == false)
			{
				fclose(file);
				return false;
			}
			apprecv_peaklist[i - 1].center = freq/1e6;
//			printf_str("apprecv_peaklist[i - 1].center = %f\n",apprecv_peaklist[i - 1].center);
			apprecv_peaklist[i-1].port = 2;
		}
//		printf_str("app_i = %d\n",i);
		i++;
	}
//	printf_str("app_i = %d\n",i);
	fclose(file);
	if(i == 0)return false;
	for(i--;i < PEAKLIST_NUM;i++)
	{
		apprecv_peaklist[i - 1].center = 0.0;
		apprecv_peaklist[i - 1].lev = -300.0;
		apprecv_peaklist[i - 1].port = 2;
	}
	return true;
}
extern void recvPeakList_refresh(void);
extern void recvSetCenterRefresh_onlyPeaklistUse(void);
extern void recvPeaklist_load_refreshCenterPort(void);
static int appRecvPeakListLoadApply(void * param)
{
//	printf_str("buf num->%d; name->%s;\n",appRecvPeakListLoad_index,peaklist_nameBuf[appRecvPeakListLoad_index]);
	if(peaklist_loadNum == 0)return 0;
	if(recvpeak_file_load_to_table(peaklist_nameBuf[appRecvPeakListLoad_index]) == true)
	{
		appRecvPeakListLoadBack(param);
		recvPeakList_refresh();
		recvPeaklist_load_refreshCenterPort();
		recvSetCenterRefresh_onlyPeaklistUse();
	}
	return 0;
}
static int appRecvPeakListLoad_add(void * param)
{
	if(peaklist_loadNum == 0)return 0;
	if(appRecvPeakListLoad_index < peaklist_loadNum - 1)
	{
		appRecvPeakListLoad_index = appRecvPeakListLoad_index + 1;
	}
	else
	{
		appRecvPeakListLoad_index = 0;
	}
	char buf_index[200];
	recvPeakListLoad_refresh_oth(appRecvPeakListLoad_index,buf_index,MAX_LIST_NUM);
	return 0;
}
static int app_recvPeakListLoad_sub(void * param)
{
	if(peaklist_loadNum == 0)return 0;
	if(appRecvPeakListLoad_index > 0)
	{
		appRecvPeakListLoad_index = appRecvPeakListLoad_index - 1;
	}
	else
	{
		appRecvPeakListLoad_index = peaklist_loadNum - 1;
	}
	char buf_index[200];
	recvPeakListLoad_refresh_oth(appRecvPeakListLoad_index,buf_index,MAX_LIST_NUM);
	return 0;
}
static void appRecvPeakListRestore(void)
{
//	printf_str("appRecvPeakListLoad_index = %d\n",appRecvPeakListLoad_index);
	if(appRecvPeakListLoad_index >= peaklist_loadNum)
		appRecvPeakListLoad_index = peaklist_loadNum -1;
	char buf_index[200];
	recvPeakListLoad_refresh_oth(appRecvPeakListLoad_index,buf_index,MAX_LIST_NUM);
}
static int appRecvPeakListLoadBut(void * param)
{
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],appRecvPeakListLoadBack);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_MRTOPeakList[str_recv.en_lan][APP_RECEIVER_NAME],appRecvPeakListLoadApply);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);

	recv_menustrinitOnlyChgfun(&recvDgtBtn.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			appRecvPeakListLoad_add,appRecvPeakListLoad_add,appRecvPeakListLoad_add,appRecvPeakListLoad_add);
	recv_menustrinitOnlyChgfun(&recvDgtBtn.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			app_recvPeakListLoad_sub,app_recvPeakListLoad_sub,app_recvPeakListLoad_sub,app_recvPeakListLoad_sub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,app_recvPeakListLoad_sub);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,appRecvPeakListLoad_add);
	recvMenStrInitOnlyChgFun(&recvDgtBtn.Enter,KEY_NOR_ENTER_DOWN,appRecvPeakListLoadApply);
	return 0;
}
