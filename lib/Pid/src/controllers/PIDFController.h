#pragma once

#include "PIDController.h"
#include "config/PIDConfig.h"

class PIDFController : public PIDController {
    public:
        PIDFController(PIDConfig config, float kf) : PIDController(config), kf(kf) {};
        
        float calculate(float measurement, float dt);

        float getFeedforwardGain() const;
        void setFeedforwardGain(float kf);
    private:
        float kf;
};