#ifndef __ENCODER_HPP
#define __ENCODER_HPP
#include <stdint.h>
#include <stdbool.h>
class Encoder
{
private:
    uint32_t ppr_;
    uint8_t polePairs_;
    float lpfCoeff_;
    volatile int32_t last_;
    volatile int32_t total_;
    volatile int32_t delta_;
    volatile float speedRpm_;
    volatile float speedRad_;
    float lpfState_;
    int32_t zeroOffset_;
    static constexpr float KTwoPi=6.28318530718f;
    static constexpr float KLoopDt=0.0001f;
public:
    explicit Encoder(uint32_t ppr=4096,uint8_t polePairs=7,float ldfCoeff=0.05f);
    void init();
    void update();
    int32_t rawCount()const;
    int32_t totalCount()const {return total_;}
    float mechAngle()const;
    float elecAngle()const;
    float speedRpm()const{return speedRpm_;}
    float speedRad()const{return speedRad_;}
    void calibrateZero();
    void setOffset(int32_t off){zeroOffset_=off;}
};
#endif