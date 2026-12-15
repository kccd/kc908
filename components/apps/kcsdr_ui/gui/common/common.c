#include "common.h"
#include "statusBar.h"
#include "menuBar.h"
#include "appBar.h"
#include "list.h"
#include "../app_config/app_config.h"
#include "../app_interferometer/app_interferometer.h"
#include "../app_receiver/app_receiver.h"
#include "../app_source/app_source.h"
#include "../app_spec/app_spec.h"
#include "../app_transceiver/app_transceiver.h"
#include "../app_vna/app_vna.h"
#include "../app_compass/app_compass.h"
#include "../app_transmitter/app_transmitter.h"
#include "fifo.h"

#define COMMON_DBG

#define userfifo 1

#ifdef COMMON_DBG
#define COMMON_TRACE printf_str
#else
#define COMMON_TRACE(...)
#define NDEBUG
#endif

#include <assert.h>

typedef struct
{
	userInputStr str_input;
}commonStr;
str_delresapp delresappfun;
commonFuncStr 	strfunc_common;
static commonStr		str_common;

str_status_port *status_port = NULL;

/**
 * @brief user input scan
 */
static fifo_t str_keyFifo;
static fifo_t speed_fifo;
static lv_task_t *pstr_task_userInput;
#define KEY_BUFFER_SIZE	(5)
uint16_t keytemp = 0;

UI_STATUS CUR_UI_STATUS = NONE_UI;


static uint16_t common_getKey(void);
static void common_task_userInput(void *paramter)
{
	common_getKey();
	strfunc_statusBar.time_get();
}

static void common_inputScanInit(void)
{
	uint16_t *pu16_keyBuf = (uint16_t *)lv_mem_alloc(sizeof(uint16_t) * KEY_BUFFER_SIZE);   //动态内存分配
	assert(pu16_keyBuf != NULL);
	uint16_t *speed_buf = (uint16_t *)lv_mem_alloc(sizeof(uint16_t) * KEY_BUFFER_SIZE);   //动态内存分配
	assert(speed_buf != NULL);

	fifo_init(&str_keyFifo, (void *)pu16_keyBuf, sizeof(uint16_t), KEY_BUFFER_SIZE);
    fifo_init(&speed_fifo, (void *)speed_buf, sizeof(uint16_t), KEY_BUFFER_SIZE);
#if __SIZEOF_POINTER__ == 8
	pstr_task_userInput = lv_task_create(common_task_userInput, 5, LV_TASK_PRIO_HIGHEST, NULL);
#else
//	pstr_task_userInput = lv_task_create(common_task_userInput, 5, LV_TASK_PRIO_HIGH, NULL);
#endif
}

static void common_pushKey(uint16_t u16_keyval)
{
#if userfifo
	static int num = 0;
	num++;
	fifo_push(&str_keyFifo, (const void *)&u16_keyval);    //将项目添加到FIFO
	//printf_str("write fifo num = %d\n",num);
#else
	keytemp = u16_keyval;
#endif
}
static void common_push_speed(uint16_t speed)
{
#if userfifo
	static int num = 0;
	num++;
	fifo_push(&speed_fifo, (const void *)&speed);    //将项目添加到FIFO
	//printf_str("write fifo num = %d\n",num);
#else
	keytemp = u16_keyval;
#endif
}

