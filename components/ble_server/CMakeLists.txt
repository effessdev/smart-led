idf_component_register(
  SRCS "ble_server.c"
  INCLUDE_DIRS "include"
  REQUIRES "log" "bt" "led" "esp_event"
)
