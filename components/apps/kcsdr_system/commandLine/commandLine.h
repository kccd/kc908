#ifndef __COMMANDLINE_H__
#define __COMMANDLINE_H__

#include <stdint.h>
#include <stdbool.h>

struct cmdFuncStr
{
    bool (*dataInit)(void);
    bool (*threadCreate)(void);
};

extern struct cmdFuncStr cmd;
extern void cmd_strInit(void);
#endif

