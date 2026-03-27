#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led.h"
#include "uart.h"
#include "ledc.h"

void app_main(void)
{
    
    uint32_t times = 0;
    unsigned char data[RX_BUF_SIZE] = {0};
    

    led_init();
    usart_init(115200);

    
    uint8_t len = 0;
    while (1)
    {
        uart_get_buffered_data_len(USART_UX, (size_t*) &len);

        if (len > 0)
        {
            memset(data, 0, RX_BUF_SIZE);                                               /* 对缓冲区清零 */
            
            
            
            int nread = uart_read_bytes(USART_UX, data, len, pdMS_TO_TICKS(100));
            uart_write_bytes(USART_UX, (const char*)data, strlen((const char*)data));   /* 写数据 */
            if (nread > 0)
            {
                uart_get_buffered_data_len(USART_UX, (size_t*) &len);
                data[nread] = '\0';
            }
            if(len > 0)
            {
                while (nread > 0 && (data[nread - 1] == '\r' || data[nread - 1] == '\n'))
                {
                    nread--;              // 去掉尾部\r/\n时同步缩短有效长度
                    data[nread] = '\0';  // 先补字符串结束符

                    // 去掉串口常见结尾: \r 和 \n
                }


                if(strcmp((char *)data, "on") == 0)
                {
                    LED(1);
                }
                else if(strcmp((char*) data, "off") == 0)
                {
                    LED(0);
                }
                else if(strcmp((char*) data, "blink") == 0)
                {
                    blink();
                }
                else if(strcmp((char*) data, "breathing") == 0)
                {
                    breathing();

                }


                printf("请输入指令:(\"on\",\"off\",\"blink\",\"breathing\")\n");
            
            }
        
        }  
            times ++;
            if(times % 500 == 0)
            {
                printf("\n请输入指令:(\"on\",\"off\",\"blink\",\"breathing\")\n");
            }
            vTaskDelay(pdMS_TO_TICKS(10));

        }
}
