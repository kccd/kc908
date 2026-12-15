#include "app_itfomt_spec_basic.h"
#include "app_itfomt_basic.h"
#include "app_itfomt_common.h"
#include "app_itfomt_display.h"

extern int itfomtCenterMenu_Enter_spec(void * param);
extern int itfomtMarkerMenu3_spec(void * param);
int itfomt_shift_Marker(void * param)
{
	itfomtCenterMenu_Enter_spec(param);
	itfomtMenuExitBtn(param);
	itfomtMarkerMenu3_spec(param);
	return 0;
}