static uint16_t common_getKey(void)
{
	uint16_t u16_key;
	//static int num = 0;
#if userfifo
	if(fifo_pop(&str_keyFifo, &u16_key) == false)   //从FIFO读取数据
	{
		str_common.str_input.u16_key = KEY_NOR_NULL;
	}
	else
	{
		str_common.str_input.u16_key = u16_key;
		str_common.str_input.encoder_up = 0;
		str_common.str_input.encoder_down = 0;
        str_common.str_input.encoder_user = 0;

		if((u16_key >= KEY_ENCODER_UP_MINIMUM) &&
		   (u16_key <= KEY_ENCODER_UP_MAXIMUM))
		{
			str_common.str_input.encoder_up = u16_key - KEY_ENCODER_UP_BASE;
			str_common.str_input.u16_key = KEY_ENCODER_UP_FORWARD;

			if(str_common.str_input.encoder_up < 0)
			{
				str_common.str_input.encoder_up = 0 - str_common.str_input.encoder_up;
				str_common.str_input.u16_key = KEY_ENCODER_UP_BACKWARD;
			}
			// printf_str("encoder up = %d\n", str_common.str_input.encoder_up);
		}
		else if((u16_key >= KEY_ENCODER_DOWN_MINIMUM) &&
			(u16_key <= KEY_ENCODER_DOWN_MAXIMUM))
		{
			str_common.str_input.encoder_down = u16_key - KEY_ENCODER_DOWN_BASE;
			str_common.str_input.u16_key = KEY_ENCODER_DOWN_FORWARD;

			if(str_common.str_input.encoder_down < 0)
			{
				str_common.str_input.encoder_down = 0 - str_common.str_input.encoder_down;
				str_common.str_input.u16_key = KEY_ENCODER_DOWN_BACKWARD;
			}
			// printf_str("encoder down = %d\n", str_common.str_input.encoder_down);
		}
		else if((u16_key >= KEY_ENCODER_USER_MINIMUM) &&
			(u16_key <= KEY_ENCODER_USER_MAXIMUM))
		{
			str_common.str_input.encoder_user = u16_key - KEY_ENCODER_USER_BASE;
			str_common.str_input.u16_key = KEY_ENCODER_USER_FORWARD;

			if(str_common.str_input.encoder_user < 0)
			{
				str_common.str_input.encoder_user = 0 - str_common.str_input.encoder_user;
				str_common.str_input.u16_key = KEY_ENCODER_USER_BACKWARD;
			}
			// printf_str("encoder user = %d\n", str_common.str_input.encoder_user);
		}

        uint16_t speed;

        fifo_pop(&speed_fifo, &speed);

        str_common.str_input.addkey_speed = speed >> 8;
        str_common.str_input.subkey_speed = speed & 0xff;
		//num++;
		//printf_str("read point = %d\n",str_keyFifo.rp);
		//printf_str("write point = %d\n",str_keyFifo.wp);
//		printf_str("key val = %X\n",u16_key);
//
//		if(u16_key == KEY_NOR_USER2_DOWN)
//		{
//			u16_key = KEY_NOR_USER2_CONTINUE;
//		}
		// printf_str("key val = %X\n",u16_key);
		//printf_str("down num = %d\n",num);
		//if(num % 2 == 0) printf_str("@@@@@@@@@@@@@@@@\n");
	}

#else
	str_common.str_input.u16_key = keytemp;
	if(keytemp != KEY_NOR_NULL)
	{
		num++;
		printf_str("down num = %d\n",num);
		if(num % 2 == 0) printf_str("@@@@@@@@@@@@@@@@\n");
		keytemp = KEY_NOR_NULL;
	}
#endif

#if 0
	switch(u16_key)
	{
        case KEY_NOR_F1_DOWN:printf_str("f1 down!\n");                        break;
        case KEY_NOR_F2_DOWN:printf_str("f2 down!\n");                        break;
        case KEY_NOR_F3_DOWN:printf_str("f3 down!\n");                        break;
        case KEY_NOR_F4_DOWN:printf_str("f4 down!\n");                        break;
        case KEY_NOR_F5_DOWN:printf_str("f5 down!\n");                        break;
        case KEY_NOR_RFCF_DOWN:printf_str("rfcf down!\n");                    break;
        case KEY_NOR_AF_DOWN:printf_str("af down!\n");                        break;
        case KEY_NOR_MODE_DOWN:printf_str("mode down!\n");                    break;
        case KEY_NOR_FUNC_DOWN:printf_str("func down!\n");                    break;
        case KEY_NOR_RUN_DOWN:printf_str("run down!\n");                      break;
        case KEY_NOR_SUB_DOWN:printf_str("sub down!\n");                      break;
        case KEY_NOR_ADD_DOWN:printf_str("add down!\n");                      break;
        case KEY_NOR_ONE_DOWN:printf_str("one down!\n");                      break;
        case KEY_NOR_TWO_DOWN:printf_str("two down!\n");                      break;
        case KEY_NOR_THREE_DOWN:printf_str("three down!\n");                  break;
        case KEY_NOR_MODU_DOWN :printf_str("modu down!\n");                   break;
        case KEY_NOR_LEV_DOWN  :printf_str("lev down!\n");                    break;
        case KEY_NOR_FOUR_DOWN :printf_str("four down!\n");                   break;
        case KEY_NOR_FIVE_DOWN :printf_str("five down!\n");                   break;
        case KEY_NOR_SIX_DOWN:printf_str("six down!\n");                      break;
        case KEY_NOR_ENCODER_UP_DOWN:printf_str("encoder <up> down!\n");      break;
        case KEY_NOR_ENCODER_DOWN_DOWN:printf_str("encoder <down> down!\n");  break;
        case KEY_NOR_SEVEN_DOWN:printf_str("seven down!\n");                  break;
        case KEY_NOR_EIGHT_DOWN	:printf_str("eight down!\n");                 break;
        case KEY_NOR_NINE_DOWN	:printf_str("nine down!\n");                  break;
        case KEY_NOR_POWER_DOWN:printf_str("power down!\n");                  break;
        case KEY_NOR_SHIFT_DOWN:printf_str("shift down!\n");                  break;
        case KEY_NOR_DOT_DOWN:printf_str("dot down!\n");                      break;
        case KEY_NOR_ZERO_DOWN:printf_str("zero down!\n");                    break;
        case KEY_NOR_ENTER_DOWN:printf_str("enter down!\n");                  break;

		case KEY_NOR_F1_LONG:printf_str("long f1 down!\n");                        break;
        case KEY_NOR_F2_LONG:printf_str("long f2 down!\n");                        break;
        case KEY_NOR_F3_LONG:printf_str("long f3 down!\n");                        break;
        case KEY_NOR_F4_LONG:printf_str("long f4 down!\n");                        break;
        case KEY_NOR_F5_LONG:printf_str("long f5 down!\n");                        break;
        case KEY_NOR_RFCF_LONG:printf_str("long rfcf down!\n");                    break;
        case KEY_NOR_AF_LONG:printf_str("long af down!\n");                        break;
        case KEY_NOR_MODE_LONG:printf_str("long mode down!\n");                    break;
        case KEY_NOR_FUNC_LONG:printf_str("long func down!\n");                    break;
        case KEY_NOR_RUN_LONG:printf_str("long run down!\n");                      break;
        case KEY_NOR_SUB_LONG:printf_str("long sub down!\n");                      break;
        case KEY_NOR_ADD_LONG:printf_str("long add down!\n");                      break;
        case KEY_NOR_ONE_LONG:printf_str("long one down!\n");                      break;
        case KEY_NOR_TWO_LONG:printf_str("long two down!\n");                      break;
        case KEY_NOR_THREE_LONG:printf_str("long three down!\n");                  break;
        case KEY_NOR_MODU_LONG :printf_str("long modu down!\n");                   break;
        case KEY_NOR_LEV_LONG  :printf_str("long lev down!\n");                    break;
        case KEY_NOR_FOUR_LONG :printf_str("long four down!\n");                   break;
        case KEY_NOR_FIVE_LONG :printf_str("long five down!\n");                   break;
        case KEY_NOR_SIX_LONG:printf_str("long six down!\n");                      break;
        case KEY_NOR_ENCODER_UP_LONG:printf_str("long encoder <up> down!\n");      break;
        case KEY_NOR_ENCODER_DOWN_LONG:printf_str("long encoder <down> down!\n");  break;
        case KEY_NOR_SEVEN_LONG:printf_str("long seven down!\n");                  break;
        case KEY_NOR_EIGHT_LONG	:printf_str("long eight down!\n");                 break;
        case KEY_NOR_NINE_LONG	:printf_str("long nine down!\n");                  break;
        case KEY_NOR_POWER_LONG:printf_str("long power down!\n");                  break;
        case KEY_NOR_SHIFT_LONG:printf_str("long shift down!\n");                  break;
        case KEY_NOR_DOT_LONG:printf_str("long dot down!\n");                      break;
        case KEY_NOR_ZERO_LONG:printf_str("long zero down!\n");                    break;
        case KEY_NOR_ENTER_LONG:printf_str("long enter down!\n");                  break;

        default:break;
	}
#endif

	return u16_key;
}
/**
 * 函数名： Setunflag
 * 描述  ： 设置运行标志
 * 参数  ： val 可以时联合体 RunFlag 的取值
 * 返回值： 返回标志变量 runflag  的地址
 */
