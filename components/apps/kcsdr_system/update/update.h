#ifndef __UPDATE_H__
#define __UPDATE_H__
#include <stdint.h>
#include <stdbool.h>
struct update_func
{
    bool (*dataInit)(void);
    bool (*process)(char * buf);
    void(*update_version)(char* buf);
};

extern struct update_func update;
extern void update_strInit(void);
#endif

