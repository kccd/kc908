/*
 * common.h
 *
 *  Created on: Sep 18, 2017
 *      Author: root
 */

#ifndef GUI_COMMON_COMMON_H_
#define GUI_COMMON_COMMON_H_

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
//#include "../../misc/misc.h"
#include "../../lvgl/lv_misc/lv_task.h"
#include "../../lvgl/lvgl.h"
//#include "../../misc/mem/fifo.h"
//#include "../../misc/mem/dyn_mem.h"
//#define LV_ANTIALIAS        1
#define LV_DOWNSCALE        (1 << 1) /*Set the downscaling value*/


/*----------------
 * Periodic task
 *----------------*/
#define USE_PTASK       1
#if USE_PTASK != 0
#define PTASK_IDLE_PERIOD  500  /*500*/
#define TASK_TICK_PER_SECOND (20)
#define TASK_STEP		(1000 / TASK_TICK_PER_SECOND)
#endif /*USE_PTASK*/


/**
 * @brief key value
 */
/// first level
#define KEY_NOR_NULL		(0x0f00)
#define KEY_NOR_F1_DOWN		(0x8001)
#define KEY_NOR_F2_DOWN		(0x8002)
#define KEY_NOR_F3_DOWN		(0x8003)
#define KEY_NOR_F4_DOWN		(0x8004)
#define KEY_NOR_F5_DOWN		(0x8005)
#define KEY_NOR_RFCF_DOWN	(0x8006)
#define KEY_NOR_AF_DOWN	    (0x8007)
#define KEY_NOR_MODE_DOWN	(0x8008)
#define KEY_NOR_FUNC_DOWN	(0x8009)
#define KEY_NOR_RUN_DOWN	(0x800a)
#define KEY_NOR_SUB_DOWN	(0x800b)
#define KEY_NOR_ADD_DOWN	(0x800c)
#define KEY_NOR_ONE_DOWN	(0x800d)
#define KEY_NOR_TWO_DOWN	(0x800e)
#define KEY_NOR_THREE_DOWN	(0x800f)
#define KEY_NOR_MODU_DOWN	(0x8011)
#define KEY_NOR_LEV_DOWN	(0x8012)
#define KEY_NOR_FOUR_DOWN	(0x8013)
#define KEY_NOR_FIVE_DOWN	(0x8014)
#define KEY_NOR_SIX_DOWN	(0x8015)
#define KEY_NOR_ENCODER_UP_DOWN		(0x8016)
#define KEY_NOR_ENCODER_DOWN_DOWN 	(0x8017)
#define KEY_NOR_SEVEN_DOWN	(0x8018)
#define KEY_NOR_EIGHT_DOWN	(0x8019)
#define KEY_NOR_NINE_DOWN	(0x801a)
#define KEY_NOR_POWER_DOWN	(0x801b)
#define KEY_NOR_SHIFT_DOWN	(0x801c)
#define KEY_NOR_DOT_DOWN	(0x801d)
#define KEY_NOR_ZERO_DOWN	(0x801e)
#define KEY_NOR_ENTER_DOWN	(0x801f)

#define KEY_ENCODER_UP_BASE				(30)

#define KEY_ENCODER_UP_FORWARD 			(KEY_ENCODER_UP_BASE + 1)
#define KEY_ENCODER_UP_FORWARD_MID  	(KEY_ENCODER_UP_BASE + 2)
#define KEY_ENCODER_UP_FORWARD_FAST		(KEY_ENCODER_UP_BASE + 3)

#define KEY_ENCODER_UP_BACKWARD 		(KEY_ENCODER_UP_BASE - 1)
#define KEY_ENCODER_UP_BACKWARD_MID 	(KEY_ENCODER_UP_BASE - 2)
#define KEY_ENCODER_UP_BACKWARD_FAST 	(KEY_ENCODER_UP_BASE - 3)

