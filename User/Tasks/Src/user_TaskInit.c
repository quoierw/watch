#include "../Inc/user_TaskInit.h"
#include "../../../LVGL/lvgl/lvgl.h"


#include "../Inc/user_KeyTask.h"


#include "../../BSP/OWDG/WDOG.h"


#include "string.h"
#include "stdio.h"
#include "tim.h"
extern TIM_HandleTypeDef        htim1;

void LvHandlerTask(void *argument);
void WDOGFeedTask(void *argument);





osThreadId_t WDOGFeedTaskHandle;
const osThreadAttr_t WDOGFeedTask_attributes = {
  .name = "WDOGFeedTask",
  .stack_size = 128 * 1,
  .priority = (osPriority_t) osPriorityHigh2,
};

osThreadId_t LvHandlerTaskHandle;
const osThreadAttr_t LvHandlerTask_attributes = {
  .name = "LvHandler",
  .stack_size = 128 * 50,
  .priority = (osPriority_t) osPriorityLow,
};



osThreadId_t keyHTaskHandle;
const osThreadAttr_t keyTask_attributes = {
  .name = "keyHandle",
  .stack_size = 128 * 1,
  .priority = (osPriority_t) osPriorityNormal,
};

// osMessageQueueId_t aht211QID;
// osMessageQueueId_t SPL06QID;
// aht211QID = osMessageQueueNew(1, 2 *sizeof(float), NULL);

// SPL06QID = osMessageQueueNew(1, 2 *sizeof(float), NULL);

void UserTaskInit(void)
{

    LvHandlerTaskHandle = osThreadNew(LvHandlerTask, NULL, &LvHandlerTask_attributes);

    WDOGFeedTaskHandle   = osThreadNew(WDOGFeedTask, NULL, &WDOGFeedTask_attributes);

    keyHTaskHandle = osThreadNew(keyTask, NULL, &keyTask_attributes);
    
}

// void button_event_cb(lv_event_t * e)
// {
//     static uint8_t flag = 0;
//     if(flag == 0)
//     {
//         flag = 1;
//         __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 1);
//     }
//     else
//     {
//         __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, 0);
//         flag = 0;
//     }
// }

void LvHandlerTask(void *argument)
{
    uint8_t i = 0;
	float HumiTemp[2] = {0};
	float pressTemp[2] = {0};
    char str[30] = {0};
    char str1[40] = {0};
	uint32_t wait;
	lv_init();
	lv_port_disp_init();
    lv_port_indev_init();
//    lv_disp_t * dispp = lv_disp_get_default();
//    lv_theme_t * theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED),
//                                               true, LV_FONT_DEFAULT);
//    lv_disp_set_theme(dispp, theme);
    lv_obj_t * scr = lv_scr_act();
    lv_obj_t * btn = lv_btn_create(scr);
    lv_obj_set_size(btn, 50, 50);
    lv_obj_set_align(btn, LV_ALIGN_CENTER);
    // lv_obj_add_event_cb(btn, button_event_cb, LV_EVENT_CLICKED, NULL);   
    // lv_obj_t* label1 = lv_label_create(btn);
    // lv_label_set_text(label1, "ok");

	// lv_obj_set_align(label1, LV_ALIGN_CENTER);
    // lv_obj_t * slider = lv_slider_create(scr);
    // lv_obj_set_size(slider, 100, 5);
    // lv_obj_set_pos(slider, 50, 50);
	
    // lv_obj_t* label2 = lv_label_create(scr);
    // lv_obj_set_size(label2, 170, 50);
    // lv_obj_set_pos(label2, 0, 200); 
    
    // lv_obj_t*  label3= lv_label_create(scr);
    // lv_obj_set_size(label3, 200, 50);
    // lv_obj_set_pos(label3, 0, 100); 
    while(1)
    {
//		if(osOK == osMessageQueueGet(SPL06QID, pressTemp, 0, 0))
//		{
//            sprintf(str1, "press:%.2f, bat:%.2f", pressTemp[0], pressTemp[1]);
//			lv_label_set_text(label3, str1);
//		}
//		if(osOK == osMessageQueueGet(aht211QID, HumiTemp, 0, 0))
//		{
//            sprintf(str, "humi:%.2f, temp:%.2f", HumiTemp[0], HumiTemp[1]);
//			lv_label_set_text(label2, str);
//		}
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