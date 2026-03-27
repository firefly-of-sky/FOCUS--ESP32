#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led.h"
#include "key.h"

/**
 * @brief       程序入口
 * @param       无
 * @retval      无
 */
void app_main(void)
{
    uint8_t key;
    
    led_init();                 /* 初始化LED */
    key_init();                 /* KEY初始化 */

    while(1)
    {
        key = key_scan(0);      /* 获取键值 */

        switch (key)
        {
            case BOOT_PRES:     /* BOOT被按下 */
            {
                LED_TOGGLE();   /* LED状态翻转 */
                break;
            }
            default:
            {
                break;
            }
        }

        vTaskDelay(10);
    }
}
