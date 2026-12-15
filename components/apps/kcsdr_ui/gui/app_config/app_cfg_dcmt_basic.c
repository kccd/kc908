#include "app_cfg_dcmt_basic.h"
#include "app_cfg_basic.h"
#include <string.h>

#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include "../common/enter_str.h"
#include "../app_source/src_iq_read/src_iq_rd_extern.h"
#include "../common/wave.h"

#include "app_cfg_dcmt.h"


static int cfg_dcmt_src_iq_rd_addPath(void * param);
dcmt_mag now_dcmt_str;

bool cfg_dcmt_enter_png = false;

static cfg_dcmt_struct *cfg_dcmt = NULL;
static char rename_namestr[200];
static bool rename_flag = false;
static void app_cfg_dcmt_delect_list(void);
static void create_page_bkrd(void);
static void cfg_dcmt_modify_bat(char * now_path);//初始化功能按键;

void cfg_dcmt_create_list(char * now_path,char * relative_path);//cfg_dcmt_list
#include "../common/statusBar.h"
static warnStr warn_dcmt1 =
{
	.str_dis.str_disBase.b_isDis = true,
	.str_dis.str_disBase.i8_loopCount = 1,
	.str_dis.str_disBase.u16_onCount = 20,
	.str_dis.str_disBase.u16_offCount = 10,
};
static void cfg_out_point(char * txt,int time,int beep_type)
{
	strfunc_statusBar.warn_on(&warn_dcmt1, txt);
	itf_beep_sound(beep_type);
//	LV_IMG_DECLARE();
}

extern lv_font_t kcfont24equaldgt;
static void app_cfg_dcmt_style(void)
{

	//创建风格,文本背景,深青色
	lv_style_copy(&cfg_dcmt->app_cfg_txtbkrd_style, &lv_style_plain);
	cfg_dcmt->app_cfg_txtbkrd_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);
	cfg_dcmt->app_cfg_txtbkrd_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	cfg_dcmt->app_cfg_txtbkrd_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	cfg_dcmt->app_cfg_txtbkrd_style.body.shadow.width= 8;
	lv_style_copy(&cfg_dcmt->txtkrd_style, &lv_style_plain);
	cfg_dcmt->txtkrd_style.text.font = &kcfont24equaldgt;

	lv_style_copy(&cfg_dcmt->app_cfg_txtbkrd_style_onlyTopic, &cfg_dcmt->app_cfg_txtbkrd_style);
	cfg_dcmt->app_cfg_txtbkrd_style_onlyTopic.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	//创建风格,文本背景,淡青色
	lv_style_copy(&cfg_dcmt->app_cfg_filebkrd_style, &cfg_dcmt->app_cfg_txtbkrd_style);
	cfg_dcmt->app_cfg_filebkrd_style.body.grad_color = LV_COLOR_MAKE(0xC8, 0xC8, 0xC8);
	cfg_dcmt->app_cfg_filebkrd_style.body.main_color = LV_COLOR_MAKE(0xC8, 0xC8, 0xC8);
	cfg_dcmt->app_cfg_filebkrd_style.text.font = &lv_font_dejavu_20;
	//创建风格,背景,灰色
	lv_style_copy(&cfg_dcmt->app_cfg_background_style, &lv_style_plain);
	cfg_dcmt->app_cfg_background_style.body.grad_color = LV_COLOR_MAKE(0x48, 0xD1, 0xCC);
	cfg_dcmt->app_cfg_background_style.body.main_color = LV_COLOR_MAKE(0x48, 0xD1, 0xCC);

	lv_style_copy(&cfg_dcmt->page_sb_style, &lv_style_btn_ina);
	cfg_dcmt->page_sb_style.body.grad_color = LV_COLOR_MAKE(0x50, 0x50, 0x50);
	cfg_dcmt->page_sb_style.body.main_color = LV_COLOR_MAKE(0x50, 0x50, 0x50);
	cfg_dcmt->page_sb_style.text.letter_space = 2;
	cfg_dcmt->page_sb_style.text.line_space = 1;
	cfg_dcmt->page_sb_style.line.width = 1;
	cfg_dcmt->page_sb_style.body.empty = false;
	cfg_dcmt->page_sb_style.body.border.width = 0;
	cfg_dcmt->page_sb_style.body.padding.hor = 0;
	cfg_dcmt->page_sb_style.body.padding.ver = 0;
	cfg_dcmt->page_sb_style.body.radius = 0;

	lv_style_copy(&cfg_dcmt->page_sg_style, &lv_style_plain);
	cfg_dcmt->page_sg_style.body.grad_color = LV_COLOR_MAKE(0x20, 0x20, 0x20);
	cfg_dcmt->page_sg_style.body.main_color = LV_COLOR_MAKE(0x20, 0x20, 0x20);
	cfg_dcmt->page_sg_style.text.letter_space = 2;
	cfg_dcmt->page_sg_style.text.line_space = 1;
	cfg_dcmt->page_sg_style.line.width = 1;
	cfg_dcmt->page_sg_style.body.empty = false;
	cfg_dcmt->page_sg_style.body.border.width = 0;
	cfg_dcmt->page_sg_style.body.padding.hor = 0;
	cfg_dcmt->page_sg_style.body.padding.ver = 0;
	cfg_dcmt->page_sg_style.body.radius = 0;


	lv_style_copy(&cfg_dcmt->page_scrl_style, &lv_style_plain);
	cfg_dcmt->page_scrl_style.body.grad_color = LV_COLOR_MAKE(0x20, 0x20, 0x20);
	cfg_dcmt->page_scrl_style.body.main_color = LV_COLOR_MAKE(0x20, 0x20, 0x20);


}

int cfg_dcmt_exit(void *param)//退出按键
{
//	printf_str("exit dcmt");
	if(cfg_dcmt_enter_png == true)
	{
		cfg_dcmt_png_exit();
	}
	cfg_flag.sysdcmt_flag = false;
	congifMainMenuVFO();//更新按键
	cfg_DigitalbuttonInit(&configdigitalbutton);
	lv_obj_del(cfg_dcmt->app_cfg_chart_dcmt_top);
	lv_obj_del(cfg_dcmt->dcmt_page_bkrd);
	lv_obj_del(cfg_dcmt->app_cfg_dcmt_topic);
	lv_obj_del(cfg_dcmt->app_cfg_father_obj);
	app_cfg_dcmt_delect_list();
	free(cfg_dcmt);
	cfg_dcmt = NULL;
	return 0;
}
static uint16_t add_num = 0;
static int cfg_dcmt_add(void *param)
{
	if(cfg_dcmt->dcmt_list_head_ptr == cfg_dcmt->dcmt_list_now_ptr)
	{
		add_num = 0;
	}
	else
	{
		if(add_num < 6)//12
		add_num++;
	}
	
	lv_obj_set_style(cfg_dcmt->dcmt_list_now_ptr->obj_background , &cfg_dcmt->app_cfg_filebkrd_style);
	if(cfg_dcmt->dcmt_list_now_ptr != cfg_dcmt->dcmt_list_now_ptr->next)
	{
		cfg_dcmt->now_index[cfg_dcmt->page_index]++;
		cfg_dcmt->dcmt_list_now_ptr = cfg_dcmt->dcmt_list_now_ptr->next;
	}
	else
	{
		cfg_dcmt->now_index[cfg_dcmt->page_index] = 0;
		cfg_dcmt->dcmt_list_now_ptr = cfg_dcmt->dcmt_list_head_ptr;
		add_num = 0;
		lv_obj_set_y(cfg_dcmt->now_page_ext->scrl, 0);
	}
//	printf_str("cfg_dcmt->now_index[cfg_dcmt->page_index = %d] = %d\n",cfg_dcmt->page_index,cfg_dcmt->now_index[cfg_dcmt->page_index]);

	lv_obj_set_style(cfg_dcmt->dcmt_list_now_ptr->obj_background , &cfg_dcmt->app_cfg_background_style);

	cfg_dcmt->now_page_ext = lv_obj_get_ext_attr(cfg_dcmt->dcmt_page_bkrd);
//	lv_coord_t height = lv_page_get_scrl_height(dcmt_page_bkrd);
	lv_coord_t scrlable_y = lv_obj_get_y(cfg_dcmt->now_page_ext->scrl);
	if(add_num > 5)
	lv_obj_set_y(cfg_dcmt->now_page_ext->scrl, scrlable_y-31);
//	printf_str("now_y= %d\n",scrlable_y);
//	printf_str("add 1->is Head 2->is end = %d\n",cfg_dcmt->dcmt_list_now_ptr->ishead_isEnd);
//	printf_str("add_num = %d\n",add_num);
	return 0;
}


static int cfg_dcmt_sub(void *param)//功能减
{

	if(cfg_dcmt->dcmt_list_head_ptr->prev == cfg_dcmt->dcmt_list_now_ptr)
	{
		add_num = 0;
	}
	else
	{
		if(add_num >= 6)//7
		add_num--;
	}

	lv_obj_set_style(cfg_dcmt->dcmt_list_now_ptr->obj_background , &cfg_dcmt->app_cfg_filebkrd_style);

	cfg_dcmt->now_page_ext = lv_obj_get_ext_attr(cfg_dcmt->dcmt_page_bkrd);
	lv_coord_t scrlable_y = lv_obj_get_y(cfg_dcmt->now_page_ext->scrl);
	//	lv_coord_t height = lv_page_get_scrl_height(dcmt_page_bkrd);
	if(cfg_dcmt->dcmt_list_now_ptr != cfg_dcmt->dcmt_list_now_ptr->prev)
	{	
		if(cfg_dcmt->now_index[cfg_dcmt->page_index] > 0)
		cfg_dcmt->now_index[cfg_dcmt->page_index]--;
		cfg_dcmt->dcmt_list_now_ptr = cfg_dcmt->dcmt_list_now_ptr->prev;
	}
	else
	{
		cfg_dcmt->now_index[cfg_dcmt->page_index] = cfg_dcmt->i - 1;
//		printf_str("cfg_dcmt->i = %d\n",cfg_dcmt->i);
		cfg_dcmt->dcmt_list_now_ptr = cfg_dcmt->dcmt_list_end_ptr;
		add_num = 12;

		if(cfg_dcmt->i > 10)
		lv_obj_set_y(cfg_dcmt->now_page_ext->scrl, scrlable_y + (cfg_dcmt->i - 6) *( -31 ));
	}

//	printf_str("cfg_dcmt->now_index[cfg_dcmt->page_index = %d] = %d\n",cfg_dcmt->page_index,cfg_dcmt->now_index[cfg_dcmt->page_index]);
	lv_obj_set_style(cfg_dcmt->dcmt_list_now_ptr->obj_background , &cfg_dcmt->app_cfg_background_style);

	if(add_num < 7)
		lv_obj_set_y(cfg_dcmt->now_page_ext->scrl, scrlable_y+31);

//	printf_str("now_y= %d;\n",scrlable_y);
//	printf_str("sub1->is Head 2->is end = %d\n",cfg_dcmt->dcmt_list_now_ptr->ishead_isEnd);
//	printf_str("add_num = %d\n",add_num);
	return 0;
}

