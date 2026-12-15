#include "gui.h"
#include "common/common.h"

guiFuncStr strfunc_gui;
static bool gui_init(void)
{
	/// app common function initialization
	common_strInit();
	strfunc_common.init();

    return true;
}

void gui_strInit(void)
{
    strfunc_gui.init = gui_init;
}
