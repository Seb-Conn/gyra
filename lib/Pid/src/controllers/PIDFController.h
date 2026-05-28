#pragma once

#include "PIDController.h"
#include "config/PIDConfig.h"
#include "config/PIDFConfig.h"

class PIDFController : public PIDController {
    public:
        PIDFController(PIDFConfig config) : PIDController(config.getPIDConfig()), kf(config.kf) {};
        
        float calculate(float measurement, float dt);

        float getFeedforwardGain() const;
        void setFeedforwardGain(float kf);
    private:
        float kf;
};