cfg_dcmt_list * cfg_dcmt_MenuAdd(void)
{
	cfg_dcmt_add(NULL);
	return cfg_dcmt->dcmt_list_now_ptr;
}
cfg_dcmt_list * cfg_dcmt_MenuSub(void)
{
	cfg_dcmt_sub(NULL);
	return cfg_dcmt->dcmt_list_now_ptr;
}
cfg_dcmt_list * cfg_dcmtMenuGet(void)
{
	return cfg_dcmt->dcmt_list_now_ptr;
}
static void cfg_dcmt_goto_before_index(int now_index)//回到之前指针指向的地方
{
	if(now_index > 0)
	{
		cfg_dcmt->now_index[cfg_dcmt->page_index] = 0;
		for(int i = 0;i < now_index;i++)
		{
			cfg_dcmt_add(NULL);
		}
	}
}
static int cfg_dcmt_findRename_index(char * Name_all)//寻找当前列表中副否有和目标名称相同的文件，如果有，则返回索引
{
	if(Name_all == NULL)return 0;
	int index = 0;
	cfg_dcmt_list *listptr_temp;
	listptr_temp = cfg_dcmt->dcmt_list_head_ptr;
	while(listptr_temp != listptr_temp->next)
	{
		listptr_temp = listptr_temp->next;
		index++;
		if(strcmp(listptr_temp->file_name,Name_all) == 0)
		{
			break;
		}
//		printf_str("listName===>%s\n",listptr_temp->file_name);
	}
//	if(listptr_temp == listptr_temp->next)
//	{
//		printf_str("dcmt find end===>%s\n",Name_all);
//	}
//	printf_str("dcmt find index = %d\n",index);
	return index;
}
static void cfg_dcmt_refreash(void)
{
	char now_path_str[PATH_SIZE];
	char relative_path_str[PATH_SIZE];

	snprintf(now_path_str,PATH_SIZE,"%s",cfg_dcmt->buf_prev_path);
	snprintf(relative_path_str,PATH_SIZE,"%s",cfg_dcmt->buf_prev_relapath);

	app_cfg_dcmt_delect_list();
	lv_obj_del(cfg_dcmt->dcmt_page_bkrd);
	lv_obj_del(cfg_dcmt->app_cfg_dcmt_topic);
	create_page_bkrd();

	snprintf(cfg_dcmt->buf_rename_path_top,PATH_SIZE,"%s%s",config_cp_lan_dcmt[str_config.en_lan][APP_CONFIG_NAME],relative_path_str);
	lv_label_set_text(cfg_dcmt->app_cfg_chart_dcmt_top_txt, cfg_dcmt->buf_rename_path_top);
//	printf_str("now_path=%s,rela_path=%s\n",now_path_str,relative_path_str);
	cfg_dcmt_create_list(now_path_str,relative_path_str);
}

 static int rename_dir(char*dir,char*new_name,uint8_t type)
 {
	char  file_name[20];
	char path[200];
	memset(path, 0, sizeof(char)*200);
	snprintf(file_name,20,"%s",new_name);
	if(type == 0)//文件夹
	{
		snprintf(path,200,"%s%s/",cfg_dcmt->buf_prev_path,file_name);
		snprintf(rename_namestr,200,"%s",file_name);
	}
	else if(type == 1)//更改文件名
	{
		char *ext=strrchr(cfg_dcmt->dcmt_list_now_ptr->file_name,'.');
	    if (ext)
		 {
		 *ext='\0';
		  ext++;
		 }
	    if(ext == NULL)
	    {
	    	snprintf(path,200,"%s%s",cfg_dcmt->buf_prev_path,file_name);
	    	snprintf(rename_namestr,200,"%s",file_name);
	    }
	    else
	    {
	    	snprintf(path,200,"%s%s.%s",cfg_dcmt->buf_prev_path,file_name,ext);
	    	snprintf(rename_namestr,200,"%s.%s",file_name,ext);
	    }
//		printf_str("path = %s\n",path);
	}
 	return rename(dir,path);
 }
 static char old_name_buf[200];
 static int cfg_set_rename_save(void *param)
  {
	 rename_flag = false;
//	 printf_str("file_type = %d\n",cfg_dcmt->dcmt_list_now_ptr->file_type);
//	 printf_str("file_name = %s\n",cfg_dcmt->dcmt_list_now_ptr->file_name);
//	 printf_str("file_path = %s\n",cfg_dcmt->dcmt_list_now_ptr->file_path);
//	 printf_str("relative_path = %s\n",cfg_dcmt->dcmt_list_now_ptr->relative_path);
//	 printf_str("cfg_dcmt->buf_prev_path = %s\n",cfg_dcmt->buf_prev_path);
	 char  rootBuf[100];

	snprintf(rootBuf,100,"%s/",config_cp_lan_sys_dcmt_root[str_config.en_lan][APP_CONFIG_NAME]);

	 if(cfg_dcmt->dcmt_list_now_ptr->file_type == FILE_TYPE_FOLDER)//判断是否为文件夹.如果为文件夹,则重命名该文件夹
	 	{
	 		if(strcmp(cfg_dcmt->dcmt_list_now_ptr->relative_path,rootBuf)==0)//判断重命名的是不是根目录,如果是根目录,则不允许重命名
	 		{
	 			cfg_out_point(config_cp_lan_sys_dcmt_rename_failed[str_config.en_lan][APP_CONFIG_NAME],40,1);
	 		}
	 		else
	 		{
	 			if(rename_dir(cfg_dcmt->dcmt_list_now_ptr->file_path,cfg_dcmt->txt_save_key,0) == 0)
	 			{
	 				cfg_out_point(config_cp_lan_sys_dcmt_rename_success[str_config.en_lan][APP_CONFIG_NAME],40,1);
	 				rename_flag = true;
	 			}
	 			else
	 			{
	 				cfg_out_point(config_cp_lan_sys_dcmt_rename_failed[str_config.en_lan][APP_CONFIG_NAME],40,1);
	 			}
	 		}
	 	}
	 	else//如果不是文件夹,则直接重命名该文件
	 	{
	 		if(rename_dir(cfg_dcmt->dcmt_list_now_ptr->file_path,cfg_dcmt->txt_save_key,1) == 0)//直接重命名
	 		{
	 			cfg_out_point(config_cp_lan_sys_dcmt_rename_success[str_config.en_lan][APP_CONFIG_NAME],40,1);
	 			rename_flag = true;
	 		}
	 		else
	 		{
	 			cfg_out_point(config_cp_lan_sys_dcmt_rename_failed[str_config.en_lan][APP_CONFIG_NAME],40,1);
	 		}
	 	}

  	return 0;
  }
/*****************************************************user name********************************************************************/

 static void appDcmtRenameExit(void)
 {
	 cfg_DigitalbuttonInit(&configdigitalbutton);
	 cfg_dcmt_refreash();
//	 printf_str("----------------->>%s",old_name_buf);
	 if(rename_flag == true)
	 {
		 cfg_dcmt_goto_before_index(cfg_dcmt_findRename_index(rename_namestr));
		 rename_flag = false;
	 }
	 else
	 {
		 snprintf(rename_namestr,200,"%s",old_name_buf);
		 if((strcmp(rename_namestr,"Root")!=0) && (strcmp(rename_namestr,"根目录")!=0))//判断重命名的是不是根目录,如果是根目录则不跳转
		 cfg_dcmt_goto_before_index(cfg_dcmt_findRename_index(rename_namestr));
	 }
	 if(PubEnterStr != NULL)
	 {
		free(PubEnterStr);
	 	PubEnterStr = NULL;
	 }
 }
 static void appDcmtRenameEnter(uint8_t style)
 {
	if(PubEnterStr->enter_buf[0] != '\0')
	snprintf(cfg_dcmt->txt_save_key,20,"%s",PubEnterStr->enter_buf);
	void * param = NULL;
	cfg_set_rename_save(param);

 }
static int dcmt_reName(void * param)
{
	snprintf(old_name_buf,200,"%s",cfg_dcmt->dcmt_list_now_ptr->file_name);
	char name[20];
	snprintf(name,20,"%s", config_cp_lan_sys_dcmt_rename[str_config.en_lan][APP_CONFIG_NAME]);
	if(PubEnterStr == NULL)
	PubEnterStr = (PubEnterStr_t*)malloc(sizeof(PubEnterStr_t));
	memset(PubEnterStr, 0, sizeof(PubEnterStr_t));
	PubEnterStr->name = name;
	PubEnterStr->y_pos = 290;
	PubEnterStr->str_len = 18;
	PubEnterStr->exit_refresh_button = appDcmtRenameExit;
	PubEnterStr->set_value_fun = appDcmtRenameEnter;
	PubEnterStr->now_father_obj = cfg_dcmt->app_cfg_father_obj;
	PubEnterStr->Str_pubMainMenuVFO = &Str_configMainMenuVFO;
	PubEnterStr->pubdgtbtn = &configdigitalbutton;
	PubEnterStr->pubMainMenu =&configmainmenu;
	pubEnterStr_init(param);
	return 0;
}
/*
 *
 *
 */
