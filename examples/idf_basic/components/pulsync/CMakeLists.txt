# Thin wrapper: register the library root as an IDF component for this example.
get_filename_component(PULSYNC_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)

idf_component_register(
    SRCS
        "${PULSYNC_ROOT}/src/PulsyncClass.cpp"
        "${PULSYNC_ROOT}/src/core/pulsync_scheduler.c"
        "${PULSYNC_ROOT}/src/core/pulsync_nvs.c"
        "${PULSYNC_ROOT}/src/core/pulsync_wifi.c"
        "${PULSYNC_ROOT}/src/core/pulsync_wifi_store.c"
        "${PULSYNC_ROOT}/src/core/pulsync_transport.c"
        "${PULSYNC_ROOT}/src/core/pulsync_enroll.c"
        "${PULSYNC_ROOT}/src/core/pulsync_heartbeat.c"
        "${PULSYNC_ROOT}/src/core/pulsync_ota.c"
        "${PULSYNC_ROOT}/src/core/pulsync_config.c"
        "${PULSYNC_ROOT}/src/core/pulsync_portal.c"
        "${PULSYNC_ROOT}/src/core/pulsync_version.c"
    INCLUDE_DIRS
        "${PULSYNC_ROOT}/src"
    REQUIRES
        nvs_flash
        esp_wifi
        esp_event
        esp_netif
        esp_http_client
        mqtt
        esp_https_ota
        app_update
        esp_timer
        esp_http_server
        mbedtls
        mdns
        freertos
        esp_driver_gpio
        esp_system
        log
)