static RunFlag runflag = RUN;
RunFlag*  Setunflag(RunFlag val)
{
	runflag = val;
	if(runflag == RUN)  COMMON_TRACE("run\n");
	else if(runflag == TIMEOUT) COMMON_TRACE("time out\n");
	else if(runflag == EXIT) COMMON_TRACE("EXIT");
	return &runflag;
}

/**
 * 函数名： GetRunflag
 * 描述  ： 获取运行标志
 * 参数  ： 空参数
 * 返回值： 无返回值
 */
RunFlag GetRunflag(void)
{
	return runflag;
}
/******* end of task user input*****/

/**
 * @brief system warning display task
 */
/******* end of task warning display ****/

/**
 * @brief user UI task
 */
static lv_task_t *pstr_task_ui;
static void common_ui_statusBar(void)
{
	strfunc_statusBar.refresh();
}
static void common_ui_menuBar(void)
{
	strfunc_menuBar.refresh();
}
extern void clear_vol_obj(void);
extern void clear_volStatus_obj(void);
extern void recvGetRecordstatus(void);
extern void cfgGetUsb30Status(void);
void get_ui_refresh_cnt(void);

static void common_ui_app(void)
{
	strfunc_appBar.refresh(&runflag);
	clear_vol_obj();
	clear_volStatus_obj();
	recvGetRecordstatus();
	cfgGetUsb30Status();

	get_ui_refresh_cnt();
}

