#include "pwm_gpio.hpp"

void pwm_enable_gpio_init(void)
{
    gpio_init_type gpio_init_struct;

    // 使能 GPIOA 时钟
    crm_periph_clock_enable(CRM_GPIOA_PERIPH_CLOCK, TRUE);

    // 默认配置
    gpio_default_para_init(&gpio_init_struct);

    gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_MODERATE;
    gpio_init_struct.gpio_out_type       = GPIO_OUTPUT_PUSH_PULL;
    gpio_init_struct.gpio_mode           = GPIO_MODE_OUTPUT;
    gpio_init_struct.gpio_pull           = GPIO_PULL_NONE;
    gpio_init_struct.gpio_pins           = PWM_EN_PIN;

    gpio_init(PWM_EN_PORT, &gpio_init_struct);

    // 上电默认关闭使能，防止误动作
    gpio_bits_reset(PWM_EN_PORT, PWM_EN_PIN);
}

void pwm_enable_on(void)
{
    gpio_bits_set(PWM_EN_PORT, PWM_EN_PIN);
}

void pwm_enable_off(void)
{
    gpio_bits_reset(PWM_EN_PORT, PWM_EN_PIN);
}