#include "twin_rotor/imu.hpp"

#include <cstdio>
#include <new>

// RTIMULib2 headers (only here)
#include "RTIMULib.h"

namespace twin_rotor {

class IMU_My::Impl {
public:
    explicit Impl(const char* iniName)
        : settings(iniName), imu(nullptr), last{} {}

    RTIMUSettings settings;
    RTIMU* imu;
    RTIMUData last;
    bool enabled_mag = true;
};

IMU_My::IMU_My(const char* iniName) : p_(new Impl(iniName)) {}

IMU_My::~IMU_My() {
    // RTIMULib2 createIMU() returns heap object; delete is typical
    delete p_->imu;
    delete p_;
}

bool IMU_My::begin(bool enable_accel, bool enable_gyro, bool enable_mag) {
    p_->imu = RTIMU::createIMU(&p_->settings);
    if (!p_->imu || p_->imu->IMUType() == RTIMU_TYPE_NULL) {
        return false;
    }

    p_->imu->IMUInit();

    p_->imu->setAccelEnable(enable_accel);
    p_->imu->setGyroEnable(enable_gyro);
    p_->imu->setCompassEnable(enable_mag);
    p_->enabled_mag = enable_mag;

    return true;
}

bool IMU_My::read() {
    if (!p_->imu) return false;

    if (p_->imu->IMURead()) {
        p_->last = p_->imu->getIMUData();
        return true;
    }
    return false;
}

Vec3 IMU_My::accel_g() const {
    return { (float)p_->last.accel.x(), (float)p_->last.accel.y(), (float)p_->last.accel.z() };
}

Vec3 IMU_My::gyro_rads() const {
    return { (float)p_->last.gyro.x(), (float)p_->last.gyro.y(), (float)p_->last.gyro.z() };
}

Vec3 IMU_My::mag_uT() const {
    return { (float)p_->last.compass.x(), (float)p_->last.compass.y(), (float)p_->last.compass.z() };
}

int IMU_My::poll_interval_ms() const {
    if (!p_->imu) return 10;
    return p_->imu->IMUGetPollInterval();
}

} // namespace twin_rotor