/*
 * Placeholder PetaLinux user application.
 *
 * Replace this with your application code
 */
#include <stdio.h>
#include "./debug.h"
#include "./sysCfg.h"
#include "./deviceDriver/display.h"
#include "./gui/gui.h"
#include "./deviceDriver/thread.h"

DEBUG_SET_LEVEL(DEBUG_LEVEL_DEBUG);
int main(int argc, char *argv[])
{
    /// data initialization
    display_strInit();
    gui_strInit();
    thread_strInit();

    if(strfunc_display.init() == false)
    {
        ERR("display driver initialization error!\n");
        goto outUi;
    }

    /// gui app initialization
    if(strfunc_gui.init() == false)
    {
        ERR("gui initialization failed!\n");
        goto outUi;
    }
    if(func_thread.init() == false)
    {
        ERR("can not initialize thread");
        goto outUi;
    }

    strfunc_display.start_refresh();
    
    while(1)
    {
        // strfunc_display.running();
        sleep(10);
    }

outUi:
	return 0;
}