static uint8_t ui_refresh_cnt = 0;
static uint8_t get_now_cnt = 0;
static bool stop_get_cnt_flag = false;

void get_ui_refresh_cnt(void)
{
	if(stop_get_cnt_flag == false)
	{
		get_now_cnt = ui_refresh_cnt;
	}
//	printf_str("get_now_cnt1 = %d\n",get_now_cnt);
	if(strfunc_common.delay_do_fun != NULL)
	{
//		printf_str("get_now_cnt2 = %d\n",get_now_cnt);
		stop_get_cnt_flag = true;
		if(get_now_cnt != ui_refresh_cnt)
		{
//			printf_str("get_now_cnt3 = %d\n",get_now_cnt);
			strfunc_common.delay_do_fun();
			strfunc_common.delay_do_fun = NULL;
			stop_get_cnt_flag = false;
		}
	}

	if(ui_refresh_cnt < 3)
	{
		ui_refresh_cnt++;
	}
	else
	{
		ui_refresh_cnt = 0;
	}
}
static void common_ui_runtime()
{
	strfunc_app_config.runtime();
}
#include <sys/time.h>
#define TIME_DEBUG1 0
static void common_task_UI(void *parameter)
{

#if TIME_DEBUG1
	struct timeval t_start;
	struct timeval end;
	gettimeofday(&t_start,NULL);
#endif
#if __SIZEOF_POINTER__ == 4
	common_task_userInput(NULL);
#endif
	common_ui_statusBar();
	common_ui_menuBar();
	common_ui_app();
	common_ui_runtime();
#if TIME_DEBUG1
    gettimeofday(&end,NULL);
    unsigned long cus_timer = 1000000 * (end.tv_sec - t_start.tv_sec) + end.tv_usec - t_start.tv_usec;
    printf_str("common refr time is %luuS\n",cus_timer);
#endif
}
void refreshUI(void)
{
	common_ui_statusBar();
//	common_ui_runtime();
//	common_task_UI(NULL);
}
extern void app_cfg_sys_init_set(void);
static void common_uiInit(void)
{

	/// common function
	list_strInit();
	strfunc_list.init();
	/// display function
	statusBar_strInit();
	strfunc_statusBar.init();
	itf_get_KC908Freq(&KC908FreqRange);

	/// app initialize
	/// @warn must before menu initialize
	strfunc_app_config.init();   //未分配按钮
	strfunc_app_spec.init();
	strfunc_app_receiver.init();
//	strfunc_app_transceiver.init();
	strfunc_app_source.init();
//	strfunc_app_vna.init();         //未分配按钮
	strfunc_app_interferometer.init();  //未分配按钮
	strfunc_app_cps.init();
	strfunc_app_tx.init();  //未分配按钮


	app_cfg_sys_init_set();

	menuBar_strInit();
	strfunc_menuBar.init();

	appBar_strInit();
	strfunc_appBar.init();

	pstr_task_ui = lv_task_create(common_task_UI,5, LV_TASK_PRIO_HIGHEST, NULL);  //TASK_STEP * 1

}
/****** end of task UI *******/
#include "./../app_config/app_cfg_sysset_basic.h"
extern cfg_all_set_value cfg_set_value;

