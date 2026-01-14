#pragma once
#include <cstdint>

namespace twin_rotor {

struct Vec3 {
    float x, y, z;
};

class IMU_My {
public:
    // iniName is the prefix for RTIMULib.ini settings (RTIMULib2 uses this)
    explicit IMU_My(const char* iniName = "RTIMULib");
    ~IMU_My();

    IMU_My(const IMU_My&) = delete;
    IMU_My& operator=(const IMU_My&) = delete;

    // returns true if IMU detected and initialized
    bool begin(bool enable_accel = true, bool enable_gyro = true, bool enable_mag = true);

    // call each loop; returns true if a new sample was read
    bool read();

    // last sample (scaled units from RTIMULib2)
    Vec3 accel_g() const;      // g
    Vec3 gyro_rads() const;    // rad/s
    Vec3 mag_uT() const;       // uT (if enabled)

    int poll_interval_ms() const;

private:
    class Impl;
    Impl* p_;   // PIMPL hides RTIMULib headers from your header
};

} // namespace twin_rotor