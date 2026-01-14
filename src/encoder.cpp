#include "twin_rotor/encoder.hpp"

namespace twin_rotor {

Encoder::Encoder(Serial& ser) : ser_(ser) {}

int Encoder::writeRequest() {
    // writeBytes needs a pointer to bytes
    const std::uint8_t cmd = COMMAND_BYTE;
    return ser_.writeBytes(&cmd, 1);
}

int Encoder::readResponse(std::uint8_t* out, int len, int timeout_ms) {
    return ser_.readBytes(out, len, timeout_ms);
}

void Encoder::set_zero_point(int64_t zero_point_1, int64_t zero_point_2) {
    zero_point_1_ = zero_point_1;
    zero_point_2_ = zero_point_2;
}

bool Encoder::update(){
    // 1) Send request (optional if you do it elsewhere)
    if (writeRequest() != 1) {
        return false;
    }

    // 2) Receive DATA_SIZE bytes
    int n = readResponse(buf_.data(), static_cast<int>(DATA_SIZE), time_out_s_);

    // 3) Validate read
    if (n != static_cast<int>(DATA_SIZE)) {
        return false;  // timeout or partial packet
    }

    // 4) Parse rx[...] here (example placeholder)
    // Example: if packet is 2x int32 (8 bytes)
    int32_t e1 = (int32_t)(buf_[0] | (buf_[1] << 8) | (buf_[2] << 16) | (buf_[3] << 24));
    int32_t e2 = (int32_t)(buf_[4] | (buf_[5] << 8) | (buf_[6] << 16) | (buf_[7] << 24));
    encoder_1_ = (int64_t)e1;
    encoder_2_ = (int64_t)e2;

    return true;
}

void Encoder::wait_until_ready() {
}

void Encoder::set_current_to_zero_points(){
    this->update();
    zero_point_1_ = encoder_1_;
    zero_point_2_ = encoder_2_;
}

int Encoder::encoder1() const {
    return static_cast<int>(encoder_1_ - zero_point_1_);
}

int Encoder::encoder2() const {
    return static_cast<int>(encoder_2_ - zero_point_2_);
}

} // namespace twin_rotor
