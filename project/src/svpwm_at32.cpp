#include "svpwm_at32.hpp"
#include "at32f403a_407_tmr.h"

// TMR1 周期值，和 wk_tmr.c 里保持一致
#define PWM_PERIOD  5999

void At32Svpwm::writeDuty(float da, float db, float dc)
{
    // 占空比 [0,1] -> 比较值 [0, 5999]
    uint32_t cmp_a = (uint32_t)(da * PWM_PERIOD);
    uint32_t cmp_b = (uint32_t)(db * PWM_PERIOD);
    uint32_t cmp_c = (uint32_t)(dc * PWM_PERIOD);

    // 写入 TMR1 三个通道的比较寄存器
    tmr_channel_value_set(TMR1, TMR_SELECT_CHANNEL_1, cmp_a);  // PA8  U相
    tmr_channel_value_set(TMR1, TMR_SELECT_CHANNEL_2, cmp_b);  // PA9  V相
    tmr_channel_value_set(TMR1, TMR_SELECT_CHANNEL_3, cmp_c);  // PA10 W相
}
