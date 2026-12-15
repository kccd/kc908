#ifndef APP_CFG_BASIC_H
#define APP_CFG_BASIC_H
#include "stdbool.h"

typedef struct{
	lv_obj_t *txt_background;
	lv_style_t style_sb;
}cfg_lcd_test_struct;
extern cfg_lcd_test_struct * cfg_lcd_basic;

extern void app_cfg_basic(void);
extern void app_cfg_menu_bar_init_style(void);
extern void app_cfg_menu_bar_init_lab(void);
extern void cfg_basic_delect(void);
extern bool cfg_check_menu_exit(void);
extern void cfg_basic_refresh_language(void);
#endif
