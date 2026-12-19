#include "svpwm.hpp"
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

Svpwm::Svpwm(float pwm_period, float vbus)
    : T(pwm_period), Vbus(vbus), enabled(false),
      duty_a(0.5f), duty_b(0.5f), duty_c(0.5f)
{
}

void Svpwm::enable()
{
    enabled = true;
    writeDuty(duty_a, duty_b, duty_c);
}

void Svpwm::disable()
{
    enabled = false;
    writeDuty(0.0f, 0.0f, 0.0f);
}

bool Svpwm::update(float u_alpha, float u_beta)
{
    if (!enabled) return false;

    // ---- 1. 逆 Park：alpha/beta -> 三相参考电压 ----
    float ua = u_alpha;
    float ub = -0.5f * u_alpha + (sqrtf(3.0f) * 0.5f) * u_beta;
    float uc = -0.5f * u_alpha - (sqrtf(3.0f) * 0.5f) * u_beta;

    // ---- 2. 零序注入（Min-Max 法）----
    // 取三相最大值和最小值
    float u_max = ua;
    float u_min = ua;
    if (ub > u_max) u_max = ub;
    if (uc > u_max) u_max = uc;
    if (ub < u_min) u_min = ub;
    if (uc < u_min) u_min = uc;

    // 零序分量 = -(最大值 + 最小值) / 2
    float u_zero = -0.5f * (u_max + u_min);

    // 注入零序
    ua += u_zero;
    ub += u_zero;
    uc += u_zero;

    // ---- 3. 限幅：归一化到 [0, 1] ----
    // 注入后电压范围是 [-Vbus/2, Vbus/2]，映射到占空比 [0, 1]
    float scale = 1.0f / Vbus;

    duty_a = ua * scale + 0.5f;
    duty_b = ub * scale + 0.5f;
    duty_c = uc * scale + 0.5f;

    // 数值兜底
    bool limited = false;
    if (duty_a < 0.0f) { duty_a = 0.0f; limited = true; }
    if (duty_a > 1.0f) { duty_a = 1.0f; limited = true; }
    if (duty_b < 0.0f) { duty_b = 0.0f; limited = true; }
    if (duty_b > 1.0f) { duty_b = 1.0f; limited = true; }
    if (duty_c < 0.0f) { duty_c = 0.0f; limited = true; }
    if (duty_c > 1.0f) { duty_c = 1.0f; limited = true; }

    // ---- 4. 写硬件 ----
    writeDuty(duty_a, duty_b, duty_c);

    return !limited;
}