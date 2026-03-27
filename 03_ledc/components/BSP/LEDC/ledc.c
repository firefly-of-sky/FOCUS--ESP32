#include "ledc.h"

uint32_t ledc_duty_pow(uint32_t duty, uint8_t m, uint8_t n)
{
    uint32_t result = 1;
    if (duty > 100)
    {
        duty = 100;
    }

    while(n--)
    {
        result *= m;
    }

    // LEDC duty legal max is (2^resolution - 1), not 2^resolution.
    uint32_t max_duty = result - 1;
    return (duty * max_duty + 50) / 100;
}//计算占空比，将百分比转换为计算机能识别的整数值，分辨率实际上指的是机器的调节平滑程度

void ledc_init(ledc_config_t *ledc_config)
{
    ledc_config->duty = ledc_duty_pow(ledc_config->duty, 2, ledc_config->duty_resolution);

    ledc_timer_config_t ledc_timer = 
    {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = ledc_config->duty_resolution,
        .clk_cfg = ledc_config->clk_cfg,
        .freq_hz = ledc_config->freq_hz,
        .timer_num = ledc_config->timer_num
    };//设置时钟源
    ledc_timer_config (&ledc_timer);
    //配置
    ledc_channel_config_t ledc_channel= 
    {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .intr_type = LEDC_INTR_DISABLE,
        .channel = ledc_config->channel,
        .duty = ledc_config->duty,
        .gpio_num = ledc_config->gpio_num,
        .hpoint = 0,
        .timer_sel = ledc_config->timer_num,
    };//配置通道

    ledc_channel_config(&ledc_channel);//配置
}

void ledc_pwm_set_duty(ledc_config_t *ledc_config, uint16_t duty)
{
    ledc_config->duty = ledc_duty_pow(duty, 2, ledc_config->duty_resolution);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, ledc_config->channel, ledc_config->duty );
    ledc_update_duty(LEDC_LOW_SPEED_MODE, ledc_config->channel);
}//修改led的占空比