#ifndef APP_CFG_DCMT_BASIC_H
#define APP_CFG_DCMT_BASIC_H
#include "app_config.h"
#include "../app_interface/app_interface_config.h"
#include "app_cfg_common.h"
//#include "app_cfg_keybd.h"
#define PATH_SIZE 200
#define OBJ_NUM_LIST 500
#define FILE_TYPE_FOLDER 4
typedef struct{
	char now_path[500];
}dcmt_mag;
extern dcmt_mag now_dcmt_str;
struct cfg_dcmt_list_t
{
	uint8_t ishead_isEnd;//0->不是头，也不是尾  1->是头 2->是尾
	char file_name[PATH_SIZE];
	char file_path[PATH_SIZE];
	char relative_path[PATH_SIZE];
	int file_type;//=4 代表文件夹,=其他,代表文件
	lv_obj_t * obj_background;
	int (*funok)(void* param);
	struct cfg_dcmt_list_t *next,*prev;
};
typedef struct cfg_dcmt_list_t cfg_dcmt_list ;

extern void cfg_dcmt_ini(char * now_path);
extern bool itf_get_now_dcmt_path(dcmt_mag * path_file);
extern int cfg_dcmt_exit(void *param);//退出按键
extern void cfg_dcmt_png_exit(void);



#endif
