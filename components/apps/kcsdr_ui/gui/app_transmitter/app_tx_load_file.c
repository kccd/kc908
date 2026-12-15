#include "app_tx_basic.h"
#include "app_tx_common.h"

#include "dirent.h"
#include "../app_config/app_cfg_dcmt_basic.h"
#include <sys/stat.h>
#include <time.h>
//recv peak


#define MAX_LIST_NUM 1000

lv_obj_t * tx_loadfile_bck_obj = NULL;

static lv_obj_t * list_page_obj = NULL;
static lv_obj_t * list_page_bck_obj = NULL;
static lv_obj_t * list_page_cnt_obj = NULL;
static lv_obj_t * listNumBck_obj[MAX_LIST_NUM];
static lv_obj_t * listNum_index_obj[MAX_LIST_NUM];

static lv_obj_t * list_cntName[MAX_LIST_NUM];
static lv_obj_t * list_cntTime[MAX_LIST_NUM];


static char loadfile_nameBuf[500][200];//存储排序后的文件及文件名称
static char loadfile_nameBuf_Time[500][200];//存储排序后的文件及文件时间
static char now_path[200];

static int loadfile_loadNum = 0;

static void tx_loadFileOpenFile_init(void);
static void tx_loadfile_refresh_oth(uint16_t it ,char * buf_index,uint16_t real_num);
static int appTx_loadfile_But(void * param);
//extern void appRecvPeakListLoad_backBut(void);
static void appTx_loadfileRestore(void);
static int appTx_loadfile_index = 0;

static lv_style_t listbck_style;
static lv_style_t selnow_style;
static lv_style_t selnot_style;
static lv_style_t pageBG_style;
static lv_style_t ch_pageTop_style;


