#include "../Inc/user_TaskInit.h"
#include "../Inc/user_HardWareInitTask.h"
#include "../../../LVGL/lvgl/lvgl.h"


#include "../Inc/user_KeyTask.h"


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

osThreadId_t keyHTaskHandle;
const osThreadAttr_t keyTask_attributes = {
  .name = "keyHandle",
  .stack_size = 128 * 1,
  .priority = (osPriority_t) osPriorityNormal,
};



osEventFlagsId_t HardIntEventHandle;





void UserTaskInit(void)
{
    userHardWareInitTaskHandle = osThreadNew(HardwareInitTask, NULL, &userHardWareInitTask_attributes);
    
    LvHandlerTaskHandle = osThreadNew(LvHandlerTask, NULL, &LvHandlerTask_attributes);

    WDOGFeedTaskHandle   = osThreadNew(WDOGFeedTask, NULL, &WDOGFeedTask_attributes);

    keyHTaskHandle = osThreadNew(keyTask, NULL, &keyTask_attributes);
    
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
