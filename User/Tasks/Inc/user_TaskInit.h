#ifndef __USER_TASKINIT_H
#define __USER_TASKINIT_H

#include "../../Middlewares/Third_Party/FreeRTOS/Source/include/FreeRTOS.h"
#include "../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2/cmsis_os.h"

#define SCRRENEW_DEPTH	5
#define HARDINT_EVENT_UART  (1U << 0)
#define HARDINT_EVENT_CHARG (1U << 1)
#define HARDINT_EVENT_MPU   (1U << 2)


extern osEventFlagsId_t HardIntEventHandle;
extern osMessageQueueId_t Key_MessageQueue;


void TaskTickHook(void);
void UserTaskInit(void);



#endif
