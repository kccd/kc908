#include "app_tx_basic.h"
#include "app_tx_common.h"
//#define USE_LEAVE_DEBUG

appTx_leaveStatus_t appTx_leaveStatus={
	1,//uint8_t cursor_marker;
};
extern uint8_t txEcdGetSelID(void);
void appTxExitSaveLeaveStatus(void)
{
	if(CUR_UI_STATUS != TRANSMITTER)return;
	appTx_leaveStatus.cursor_marker = txEcdGetSelID();
#ifdef USE_LEAVE_DEBUG
	printf_str("apptx_leaveStatus.cursor_marker = %d\n",appTx_leaveStatus.cursor_marker);
#endif
}


extern void txLeaveReturnSetSelID(uint8_t setID);
void txReturnOldLeaveMode(void)
{
	txLeaveReturnSetSelID(appTx_leaveStatus.cursor_marker);
#ifdef USE_LEAVE_DEBUG
	printf_str("apptx_leaveStatus.cursor_marker = %d\n",appTx_leaveStatus.cursor_marker);
#endif
}
