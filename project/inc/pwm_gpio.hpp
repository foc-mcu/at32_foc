#pragma once
#include "at32f403a_407_gpio.h"

// 使能引脚：PA2
#define PWM_EN_PORT     GPIOA
#define PWM_EN_PIN      GPIO_PINS_2

// 初始化 PA2 为推挽输出，默认拉低（关闭使能）
void pwm_enable_gpio_init(void);

// 拉高 PA2，使能驱动板
void pwm_enable_on(void);

// 拉低 PA2，关闭驱动板
void pwm_enable_off(void);