cmake_minimum_required(VERSION 3.16)
project(twin_rotor LANGUAGES CXX)

# -----------------------------
# C++ standard
# -----------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# -----------------------------
# Options
# -----------------------------
option(ENABLE_RTIMULIB2 "Build with RTIMULib2 (Linux/Raspberry Pi)" ON)

# If building on Windows, default OFF (RTIMULib2 usually won't build there)
if (WIN32)
  set(ENABLE_RTIMULIB2 OFF CACHE BOOL "Build with RTIMULib2 (Linux/Raspberry Pi)" FORCE)
endif()

# -----------------------------
# Your executable
# -----------------------------
add_executable(twin_rotor_app
  app/main.cpp
  src/twin_rotor.cpp
  src/serial.cpp
  src/encoder.cpp
  src/imu.cpp
  src/motor_driver.cpp
  src/pid_lib.cpp
)

# Your includes
target_include_directories(twin_rotor_app PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${CMAKE_CURRENT_SOURCE_DIR}/external/socketcan_wrapper/include
  ${CMAKE_CURRENT_SOURCE_DIR}/external/ICM20948-linux-i2c-main/src
  ${CMAKE_CURRENT_SOURCE_DIR}/external/ICM20948-linux-i2c-main/src/ahrs
  ${CMAKE_CURRENT_SOURCE_DIR}/external/ICM20948-linux-i2c-main/I2C/src
)

# Warnings (optional but nice)
if (MSVC)
  target_compile_options(twin_rotor_app PRIVATE /W4)
else()
  target_compile_options(twin_rotor_app PRIVATE -Wall -Wextra -Wpedantic)
endif()

find_package(Threads REQUIRED)
target_link_libraries(twin_rotor_app PRIVATE Threads::Threads)

# -----------------------------
# RTIMULib2 integration (Linux only)
# -----------------------------
if (ENABLE_RTIMULIB2)
  if (UNIX AND NOT APPLE)
    # RTIMULib2 headers
    target_include_directories(twin_rotor_app PRIVATE
      ${CMAKE_CURRENT_SOURCE_DIR}/third_party/RTIMULib2/RTIMULib
      ${CMAKE_CURRENT_SOURCE_DIR}/third_party/RTIMULib2/RTIMULib/IMUDrivers
    )

    # Compile RTIMULib2 sources into your executable
    file(GLOB RTIMU_SOURCES
      ${CMAKE_CURRENT_SOURCE_DIR}/third_party/RTIMULib2/RTIMULib/*.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/third_party/RTIMULib2/RTIMULib/IMUDrivers/*.cpp
    )

    target_sources(twin_rotor_app PRIVATE ${RTIMU_SOURCES})


    # Optional: define a macro you can use in your code if needed
    target_compile_definitions(twin_rotor_app PRIVATE USE_RTIMULIB2=1)

  else()
    message(FATAL_ERROR
      "ENABLE_RTIMULIB2 is ON but you are not on Linux. "
      "Turn it OFF: -DENABLE_RTIMULIB2=OFF (or build on Raspberry Pi)."
    )
  endif()
endif()

# SocketCAN wrapper sources
target_sources(twin_rotor_app PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/external/socketcan_wrapper/src/CanDriver.cpp
)

# ICM20948 sources
file(GLOB ICM20948_AHRS_SOURCES
  ${CMAKE_CURRENT_SOURCE_DIR}/external/ICM20948-linux-i2c-main/src/ahrs/*.cpp
)

target_sources(twin_rotor_app PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/external/ICM20948-linux-i2c-main/src/icm20948.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/external/ICM20948-linux-i2c-main/I2C/src/i2c.cpp
  ${ICM20948_AHRS_SOURCES}
)

# -----------------------------
# Helpful output
# -----------------------------
message(STATUS "ENABLE_RTIMULIB2 = ${ENABLE_RTIMULIB2}")
message(STATUS "CMAKE_SYSTEM_NAME = ${CMAKE_SYSTEM_NAME}")
