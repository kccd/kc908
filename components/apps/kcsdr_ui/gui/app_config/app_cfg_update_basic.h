#ifndef APP_CFG_UPDATE_BASIC_H
#define APP_CFG_UPDATE_BASIC_H
#include "../app_interface/app_interface_config.h"
#include "app_cfg_common.h"


extern void cfg_update_system_init(void);
extern bool itf_get_update_ver_ifm(uint32_t *addr ,languageEnum language);
extern int cfg_update_menu_exit(void*param);
#endif
