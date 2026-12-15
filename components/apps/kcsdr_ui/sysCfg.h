#ifndef __SYSCFG_H__
#define __SYSCFG_H__

#define _GNU_SOURCE
#define __USE_MISC

#define KCSDR_RT_THREAD_MINIMUM_PRIO    (99)

/// 以守护进程的方式运行
//#define DAEMON_PROCESS
#ifdef DAEMON_PROCESS
#define STDOUT_FILE    "/home/root/ui_out"
#define STDERR_FILE    "/home/root/ui_err"
#endif

#endif