static int cfg_dcmt_playWavCheck(void * param);
static int cfg_dcmt_enter(void *param)//进入键,
{
	if(itf_sdCard_status() == 0)
	{
		return 0;
	}

	if(cfg_dcmt->dcmt_list_now_ptr->file_type == FILE_TYPE_FOLDER)//判断是否为文件夹
	{
		char now_path_str[PATH_SIZE];
		char relative_path_str[PATH_SIZE];
		snprintf(now_path_str,PATH_SIZE,"%s",cfg_dcmt->dcmt_list_now_ptr->file_path);
		snprintf(relative_path_str,PATH_SIZE,"%s",cfg_dcmt->dcmt_list_now_ptr->relative_path);
		app_cfg_dcmt_delect_list();
		lv_obj_del(cfg_dcmt->dcmt_page_bkrd);
		lv_obj_del(cfg_dcmt->app_cfg_dcmt_topic);
		create_page_bkrd();
		snprintf(cfg_dcmt->buf_rename_path_top,PATH_SIZE,"%s%s",config_cp_lan_dcmt[str_config.en_lan][APP_CONFIG_NAME],relative_path_str);
		lv_label_set_text(cfg_dcmt->app_cfg_chart_dcmt_top_txt, cfg_dcmt->buf_rename_path_top);
		cfg_dcmt_create_list(now_path_str,relative_path_str);
		cfg_dcmt->page_index++;
		cfg_dcmt->now_index[cfg_dcmt->page_index] = 0;
//		printf_str("cfg_dcmt->now_index[cfg_dcmt->page_index = %d] = %d\n",cfg_dcmt->page_index,cfg_dcmt->now_index[cfg_dcmt->page_index]);
	}
	else
	{
		if(strcmp(cfg_dcmt->dcmt_list_now_ptr->file_name + strlen(cfg_dcmt->dcmt_list_now_ptr->file_name) - 3, "png") == 0)
		{
			if(src_load_IQ_flag == true)
			{
				cfg_out_point(config_cp_lan_sys_isnot_wav[str_config.en_lan][APP_CONFIG_NAME],40,1);
			}
			else
			{
				extern uint8_t cfg_dcmt_read_png(char * path,char*filename,uint8_t style);
				cfg_dcmt_read_png(cfg_dcmt->dcmt_list_now_ptr->file_path,cfg_dcmt->dcmt_list_now_ptr->file_name,0);
			}
		}
		else if(strcmp(cfg_dcmt->dcmt_list_now_ptr->file_name + strlen(cfg_dcmt->dcmt_list_now_ptr->file_name) - 3, "wav") == 0)
		{
			if(src_load_IQ_flag == true)
			{
				cfg_dcmt_src_iq_rd_addPath(NULL);
			}
			else
			{

				cfg_dcmt_playWavCheck(NULL);
//				cfg_out_point(config_cp_lan_sys_dcmt_cant_open[str_config.en_lan][APP_CONFIG_NAME],40,1);
			}
		}
		else
		{
			if(src_load_IQ_flag == true)
			{
				cfg_out_point(config_cp_lan_sys_isnot_wav[str_config.en_lan][APP_CONFIG_NAME],40,1);
			}
			else
			{
				cfg_out_point(config_cp_lan_sys_dcmt_cant_open[str_config.en_lan][APP_CONFIG_NAME],40,1);
			}

		}
	}
	return 0;
}
static void cfg_get_prev_path(char *now_path,char *prev_path)//获取上一级目录
{
	if(now_path == NULL)
	{
//		printf_str("prev path error\n");
	}
	else
	{
		int strnum = strlen(now_path);
		int p_num=0;
		int p_num_temp=0;
		for (int i_i=0;i_i < strnum ;i_i++)
		{
			if(*(now_path + i_i) == '/')
			{
				p_num = p_num +1;
			}
		}
		for (int i_i=0;i_i < strnum ;i_i++)
		{
			*(prev_path + i_i) = *(now_path + i_i);
			if(*(now_path + i_i) == '/')
			{
				p_num_temp = p_num_temp +1;
				if(p_num_temp == p_num -1)
				{
					*(prev_path + i_i + 1) = 0;
					break;
				}
				if(i_i > 199)
				{
					break;
				}
			}
		}
	}

}
static int cfg_dcmt_delect_exit(void * param)
{
	lv_obj_del(cfg_dcmt->delect_win_topbck_obj);
	lv_obj_del(cfg_dcmt->delect_win_cntbck_obj);
	cfg_dcmt_modify_bat(cfg_dcmt->buf_prev_path);
	return 0;
}
void cfg_dcmt_MenuBut_return(void)
{
	cfg_dcmt_modify_bat(cfg_dcmt->buf_prev_path);
}

/**
* 递归删除目录(删除该目录以及该目录包含的文件和目录)
* @dir:要删除的目录绝对路径
*/
static int remove_dir(char *dir)
{
    char cur_dir[] = ".";
    char up_dir[] = "..";
    char dir_name[128];
    DIR *dirp;
    struct dirent *dp;
    struct stat dir_stat;

    // 参数传递进来的目录不存在，直接返回
    if ( 0 != access(dir, F_OK) ) {
        return 0;
    }

    // 获取目录属性失败，返回错误
    if ( 0 > stat(dir, &dir_stat) ) {
        perror("get directory stat error");
        return -1;
    }

    if ( S_ISREG(dir_stat.st_mode) ) {  // 普通文件直接删除
        remove(dir);
    } else if ( S_ISDIR(dir_stat.st_mode) ) {   // 目录文件，递归删除目录中内容
        dirp = opendir(dir);
        while ( (dp=readdir(dirp)) != NULL ) {
            // 忽略 . 和 ..
            if ( (0 == strcmp(cur_dir, dp->d_name)) || (0 == strcmp(up_dir, dp->d_name)) ) {
                continue;
            }

            snprintf(dir_name,128, "%s/%s", dir, dp->d_name);
            remove_dir(dir_name);   // 递归调用
        }
        closedir(dirp);

        rmdir(dir);     // 删除空目录
    } else {
        perror("unknow file type!");
    }

    return 0;
}

static int cfg_dcmt_delect_ok(void * param)//确认删除按钮的功能函数
{
	bool delete_flag = false;
	 char  rootBuf[100];
	 snprintf(rootBuf,100,"%s/",config_cp_lan_sys_dcmt_root[str_config.en_lan][APP_CONFIG_NAME]);
	if(cfg_dcmt->dcmt_list_now_ptr->file_type == FILE_TYPE_FOLDER)//判断是否为文件夹.如果为文件夹,则删除该文件夹,以及包含的文件
	{
		if(strcmp(cfg_dcmt->dcmt_list_now_ptr->relative_path,rootBuf)==0)//判断删除的是不是根目录,如果是根目录,则不允许删除
		{
			cfg_out_point(config_cp_lan_sys_dcmt_delete_failed[str_config.en_lan][APP_CONFIG_NAME],40,1);
		}
		else
		{
			if(remove_dir(cfg_dcmt->dcmt_list_now_ptr->file_path) == 0)
			{
				cfg_out_point(config_cp_lan_sys_dcmt_delete_success[str_config.en_lan][APP_CONFIG_NAME],40,1);
				delete_flag = true;
			}
			else
			{
				cfg_out_point(config_cp_lan_sys_dcmt_delete_failed[str_config.en_lan][APP_CONFIG_NAME],40,1);
			}

		}
	}
	else//如果不是文件夹,则直接删除该文件
	{
		if(remove(cfg_dcmt->dcmt_list_now_ptr->file_path) == 0)//直接删除
		{
			cfg_out_point(config_cp_lan_sys_dcmt_delete_success[str_config.en_lan][APP_CONFIG_NAME],40,1);
			delete_flag = true;
		}
		else
		{
			cfg_out_point(config_cp_lan_sys_dcmt_delete_failed[str_config.en_lan][APP_CONFIG_NAME],40,1);
		}
	}
	lv_obj_del(cfg_dcmt->delect_win_topbck_obj);
	lv_obj_del(cfg_dcmt->delect_win_cntbck_obj);
	cfg_dcmt_refreash();
	if(delete_flag == true)//判断是否删除成功，删除成功后才改变光标的位置。删除失败不改变
	{
		if(cfg_dcmt->now_index[cfg_dcmt->page_index] > 0)
		{
			cfg_dcmt->now_index[cfg_dcmt->page_index]--;
		}
	}
	cfg_dcmt_goto_before_index(cfg_dcmt->now_index[cfg_dcmt->page_index]);
	return 0;
}
static void cfg_dcmt_modify_delect_but(void)//删除文件的功能按键重定义
{
/******************refresh  button****************/
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_dcmt_delect_ok,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_dcmt_delect_exit,NULL);
//	config_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,NULL);
//	config_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,NULL);
	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			NULL,NULL,NULL,NULL);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			NULL,NULL,NULL,NULL);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,NULL);
}

static int cfg_dcmt_delect_file(void *param)//删除文件夹及文件的接口
{
	char text_head_buf[200];
	lv_style_copy(&cfg_dcmt->delete_top_style, &lv_style_pretty);
	cfg_dcmt->delete_top_style.body.grad_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	cfg_dcmt->delete_top_style.body.main_color = LV_COLOR_MAKE(0x36, 0x64, 0x8B);
	cfg_dcmt->delete_top_style.text.letter_space = 2;
	cfg_dcmt->delete_top_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	cfg_dcmt->delete_top_style.body.border.width = 0;
	cfg_dcmt->delete_top_style.body.padding.hor = 0;
	cfg_dcmt->delete_top_style.body.padding.ver = 0;
	cfg_dcmt->delete_top_style.body.radius = 0;

	lv_style_copy(&cfg_dcmt->delete_cnt_style, &cfg_dcmt->delete_top_style);
	cfg_dcmt->delete_cnt_style.text.color = LV_COLOR_MAKE(0x00, 0x00, 0x00);


	cfg_dcmt->delect_win_topbck_obj = lv_obj_create(cfg_dcmt->app_cfg_father_obj,NULL);
	lv_obj_set_style(cfg_dcmt->delect_win_topbck_obj, &cfg_dcmt->delete_top_style);
	lv_obj_set_size(cfg_dcmt->delect_win_topbck_obj, 800, 30);
	lv_obj_set_pos(cfg_dcmt->delect_win_topbck_obj,0,290);

	cfg_dcmt->delect_win_topcnt_obj = lv_label_create(cfg_dcmt->delect_win_topbck_obj,NULL);
	lv_obj_set_style(cfg_dcmt->delect_win_topcnt_obj, &cfg_dcmt->delete_top_style);
	lv_obj_set_pos(cfg_dcmt->delect_win_topcnt_obj,10,3);
	lv_label_set_text(cfg_dcmt->delect_win_topcnt_obj, config_cp_lan_sys_dcmt_warning[str_config.en_lan][APP_CONFIG_NAME]);

	cfg_dcmt->delect_win_cntbck_obj = lv_obj_create(cfg_dcmt->app_cfg_father_obj,NULL);
	lv_obj_set_style(cfg_dcmt->delect_win_cntbck_obj, &lv_style_plain);
	lv_obj_set_size(cfg_dcmt->delect_win_cntbck_obj, 800, 420 - 290 -30);
	lv_obj_set_pos(cfg_dcmt->delect_win_cntbck_obj,0,290 + 30);

	cfg_dcmt->delect_win_cntcnt_obj = lv_label_create(cfg_dcmt->delect_win_cntbck_obj,NULL);
	lv_obj_set_style(cfg_dcmt->delect_win_cntcnt_obj, &cfg_dcmt->delete_cnt_style);

	snprintf(text_head_buf,200,config_cp_lan_sys_dcmt_deleteMsg[str_config.en_lan][APP_CONFIG_NAME],\
					cfg_dcmt->dcmt_list_now_ptr->relative_path);
			lv_label_set_text(cfg_dcmt->delect_win_cntcnt_obj, text_head_buf);

	lv_obj_set_pos(cfg_dcmt->delect_win_cntcnt_obj,10,10);
	cfg_dcmt_modify_delect_but();//进入删除文件的按键更新
	return 0;
}

