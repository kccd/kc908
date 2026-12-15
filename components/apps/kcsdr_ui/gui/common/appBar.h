/*
 * appBar.h
 *
 *  Created on: Sep 20, 2017
 *      Author: root
 */

#ifndef GUI_COMMON_APPBAR_H_
#define GUI_COMMON_APPBAR_H_

#include <stdbool.h>
#include "menuBar.h"

typedef int (*app_func)(void *parameter);



typedef struct
{
    bool (*init)(void);
    void (*refresh)(void* param);
    //void (*add)(void);
    void (*add)(menuStr *pstr_menu, struct list_head *pstr_head);
    void (*app_func_set)(app_func p_func);
}appBarFuncStr;
extern appBarFuncStr strfunc_appBar;
extern void appBar_strInit(void);

#endif /* GUI_COMMON_APPBAR_H_ */
