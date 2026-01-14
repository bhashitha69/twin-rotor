#pragma once

#include "encoder.hpp"
#include <cstdint>
#include <ctime>
#include "imu.hpp"
#include "motor_driver.hpp"
#include "serial.hpp"

namespace twin_rotor {

class Twin_Rotor{
    public:
        explicit Twin_Rotor();
        void stop();
        void update_readings();

        Serial serial_;
        Encoder encoder_;
        IMU_My imu_;
        Motor motor_;
    private:
        int _set_running();
        int _set_error();
        int _set_standby();
        std::time_t default_timer_function();

        std::time_t init_time_{};
};

}
