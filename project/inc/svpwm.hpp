#pragma once
#include <cstdint>

class Svpwm {
public:
    Svpwm(float pwm_period, float vbus);

    // 输入 alpha/beta 轴电压(V)，算出三相占空比
    bool update(float u_alpha, float u_beta);

    void enable();
    void disable();

    void setVbus(float vbus) { Vbus = vbus; }

    float dutyA() const { return duty_a; }
    float dutyB() const { return duty_b; }
    float dutyC() const { return duty_c; }

protected:
    virtual void writeDuty(float da, float db, float dc) = 0;

private:
    float T;
    float Vbus;
    bool  enabled;

    float duty_a, duty_b, duty_c;
};