#define KEY_ENCODER_UP_MINIMUM 			(KEY_ENCODER_UP_BASE - 20)
#define KEY_ENCODER_UP_MAXIMUM			(KEY_ENCODER_UP_BASE + 20)

#define KEY_ENCODER_DOWN_BASE			(80)

#define KEY_ENCODER_DOWN_FORWARD 		(KEY_ENCODER_DOWN_BASE + 1)
#define KEY_ENCODER_DOWN_FORWARD_MID 	(KEY_ENCODER_DOWN_BASE + 2)
#define KEY_ENCODER_DOWN_FORWARD_FAST 	(KEY_ENCODER_DOWN_BASE + 3)

#define KEY_ENCODER_DOWN_BACKWARD 		(KEY_ENCODER_DOWN_BASE - 1)
#define KEY_ENCODER_DOWN_BACKWARD_MID 	(KEY_ENCODER_DOWN_BASE - 2)
#define KEY_ENCODER_DOWN_BACKWARD_FAST 	(KEY_ENCODER_DOWN_BASE - 3)

#define KEY_ENCODER_DOWN_MINIMUM 		(KEY_ENCODER_DOWN_BASE - 20)
#define KEY_ENCODER_DOWN_MAXIMUM		(KEY_ENCODER_DOWN_BASE + 20)


#define KEY_ENCODER_USER_BASE			(130)

#define KEY_ENCODER_USER_FORWARD 		(KEY_ENCODER_USER_BASE + 1)
#define KEY_ENCODER_USER_FORWARD_MID 		(KEY_ENCODER_USER_BASE + 2)
#define KEY_ENCODER_USER_FORWARD_FAST 		(KEY_ENCODER_USER_BASE + 3)

#define KEY_ENCODER_USER_BACKWARD 		(KEY_ENCODER_USER_BASE - 1)
#define KEY_ENCODER_USER_BACKWARD_MID 		(KEY_ENCODER_USER_BASE - 2)
#define KEY_ENCODER_USER_BACKWARD_FAST 		(KEY_ENCODER_USER_BASE - 3)

#define KEY_ENCODER_USER_MINIMUM 		(KEY_ENCODER_USER_BASE - 20)
#define KEY_ENCODER_USER_MAXIMUM		(KEY_ENCODER_USER_BASE + 20)
/// second level
#define KEY_MUX_F1_DOWN		(0x8021)
#define KEY_MUX_F2_DOWN		(0x8022)
#define KEY_MUX_F3_DOWN		(0x8023)
#define KEY_MUX_F4_DOWN		(0x8024)
#define KEY_MUX_F5_DOWN		(0x8025)
#define KEY_MUX_RFCF_DOWN	(0x8026)
#define KEY_MUX_AF_DOWN	    (0x8027)
#define KEY_MUX_MODE_DOWN	(0x8028)
#define KEY_MUX_FUNC_DOWN	(0x8029)
#define KEY_MUX_RUN_DOWN	(0x802a)
#define KEY_MUX_SUB_DOWN	(0x802b)
#define KEY_MUX_ADD_DOWN	(0x802c)
#define KEY_MUX_ONE_DOWN	(0x802d)
#define KEY_MUX_TWO_DOWN	(0x802e)
#define KEY_MUX_THREE_DOWN	(0x802f)
#define KEY_MUX_MODU_DOWN	(0x8031)
#define KEY_MUX_LEV_DOWN	(0x8032)
#define KEY_MUX_FOUR_DOWN	(0x8033)
#define KEY_MUX_FIVE_DOWN	(0x8034)
#define KEY_MUX_SIX_DOWN	(0x8035)
#define KEY_MUX_ENCODER_UP_DOWN		(0x8036)
#define KEY_MUX_ENCODER_DOWN_DOWN 	(0x8037)
#define KEY_MUX_SEVEN_DOWN	(0x8038)
#define KEY_MUX_EIGHT_DOWN	(0x8039)
#define KEY_MUX_NINE_DOWN	(0x803a)
#define KEY_MUX_POWER_DOWN	(0x803b)
#define KEY_MUX_SHIFT_DOWN	(0x803c)
#define KEY_MUX_DOT_DOWN	(0x803d)
#define KEY_MUX_ZERO_DOWN	(0x803e)
#define KEY_MUX_ENTER_DOWN	(0x803f)