static int cfg_dcmt_prev(void *param)//返回上一级目录
{
		char now_path_str[PATH_SIZE];
		char relative_path_str[PATH_SIZE];
		char  rootBuf[100];
	    snprintf(rootBuf,100,"%s/",config_cp_lan_sys_dcmt_root[str_config.en_lan][APP_CONFIG_NAME]);
		if(strcmp(cfg_dcmt->buf_prev_relapath,rootBuf)!=0)
		{
			cfg_get_prev_path(cfg_dcmt->buf_prev_path,now_path_str);
			cfg_get_prev_path(cfg_dcmt->buf_prev_relapath,relative_path_str);
//			printf_str("now_path=%s,rela_path=%s\n",now_path_str,relative_path_str);
		}
		else
		{
			snprintf(now_path_str,PATH_SIZE,"%s",cfg_dcmt->buf_prev_path);
			snprintf(relative_path_str,PATH_SIZE,"%s",cfg_dcmt->buf_prev_relapath);
		}
		app_cfg_dcmt_delect_list();
		lv_obj_del(cfg_dcmt->dcmt_page_bkrd);
		lv_obj_del(cfg_dcmt->app_cfg_dcmt_topic);

		create_page_bkrd();

		snprintf(cfg_dcmt->buf_rename_path_top,PATH_SIZE,"%s%s",config_cp_lan_dcmt[str_config.en_lan][APP_CONFIG_NAME],relative_path_str);
		lv_label_set_text(cfg_dcmt->app_cfg_chart_dcmt_top_txt, cfg_dcmt->buf_rename_path_top);
//		printf_str("now_path=%s,rela_path=%s\n",now_path_str,relative_path_str);
		cfg_dcmt_create_list(now_path_str,relative_path_str);

		cfg_dcmt->now_index[cfg_dcmt->page_index] = 0;
		if(cfg_dcmt->page_index > 0)
			cfg_dcmt->page_index--;
//		printf_str("cfg_dcmt->now_index[cfg_dcmt->page_index = %d] = %d\n",cfg_dcmt->page_index,cfg_dcmt->now_index[cfg_dcmt->page_index]);
		cfg_dcmt_goto_before_index(cfg_dcmt->now_index[cfg_dcmt->page_index]);
//		printf_str("cfg_dcmt->now_index[cfg_dcmt->page_index = %d] = %d\n",cfg_dcmt->page_index,cfg_dcmt->now_index[cfg_dcmt->page_index]);
	return 0;
}

