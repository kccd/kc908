/*
 * statusBar.h
 *
 *  Created on: Sep 18, 2017
 *      Author: root
 */

#ifndef GUI_COMMON_STATUSBAR_H_
#define GUI_COMMON_STATUSBAR_H_

#include <stdbool.h>
#include <stdint.h>
#include "common.h"
#include "../app_interface/app_interface_config.h"
#include "../app_config/app_config.h"
/**
 * @brief warning struct
 */

#define LOOP_FOREVER 	(-100)

typedef enum
{
	WARN_S_ON,
	WARN_S_ON_WAIT,
	WARN_S_OFF_WAIT,
}warnStateEnum;
typedef struct
{
	bool 		b_isOn;
	bool 		b_isDis;
	int8_t		i8_loopCount; /// -100 means forever, can't be zero!   //LOOP_FOREVER
	uint16_t	u16_onCount;
	uint16_t	u16_offCount;
	uint16_t	u16_curCount;
	uint8_t 	u8_curloopCount;
	warnStateEnum en_state;
}warBaseStr;
typedef struct
{
	warBaseStr 	str_disBase;
	const char	*pi8_dis;
}warDisStr;
typedef struct
{
	warBaseStr 	str_buzBase;
	uint16_t	u16_freq;
}buzBaseStr;
typedef struct
{
	warDisStr	str_dis;
	buzBaseStr	str_buz;
	struct list_head str_node;
}warnStr;

typedef struct
{
    bool (*init)(void);
    void (*time_get)(void);
    void (*refresh)(void);
    void (*warn_on)(warnStr *pstr_warn, const char *str);
    void (*warn_off)(warnStr *pstr_warn);
}statusBarFuncStr;
extern statusBarFuncStr strfunc_statusBar;
extern void statusBar_strInit(void);
const char* gitpower(void);  //获取电量

void userrunmode(const char *cp_char);
//extern void statueBar_warn_Set(const char* text,uint16_t time);

extern bool GetShiftFlag(void);
extern bool GetKeyLock(void);
extern bool GetShiftFlagLock(void);
extern bool GetShiftFlagLock_other(void);



extern RunFlag GetRunflag(void);


#endif /* GUI_COMMON_STATUSBAR_H_ */
