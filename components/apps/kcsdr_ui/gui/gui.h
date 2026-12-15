#ifndef __GUI_H__
#define __GUI_H__
#include <stdbool.h>
#include <stdint.h>
typedef struct
{
    bool (*init)(void);
}guiFuncStr;
extern guiFuncStr strfunc_gui;
extern void gui_strInit(void);
#endif
