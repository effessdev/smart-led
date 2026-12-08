idf_component_register(
    SRCS "mqtt.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES esp_event esp_wifi nvs_flash mqtt log
)