/// long key
#define KEY_NOR_F1_LONG		(0x4001)
#define KEY_NOR_F2_LONG		(0x4002)
#define KEY_NOR_F3_LONG		(0x4003)
#define KEY_NOR_F4_LONG		(0x4004)
#define KEY_NOR_F5_LONG		(0x4005)
#define KEY_NOR_RFCF_LONG	(0x4006)
#define KEY_NOR_AF_LONG	    (0x4007)
#define KEY_NOR_MODE_LONG	(0x4008)
#define KEY_NOR_FUNC_LONG	(0x4009)
#define KEY_NOR_RUN_LONG	(0x400a)
#define KEY_NOR_SUB_LONG	(0x400b)
#define KEY_NOR_ADD_LONG	(0x400c)
#define KEY_NOR_ONE_LONG	(0x400d)
#define KEY_NOR_TWO_LONG	(0x400e)
#define KEY_NOR_THREE_LONG	(0x400f)
#define KEY_NOR_MODU_LONG	(0x4011)
#define KEY_NOR_LEV_LONG	(0x4012)
#define KEY_NOR_FOUR_LONG	(0x4013)
#define KEY_NOR_FIVE_LONG	(0x4014)
#define KEY_NOR_SIX_LONG	(0x4015)
#define KEY_NOR_ENCODER_UP_LONG		(0x4016)
#define KEY_NOR_ENCODER_DOWN_LONG 	(0x4017)
#define KEY_NOR_SEVEN_LONG	(0x4018)
#define KEY_NOR_EIGHT_LONG	(0x4019)
#define KEY_NOR_NINE_LONG	(0x401a)
#define KEY_NOR_POWER_LONG	(0x401b)
#define KEY_NOR_SHIFT_LONG	(0x401c)
#define KEY_NOR_DOT_LONG	(0x401d)
#define KEY_NOR_ZERO_LONG	(0x401e)
#define KEY_NOR_ENTER_LONG	(0x401f)

/// continue key
#define KEY_NOR_F1_CONTINUE		(0x2001)
#define KEY_NOR_F2_CONTINUE		(0x2002)
#define KEY_NOR_F3_CONTINUE		(0x2003)
#define KEY_NOR_F4_CONTINUE		(0x2004)
#define KEY_NOR_F5_CONTINUE		(0x2005)
#define KEY_NOR_RFCF_CONTINUE	(0x2006)
#define KEY_NOR_AF_CONTINUE	    (0x2007)
#define KEY_NOR_MODE_CONTINUE	(0x2008)
#define KEY_NOR_FUNC_CONTINUE	(0x2009)
#define KEY_NOR_RUN_CONTINUE	(0x200a)
#define KEY_NOR_SUB_CONTINUE	(0x200b)
#define KEY_NOR_ADD_CONTINUE	(0x200c)
#define KEY_NOR_ONE_CONTINUE	(0x200d)
#define KEY_NOR_TWO_CONTINUE	(0x200e)
#define KEY_NOR_THREE_CONTINUE	(0x200f)
#define KEY_NOR_MODU_CONTINUE	(0x2011)
#define KEY_NOR_LEV_CONTINUE	(0x2012)
#define KEY_NOR_FOUR_CONTINUE	(0x2013)
#define KEY_NOR_FIVE_CONTINUE	(0x2014)
#define KEY_NOR_SIX_CONTINUE	(0x2015)
#define KEY_NOR_ENCODER_UP_CONTINUE		(0x2016)
#define KEY_NOR_ENCODER_DOWN_CONTINUE 	(0x2017)
#define KEY_NOR_SEVEN_CONTINUE	(0x2018)
#define KEY_NOR_EIGHT_CONTINUE	(0x2019)
#define KEY_NOR_NINE_CONTINUE	(0x201a)
#define KEY_NOR_POWER_CONTINUE	(0x201b)
#define KEY_NOR_SHIFT_CONTINUE	(0x201c)
#define KEY_NOR_DOT_CONTINUE	(0x201d)
#define KEY_NOR_ZERO_CONTINUE	(0x201e)
#define KEY_NOR_ENTER_CONTINUE	(0x201f)


