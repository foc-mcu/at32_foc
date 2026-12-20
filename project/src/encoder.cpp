#include "encoder.hpp"
#include "at32f403a_407.h"
#include <math.h>
Encoder::Encoder(uint32_t ppr,uint8_t polePairs,float lpfCoeff):ppr_(ppr),polePairs_(polePairs),lpfCoeff_(lpfCoeff),last_(0),total_(0),delta_(0),speedRpm_(0),speedRad_(0),lpfState_(0),zeroOffset_(0){}
void Encoder::init(){
    last_=(int32_t)tmr_counter_value_get(TMR3);
    total_=0;
    delta_=0;
    speedRpm_=0;
    speedRad_=0;
    lpfState_=0;
    zeroOffset_=0;
}
int32_t Encoder::rawCount()const{
    return (int32_t)tmr_counter_value_get(TMR3);
}
void Encoder::update(){
    int32_t now=rawCount();
    int32_t diff=now-last_;
    if(diff>32767)diff-=65536;
    if(diff<-32767)diff+=65536;
    last_=now;
    delta_=diff;
    total_+=delta_;
    float rpm=(float)delta_*60.0f/((float)ppr_*KLoopDt);
    lpfState_=(1.0-lpfCoeff_)*lpfState_+lpfCoeff_*rpm;
    speedRpm_=lpfState_;
    speedRad_=lpfState_*KTwoPi/60.0f;
}
float Encoder::mechAngle()const{
    int32_t rel=(rawCount()-zeroOffset_)%(int32_t)ppr_;
    if(rel<0)rel+=(int32_t)ppr_;
    return (float)rel*KTwoPi/(float)ppr_;
}
float Encoder::elecAngle()const{
    float th=mechAngle()*(float)polePairs_;
    th=fmodf(th,KTwoPi);
    return th;
}
void Encoder::calibrateZero(){
    zeroOffset_=rawCount();
}