void cfg_src_iq_load_enter_fun(void)
{
	extern void app_dcmt_extern_use(void);
	configinit(NULL);
	app_dcmt_extern_use();
}
static int cfg_dcmt_extern_exit(void* param)
{
	cfg_src_iq_load_exit_fun();
	return 0;
}
static void cfg_dcmt_src_iq_rd_addPath_bat_return(void)
{
	cfg_dcmt_modify_bat(cfg_dcmt->dcmt_list_now_ptr->file_path);
}
static void cfg_dcmt_win_msg(char *buf_msg)
{
	char buf[200];
	memset(&WinMsg, 0, sizeof(WinMsg_t));
	WinMsg.y_pos = 290;
	WinMsg.now_father_obj = cfg_dcmt->app_cfg_father_obj;
	WinMsg.Str_pubMainMenuVFO = &Str_configMainMenuVFO;
	WinMsg.pubdgtbtn = &configdigitalbutton;
	WinMsg.pubMainMenu =&configmainmenu;
	WinMsg.not_disp_but = false;
	WinMsg.back_fun = cfg_dcmt_src_iq_rd_addPath_bat_return;
	WinMsg.enter_fun = cfg_dcmt_src_iq_rd_addPath_bat_return;
	snprintf(buf,200,"%s:%s",config_cp_lan_addfailed[str_config.en_lan][APP_CONFIG_NAME],
			buf_msg);
	WinMsg_init(config_cp_lan_warning[str_config.en_lan][APP_CONFIG_NAME],buf);
}
#define MAX_RAM_FOR_IQ_SRC 640  //单位 MB
#define MAX_RAM_FOR_IQ_SRC_REAL 160  //单位 MB
#define MIN_SAMPRATE 2.6
#define IQ_SIZE_BYTE 8
static int cfg_dcmt_src_iq_rd_addPath(void * param)
{
	if(strcmp(cfg_dcmt->dcmt_list_now_ptr->file_name + strlen(cfg_dcmt->dcmt_list_now_ptr->file_name) - 3, "wav") == 0)
	{

		cfg_dcmt->fp = fopen(cfg_dcmt->dcmt_list_now_ptr->file_path, "rb");
	    if (!cfg_dcmt->fp) {
	    	cfg_out_point(config_cp_lan_sys_dcmt_cant_open[str_config.en_lan][APP_CONFIG_NAME],40,1);
	        exit(1);
	    }
	    fread(&cfg_dcmt->wav, 1, sizeof(cfg_dcmt->wav), cfg_dcmt->fp);
	    cfg_dcmt->riff = cfg_dcmt->wav.riff;
	    cfg_dcmt->fmt = cfg_dcmt->wav.fmt;
	    cfg_dcmt->data = cfg_dcmt->wav.data;

	    printf_str("ChunkSize \t%d\n", cfg_dcmt->riff.ChunkSize);
	    printf_str("Subchunk1Size \t%d\n", cfg_dcmt->fmt.Subchunk1Size);
	    printf_str("AudioFormat \t%d\n", cfg_dcmt->fmt.AudioFormat);
	    printf_str("NumChannels \t%d\n", cfg_dcmt->fmt.NumChannels);
	    printf_str("SampleRate \t%d\n", cfg_dcmt->fmt.SampleRate);
	    printf_str("ByteRate \t%d\n", cfg_dcmt->fmt.ByteRate);
	    printf_str("BlockAlign \t%d\n", cfg_dcmt->fmt.BlockAlign);//一组IQ占用多少字节
	    printf_str("BitsPerSample \t%d\n", cfg_dcmt->fmt.BitsPerSample);
	    printf_str("blockSize \t%d\n", cfg_dcmt->data.Subchunk2Size);
	    uint32_t ChunkSize_data = cfg_dcmt->riff.ChunkSize - 44;
	    printf_str("blockSize1 \t%d\n", ChunkSize_data);
//	    printf_str("duration \t%d\n", cfg_dcmt->data.Subchunk2Size / cfg_dcmt->fmt.ByteRate);

	    if(cfg_dcmt->fmt.NumChannels != 2)
	    {
	    	cfg_dcmt_win_msg(config_cp_lan_sys_isnot2Channel[str_config.en_lan][APP_CONFIG_NAME]);
	    	fclose(cfg_dcmt->fp);
	    	return 0;
	    }

	    if(cfg_dcmt->fmt.BlockAlign != IQ_SIZE_BYTE)
	    {
	    	cfg_dcmt_win_msg(config_cp_lan_sys_not32byte[str_config.en_lan][APP_CONFIG_NAME]);
	    	fclose(cfg_dcmt->fp);
	    	return 0;
	    }

	    if((float)ChunkSize_data / IQ_SIZE_BYTE / cfg_dcmt->fmt.SampleRate < 0.25)
	    {
	    	cfg_dcmt_win_msg(config_cp_lan_sys_time_low[str_config.en_lan][APP_CONFIG_NAME]);
	    	fclose(cfg_dcmt->fp);
	    	return 0;
	    }

	    if(cfg_dcmt->fmt.SampleRate > 40*KC_MHz)
	    {
	    	cfg_dcmt_win_msg(config_cp_lan_sys_sample_than40MHz[str_config.en_lan][APP_CONFIG_NAME]);
			fclose(cfg_dcmt->fp);
			return 0;
	    }
	    else if(cfg_dcmt->fmt.SampleRate < 10 * KC_kHz)
	    {
    		char buf[200];
    		snprintf(buf,200,"%s10kHz",config_cp_lan_sys_sample_Min[str_config.en_lan][APP_CONFIG_NAME]);
    		cfg_dcmt_win_msg(buf);
			fclose(cfg_dcmt->fp);
			return 0;
	    }

	    else if(cfg_dcmt->fmt.SampleRate > MIN_SAMPRATE * KC_MHz)
	    {	//实际存储的4字节
	    	uint32_t send_sp = 40 * KC_MHz;
	    	uint32_t send_sp_last = cfg_dcmt->fmt.SampleRate % 100000;
	    	if(send_sp_last == 0)
	    	{
	    		send_sp = cfg_dcmt->fmt.SampleRate;
	    	}
	    	else
	    	{
	    		send_sp = cfg_dcmt->fmt.SampleRate - cfg_dcmt->fmt.SampleRate % 100000 + 100000;
	    	}
	    	if(send_sp > 40000000)send_sp = 40000000;

    		float file_time_len = (float)ChunkSize_data / IQ_SIZE_BYTE / cfg_dcmt->fmt.SampleRate;
    		float real_time_len = (float)MAX_RAM_FOR_IQ_SRC_REAL * 1e6 / 4 / send_sp;
    		printf_str("file_time_len = %f;real_time_len = %f\n",file_time_len,real_time_len);
    		if(real_time_len > 60)real_time_len = 60;
	    	if(file_time_len > real_time_len)
	    	{
	    		char buf[200];
	    		snprintf(buf,200,"%s:%.2fs\n%s:%.2fs,%s",config_cp_lan_sys_sample_than600MB[str_config.en_lan][APP_CONFIG_NAME],real_time_len,
	    				config_cp_lan_sys_now_file_size[str_config.en_lan][APP_CONFIG_NAME],file_time_len,
						config_cp_lan_sys_toolarge_other_msg[str_config.en_lan][APP_CONFIG_NAME]);
	    		cfg_dcmt_win_msg(buf);
				fclose(cfg_dcmt->fp);
				return 0;
	    	}
	    }
	    else
	    {
	    	float file_time_len = (float)ChunkSize_data / IQ_SIZE_BYTE / cfg_dcmt->fmt.SampleRate;
			float real_time_len = (float)MAX_RAM_FOR_IQ_SRC * 1e6 / 4 / MIN_SAMPRATE / KC_MHz;

			printf_str("file_time_len = %f;real_time_len = %f\n",file_time_len,real_time_len);

			if(real_time_len > 60)real_time_len = 60;
			if(file_time_len > real_time_len)
	    	{
	    		char buf[200];
	    		snprintf(buf,200,"%s:%.2fs\n%s:%.2fs,%s",config_cp_lan_sys_sample_than600MB[str_config.en_lan][APP_CONFIG_NAME],real_time_len,
	    			    				config_cp_lan_sys_now_file_size[str_config.en_lan][APP_CONFIG_NAME],file_time_len,
										config_cp_lan_sys_toolarge_other_msg[str_config.en_lan][APP_CONFIG_NAME]);
	    		cfg_dcmt_win_msg(buf);
				fclose(cfg_dcmt->fp);
				return 0;
	    	}
	    }

		src_iqrd_filePath.file_samplerate = cfg_dcmt->fmt.SampleRate;
		src_iqrd_filePath.ChunkSize = ChunkSize_data;
		src_iqrd_filePath.start_time = 0;
		src_iqrd_filePath.stop_time = (float)ChunkSize_data / IQ_SIZE_BYTE / cfg_dcmt->fmt.SampleRate;

	    fclose(cfg_dcmt->fp);
		snprintf(src_iqrd_filePath.real_file_path,200,"%s",cfg_dcmt->dcmt_list_now_ptr->file_path);
		snprintf(src_iqrd_filePath.relative_file_path,200,"%s",cfg_dcmt->dcmt_list_now_ptr->relative_path);

		src_iqrd_filePath.file_path_flag = true;
		cfg_dcmt_extern_exit(NULL);
	}
	else
	{
		cfg_out_point(config_cp_lan_sys_isnot_wav[str_config.en_lan][APP_CONFIG_NAME],40,1);
	}

	return 0;
}
static void dcmt_wav_play_win_creat(void);
static int cfg_dcmt_playWavCheck(void * param)
{
	if(strcmp(cfg_dcmt->dcmt_list_now_ptr->file_name + strlen(cfg_dcmt->dcmt_list_now_ptr->file_name) - 3, "wav") == 0)
	{

		cfg_dcmt->fp = fopen(cfg_dcmt->dcmt_list_now_ptr->file_path, "rb");
	    if (!cfg_dcmt->fp) {
	    	cfg_out_point(config_cp_lan_sys_dcmt_cant_open[str_config.en_lan][APP_CONFIG_NAME],40,1);
	        exit(1);
	    }
	    fread(&cfg_dcmt->wav, 1, sizeof(cfg_dcmt->wav), cfg_dcmt->fp);
	    cfg_dcmt->riff = cfg_dcmt->wav.riff;
	    cfg_dcmt->fmt = cfg_dcmt->wav.fmt;
	    cfg_dcmt->data = cfg_dcmt->wav.data;

	    printf_str("ChunkSize \t%d\n", cfg_dcmt->riff.ChunkSize);
	    printf_str("Subchunk1Size \t%d\n", cfg_dcmt->fmt.Subchunk1Size);
	    printf_str("AudioFormat \t%d\n", cfg_dcmt->fmt.AudioFormat);
	    printf_str("NumChannels \t%d\n", cfg_dcmt->fmt.NumChannels);
	    printf_str("SampleRate \t%d\n", cfg_dcmt->fmt.SampleRate);
	    printf_str("ByteRate \t%d\n", cfg_dcmt->fmt.ByteRate);
	    printf_str("BlockAlign \t%d\n", cfg_dcmt->fmt.BlockAlign);//一组IQ占用多少字节
	    printf_str("BitsPerSample \t%d\n", cfg_dcmt->fmt.BitsPerSample);
	    printf_str("blockSize \t%d\n", cfg_dcmt->data.Subchunk2Size);
//	    printf_str("duration \t%d\n", cfg_dcmt->data.Subchunk2Size / cfg_dcmt->fmt.ByteRate);
	    uint32_t ChunkSize_data = cfg_dcmt->riff.ChunkSize - 44;
	    if(cfg_dcmt->fmt.NumChannels != 1)
	    {
	    	cfg_dcmt_win_msg(config_cp_lan_sys_isnot1Channel[str_config.en_lan][APP_CONFIG_NAME]);
	    	fclose(cfg_dcmt->fp);
	    	return 0;
	    }

	    if(cfg_dcmt->fmt.BlockAlign != IQ_SIZE_BYTE / 4)
	    {
	    	cfg_dcmt_win_msg(config_cp_lan_sys_not32byte[str_config.en_lan][APP_CONFIG_NAME]);
	    	fclose(cfg_dcmt->fp);
	    	return 0;
	    }


//	    if((float)cfg_dcmt->data.Subchunk2Size / IQ_SIZE_BYTE / cfg_dcmt->fmt.SampleRate < 0.25)
//	    {
//	    	cfg_dcmt_win_msg(config_cp_lan_sys_time_low[str_config.en_lan][APP_CONFIG_NAME]);
//	    	fclose(cfg_dcmt->fp);
//	    	return 0;

//	    }

	    if(cfg_dcmt->fmt.SampleRate != 32000)
	    {
	    	cfg_dcmt_win_msg(config_cp_lan_sys_sample_noteQual32k[str_config.en_lan][APP_CONFIG_NAME]);
			fclose(cfg_dcmt->fp);
			return 0;
	    }

//	    else if(cfg_dcmt->fmt.SampleRate < 10 * KC_kHz)
//	    {
//    		char buf[200];
//    		snprintf(buf,200,"%s10kHz",config_cp_lan_sys_sample_Min[str_config.en_lan][APP_CONFIG_NAME]);
//    		cfg_dcmt_win_msg(buf);
//			fclose(cfg_dcmt->fp);
//			return 0;
//	    }

//	    else if(cfg_dcmt->fmt.SampleRate > MIN_SAMPRATE * KC_MHz)
//	    {	//实际存储的4字节
//	    	uint32_t send_sp = 40 * KC_MHz;
//	    	uint32_t send_sp_last = cfg_dcmt->fmt.SampleRate % 100000;
//	    	if(send_sp_last == 0)
//	    	{
//	    		send_sp = cfg_dcmt->fmt.SampleRate;
//	    	}
//	    	else
//	    	{
//	    		send_sp = cfg_dcmt->fmt.SampleRate - cfg_dcmt->fmt.SampleRate % 100000 + 100000;
//	    	}
//	    	if(send_sp > 40000000)send_sp = 40000000;
//
//    		float file_time_len = (float)cfg_dcmt->data.Subchunk2Size / IQ_SIZE_BYTE / cfg_dcmt->fmt.SampleRate;
//    		float real_time_len = (float)MAX_RAM_FOR_IQ_SRC_REAL * 1e6 / 4 / send_sp;
//    		printf_str("file_time_len = %f;real_time_len = %f\n",file_time_len,real_time_len);
//    		if(real_time_len > 60)real_time_len = 60;
//	    	if(file_time_len > real_time_len)
//	    	{
//	    		char buf[200];
//	    		snprintf(buf,200,"%s:%.2fs\n%s:%.2fs,%s",config_cp_lan_sys_sample_than600MB[str_config.en_lan][APP_CONFIG_NAME],real_time_len,
//	    				config_cp_lan_sys_now_file_size[str_config.en_lan][APP_CONFIG_NAME],file_time_len,
//						config_cp_lan_sys_toolarge_other_msg[str_config.en_lan][APP_CONFIG_NAME]);
//	    		cfg_dcmt_win_msg(buf);
//				fclose(cfg_dcmt->fp);
//				return 0;
//	    	}
//	    }
//	    else
//	    {
//	    	float file_time_len = (float)cfg_dcmt->data.Subchunk2Size / IQ_SIZE_BYTE / cfg_dcmt->fmt.SampleRate;
//			float real_time_len = (float)MAX_RAM_FOR_IQ_SRC * 1e6 / 4 / MIN_SAMPRATE / KC_MHz;
//
//			printf_str("file_time_len = %f;real_time_len = %f\n",file_time_len,real_time_len);
//
//			if(real_time_len > 60)real_time_len = 60;
//			if(file_time_len > real_time_len)
//	    	{
//	    		char buf[200];
//	    		snprintf(buf,200,"%s:%.2fs\n%s:%.2fs,%s",config_cp_lan_sys_sample_than600MB[str_config.en_lan][APP_CONFIG_NAME],real_time_len,
//	    			    				config_cp_lan_sys_now_file_size[str_config.en_lan][APP_CONFIG_NAME],file_time_len,
//										config_cp_lan_sys_toolarge_other_msg[str_config.en_lan][APP_CONFIG_NAME]);
//	    		cfg_dcmt_win_msg(buf);
//				fclose(cfg_dcmt->fp);
//				return 0;
//	    	}
//	    }

//		src_iqrd_filePath.file_samplerate = cfg_dcmt->fmt.SampleRate;
//		src_iqrd_filePath.ChunkSize = cfg_dcmt->data.Subchunk2Size;
//		src_iqrd_filePath.start_time = 0;
//		src_iqrd_filePath.stop_time = (float)cfg_dcmt->data.Subchunk2Size / IQ_SIZE_BYTE / cfg_dcmt->fmt.SampleRate;

	    fclose(cfg_dcmt->fp);
//		snprintf(src_iqrd_filePath.real_file_path,200,"%s",cfg_dcmt->dcmt_list_now_ptr->file_path);
//		snprintf(src_iqrd_filePath.relative_file_path,200,"%s",cfg_dcmt->dcmt_list_now_ptr->relative_path);
//
//		src_iqrd_filePath.file_path_flag = true;
//		cfg_dcmt_extern_exit(NULL);

		extern void  itf_recv_runStop(int menu);
		itf_recv_runStop(0);
		extern bool recv_not_stop_flag;
		recv_not_stop_flag = false;
		dcmt_wav_play_win_creat();
	}
	else
	{
		cfg_out_point(config_cp_lan_sys_isnot_wav[str_config.en_lan][APP_CONFIG_NAME],40,1);
	}

	return 0;
}
//#include "./lv_demo_music.h"
static void cfg_dcmt_win_msg_iqrd(char *buf_msg,float file_time,float max_time,uint8_t style);
static void dcmt_wav_play_win_creat(void)
{
	float file_time = 0;
	file_time = (float)(cfg_dcmt->riff.ChunkSize - 44) /( IQ_SIZE_BYTE / 4)/ cfg_dcmt->fmt.SampleRate;
	cfg_dcmt_win_msg_iqrd(NULL,file_time,0,1);
}
#include "app_cfg_iq_rd_edit_win.h"
static void cfg_dcmt_src_iq_rd_edit_ok(void)
{
	cfg_dcmt_modify_bat(cfg_dcmt->dcmt_list_now_ptr->file_path);

	src_iqrd_filePath.file_samplerate = cfg_dcmt->fmt.SampleRate;
	src_iqrd_filePath.ChunkSize = (cfg_dcmt->riff.ChunkSize - 44);
	src_iqrd_filePath.start_time = WinMsg_iqrd.start_time;
	src_iqrd_filePath.stop_time = WinMsg_iqrd.stop_time;

	snprintf(src_iqrd_filePath.real_file_path,200,"%s",cfg_dcmt->dcmt_list_now_ptr->file_path);
	snprintf(src_iqrd_filePath.relative_file_path,200,"%s",cfg_dcmt->dcmt_list_now_ptr->relative_path);

	src_iqrd_filePath.file_path_flag = true;
	cfg_dcmt_extern_exit(NULL);

}
static void cfg_dcmt_win_msg_iqrd(char *buf_msg,float file_time,float max_time,uint8_t style)
{
	char buf[200];
	memset(&WinMsg_iqrd, 0, sizeof(WinMsg_iqrd_t));

	WinMsg_iqrd.now_father_obj = cfg_dcmt->app_cfg_father_obj;
	WinMsg_iqrd.Str_pubMainMenuVFO = &Str_configMainMenuVFO;
	WinMsg_iqrd.pubdgtbtn = &configdigitalbutton;
	WinMsg_iqrd.pubMainMenu =&configmainmenu;
	WinMsg_iqrd.not_disp_but = false;
	WinMsg_iqrd.back_fun = cfg_dcmt_src_iq_rd_addPath_bat_return;
	if(style == 0)
	{
		WinMsg_iqrd.y_pos = 240;
		WinMsg_iqrd.enter_fun = cfg_dcmt_src_iq_rd_edit_ok;
	}
	else if(style == 1)
	{
		WinMsg_iqrd.y_pos = 240;
		WinMsg_iqrd.enter_fun = NULL;
	}
	WinMsg_iqrd.file_time = file_time;
	WinMsg_iqrd.max_time = max_time;
	WinMsg_iqrd.start_time = 0;
	WinMsg_iqrd.stop_time = file_time;


	if(style == 0)
	{
		snprintf(buf,200,"%s:%s",config_cp_lan_addedit[str_config.en_lan][APP_CONFIG_NAME],
				buf_msg);
		WinMsg_iqrd_init(config_cp_lan_edit[str_config.en_lan][APP_CONFIG_NAME],buf,style,cfg_dcmt);
	}
	else if(style == 1)
	{
		snprintf(buf,200,"%s:%s",config_cp_lan_wav_replay[str_config.en_lan][APP_CONFIG_NAME],
				cfg_dcmt->dcmt_list_now_ptr->file_name);
		WinMsg_iqrd_init(buf,NULL,style,cfg_dcmt);
	}
}
static int cfg_dcmt_src_iq_rd_addPath_edit(void * param)
{
	if(strcmp(cfg_dcmt->dcmt_list_now_ptr->file_name + strlen(cfg_dcmt->dcmt_list_now_ptr->file_name) - 3, "wav") == 0)
	{

		cfg_dcmt->fp = fopen(cfg_dcmt->dcmt_list_now_ptr->file_path, "rb");
	    if (!cfg_dcmt->fp) {
	    	cfg_out_point(config_cp_lan_sys_dcmt_cant_open[str_config.en_lan][APP_CONFIG_NAME],40,1);
	        exit(1);
	    }
	    fread(&cfg_dcmt->wav, 1, sizeof(cfg_dcmt->wav), cfg_dcmt->fp);
	    cfg_dcmt->riff = cfg_dcmt->wav.riff;
	    cfg_dcmt->fmt = cfg_dcmt->wav.fmt;
	    cfg_dcmt->data = cfg_dcmt->wav.data;

	    printf_str("ChunkSize \t%d\n", cfg_dcmt->riff.ChunkSize);
	    printf_str("Subchunk1Size \t%d\n", cfg_dcmt->fmt.Subchunk1Size);
	    printf_str("AudioFormat \t%d\n", cfg_dcmt->fmt.AudioFormat);
	    printf_str("NumChannels \t%d\n", cfg_dcmt->fmt.NumChannels);
	    printf_str("SampleRate \t%d\n", cfg_dcmt->fmt.SampleRate);
	    printf_str("ByteRate \t%d\n", cfg_dcmt->fmt.ByteRate);
	    printf_str("BlockAlign \t%d\n", cfg_dcmt->fmt.BlockAlign);//一组IQ占用多少字节
	    printf_str("BitsPerSample \t%d\n", cfg_dcmt->fmt.BitsPerSample);
	    printf_str("blockSize \t%d\n", cfg_dcmt->data.Subchunk2Size);
//	    printf_str("duration \t%d\n", cfg_dcmt->data.Subchunk2Size / cfg_dcmt->fmt.ByteRate);

	    if(cfg_dcmt->fmt.NumChannels != 2)
	    {
	    	cfg_dcmt_win_msg(config_cp_lan_sys_isnot2Channel[str_config.en_lan][APP_CONFIG_NAME]);
	    	fclose(cfg_dcmt->fp);
	    	return 0;
	    }

	    if(cfg_dcmt->fmt.BlockAlign != IQ_SIZE_BYTE)
	    {
	    	cfg_dcmt_win_msg(config_cp_lan_sys_not32byte[str_config.en_lan][APP_CONFIG_NAME]);
	    	fclose(cfg_dcmt->fp);
	    	return 0;
	    }

	    if((float)(cfg_dcmt->riff.ChunkSize - 44) / IQ_SIZE_BYTE / cfg_dcmt->fmt.SampleRate < 0.25)
	    {
	    	cfg_dcmt_win_msg(config_cp_lan_sys_time_low[str_config.en_lan][APP_CONFIG_NAME]);
	    	fclose(cfg_dcmt->fp);
	    	return 0;
	    }

	    if(cfg_dcmt->fmt.SampleRate > 40*KC_MHz)
	    {
	    	cfg_dcmt_win_msg(config_cp_lan_sys_sample_than40MHz[str_config.en_lan][APP_CONFIG_NAME]);
			fclose(cfg_dcmt->fp);
			return 0;
	    }
	    else if(cfg_dcmt->fmt.SampleRate < 10 * KC_kHz)
	    {
    		char buf[200];
    		snprintf(buf,200,"%s10kHz",config_cp_lan_sys_sample_Min[str_config.en_lan][APP_CONFIG_NAME]);
    		cfg_dcmt_win_msg(buf);
			fclose(cfg_dcmt->fp);
			return 0;
	    }
	    else
	    {
	    	uint32_t send_sp = 2.6 * KC_MHz;
	    	float file_time = 0;
	    	float max_time = 0;
	    	if(cfg_dcmt->fmt.SampleRate > MIN_SAMPRATE * KC_MHz)
	    	{
				uint32_t send_sp_last = cfg_dcmt->fmt.SampleRate % 100000;
				if(send_sp_last == 0)
				{
					send_sp = cfg_dcmt->fmt.SampleRate;
				}
				else
				{
					send_sp = cfg_dcmt->fmt.SampleRate - cfg_dcmt->fmt.SampleRate % 100000 + 100000;
				}
				if(send_sp > 40000000)send_sp = 40000000;

		    	 file_time = (float)(cfg_dcmt->riff.ChunkSize - 44) / IQ_SIZE_BYTE / cfg_dcmt->fmt.SampleRate;
				 max_time = (float)MAX_RAM_FOR_IQ_SRC_REAL * 1e6 / 4 / send_sp;
	    	}
	    	else
	    	{
		    	 file_time = (float)(cfg_dcmt->riff.ChunkSize - 44) / IQ_SIZE_BYTE / cfg_dcmt->fmt.SampleRate;
				 max_time = (float)MAX_RAM_FOR_IQ_SRC * 1e6 / 4 / send_sp;
	    	}
	    	if(max_time > 60)max_time = 60;
	    	cfg_dcmt_win_msg_iqrd(NULL,file_time,max_time,0);
	    }
	    fclose(cfg_dcmt->fp);
	}
	else
	{
		cfg_out_point(config_cp_lan_sys_isnot_wav[str_config.en_lan][APP_CONFIG_NAME],40,1);
	}

	return 0;
}
static void cfg_dcmt_modify_bat(char * now_path)//初始化功能按键
{
	bool is_path_top = false;
	if(now_path != NULL)//判断是否当前路径是根目录
	{
		dcmt_mag dcmt_path_top;
		itf_get_now_dcmt_path(&dcmt_path_top);
		if(strcmp(now_path,dcmt_path_top.now_path) == 0)
		{
			is_path_top = true;
		}
	}
    /******************refresh  button****************/
	config_Modifybutton(&Str_configMainMenuVFO.key1,config_cp_lan_sys_abt_bar_ok[str_config.en_lan][APP_CONFIG_NAME],cfg_dcmt_enter,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,config_cp_lan_sys_path_prev[str_config.en_lan][APP_CONFIG_NAME],cfg_dcmt_prev,NULL);
	if(src_load_IQ_flag == true)
	{
		config_Modifybutton(&Str_configMainMenuVFO.key3,config_cp_lan_edit[str_config.en_lan][APP_CONFIG_NAME],cfg_dcmt_src_iq_rd_addPath_edit,NULL);
//		config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
		config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	}
	else
	{
		config_Modifybutton(&Str_configMainMenuVFO.key3,config_cp_lan_sys_delete[str_config.en_lan][APP_CONFIG_NAME],cfg_dcmt_delect_file,NULL);
		config_Modifybutton(&Str_configMainMenuVFO.key4,config_cp_lan_sys_rename[str_config.en_lan][APP_CONFIG_NAME],dcmt_reName,NULL);
	}

	if(is_path_top == true)
	{
		if(src_load_IQ_flag == true)
		{
			config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_dcmt_extern_exit,NULL);
		}
		else
		{
			config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_exit[str_config.en_lan][APP_CONFIG_NAME],cfg_dcmt_exit,NULL);
		}
	}
	else
	{
		config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_back[str_config.en_lan][APP_CONFIG_NAME],cfg_dcmt_prev,NULL);
	}

	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			cfg_dcmt_add,cfg_dcmt_add,cfg_dcmt_add,cfg_dcmt_add);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			cfg_dcmt_sub,cfg_dcmt_sub,cfg_dcmt_sub,cfg_dcmt_sub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,cfg_dcmt_enter);
}
static void create_page_bkrd(void)//创建背景
{
	cfg_dcmt->dcmt_page_bkrd = lv_page_create(cfg_dcmt->app_cfg_father_obj, NULL);
	lv_obj_set_size(cfg_dcmt->dcmt_page_bkrd, 800, 374);
	lv_page_set_sb_mode(cfg_dcmt->dcmt_page_bkrd, LV_SB_MODE_AUTO);                     /*Show scroll bars is scrolling is possible*/
	lv_page_set_style(cfg_dcmt->dcmt_page_bkrd, LV_PAGE_STYLE_BG, &cfg_dcmt->page_sg_style);
	lv_page_set_style(cfg_dcmt->dcmt_page_bkrd, LV_PAGE_STYLE_SCRL, &cfg_dcmt->page_scrl_style);
	lv_page_set_style(cfg_dcmt->dcmt_page_bkrd, LV_PAGE_STYLE_SB, &cfg_dcmt->page_sb_style);
	lv_obj_set_pos(cfg_dcmt->dcmt_page_bkrd, 0 , 53);
	//创建主题背景
	cfg_dcmt->app_cfg_dcmt_topic= lv_obj_create(cfg_dcmt->app_cfg_father_obj, NULL);
	lv_obj_set_size(cfg_dcmt->app_cfg_dcmt_topic, 800, 30);
	lv_obj_set_pos(cfg_dcmt->app_cfg_dcmt_topic,0,30);
	lv_obj_set_top(cfg_dcmt->app_cfg_dcmt_topic,true);
	lv_obj_set_style(cfg_dcmt->app_cfg_dcmt_topic, &lv_style_plain);
	//创建主题文本
	cfg_dcmt->app_cfg_dcmt_topic_txt= lv_label_create(cfg_dcmt->app_cfg_dcmt_topic,NULL);
	lv_label_set_text(cfg_dcmt->app_cfg_dcmt_topic_txt, config_cp_lan_sys_dcmt_topic[str_config.en_lan][APP_CONFIG_NAME]);
	lv_obj_set_style(cfg_dcmt->app_cfg_dcmt_topic_txt, &cfg_dcmt->app_cfg_txtbkrd_style_onlyTopic);                       /*Set the new style*/
	lv_obj_set_pos(cfg_dcmt->app_cfg_dcmt_topic_txt, 2 , 4);
	lv_label_set_body_draw(cfg_dcmt->app_cfg_dcmt_topic_txt,true);
//	lv_obj_set_hidden(cfg_dcmt->app_cfg_dcmt_topic_txt,true);
}