void tx_load_file_init(lv_obj_t * farther_obj)
{

	//创建风格,文本背景,深青色
	lv_style_copy(&listbck_style, &lv_style_pretty);
	listbck_style.body.grad_color = LV_COLOR_WHITE;
	listbck_style.body.radius = 0;

	//创建风格,文本背景,淡青色
	lv_style_copy(&selnow_style, &lv_style_plain);
	selnow_style.text.color = LV_COLOR_BLACK;
	selnow_style.body.grad_color = LV_COLOR_MAKE(0x48, 0xD1, 0xCC);
	selnow_style.body.main_color = LV_COLOR_MAKE(0x48, 0xD1, 0xCC);
	//创建风格,背景,灰色
	lv_style_copy(&selnot_style, &lv_style_plain);
	selnot_style.text.color = LV_COLOR_BLACK;
	selnot_style.body.grad_color = LV_COLOR_MAKE(0xF8, 0xF8, 0xF8);
	selnot_style.body.main_color = LV_COLOR_MAKE(0xF8, 0xF8, 0xF8);


	lv_style_copy(&pageBG_style, &lv_style_btn_pr);//设置页面未显示区域的风格
	pageBG_style.text.color = LV_COLOR_WHITE;
	pageBG_style.body.main_color = LV_COLOR_MAKE(0x10, 0x4E, 0x8B);
	pageBG_style.body.grad_color = LV_COLOR_MAKE(0x10, 0x4E, 0x8B);
	pageBG_style.text.letter_space = 2;
	pageBG_style.text.line_space = 1;
	pageBG_style.line.width = 1;
	pageBG_style.body.empty = false;
	pageBG_style.body.border.width = 0;
	pageBG_style.body.padding.hor = 0;
	pageBG_style.body.padding.ver = 0;
	pageBG_style.body.radius = 0;
	pageBG_style.body.border.part = LV_BORDER_BOTTOM;

	lv_style_copy(&ch_pageTop_style, &lv_style_pretty);
	ch_pageTop_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	ch_pageTop_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	ch_pageTop_style.text.letter_space = 2;
	ch_pageTop_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	ch_pageTop_style.body.border.width = 0;
	ch_pageTop_style.body.padding.hor = 0;
	ch_pageTop_style.body.padding.ver = 0;
	ch_pageTop_style.body.radius = 0;


	if(tx_loadfile_bck_obj != NULL)lv_obj_del(tx_loadfile_bck_obj);
	tx_loadfile_bck_obj = lv_obj_create(farther_obj, NULL);
	lv_obj_set_size(tx_loadfile_bck_obj, 780, 374);
	lv_obj_set_pos(tx_loadfile_bck_obj,10,37);
	lv_obj_set_style(tx_loadfile_bck_obj, &listbck_style);

	list_page_obj = lv_page_create(tx_loadfile_bck_obj, NULL);

	lv_obj_set_size(list_page_obj, 774, 341);
	lv_page_set_sb_mode(list_page_obj, LV_SB_MODE_HIDE);
	lv_page_set_style(list_page_obj, LV_PAGE_STYLE_BG, &pageBG_style);
	lv_page_set_style(list_page_obj, LV_PAGE_STYLE_SCRL, &pageBG_style);
	lv_obj_set_pos(list_page_obj, 3,30);

	//创建列表背景头
	list_page_bck_obj = lv_obj_create(tx_loadfile_bck_obj, NULL);
	lv_obj_set_size(list_page_bck_obj, 774, 27);
	lv_obj_set_pos(list_page_bck_obj,3,3);
	lv_obj_set_style(list_page_bck_obj, &ch_pageTop_style);

	list_page_cnt_obj= lv_label_create(list_page_bck_obj,NULL);
	lv_label_set_text(list_page_cnt_obj,tx_lg_loadfile_menu_top[str_tx.en_lan][APP_TX_NM]);
	lv_obj_align(list_page_cnt_obj,list_page_bck_obj,LV_ALIGN_IN_LEFT_MID,5,0);

	int i = 0;
	int base_y_pos_add = 31;//对象偏移位置
	char buf_index[20];
	for(i = 0;i<11;i++)
	{
		listNumBck_obj[i] = lv_obj_create(list_page_obj, NULL);

		lv_obj_set_size(listNumBck_obj[i],774,30);

		lv_obj_set_style(listNumBck_obj[i], &selnot_style);
		lv_obj_set_pos(listNumBck_obj[i],0,i * base_y_pos_add);

		listNum_index_obj[i] = lv_label_create(listNumBck_obj[i], NULL);
		lv_obj_set_pos(listNum_index_obj[i],5,5);

		snprintf(buf_index,20,"%d",i);
		lv_label_set_text(listNum_index_obj[i],buf_index);


		list_cntName[i] = lv_label_create(listNumBck_obj[i], NULL);
		lv_obj_set_style(list_cntName[i], &selnot_style);
		list_cntTime[i] = lv_label_create(listNumBck_obj[i], NULL);
		lv_obj_set_style(list_cntTime[i], &selnot_style);

		lv_obj_set_hidden(list_cntName[i],true);
		lv_obj_set_hidden(list_cntTime[i],true);
	}
	tx_loadFileOpenFile_init();
	lv_obj_set_style(listNumBck_obj[0] , &selnow_style);
	appTx_loadfile_But(NULL);
	if(loadfile_loadNum == 0)return;
	appTx_loadfileRestore();
}
static void tx_loadFileOpenFile_init(void)
{
	char file_buf[200];//文件临时
	loadfile_loadNum = 0;
	itf_get_now_dcmt_path(&now_dcmt_str);
	snprintf(now_path,200,"%sIQ_record",now_dcmt_str.now_path);//./gui/app_config/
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
		    	if(strcmp(ext,"wav") == 0)
		    	{

		    		snprintf(loadfile_nameBuf[loadfile_loadNum],200,"%s.wav",now_dir->d_name);
		    		snprintf(file_buf,200,"%s/%s",now_path,loadfile_nameBuf[loadfile_loadNum]);
		    		lstat(file_buf,&sb_property);//获取文件属性
//		    		struct tm *str_tm = localtime(&sb_property.st_atime);//获取文件最后修改的时间
		    		localtime_r(&sb_property.st_mtime, &str_tm);
					snprintf(loadfile_nameBuf_Time[loadfile_loadNum],200,"%4d.%02d.%02d %02d:%02d:%02d",(str_tm.tm_year+1900),(str_tm.tm_mon+1),
							str_tm.tm_mday,str_tm.tm_hour,str_tm.tm_min,str_tm.tm_sec);//将大小,时间一起打印出来
					loadfile_loadNum++;
		    	}
		    }
		}
	}
	close_open:
	closedir(opendir_ptr);//关闭文件
}

