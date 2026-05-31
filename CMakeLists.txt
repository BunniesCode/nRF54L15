cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(nRF54L15)

file(GLOB SENSOR_SOURCES "src/sensor/*.c")
file(GLOB NFC_SOURCES "src/nfc/*.c")

target_sources(app PRIVATE src/main.c ${SENSOR_SOURCES} ${NFC_SOURCES})
target_include_directories(app PRIVATE src/sensor src/nfc)