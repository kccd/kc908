#ifndef __SYSCFG_H__
#define __SYSCFG_H__

#define _GNU_SOURCE

#define KHZ     (1000ULL)
#define MHZ     (KHZ * 1000UL)
#define GHZ     (MHZ * 1000UL)

#define TEMP_TEST           (0)

// 是否使用 SHELL
#if TEMP_TEST
#define USE_SHELL
#endif
// #define USE_SHELL

/**
 * @brief default setting
 */
/***** process start *****/
//rt(fifo) policy priority
#define KCSDR_RT_THREAD_MAXIMUM_PRIO    (99)
/***** process end *****/

/***** version start *****/
//when an important function or struct is merged,this version should be increase
#define ENGINE_VERSION  2
//when an normal function is merged,this version should be increase
#define ENGINE_SUB_VERSION 4
//when bug fix is merged,this version should be increase
#define ENGINE_PATCH    1

#define ENGINE_FULL_VERSION (ENGINE_VERSION * 10000 + \
        ENGINE_SUB_VERSION * 100 + ENGINE_PATCH)

#define PM_DEFAULT_VERSION (10001)
#define RFM_DEFAULT_VERSION (10002)

#define MB_DEFAULT_VERSION (10003)
#define RB_DEFAULT_VERSION (10004)
/***** version end *****/

/***** serial number start****/
#define ENGINE_SERIAL ("isn't set")
/***** serial number end****/

/***** frequency range start(MHz)****/
#define ENGINE_FREQ_TX_START    (0)
#define ENGINE_FREQ_TX_STOP     (6000)
#define ENGINE_FREQ_RX_START    (0)
#define ENGINE_FREQ_RX_STOP     (9500)
/***** frequency range stop****/

//the version of RB
#define RB_VER_BATE1    0
#define RB_VER_BATE2    1    
#define RB_VER_10P8G    2
#define RB_VER_18P6G1   3
#define RB_VER_18P6G2   4
#define RB_VER_4G       5
#define RB_VER_6G       6
#define RB_VER_43G      7
#define RB_VER_18G_10G  9
#endif

