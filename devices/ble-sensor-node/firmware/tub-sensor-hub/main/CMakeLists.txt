idf_component_register(SRCS "hub.c" "registers.c"
    PRIV_INCLUDE_DIRS "../../../../../software/tub-sensor-hub-protocol/include"
    PRIV_REQUIRES esp_driver_gpio esp_driver_i2c esp_driver_pcnt esp_hw_support esp_timer nvs_flash hal bt)
if(HUB_BOARD STREQUAL "firebeetle")
    if(NOT CONFIG_BT_NIMBLE_ENABLED OR NOT CONFIG_BT_NIMBLE_NVS_PERSIST)
        message(FATAL_ERROR "FireBeetle needs NimBLE and bond persistence. Configure a fresh build directory.")
    endif()
    target_sources(${COMPONENT_LIB} PRIVATE "ble_server.c" "ble_data.c")
elseif(HUB_BOARD STREQUAL "thing_plus")
    target_compile_definitions(${COMPONENT_LIB} PRIVATE HUB_THING_PLUS=1)
endif()
