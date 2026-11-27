#ifndef __USER_TASKINIT_H
#define __USER_TASKINIT_H

#include "../../Middlewares/Third_Party/FreeRTOS/Source/include/FreeRTOS.h"
#include "../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2/cmsis_os.h"

extern osMessageQueueId_t externFlagQID;


void TaskTickHook(void);
void UserTaskInit(void);



#endif
