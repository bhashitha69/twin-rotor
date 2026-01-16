#include "twin_rotor/imu.hpp"

#include <cstdio>
#include <cstring>
#include <new>

#include "icm20948.h"
#include "imu_data.h"

namespace twin_rotor {

class IMU_My::Impl {
public:
    explicit Impl()
        : imu(), cfg(), d(nullptr) {}

    ICM20948 imu;
    ICM20948::Config cfg;
    const IMUData* d;
};

IMU_My::IMU_My() : p_(new Impl()) {}

IMU_My::~IMU_My() {
    delete p_;
}

bool IMU_My::begin(bool enable_accel, bool enable_gyro, bool enable_mag) {
    std::strncpy(p_->cfg.mDevice, "/dev/i2c-1", sizeof(p_->cfg.mDevice) - 1);
    p_->cfg.mDevice[sizeof(p_->cfg.mDevice) - 1] = '\0';

    p_->cfg.mAcc.mEnabled = enable_accel;
    p_->cfg.mGyro.mEnabled = enable_gyro;
    p_->cfg.mMagEnabled = enable_mag;
    p_->cfg.mTemp.mEnabled = false;          // disable temperature sensor (TEMP_DIS set in reset())
    p_->cfg.mAHRS = ICM20948::NONE;          // NO fusion, NO quaternion, NO angles
    p_->cfg.mFramerate = 200.0f;

    if (!p_->imu.initialise(p_->cfg)) {
        std::puts("ICM-20948 init failed");
        return false;
    }

    std::puts("ICM-20948 OK (RAW accel+gyro only, no fusion)");

    return true;
}

bool IMU_My::read() {
    p_->d = &p_->imu.imuDataGet();
    return true;
}

Vec3 IMU_My::accel_g() const {
    if (!p_->d) return {0.0f, 0.0f, 0.0f};
    return { p_->d->mAcc[0], p_->d->mAcc[1], p_->d->mAcc[2] };
}

Vec3 IMU_My::gyro_rads() const {
    if (!p_->d) return {0.0f, 0.0f, 0.0f};
    return { p_->d->mGyro[0], p_->d->mGyro[1], p_->d->mGyro[2] };
}

Vec3 IMU_My::mag_uT() const {
    if (!p_->d) return {0.0f, 0.0f, 0.0f};
    return { p_->d->mMag[0], p_->d->mMag[1], p_->d->mMag[2] };
}

int IMU_My::poll_interval_ms() const {
    if (p_->cfg.mFramerate <= 0.0f) return 10;
    return static_cast<int>(1000.0f / p_->cfg.mFramerate);
}

} // namespace twin_rotor
