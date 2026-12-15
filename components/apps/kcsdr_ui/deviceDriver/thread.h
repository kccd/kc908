#ifndef __THREAD_H__
#define __THREAD_H__

#include <stdbool.h>
#include <stdint.h>
typedef struct
{
    bool (*init)(void);
}threadStr;
extern threadStr func_thread;
extern void thread_strInit(void);
#endif
