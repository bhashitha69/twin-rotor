#include "twin_rotor/twin_rotor.hpp"

#include <cstdio>
#include <new>
#include <chrono>
#include <thread>

namespace twin_rotor {


Twin_Rotor::Twin_Rotor()
    : serial_("/dev/ttyS0", 9600),
      encoder_(serial_),
      imu_("RTIMULib"),
      motor_() {
        encoder_.wait_until_ready();
        auto now = std::chrono::system_clock::now();
        init_time_ = std::chrono::system_clock::to_time_t(now);
        encoder_.writeRequest();
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
        encoder_.update();
        encoder_.set_current_to_zero_points();
        this->_set_running();
}

int Twin_Rotor::_set_running(){
  const std::uint8_t cmd = __RUNNING_CODE;
  return serial_.writeBytes(&cmd, 1);
}

int Twin_Rotor::_set_error(){
  const std::uint8_t cmd = __ERROR_CODE;
  return serial_.writeBytes(&cmd, 1);
}

int Twin_Rotor::_set_standby(){
  const std::uint8_t cmd = __STANDBY_CODE;
  return serial_.writeBytes(&cmd, 1);
}

std::time_t Twin_Rotor::default_timer_function(){
    auto now = std::chrono::system_clock::now();
    return std::chrono::system_clock::to_time_t(now) - init_time_;
}

void Twin_Rotor::stop(){
    motor_.stop();
    }

void Twin_Rotor::update_readings(){
    encoder_.update();
    imu_.read();
    encoder_.writeRequest();}


}
