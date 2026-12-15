#include <math.h>
#include "app_recv.h"
#include "app_recv_common.h"
#include "app_recv_basic.h"

int recvLevMenuAdvance(void * param);
int recvLevMenuMore2(void * param);
extern int apprecv_setAntGain(void * param);
extern int apprecv_setdBDiv(void * param);

int recvLevMenuButtonMore(void *param)
{
	recv_init_str->LevMenuMore++;
	if(recv_init_str->LevMenuMore == 2)
	{
		recv_init_str->LevMenuMore = 0;
	}
	switch(recv_init_str->LevMenuMore)
	{
		case 0:recvLevMenuAdvance(NULL);break;
		case 1:recvLevMenuMore2(NULL);break;
		default:break;
	}
	return 0;
}

int recvLevMenuAdvance(void * param)
{
//	pubNumKey_enter_exit();
	recvReturnButtonColor();
//	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_detector[str_recv.en_lan][APP_RECEIVER_NAME],recvLevDetectorMenu);
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_dbDiv[str_recv.en_lan][APP_RECEIVER_NAME],apprecv_setdBDiv);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_Unit[str_recv.en_lan][APP_RECEIVER_NAME],recvLevUnitMenu);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_AntGain[str_recv.en_lan][APP_RECEIVER_NAME],apprecv_setAntGain);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore12[str_recv.en_lan][APP_RECEIVER_NAME],recvLevMenuButtonMore);
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvLevMenu_spec);
	return 0;
}

int recvLevMenuMore2(void * param)
{
//	pubNumKey_enter_exit();
	recvReturnButtonColor();
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_LevOffset1[str_recv.en_lan][APP_RECEIVER_NAME],apprecv_setLevOffset);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_menuMore22[str_recv.en_lan][APP_RECEIVER_NAME],recvLevMenuButtonMore);
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvLevMenu_spec);
	return 0;
}
static int recvLevDetectorMenuExit(void)
{
	recvLevMenuButtonReturn();
	return 0;
}

int recvLevDetectorMenu(void * param)
{
	pubNumKey_enter_exit();
	recvReturnButtonColor();
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_detectorTrace[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuDetSet);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_detectorPower[str_recv.en_lan][APP_RECEIVER_NAME],recvMenuLevDetSet);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvLevDetectorMenuExit);

	return 0;
}

int recvLevUnitMenu(void * param)
{
	pubNumKey_enter_exit();
	recvReturnButtonColor();
	recvModifybutton(&recvMainMenuVFO.key1,cp_recv_UnitTrace[str_recv.en_lan][APP_RECEIVER_NAME],recvLevSetUnit);
	recvModifybutton(&recvMainMenuVFO.key2,cp_recv_UnitPower[str_recv.en_lan][APP_RECEIVER_NAME],recvModuLevSetUnit);
	recvModifybutton(&recvMainMenuVFO.key3,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key4,cp_recv_NULL[str_recv.en_lan][APP_RECEIVER_NAME],NULL);
	recvModifybutton(&recvMainMenuVFO.key5,cp_recv_back[str_recv.en_lan][APP_RECEIVER_NAME],recvLevMenuAdvance);

	return 0;
}
