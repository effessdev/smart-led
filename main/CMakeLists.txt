idf_component_register(
  SRCS "main.c"
  INCLUDE_DIRS "."
  REQUIRES app_mqtt led ble_server ota wifi_manager esp_wifi esp_event nvs_flash
)