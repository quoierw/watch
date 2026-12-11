#include "../../BSP/KEY/key.h"
#include "../../Middlewares/Third_Party/FreeRTOS/Source/include/FreeRTOS.h"
#include "../../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2/cmsis_os.h"
#include "../../Func/Inc/PageManager.h"
#include "../../Gui_app/ui.h"
extern osMessageQueueId_t Key_MessageQueue;




void keyTask(void *argument)
{
	uint8_t keystr=0;
	uint8_t Stopstr=0;
	uint8_t IdleBreakstr=0;
    while(1)
    {
        switch (key_scan(0))
        {
			case 1:
				keystr = 1;
				osMessageQueuePut(Key_MessageQueue, &keystr, 0, 1);
				break;

			case 2:
				if(Page_Get_NowPage()->page_obj == &ui_homePage)
				{
					// osMessageQueuePut(Stop_MessageQueue, &Stopstr, 0, 1);
				}
				else
				{
					keystr = 2;
					osMessageQueuePut(Key_MessageQueue, &keystr, 0, 1);
//					osMessageQueuePut(IdleBreak_MessageQueue, &IdleBreakstr, 0, 1);
				}
				break;

        }
        osDelay(1);
    } 
}