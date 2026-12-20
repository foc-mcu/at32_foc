#pragma once
#include "encoder.hpp"
#include "pi.hpp"
#include "svpwm_at32.hpp"
class Motor_control
{
private:
    static constexpr float CTRL_TS=0.0001f;
    static constexpr float SPEED_TS=0.05f;
    static constexpr uint16_t SPEED_DECIM=500;
    static constexpr float POLE_PAIRS=7.0f;
    static constexpr float KF=0.0f;
    static constexpr float AMP_OFFSET=2.5f;
    static constexpr float AMP_MAX=3.5f;
    Encoder encoder_;
    At32Svpwm svpwm_;
    pi<false> speed_pi_;
    float target_rpm_=0.0f;
    float actual_rpm_=0.0f;
    float freq_hz_=0.0f;
    float theta_=0.0f;
    float amp_=0.0f;
    float freq_offset_hz_=0.0f;
    uint16_t speed_decim_=0;
    float freq_cmd_hz_=0.0f;
    static constexpr float FREQ_RAMP=5.0f;
public:
    Motor_control();
    void init();
    void update();
    void setTargetRPM(float rpm){target_rpm_=rpm;}
    float getActualRPM()const {return actual_rpm_;}
    float getFreqHz()const{return freq_hz_;}
    float getTheta()const {return theta_;}
    void enablePwm(){svpwm_.enable();}
    
};
