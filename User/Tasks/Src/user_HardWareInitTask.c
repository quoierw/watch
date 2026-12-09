#include "string.h"
#include "stdio.h"

#include "../../../SYSTEM/delay.h"
#include "../../../Core/Inc/usart.h"
#include "../../../Core/Inc/stm32f4xx_it.h"

#include "../../../LVGL/lvgl/lvgl.h"
#include "../../../LVGL/lvgl/src/porting/lv_port_disp.h"
#include "../../../LVGL/lvgl/src/porting/lv_port_indev.h"

#include "../../../BSP/LCD/lcd_init.h"
#include "../../../BSP/LCD/lcd.h"
#include "../../../BSP/TOUCH/CST816.h"
#include "../../../BSP/IIC/iic_hal.h"
#include "../../../BSP/AHT21/AHT21.h"
#include "../../../BSP/KEY/key.h"
#include "../../../BSP/BL24C02/DataSave.h"
#include "../../../BSP/KT6328/KT6328.h"
#include "../../../BSP/SPL06_001/SPL06_001.h"
#include "../../../BSP/MPU6050/mpu6050.h"

#include "../../Func/Inc/HWDataAccess.h"



void HardwareInitTask(void *argument)
{
	while(1)
	{
        vTaskSuspendAll();

        HAL_UART_Receive_DMA(&huart1,(uint8_t*)HardInt_receive_str,25);
        __HAL_UART_ENABLE_IT(&huart1,UART_IT_IDLE);


        HWInterface.Power.Init();

        key_init();
        uint8_t num = 3;
        while(num && HWInterface.AHT21.ConnectionError)
        {
            num--;
            HWInterface.AHT21.ConnectionError = HWInterface.AHT21.Init();
        }

        num = 3;
        while(num && HWInterface.Ecompass.ConnectionError)
        {
            num--;
            HWInterface.Ecompass.ConnectionError = HWInterface.Ecompass.Init();
        }
        if(0 == HWInterface.Ecompass.ConnectionError)
        {
            HWInterface.Ecompass.Sleep();
        }

        num = 3;
        while(num && HWInterface.Barometer.ConnectionError)
        {
            num--;
            HWInterface.Barometer.ConnectionError = HWInterface.Barometer.Init();
        }

        num = 3;
        while(num && HWInterface.IMU.ConnectionError)
        {
            num--;
            HWInterface.IMU.ConnectionError = HWInterface.IMU.Init();
        }

        num = 3;
        while(num && HWInterface.HR_meter.ConnectionError)
        {
            num--;
            HWInterface.HR_meter.ConnectionError = HWInterface.HR_meter.Init();
        }
        if(!HWInterface.HR_meter.ConnectionError)
        HWInterface.HR_meter.Sleep();        


        EEPROM_Init();
        if(!EEPROM_Check())
        {
            uint8_t recBuf[3];
            settingGet(0x10, 2, recBuf);
            if((recBuf[0]!=0 && recBuf[0]!=1) || (recBuf[1]!=0 && recBuf[1]!=1))
            {
                HWInterface.IMU.wrist_is_enabled = 0;
                // ui_APPSy_EN = 0;
            }
            else
            {
                HWInterface.IMU.wrist_is_enabled = recBuf[0];
                // ui_APPSy_EN = recBuf[1];
            }

            RTC_DateTypeDef nowdate;
            HAL_RTC_GetDate(&hrtc,&nowdate,RTC_FORMAT_BIN);

            settingGet(0x20,3,recBuf);
            if(recBuf[0] == nowdate.Date)
            {
                uint16_t steps=0;
                steps = recBuf[1]&0x00ff;
                steps = steps<<8 | recBuf[2];
                if(!HWInterface.IMU.ConnectionError)
                dmp_set_pedometer_step_count((unsigned long)steps);
            }
        
        }


        HWInterface.BLE.Init();
        HWInterface.BLE.Disable();




        lcd_init();
        lcd_clearScreen(BLACK);
        #if !SOFTWARE_SPI
            lcd_openLight();
            lcd_setLight(50);
        #endif
        CST816_GPIO_Init();
        CST816_RESET();

        lcd_show_string(72, LCD_HEIGHT/2, (uint8_t*)"Watch1!", BLACK, WHITE, 24, 0);
        delay_ms(500);
        lcd_fill(0, LCD_HEIGHT/2 - 24, LCD_WIDTH, LCD_HEIGHT/2 + 24, BLACK);
        
        lv_init();
        lv_port_disp_init();
        lv_port_indev_init();
        ui_init();

        xTaskResumeAll();
        vTaskDelete(NULL);
	}

}