#ifndef APP_CFG_SYS_ABT_H
#define APP_CFG_SYS_ABT_H
#include "app_config.h"
#include "app_cfg_common.h"
#include "app_cfg_sysset_basic.h"

 struct cfg_sysabt_list_t
{
	lv_obj_t * obj_background;
	struct cfg_sysabt_list_t *next,*prev;
};

typedef struct cfg_sysabt_list_t cfg_sysabt_list ;

extern void cfg_sys_abt_init(void);

#endif
