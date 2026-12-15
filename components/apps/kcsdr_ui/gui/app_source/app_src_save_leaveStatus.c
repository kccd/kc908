#include "app_source_basic.h"
#include "app_src_common.h"
//#define USE_LEAVE_DEBUG

appSrc_leaveStatus_t appSrc_leaveStatus={
	1,//uint8_t cursor_marker;
};
extern uint8_t srcEcdGetSelID(void);
void appSrcExitSaveLeaveStatus(void)
{
	if(CUR_UI_STATUS != SOURCE)return;
	appSrc_leaveStatus.cursor_marker = srcEcdGetSelID();
#ifdef USE_LEAVE_DEBUG
	printf_str("appSrc_leaveStatus.cursor_marker = %d\n",appSrc_leaveStatus.cursor_marker);
#endif
}


extern void srcLeaveReturnSetSelID(uint8_t setID);
void srcReturnOldLeaveMode(void)
{
	srcLeaveReturnSetSelID(appSrc_leaveStatus.cursor_marker);
#ifdef USE_LEAVE_DEBUG
	printf_str("appSrc_leaveStatus.cursor_marker = %d\n",appSrc_leaveStatus.cursor_marker);
#endif
}
