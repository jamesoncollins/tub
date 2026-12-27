cmake_minimum_required(VERSION 3.21)

# Expose the hub to CMake Tools when the repository root is open.
set(HUB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/devices/ble-sensor-node/firmware/tub-sensor-hub")
set(HUB_BOARD firebeetle)
set(IDF_TARGET esp32c6)
set(EXTRA_COMPONENT_DIRS "${HUB_DIR}/main")
set(SDKCONFIG "${CMAKE_BINARY_DIR}/sdkconfig")
set(SDKCONFIG_DEFAULTS "${HUB_DIR}/sdkconfig.defaults;${HUB_DIR}/sdkconfig.firebeetle")
option(HUB_RELEASE "Optimize FireBeetle firmware for speed" OFF)
if(HUB_RELEASE)
    list(APPEND SDKCONFIG_DEFAULTS "${HUB_DIR}/sdkconfig.release")
endif()

set(ENV{ESP_MERGE_BIN_OUTPUT} "hub_firebeetle_full.bin")
include("$ENV{IDF_PATH}/tools/cmake/project.cmake")
idf_build_set_property(MINIMAL_BUILD ON)
project(hub_firebeetle)

# ESP-IDF's merge target already depends on the app and bootloader.
add_dependencies(merge-bin partition-table)
add_custom_target(firmware ALL DEPENDS merge-bin)
