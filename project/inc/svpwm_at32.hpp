#pragma once
#include "svpwm.hpp"

class At32Svpwm : public Svpwm {
public:
    At32Svpwm() : Svpwm(1.0f / 20000.0f, 12.0f) {}  // 20kHz, 24V

protected:
    void writeDuty(float da, float db, float dc) override;
};