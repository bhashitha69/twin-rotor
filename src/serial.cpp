#include "twin_rotor/serial.hpp"

#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#include <cstring>
#include <stdexcept>

static speed_t baudToSpeed(int baud) {
    switch (baud) {
        case 9600:   return B9600;
        case 19200:  return B19200;
        case 38400:  return B38400;
        case 57600:  return B57600;
        case 115200: return B115200;
        case 230400: return B230400;
        case 460800: return B460800;
        case 921600: return B921600;
        default:
            throw std::runtime_error("Unsupported baud rate in this example.");
    }
}

Serial::Serial(const std::string& device, int baud) {
    fd_ = ::open(device.c_str(), O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (fd_ < 0) throw std::runtime_error("Failed to open " + device);

    termios tty{};
    if (tcgetattr(fd_, &tty) != 0) throw std::runtime_error("tcgetattr failed");

    // Raw mode (no echo, no line processing)
    cfmakeraw(&tty);

    // 8N1
    tty.c_cflag &= ~PARENB;  // no parity
    tty.c_cflag &= ~CSTOPB;  // 1 stop bit
    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8;      // 8 data bits

    // Enable receiver, ignore modem control lines
    tty.c_cflag |= (CLOCAL | CREAD);

    // No HW flow control
    tty.c_cflag &= ~CRTSCTS;

    // No SW flow control
    tty.c_iflag &= ~(IXON | IXOFF | IXANY);

    // Set baud
    speed_t spd = baudToSpeed(baud);
    cfsetispeed(&tty, spd);
    cfsetospeed(&tty, spd);

    // Make reads return immediately (we'll do timeout with select)
    tty.c_cc[VMIN]  = 0;
    tty.c_cc[VTIME] = 0;

    if (tcsetattr(fd_, TCSANOW, &tty) != 0) throw std::runtime_error("tcsetattr failed");
}

Serial::~Serial() {
    if (fd_ >= 0) ::close(fd_);
}

bool Serial::isOpen() const { return fd_ >= 0; }

int Serial::writeBytes(const uint8_t* data, int len) {
    if (fd_ < 0) return -1;
    return static_cast<int>(::write(fd_, data, len));
}

int Serial::readBytes(uint8_t* out, int len, int timeout_ms) {
    if (fd_ < 0) return -1;

    fd_set set;
    FD_ZERO(&set);
    FD_SET(fd_, &set);

    timeval tv{};
    tv.tv_sec  = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;

    int rv = select(fd_ + 1, &set, nullptr, nullptr, &tv);
    if (rv <= 0) return 0; // timeout or error (keep simple)

    int n = static_cast<int>(::read(fd_, out, len));
    return (n < 0) ? 0 : n;
}