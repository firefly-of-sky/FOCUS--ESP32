#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ledc.h"
#include <stdio.h>


void app_main(void)
{
    uint8_t dir = 1;
    uint16_t ledpwmval = 0;

    ledc_config_t *ledc_config = malloc(sizeof(ledc_config_t));

    ledc_config->clk_cfg = LEDC_AUTO_CLK;
    ledc_config->timer_num = LEDC_PWM_TIMER;
    ledc_config->freq_hz = 1000;
    ledc_config->duty_resolution = LEDC_TIMER_14_BIT;
    ledc_config->channel = LEDC_PWM_CHO_CHANNEL;
    ledc_config->duty = 0;
    ledc_config->gpio_num = LEDC_PWM_CHO_GPIO;
    ledc_init(ledc_config);

    while(1)
    {
        vTaskDelay(50);
        if(dir == 1)
        {
            ledpwmval += 5;
        }
        else if(dir == 0)
        {
            ledpwmval -= 5;
        }

        if (ledpwmval >= 95)
        {
            dir = 0;
        }
        else if (ledpwmval < 5)
        {
            dir = 1;
        }
        ledc_pwm_set_duty(ledc_config, ledpwmval);
    }
}
