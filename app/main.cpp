#include "twin_rotor/twin_rotor.hpp"

#include <cstdio>
#include <cstdlib>
#include <chrono>
#include <cstring>
#include <thread>

int main(int argc, char** argv) {
    const char* device = "/dev/ttyS0";
    int baud = 9600;
    bool motor_test = false;

    if (argc > 1) {
        device = argv[1];
    }
    if (argc > 2) {
        baud = std::atoi(argv[2]);
    }
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--motor-test") == 0) {
            motor_test = true;
        }
    }

    (void)device;
    (void)baud;

    twin_rotor::Twin_Rotor rotor;

    if (motor_test) {
        std::printf("Motor test: set both motors to 100 RPM for 2 seconds, then stop\n");
        rotor.motor_.set_speed(200.0f, 200.0f);
        std::this_thread::sleep_for(std::chrono::seconds(2));
        rotor.motor_.stop();
        return 0;
    }

    if (!rotor.imu_.begin(true, true, false)) {
        std::fprintf(stderr, "IMU init failed\n");
        return 1;
    }

    rotor.encoder_.set_current_to_zero_points();

    while (true) {
        const bool enc_ok = rotor.encoder_.update();
        const bool imu_ok = rotor.imu_.read();

        if (imu_ok) {
            const twin_rotor::Vec3 accel = rotor.imu_.accel_g();
            const twin_rotor::Vec3 gyro = rotor.imu_.gyro_rads();
            std::printf(
                "enc1=%d enc2=%d | accel[g]=%.3f %.3f %.3f | gyro[rad/s]=%.3f %.3f %.3f\n",
                enc_ok ? rotor.encoder_.encoder1() : 0,
                enc_ok ? rotor.encoder_.encoder2() : 0,
                accel.x, accel.y, accel.z,
                gyro.x, gyro.y, gyro.z);
        } else {
            std::printf("enc1=%d enc2=%d | imu=NO_DATA\n",
                        enc_ok ? rotor.encoder_.encoder1() : 0,
                        enc_ok ? rotor.encoder_.encoder2() : 0);
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}
