#include "motor_control.hpp"
#include <math.h>
Motor_control::Motor_control()
    :encoder_(4096,7,0.05f),
    speed_pi_(0.3f,0.5f,0.5f,2.0f,-2.0f){}
void Motor_control::init(){
    encoder_.init();
    speed_pi_.reset();
    target_rpm_=0.0f;
    actual_rpm_=0.0f;
    freq_hz_=0.0f;
    theta_=0.0f;
    amp_=0.0f;
    speed_decim_=0;
}
void Motor_control::update(){
    encoder_.update();
    float target_freq_hz=target_rpm_*POLE_PAIRS/60.0f;
    float df=target_freq_hz-freq_cmd_hz_;
    float df_max=FREQ_RAMP*CTRL_TS;
    if(df>df_max)df=df_max;
    if(df<df_max)df=-df_max;
    freq_cmd_hz_+=df;
    if (++speed_decim_>=SPEED_DECIM)
    {
        speed_decim_=0;
        actual_rpm_=encoder_.speedRpm();
        freq_offset_hz_=speed_pi_.update(target_rpm_,actual_rpm_,SPEED_TS);
    }
    freq_hz_=freq_cmd_hz_;
    float amp_cmd=KF*fabsf(freq_hz_)+AMP_OFFSET+freq_offset_hz_;
    if(amp_cmd>AMP_MAX)amp_=AMP_MAX;
    if(amp_cmd<-AMP_MAX)amp_=-AMP_MAX;
    amp_=(freq_hz_<0.0f)?-amp_cmd:amp_cmd;
    theta_+=2.0f*M_PI*freq_hz_*CTRL_TS;
    if(theta_>=2.0f*M_PI)theta_-=2.0f*M_PI;
    if(theta_<-2.0f*M_PI)theta_+=2.0f*M_PI;
    float u_alpha=amp_*cosf(theta_);
    float u_beta=amp_*sinf(theta_);
    svpwm_.update(u_alpha,u_beta);
    
}