#define KEY_NOR_SPAN_DOWN       (0x8042)
#define KEY_NOR_SPAN_LONG       (0x4042)
#define KEY_NOR_SPAN_CONTINUE   (0x2042)
#define KEY_MUX_SPAN_DOWN   (0x8062)


#define KEY_NOR_MARK_DOWN       (0x8043)
#define KEY_NOR_MARK_LONG       (0x4043)
#define KEY_NOR_MARK_CONTINUE   (0x2043)
#define KEY_MUX_MARK_DOWN   (0x8063)

#define KEY_NOR_USER1_DOWN       (0x8044)
#define KEY_NOR_USER1_LONG       (0x4044)
#define KEY_NOR_USER1_CONTINUE   (0x2044)
#define KEY_MUX_USER1_DOWN   (0x8064)

#define KEY_NOR_USER2_DOWN       (0x8045)
#define KEY_NOR_USER2_LONG       (0x4045)
#define KEY_NOR_USER2_CONTINUE   (0x2045)
#define KEY_MUX_USER2_DOWN   (0x8065)

#define KEY_NOR_ENCODER_USER_DOWN		(0x8047)
#define KEY_NOR_ENCODER_USER_LONG		(0x4047)
#define KEY_NOR_ENCODER_USER_CONTINUE		(0x2047)

typedef struct
{
    bool (*init)(void);
    void (*key_push)(uint16_t u16_keyVal);
    void (*speed_push)(uint16_t speed);
    void (*delay_do_fun)(void);
    uint16_t (*key_val)(void);
}commonFuncStr;
extern commonFuncStr strfunc_common;



typedef struct
{
	bool (*delappfun)(void* par);
	void (*restorefun)(void* par);
	bool (*pwroff_param_save)(void);
}str_delresapp;
extern str_delresapp delresappfun;

extern void common_strInit(void);
bool common_init(void);

typedef enum
{
	RUN = 1,
	TIMEOUT,
	EXIT,
}RunFlag;

typedef struct
{
	bool RX;
	bool TX;
}RF_PORT;

typedef struct
{
	RF_PORT	P1;
	RF_PORT P2;
}str_status_port;
extern str_status_port *status_port;

typedef struct
{
    uint16_t u16_key;
    int16_t   encoder_up;
    int16_t   encoder_down;
    int16_t   encoder_user;
    int8_t   addkey_speed;
    int8_t   subkey_speed;
}userInputStr;

typedef enum
{
	SPECTRUM = 1,
	RECEIVER,
	SOURCE,
	CONFIG,
	VNA,
	INTERFEROMETER,
	TRANSMITTER = 8,  /* 7 is retired. Keep persisted mode IDs stable. */
	NONE_UI,
	TRANSCEIVER,
}UI_STATUS;

extern UI_STATUS CUR_UI_STATUS;

RunFlag*  Setunflag(RunFlag val);
RunFlag GetRunflag(void);

extern uint8_t common_encoder_up_value(void);
extern uint8_t common_encoder_down_value(void);
extern uint8_t common_addkey_speed_value(void);
extern uint8_t common_subkey_speed_value(void);

#endif /* GUI_COMMON_COMMON_H_ */
