#ifndef __LEDC_H_
#define __LEDC_H_

#include "driver/gpio.h"
#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led.h"

#define LEDC_PWM_TIMER  LEDC_TIMER_0
#define LEDC_PWM_CHO_GPIO  LED_GPIO_PIN
#define LEDC_PWM_CHO_CHANNEL LEDC_CHANNEL_0

typedef struct  ledc
{
    ledc_clk_cfg_t  clk_cfg;
    ledc_timer_t timer_num;
    uint32_t freq_hz;
    ledc_timer_bit_t  duty_resolution;
    ledc_channel_t channel;
    uint32_t duty;
    int gpio_num;
}ledc_config_t;//配置ledc各个属性

uint32_t ledc_duty_pow(uint32_t duty, uint8_t m, uint8_t n);

void ledc_init(ledc_config_t *ledc_config);

void ledc_pwm_set_duty(ledc_config_t *ledc_config, uint16_t duty);

void breathing();


#endif