void cfg_dcmt_ini(char * now_path)//文件接口 ,初始化
{
	if(cfg_dcmt == NULL)
	{
		cfg_dcmt = (cfg_dcmt_struct *)malloc(sizeof(cfg_dcmt_struct));
		memset(cfg_dcmt, 0, sizeof(cfg_dcmt_struct));
	}
	cfg_dcmt->page_index = 0;
	cfg_dcmt->i = 1;
	cfg_dcmt->i_file = 1;

	cfg_dcmt->app_cfg_father_obj=lv_obj_create(app_cfg_father_obj_lab, NULL);
	lv_obj_set_size(cfg_dcmt->app_cfg_father_obj, 800, 420);
	lv_obj_set_pos(cfg_dcmt->app_cfg_father_obj,0,0);
	lv_obj_set_style(cfg_dcmt->app_cfg_father_obj, &cfg_dcmt->page_scrl_style);

	cfg_dcmt_modify_bat(now_path);
	app_cfg_dcmt_style();

	//创建风格,头,蓝色
	lv_style_copy(&cfg_dcmt->app_cfg_chart_style_bar, &lv_style_plain);
	cfg_dcmt->app_cfg_chart_style_bar.body.main_color=LV_COLOR_MAKE(0x3A, 0x5F, 0xCD);
	cfg_dcmt->app_cfg_chart_style_bar.body.grad_color=LV_COLOR_MAKE(0x3A, 0x5F, 0xCD);
	cfg_dcmt->app_cfg_chart_style_bar.text.color=LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);
	//创建头背景
	cfg_dcmt->app_cfg_chart_dcmt_top = lv_obj_create(cfg_dcmt->app_cfg_father_obj, NULL);
	lv_obj_set_size(cfg_dcmt->app_cfg_chart_dcmt_top, 800, 30);
	lv_obj_set_pos(cfg_dcmt->app_cfg_chart_dcmt_top,0,0);
	lv_obj_set_style(cfg_dcmt->app_cfg_chart_dcmt_top, &cfg_dcmt->app_cfg_chart_style_bar);
	//创建头文本

	cfg_dcmt->app_cfg_chart_dcmt_top_txt =  lv_label_create(cfg_dcmt->app_cfg_chart_dcmt_top, NULL);   /*Create a Label on the current screen*/
	lv_label_set_text(cfg_dcmt->app_cfg_chart_dcmt_top_txt, config_cp_lan_dcmt[str_config.en_lan][APP_CONFIG_NAME]);                  /*Modify the Label's text*/
	lv_obj_set_style(cfg_dcmt->app_cfg_chart_dcmt_top_txt, &cfg_dcmt->app_cfg_chart_style_bar);                       /*Set the new style*/
	lv_obj_set_pos(cfg_dcmt->app_cfg_chart_dcmt_top_txt, 10 , 4);
	lv_label_set_body_draw(cfg_dcmt->app_cfg_chart_dcmt_top_txt,false);

	create_page_bkrd();
	char  rootBuf[100];

    snprintf(rootBuf,100,"%s/",config_cp_lan_sys_dcmt_root[str_config.en_lan][APP_CONFIG_NAME]);

	snprintf(cfg_dcmt->buf_rename_path_top,PATH_SIZE,"%s%s",config_cp_lan_dcmt[str_config.en_lan][APP_CONFIG_NAME],rootBuf);
	lv_label_set_text(cfg_dcmt->app_cfg_chart_dcmt_top_txt, cfg_dcmt->buf_rename_path_top);
	cfg_dcmt_create_list(now_path,rootBuf);
}


