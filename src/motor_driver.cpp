#include "twin_rotor/motor_driver.hpp"
#include "CanDriver.hpp"

#include <cstdlib>   // std::system
#include <iostream>
#include <array>
#include <string>
#include <chrono>

using sockcanpp::CanDriver;
using sockcanpp::CanMessage;
using sockcanpp::exceptions::CanException;
using namespace std::chrono_literals;

static bool run_cmd(const char* cmd) {
    int rc = std::system(cmd);
    if (rc != 0) {
        std::cerr << "Command failed (" << rc << "): " << cmd << "\n";
        return false;
    }
    return true;
}

namespace twin_rotor {



Motor::Motor() : motorid0(0x141), motorid1(0x142),
                       speedControlCommandID(0xA2), motorOffID(0x80),
                       motorStopID(0x81), motorRunID(0x88), canDriver_("can0", CanDriver::CAN_SOCK_RAW),
                       current_rpm_speed_M0(0.0f), current_rpm_speed_M1(0.0f) {
}

void Motor::set_speed_M0(float speed_rpm) {
    _speedControlM0(_converted_speed(speed_rpm));
}

void Motor::set_speed_M1(float speed_rpm) {
    _speedControlM1(_converted_speed(speed_rpm));
}


int Motor::_converted_speed(float speed_rpm) {
    double speed_dps = speed_rpm * (360.0 / 60.0);
    double raw_speed = speed_dps * 0.01;
    return static_cast<std::uint32_t>(raw_speed); // Example conversion
}

void Motor::stop(){
    set_speed_M0(0);
    set_speed_M1(0);
}

void Motor::set_speed(float speed_rpm_M0, float speed_rpm_M1){
    set_speed_M0(speed_rpm_M0);
    set_speed_M1(speed_rpm_M1);
}



void Motor::_speedControlM0(std::uint32_t speed) {
    std::uint8_t byte_1 = static_cast<std::uint8_t>(speed & 0xFF);
    std::uint8_t byte_2 = static_cast<std::uint8_t>((speed & 0xFF00) >> 8);
    std::uint8_t byte_3 = static_cast<std::uint8_t>((speed & 0xFF0000) >> 16);
    std::uint8_t byte_4 = static_cast<std::uint8_t>((speed & 0xFF000000) >> 24);

    std::array<std::uint8_t, 8> b = {speedControlCommandID, 0x00, 0x00, 0x00, byte_1, byte_2, byte_3, byte_4};

    const std::string frame(reinterpret_cast<const char*>(b.data()), b.size());
    CanMessage msg(motorid0, frame);
    canDriver_.sendMessage(msg);

    // ---- wait ONLY 1 ms for a reply ----
    if (!canDriver_.waitForMessages(1ms)) {  // if your API takes seconds as float/double
        // no message arrived within 1 ms
        return;
    }



    // ---- read one message ----
    const auto rxMsg = canDriver_.readMessage();
    const auto expectedId = motorid0 + 0x100;

    if (rxMsg.getCanId() == expectedId) {

    const std::string data = rxMsg.getFrameData();  // or whatever your API returns

    if (data.size() < 6) { // need indices 4 and 5 at least
        return;
    }

    const std::uint8_t low  = static_cast<std::uint8_t>(data[4]);
    const std::uint8_t high = static_cast<std::uint8_t>(data[5]);

    const std::uint16_t value16 =
        (static_cast<std::uint16_t>(high) << 8) |
         static_cast<std::uint16_t>(low);

    float dps_speed_M0 = static_cast<float>(value16); // Example conversion back to dps
    current_rpm_speed_M0 = dps_speed_M0 / 6.0f;

 }


}
    



void Motor::_speedControlM1(std::uint32_t speed) {
    std::uint8_t byte_1 = static_cast<std::uint8_t>(speed & 0xFF);
    std::uint8_t byte_2 = static_cast<std::uint8_t>((speed & 0xFF00) >> 8);
    std::uint8_t byte_3 = static_cast<std::uint8_t>((speed & 0xFF0000) >> 16);
    std::uint8_t byte_4 = static_cast<std::uint8_t>((speed & 0xFF000000) >> 24);

    std::array<std::uint8_t, 8> b = {speedControlCommandID, 0x00, 0x00, 0x00, byte_1, byte_2, byte_3, byte_4};

    const std::string frame(reinterpret_cast<const char*>(b.data()), b.size());
    CanMessage msg(motorid1, frame);
    canDriver_.sendMessage(msg);

    // ---- wait ONLY 1 ms for a reply ----
    if (!canDriver_.waitForMessages(1ms)) {  // if your API takes seconds as float/double
        // no message arrived within 1 ms
        return;
    }

    // ---- read one message ----
    const auto rxMsg = canDriver_.readMessage();
    const auto expectedId = motorid1 + 0x100;

    if (rxMsg.getCanId() == expectedId) {

    const std::string data = rxMsg.getFrameData();  // or whatever your API returns

    if (data.size() < 6) { // need indices 4 and 5 at least
        return;
    }

    const std::uint8_t low  = static_cast<std::uint8_t>(data[4]);
    const std::uint8_t high = static_cast<std::uint8_t>(data[5]);

    const std::uint16_t value16 =
        (static_cast<std::uint16_t>(high) << 8) |
         static_cast<std::uint16_t>(low);

    float dps_speed_M1 = static_cast<float>(value16); // Example conversion back to dps
    current_rpm_speed_M1 = dps_speed_M1 / 6.0f;

 }

}



void Motor::turnOffM0() {
    std::array<std::uint8_t, 8> b = {motorOffID, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    const std::string frame(reinterpret_cast<const char*>(b.data()), b.size());
    CanMessage msg(motorid0, frame);
    canDriver_.sendMessage(msg);
}

void Motor::turnOffM1() {
    std::array<std::uint8_t, 8> b = {motorOffID, 0x00, 0x00, 0x00, 0x01, 0x88, 255, 255};
    const std::string frame(reinterpret_cast<const char*>(b.data()), b.size());
    CanMessage msg(motorid1, frame);
    canDriver_.sendMessage(msg);
}

void Motor::stopM0() {
    std::array<std::uint8_t, 8> b = {motorStopID, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    const std::string frame(reinterpret_cast<const char*>(b.data()), b.size());
    CanMessage msg(motorid0, frame);
    canDriver_.sendMessage(msg);
}

void Motor::stopM1() {
    std::array<std::uint8_t, 8> b = {motorStopID, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    const std::string frame(reinterpret_cast<const char*>(b.data()), b.size());
    CanMessage msg(motorid1, frame);
    canDriver_.sendMessage(msg);
}

void Motor::runM0() {
    std::array<std::uint8_t, 8> b = {motorRunID, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    const std::string frame(reinterpret_cast<const char*>(b.data()), b.size());
    CanMessage msg(motorid0, frame);
    canDriver_.sendMessage(msg);
}

void Motor::runM1() {
    std::array<std::uint8_t, 8> b = {motorRunID, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    const std::string frame(reinterpret_cast<const char*>(b.data()), b.size());
    CanMessage msg(motorid1, frame);
    canDriver_.sendMessage(msg);
}

} // namespace twin_rotor
