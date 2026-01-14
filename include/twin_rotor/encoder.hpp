#pragma once
#include <cstdint>
#include <cstddef>
#include <vector>
#include <array>

#include "twin_rotor/serial.hpp"   // or "serial.hpp" depending on your paths

namespace twin_rotor {

class Encoder {
public:
    explicit Encoder(Serial& ser);   // store reference (no copy)
    ~Encoder() = default;            // no manual delete

    // sends the command byte
    int writeRequest();

    // reads DATA_SIZE bytes into out (returns number read)
    int readResponse(std::uint8_t* out, int len,int timeout_ms);

    void set_zero_point(int64_t zero_point_1, int64_t zero_point_2);
    
    // updates the internally stored encoder values if unable to obtain the data the values won't be updated and returns False 
    // otherwise returns False
    bool update();

    void wait_until_ready();

    void set_current_to_zero_points();
    int encoder1() const;
    int encoder2() const;



private:
    Serial& ser_;  // reference: Encoder doesn't own Serial

    int64_t encoder_1_ = 0;
    int64_t encoder_2_ = 0;
    int64_t zero_point_1_ = 0;
    int64_t zero_point_2_ = 0;
    
    int time_out_s_ = 1; // 100 ms timeout

    static constexpr std::uint8_t COMMAND_BYTE = 0x63;
    static constexpr std::size_t  DATA_SIZE    = 8;
    
    std::array<std::uint8_t, DATA_SIZE> buf_{};

};

} // namespace twin_rotor