static void app_cfg_dcmt_delect_list(void)//删除当前链表
{
	cfg_dcmt_list *temp;
	int i_i;
	for (i_i=0;i_i < cfg_dcmt->i;i_i ++)
	{
		temp = cfg_dcmt->dcmt_list_head_ptr;
		cfg_dcmt->dcmt_list_head_ptr = cfg_dcmt->dcmt_list_head_ptr->next;
		free(temp);
	}
//	printf_str("i_i = %d;i = %d;\n",i_i,i);
	cfg_dcmt->i = 1;
	cfg_dcmt->i_file = 1;
}


void cfg_dcmt_create_list(char * now_path , char * relative_path )//cfg_dcmt_list//创建新的链表/
{
	cfg_dcmt_modify_bat(now_path);
	snprintf(cfg_dcmt->buf_prev_path,PATH_SIZE,"%s",now_path);
	snprintf(cfg_dcmt->buf_prev_relapath,PATH_SIZE,"%s",relative_path);
//	printf_str("%s\n",relative_path);
    int file_size = 0;//文件大小
	char file_size_c[9];//文件大小转字符串
	struct dirent * now_dir;//当前dir
	struct stat sb_property;//属性结构体
	char file_buf[PATH_SIZE];//文件临时
	char buf_file_name_temp[OBJ_NUM_LIST][PATH_SIZE];//存储排序后的文件及文件夹名称
	lv_obj_t *dcmt_background[OBJ_NUM_LIST];
	lv_obj_t *dcmt_bckSymbol[OBJ_NUM_LIST];
	lv_obj_t *dcmt_disp_obj[OBJ_NUM_LIST];
	lv_obj_t *dcmt_disp_obj_property[OBJ_NUM_LIST];
	int base_y_pos = 16;//基本对象位置-->Y
	int base_y_pos_add = 31;//对象偏移位置
	dcmt_background[0] = lv_obj_create(cfg_dcmt->dcmt_page_bkrd, NULL);//创建基本目录的背景
	lv_obj_set_size(dcmt_background[0],800,30);
	lv_obj_set_style(dcmt_background[0], &cfg_dcmt->app_cfg_background_style);
	lv_obj_set_pos(dcmt_background[0],0,0);

	dcmt_bckSymbol[0] = lv_label_create(dcmt_background[0],NULL);//创建基本目录的内容
	lv_label_set_text(dcmt_bckSymbol[0], FILE_MIG);
	lv_obj_set_style(dcmt_bckSymbol[0], &cfg_dcmt->app_cfg_filebkrd_style);
	lv_obj_set_pos(dcmt_bckSymbol[0], 20 , 3);

	char  rootBuf[100];
	snprintf(rootBuf,100,"%s/",config_cp_lan_sys_dcmt_root[str_config.en_lan][APP_CONFIG_NAME]);

	dcmt_disp_obj[0] = lv_label_create(dcmt_background[0],NULL);//创建基本目录的内容
	lv_label_set_text(dcmt_disp_obj[0],rootBuf);
	lv_obj_set_style(dcmt_disp_obj[0], &cfg_dcmt->app_cfg_txtbkrd_style);
	lv_obj_align(dcmt_disp_obj[0],dcmt_bckSymbol[0],LV_ALIGN_OUT_RIGHT_MID,20,0);


	cfg_dcmt_list *p,*t;
	cfg_dcmt_list *head;
	head=(cfg_dcmt_list *)malloc(sizeof(cfg_dcmt_list));//
	memset(head, 0, sizeof(cfg_dcmt_list));
	p = head;
	t = p;
	p->obj_background = dcmt_background[0];
	snprintf(p->file_path,PATH_SIZE,"%s",now_dcmt_str.now_path);//./gui/app_config/
//	snprintf(p->file_path,PATH_SIZE,"%s","./gui/app_config/");//./gui/app_config/
	snprintf(p->relative_path,PATH_SIZE,"%s",rootBuf);
	snprintf(p->file_name,PATH_SIZE,"%s",config_cp_lan_sys_dcmt_root[str_config.en_lan][APP_CONFIG_NAME]);

	p->file_type = FILE_TYPE_FOLDER;
	p->funok = NULL;
	p->ishead_isEnd = 1;
	DIR *opendir_ptr = opendir(now_path);//打开文件
	if(opendir_ptr == NULL) {
		goto close_open;
	}
//	buf_file_name_temp
	while((now_dir = readdir(opendir_ptr)) != NULL)//读取文件夹
	{
		if((strcmp(now_dir->d_name,"..") == 0) || (strcmp(now_dir->d_name,".") == 0))
		{

		}
		else if(now_dir->d_type == FILE_TYPE_FOLDER)
		{
			snprintf(buf_file_name_temp[cfg_dcmt->i],PATH_SIZE,"%s",now_dir->d_name);
//			buf_file_name_temp[i] = now_dir->d_name;
			cfg_dcmt->i = cfg_dcmt->i +1;//缓存总数量
			cfg_dcmt->i_file = cfg_dcmt->i_file + 1;//缓存文件夹的数量
		}
	}
	closedir(opendir_ptr);//关闭文件

	opendir_ptr = opendir(now_path);//再次打开
	//	buf_file_name_temp
		while((now_dir = readdir(opendir_ptr)) != NULL)//读取文件
		{
			if((strcmp(now_dir->d_name,"..") == 0) || (strcmp(now_dir->d_name,".") == 0))
			{

			}
			else if(now_dir->d_type != FILE_TYPE_FOLDER)
			{
				snprintf(buf_file_name_temp[cfg_dcmt->i],PATH_SIZE,"%s",now_dir->d_name);
//				buf_file_name_temp[i] = now_dir->d_name;
				cfg_dcmt->i = cfg_dcmt->i +1;//缓存总数量
			}
		}
	close_open:
	closedir(opendir_ptr);//关闭文件
	int j;
	for (j = 1; j < cfg_dcmt->i; j++)//显示
	{
		dcmt_background[j] = lv_obj_create(cfg_dcmt->dcmt_page_bkrd, NULL);
		lv_obj_set_size(dcmt_background[j],802,30);
		lv_obj_set_style(dcmt_background[j], &cfg_dcmt->app_cfg_filebkrd_style);
		lv_obj_set_pos(dcmt_background[j],0,base_y_pos + j * base_y_pos_add);
		if(j < cfg_dcmt->i_file)//创建文件夹的对象,显示
		{

			dcmt_bckSymbol[j] = lv_label_create(dcmt_background[j],NULL);//创建基本目录的内容
			lv_label_set_text(dcmt_bckSymbol[j], FILE_MIG);
			lv_obj_set_style(dcmt_bckSymbol[j], &cfg_dcmt->app_cfg_filebkrd_style);
			lv_obj_set_pos(dcmt_bckSymbol[j], 20 , 3);

			snprintf(file_buf,PATH_SIZE,"%s/",buf_file_name_temp[j]);
			dcmt_disp_obj[j] = lv_label_create(dcmt_background[j],NULL);
			lv_label_set_text(dcmt_disp_obj[j], file_buf);                  /*Modify the Label's text*/
			lv_obj_set_style(dcmt_disp_obj[j], &cfg_dcmt->app_cfg_txtbkrd_style);                       /*Set the new style*/
			lv_obj_align(dcmt_disp_obj[j],dcmt_bckSymbol[j],LV_ALIGN_OUT_RIGHT_MID,20,0);

			p=(cfg_dcmt_list *)malloc(sizeof(cfg_dcmt_list));
			memset(p, 0, sizeof(cfg_dcmt_list));
			t->next = p;
			p->prev = t;
			t = p;
			p->file_type = FILE_TYPE_FOLDER;
			p->obj_background = dcmt_background[j];
			p->ishead_isEnd = 0;
			snprintf(p->file_path,PATH_SIZE,"%s%s/",now_path,buf_file_name_temp[j]);
			snprintf(p->relative_path,PATH_SIZE,"%s%s/",relative_path,buf_file_name_temp[j]);
			snprintf(p->file_name,PATH_SIZE,"%s",buf_file_name_temp[j]);
		}
		else//创建文件的对象,显示
		{
			dcmt_bckSymbol[j] = lv_label_create(dcmt_background[j],NULL);//创建基本目录的内容
			lv_label_set_text(dcmt_bckSymbol[j], FILE_TXT);
			lv_obj_set_style(dcmt_bckSymbol[j], &cfg_dcmt->app_cfg_filebkrd_style);
			lv_obj_set_pos(dcmt_bckSymbol[j], 20 , 3);

			snprintf(file_buf,PATH_SIZE,"%s",buf_file_name_temp[j]);
			dcmt_disp_obj[j] = lv_label_create(dcmt_background[j],NULL);
			lv_label_set_text(dcmt_disp_obj[j], file_buf);                  /*Modify the Label's text*/
			lv_obj_set_style(dcmt_disp_obj[j], &cfg_dcmt->app_cfg_txtbkrd_style);                       /*Set the new style*/
			lv_obj_align(dcmt_disp_obj[j],dcmt_bckSymbol[j],LV_ALIGN_OUT_RIGHT_MID,20,0);


			snprintf(file_buf,PATH_SIZE,"%s%s",now_path,buf_file_name_temp[j]);//获取绝对路径
			lstat(file_buf,&sb_property);//获取文件属性
			if((sb_property.st_size > 1000) && sb_property.st_size < 1000000)//判断是否大于1K
			{
				file_size = sb_property.st_size / 1000;
				snprintf(file_size_c,9,"%4dKB",file_size);
				//file_size
			}
			else if((sb_property.st_size > 1000000) && sb_property.st_size < 1000000000)//判断是否大于1M
			{
				file_size = sb_property.st_size / 1000000;
				snprintf(file_size_c,9,"%4dMB",file_size);
			}
			else if((sb_property.st_size > 1000000000) && sb_property.st_size < 1000000000000)//判断是否大于1M
			{
				file_size = sb_property.st_size / 1000000000;
				snprintf(file_size_c,9,"%4dGB",file_size);
			}
			else//其他状态(默认没有大于1G 的文件)
			{
				file_size = sb_property.st_size ;
				snprintf(file_size_c,9,"%4dB",file_size);
			}
//			struct tm *str_tm = localtime(&sb_property.st_atime);//获取文件最后修改的时间
//			snprintf(file_buf,PATH_SIZE,"%7s %4d.%02d.%02d %02d:%02d:%02d", file_size_c,(str_tm->tm_year+1900),(str_tm->tm_mon+1),\
//					str_tm->tm_mday,str_tm->tm_hour,str_tm->tm_min,str_tm->tm_sec);//将大小,时间一起打印出来

//			time_t time_seconds = time(0);

			localtime_r(&sb_property.st_mtime, &str_tm);
			snprintf(file_buf,PATH_SIZE,"%7s %4d.%02d.%02d %02d:%02d:%02d", file_size_c,(str_tm.tm_year+1900),(str_tm.tm_mon+1),\
								str_tm.tm_mday,str_tm.tm_hour,str_tm.tm_min,str_tm.tm_sec);//将大小,时间一起打印出来

			dcmt_disp_obj_property[j] = lv_label_create(dcmt_background[j],NULL);
			lv_label_set_text(dcmt_disp_obj_property[j], file_buf);
			lv_obj_set_style(dcmt_disp_obj_property[j], &cfg_dcmt->txtkrd_style);//app_cfg_txtbkrd_style
			lv_obj_set_pos(dcmt_disp_obj_property[j], 483 , 3);

			p=(cfg_dcmt_list *)malloc(sizeof(cfg_dcmt_list));
			memset(p, 0, sizeof(cfg_dcmt_list));
			t->next = p;
			p->prev = t;
			t = p;
			p->file_type = 0;
			p->obj_background = dcmt_background[j];
			p->ishead_isEnd = 0;
			snprintf(p->file_path,PATH_SIZE,"%s%s",now_path,buf_file_name_temp[j]);
			snprintf(p->relative_path,PATH_SIZE,"%s%s",relative_path,buf_file_name_temp[j]);
			snprintf(p->file_name,PATH_SIZE,"%s",buf_file_name_temp[j]);
		}
//		lv_obj_set_hidden(dcmt_background[j],true);
	}
	/********last*****/
	head->prev = head;
	t->next = t;
	t->ishead_isEnd = 2;

//	/*************/
	cfg_dcmt->dcmt_list_end_ptr = t;
	cfg_dcmt->dcmt_list_now_ptr = head;
	cfg_dcmt->dcmt_list_head_ptr = head;
//	printf_str("i=%d,j=%d\n",i,j);
}
