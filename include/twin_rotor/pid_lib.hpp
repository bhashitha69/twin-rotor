#pragma once

#include <cstdio>
#include <new>
#include <chrono>

namespace twin_rotor {

class PID{
    public:
        explicit PID(float kp, float ki, float kd, float derivative_filter_omega, bool derivative_on_measurement, float low_limit, float high_limit);

        

        void set_set_point(float set_point);

        void set_parameters(float kp, float ki, float kd);

        float clamp(float value);

        float get_val();

    private:
        float kp_;
        float ki_;
        float kd_;
        float derivative_filter_omega_;
        bool derivative_on_measurement_;
        float low_limit_;
        float high_limit_;
        float _set_point;
        float _pre_i;
        float _pre_d;
        float _pre_e;
        float _prev_measured_value;
        
};
}
