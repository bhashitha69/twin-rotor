#pragma once
#include <cmath>
#include <cstdint>
#include "CanDriver.hpp"

using sockcanpp::CanDriver;

namespace twin_rotor {

class Motor{
    public:
        explicit Motor();
        void stop();

    private:
        // M0 CAN ID
        std::uint16_t motorid0;

        // M1 CAN ID
        std::uint16_t motorid1;

        // Speed control command ID
        std::uint8_t speedControlCommandID;

        // Motor off command ID
        std::uint8_t motorOffID;

        // Motor stop command ID
        std::uint8_t motorStopID;

        // Motor run command ID
        std::uint8_t motorRunID;

        void sendCanFrame(CanDriver& driver);

        sockcanpp::CanDriver canDriver_;

        std::float_t current_rpm_speed_M0;
        std::float_t current_rpm_speed_M1;

        void set_speed_M0(float speed_rpm);
        void set_speed_M1(float speed_rpm);

        int _converted_speed(float speed_rpm);

        void _speedControlM0(std::uint32_t speed);

        void _speedControlM1(std::uint32_t speed);

        void set_speed(float speed_rpm_M0, float speed_rpm_M1);

        void turnOffM0();
        void turnOffM1();

        void stopM0();
        void stopM1();

        void runM0();
        void runM1();

        
};

}
