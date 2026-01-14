#pragma once
#include <string>
#include <cstdint>

class Serial {
public:
    Serial(const std::string& device, int baud);
    ~Serial();

    // non-copyable
    Serial(const Serial&) = delete;
    Serial& operator=(const Serial&) = delete;

    bool isOpen() const;

    // write bytes
    int writeBytes(const uint8_t* data, int len);

    // read up to len bytes (returns number read, 0 on timeout)
    int readBytes(uint8_t* out, int len, int timeout_ms);

private:
    int fd_ = -1;
};