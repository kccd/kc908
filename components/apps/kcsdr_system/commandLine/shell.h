#ifndef __SHELL_H__
#define __SHELL_H__

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#define  SHELL_OUT          printf

typedef int (*shellCmd)(int argc, char *argv[]);
struct shellFuncStr
{
    bool (*dataInit)(void);
    bool (*threadCreate)(void);
    bool (*addCmd)(shellCmd p_func, char * pi8_name, char * pi8_desc);
    void (*restore)(void);
};

extern struct shellFuncStr shell;
extern void shell_strInit(void);
#endif

