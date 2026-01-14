#include "twin_rotor/pid_lib.hpp"

#include <cstdio>
#include <new>
#include <chrono>

namespace twin_rotor {

PID::PID(float kp, float ki, float kd,  float derivative_filter_omega, bool derivative_on_measurement, float low_limit, float high_limit)
    : kp_(kp), ki_(ki), kd_(kd), 
      derivative_filter_omega_(derivative_filter_omega),
      derivative_on_measurement_(derivative_on_measurement),
      low_limit_(low_limit), high_limit_(high_limit),
      _set_point(0.0f), _pre_i(0.0f), _pre_d(0.0f), _pre_e(0.0f), _prev_measured_value(0.0f) {}

void PID::set_set_point(float set_point) {
    _set_point = set_point;}

void PID::set_parameters(float kp, float ki, float kd) {
    kp_ = kp;
    ki_ = ki;
    kd_ = kd;}

float PID::clamp(float value) {
    if (value > high_limit_) return high_limit_;
    if (value < low_limit_) return low_limit_;
    return value;}

float PID::get_val() {
    return _set_point;}

}
