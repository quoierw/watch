#include "../../BSP/KEY/key.h"
#include "../../Middlewares/Third_Party/FreeRTOS/Source/include/FreeRTOS.h"




void keyTask(void *argument)
{
    uint8_t keyStr = 0;
    uint8_t stopStr = 0;
    uint8_t idleBreakStr = 0;
    while(1)
    {
        switch (key_scan(0))
        {
        case 1:
            break;
        case 2:
            break;
        default:
            break;
        }
        osDelay(1);
    } 
}