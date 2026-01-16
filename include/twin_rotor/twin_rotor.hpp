#pragma once

#include "encoder.hpp"
#include <cstdint>
#include <ctime>
#include "imu.hpp"
#include "motor_driver.hpp"
#include "serial.hpp"

namespace twin_rotor {

#ifndef __RUNNING_CODE
#define __RUNNING_CODE 0x01
#endif
#ifndef __ERROR_CODE
#define __ERROR_CODE 0x02
#endif
#ifndef __STANDBY_CODE
#define __STANDBY_CODE 0x03
#endif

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