bool common_init(void)
{
	bool b_return = true;

	/// initialize app data structure
    app_config_strInit();
    app_spec_strInit();
    app_receiver_strInit();
//    app_transceiver_strInit();
    app_source_strInit();
//    app_vna_strInit();
    app_interferometer_strInit();
    app_cps_strInit();
    app_tx_strInit();

    /// initialize user input scan
    common_inputScanInit();
    /// initialize UI
    common_uiInit();
    extern int kc908_initial_mode(void);
    switch(kc908_initial_mode())
    {
    	case SPECTRUM:{
    		into_current_work_mode(SPECTRUM);break;
		}
		case RECEIVER:
		{
			into_current_work_mode(RECEIVER);break;
		}
		case TRANSMITTER:
		{
			into_current_work_mode(TRANSMITTER);break;
		}
		case SOURCE:
		{
			into_current_work_mode(SOURCE);break;
		}
		case COMPASS:
		{
			into_current_work_mode(COMPASS);break;
		}
		case INTERFEROMETER:
		{
			into_current_work_mode(INTERFEROMETER);break;
		}

		default:{
			into_current_work_mode(SPECTRUM);break;
		}
    }
//    into_current_work_mode(COMPASS);
	return b_return;
}

static uint16_t common_key_val(void)
{
	//COMMON_TRACE("key val = %x\n", str_common.str_input.u16_key);
	return str_common.str_input.u16_key;
}

extern void apprecvDemodChanInitFirst(void);
void common_strInit(void)
{
	apprecvDemodChanInitFirst();
	strfunc_common.init = common_init;
	strfunc_common.key_push = common_pushKey;
	strfunc_common.key_val = common_key_val;
    strfunc_common.speed_push = common_push_speed;
}

uint8_t common_encoder_up_value(void)
{
#ifdef use_pc_linux
	return 1;
#else
	if(str_common.str_input.encoder_up > str_common.str_input.encoder_user)
		return str_common.str_input.encoder_up;
	else
		return str_common.str_input.encoder_user;
#endif

}

uint8_t common_encoder_down_value(void)
{
#ifdef use_pc_linux
	return 1;
#else
	return str_common.str_input.encoder_down;
#endif
}
uint8_t common_addkey_speed_value(void)
{
#ifdef use_pc_linux
	return 1;
#else
	return str_common.str_input.addkey_speed;
#endif
}

uint8_t common_subkey_speed_value(void)
{
#ifdef use_pc_linux
	return 1;
#else
	return str_common.str_input.subkey_speed;
#endif
}