static void tx_loadfile_refresh_oth(uint16_t it ,char * buf_index,uint16_t real_num)
{
	int i = 0;
	int base = real_num - 6;
	for(i = 0; i < 11;i++)
	{
		if((it >= 5) && (it < base))
		{
			snprintf(buf_index,20,"%d",it - 5 + i);
			lv_label_set_text(listNum_index_obj[i],buf_index);

			lv_obj_set_style(listNumBck_obj[i] , &selnot_style);
			lv_obj_set_style(listNumBck_obj[5] , &selnow_style);

			lv_obj_set_hidden(list_cntName[i],false);
			lv_obj_set_hidden(list_cntTime[i],false);


			if((loadfile_loadNum > 0) && (i +1) <= loadfile_loadNum)
			{
//				snprintf(buf_index,20,"%s",loadfile_nameBuf[it - 5 + i]);
				lv_label_set_text(list_cntName[i],loadfile_nameBuf[it - 5 + i]);
				lv_obj_align(list_cntName[i],listNumBck_obj[i],LV_ALIGN_IN_LEFT_MID,75,0);

				lv_label_set_text(list_cntTime[i],loadfile_nameBuf_Time[it - 5 + i]);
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

			lv_obj_set_style(listNumBck_obj[i] , &selnot_style);
			lv_obj_set_style(listNumBck_obj[it] , &selnow_style);

			lv_obj_set_hidden(list_cntName[i],false);
			lv_obj_set_hidden(list_cntTime[i],false);


			if((loadfile_loadNum > 0) && (i +1) <= loadfile_loadNum)
			{
//				snprintf(buf_index,20,"%s",loadfile_nameBuf[i]);
				lv_label_set_text(list_cntName[i],loadfile_nameBuf[i]);
				lv_obj_align(list_cntName[i],listNumBck_obj[i],LV_ALIGN_IN_LEFT_MID,75,0);

				lv_label_set_text(list_cntTime[i],loadfile_nameBuf_Time[i]);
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

			lv_obj_set_style(listNumBck_obj[i] , &selnot_style);
			lv_obj_set_style(listNumBck_obj[it - base + 5] , &selnow_style);

			lv_obj_set_hidden(list_cntName[i],false);
			lv_obj_set_hidden(list_cntTime[i],false);


			if((loadfile_loadNum > 0) && (i +1) <= loadfile_loadNum)
			{
//				snprintf(buf_index,20,"%s",loadfile_nameBuf[base - 5 + i]);
				lv_label_set_text(list_cntName[i],loadfile_nameBuf[base - 5 + i]);
				lv_obj_align(list_cntName[i],listNumBck_obj[i],LV_ALIGN_IN_LEFT_MID,75,0);

				lv_label_set_text(list_cntTime[i],loadfile_nameBuf_Time[base - 5 + i]);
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

static int appTx_loadfileBack(void * param)
{
	if(tx_loadfile_bck_obj != NULL)lv_obj_del(tx_loadfile_bck_obj);
	tx_loadfile_bck_obj = NULL;
//	appRecvPeakListLoad_backBut();
	return 0;
}
#include "../common/statusBar.h"
bool tx_loadfile_to_table(const char *filename)
{
	//	char f_buff[255];
	//	FILE * file = NULL;
	int i=0;
	dcmt_mag SD_tx_loadfile_path;
	itf_get_now_dcmt_path(&SD_tx_loadfile_path);
	strcat(SD_tx_loadfile_path.now_path,"IQ_record/");
	char *file_path = SD_tx_loadfile_path.now_path;
	char file_path_name[strlen(file_path) + 100];
	snprintf(file_path_name,sizeof(file_path_name),"%s%s", file_path, filename);
	char status_str[1000];
	itf_tx_load_wav_file(file_path_name,status_str,false);
	if(i == 0)return false;
	return true;
}

static int appTx_loadfileApply(void * param)
{
//	printf_str("buf num->%d; name->%s;\n",appTx_loadfile_index,loadfile_nameBuf[appTx_loadfile_index]);
	if(loadfile_loadNum == 0)return 0;
	if(tx_loadfile_to_table(loadfile_nameBuf[appTx_loadfile_index]) == true)
	{
		appTx_loadfileBack(param);
//		recvPeakList_refresh();
//		recvPeaklist_load_refreshCenterPort();
//		recvSetCenterRefresh_onlyPeaklistUse();
	}
	return 0;
}
static int appTx_loadfile_add(void * param)
{
	if(loadfile_loadNum == 0)return 0;
	if(appTx_loadfile_index < loadfile_loadNum - 1)
	{
		appTx_loadfile_index = appTx_loadfile_index + 1;
	}
	else
	{
		appTx_loadfile_index = 0;
	}
	char buf_index[200];
	tx_loadfile_refresh_oth(appTx_loadfile_index,buf_index,MAX_LIST_NUM);
	return 0;
}
static int appTx_loadfile_sub(void * param)
{
	if(loadfile_loadNum == 0)return 0;
	if(appTx_loadfile_index > 0)
	{
		appTx_loadfile_index = appTx_loadfile_index - 1;
	}
	else
	{
		appTx_loadfile_index = loadfile_loadNum - 1;
	}
	char buf_index[200];
	tx_loadfile_refresh_oth(appTx_loadfile_index,buf_index,MAX_LIST_NUM);
	return 0;
}
static void appTx_loadfileRestore(void)
{
//	printf_str("appTx_loadfile_index = %d\n",appTx_loadfile_index);
	if(appTx_loadfile_index >= loadfile_loadNum)
		appTx_loadfile_index = loadfile_loadNum -1;
	char buf_index[200];
	tx_loadfile_refresh_oth(appTx_loadfile_index,buf_index,MAX_LIST_NUM);
}
static int appTx_loadfile_But(void * param)
{
	txModifybutton(&Str_txMainMenuVFO.key5,tx_lg_back[str_tx.en_lan][APP_TX_NM],appTx_loadfileBack);
	txModifybutton(&Str_txMainMenuVFO.key1,tx_lg_apply[str_tx.en_lan][APP_TX_NM],appTx_loadfileApply);
	txModifybutton(&Str_txMainMenuVFO.key2,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key3,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);
	txModifybutton(&Str_txMainMenuVFO.key4,tx_lg_NULL[str_tx.en_lan][APP_TX_NM],NULL);

	tx_BindMenuOnlyAddSub(&txDgtBtn.Add,KEY_NOR_ADD_DOWN,appTx_loadfile_add);
	tx_BindMenuOnlyAddSub(&txDgtBtn.Sub,KEY_NOR_SUB_DOWN,appTx_loadfile_sub);
	tx_BindMenuOnly(&txDgtBtn.Add_up,KEY_ENCODER_UP_FORWARD,appTx_loadfile_sub);
	tx_BindMenuOnly(&txDgtBtn.Sub_up,KEY_ENCODER_UP_BACKWARD,appTx_loadfile_add);
	tx_BindMenuOnly(&txDgtBtn.Enter,KEY_NOR_ENTER_DOWN,appTx_loadfileApply);
	return 0;
}
