/*
 * appBar.c
 *
 *  Created on: Sep 20, 2017
 *      Author: root
 */
#define APPBAR_DEBUG
#ifdef APPBAR_DEBUG
#define APPBAR_TRACE	printf
#else
#define NDEBUG
#define APPBAR_TRACE(...)
#endif
#include <assert.h>
#include "appBar.h"
#include "menuBar.h"
#include "list.h"
#include <stdio.h>

typedef struct
{
	app_func p_app_func;
}appBarStr;
static appBarStr str_appBar;

appBarFuncStr strfunc_appBar;

static int appBar_default_func(void *parameter)
{
	//APPBAR_TRACE("idle running...\n");

	return 0;
}

static bool appBar_init(void)
{
	bool b_return = true;
	strfunc_appBar.app_func_set(appBar_default_func);

	return b_return;
}

static void appBar_refresh(void* flag)
{
	if(str_appBar.p_app_func != NULL)  str_appBar.p_app_func(flag);
}

/*原函数备份
static void appBar_add(void)
{

}
*/


/*
*函数名：appBar_add
*描述  ：添加链表  在指定的头后插入新条目
*参数  ：
*返回值：
*/
static void appBar_add(menuStr *pstr_menu, struct list_head *pstr_head)
{
   strfunc_list.add_tail(&pstr_menu->str_node, pstr_head);
}


static void appBar_app_func_set(app_func p_func)
{
	str_appBar.p_app_func = p_func;
}

void appBar_strInit(void)
{
	strfunc_appBar.init = appBar_init;
	strfunc_appBar.refresh = appBar_refresh;
	strfunc_appBar.add = appBar_add;
	strfunc_appBar.app_func_set = appBar_app_func_set;
}

