#include "../Inc/user_TaskInit.h"
#include "../Inc/user_HardWareInitTask.h"
#include "../Inc/user_KeyTask.h"
#include "../Inc/user_RenewScreen.h"


#include "../../../LVGL/lvgl/lvgl.h"




#include "../../BSP/OWDG/WDOG.h"


#include "string.h"
#include "stdio.h"
#include "tim.h"
extern TIM_HandleTypeDef  htim1;

void LvHandlerTask(void *argument);
void WDOGFeedTask(void *argument);

osThreadId_t userHardWareInitTaskHandle;
const osThreadAttr_t userHardWareInitTask_attributes = {
  .name = "userHardWareInit",
  .stack_size = 128 * 40,
  .priority = (osPriority_t) osPriorityHigh3,
};

osThreadId_t WDOGFeedTaskHandle;
const osThreadAttr_t WDOGFeedTask_attributes = {
  .name = "WDOGFeedTask",
  .stack_size = 128 * 1,
  .priority = (osPriority_t) osPriorityHigh2,
};

osThreadId_t LvHandlerTaskHandle;
const osThreadAttr_t LvHandlerTask_attributes = {
  .name = "LvHandler",
  .stack_size = 128 * 30,
  .priority = (osPriority_t) osPriorityLow,
};

osThreadId_t keyTaskHandle;
const osThreadAttr_t keyTask_attributes = {
  .name = "keyHandle",
  .stack_size = 128 * 1,
  .priority = (osPriority_t) osPriorityNormal,
};

osThreadId_t ScreenRenewHandle;
const osThreadAttr_t ScreenRenewHandle_attributes = {
  .name = "ScreenRenewHandle",
  .stack_size = 128 * 10,
  .priority = (osPriority_t) osPriorityLow1,
};



osEventFlagsId_t HardIntEventHandle;
osMessageQueueId_t Key_MessageQueue;



void UserTaskInit(void)
{
    Key_MessageQueue = osMessageQueueNew(1, 1, NULL);

    userHardWareInitTaskHandle = osThreadNew(HardwareInitTask, NULL, &userHardWareInitTask_attributes);
    
    LvHandlerTaskHandle = osThreadNew(LvHandlerTask, NULL, &LvHandlerTask_attributes);

    WDOGFeedTaskHandle   = osThreadNew(WDOGFeedTask, NULL, &WDOGFeedTask_attributes);

    keyTaskHandle = osThreadNew(keyTask, NULL, &keyTask_attributes);

    ScreenRenewHandle = osThreadNew(ScrRenewTask, NULL, &ScreenRenewHandle_attributes);

}



void LvHandlerTask(void *argument)
{

	uint32_t wait;

    while(1)
    {

        wait = lv_timer_handler();
        if(wait < 1U) wait = 1U; 
        if(wait > 30U) wait = 30U;
        osDelay(wait);
    }
    
}




void TaskTickHook(void)
{
    lv_tick_inc(1);
}


void WDOGFeedTask(void *argument)
{
	//owdg
	WDOG_Port_Init();
  while(1)
  {
	WDOG_Feed();
	WDOG_Enable();
	osDelay(100);
  }
}
