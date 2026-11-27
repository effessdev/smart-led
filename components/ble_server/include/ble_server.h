#pragma once

#include "esp_err.h"
#include "esp_event.h"

ESP_EVENT_DECLARE_BASE(BLE_SERVER_EVENT);

typedef enum {
  BLE_SERVER_EVENT_SET_INTENSITY,
  BLE_SERVER_EVENT_SET_PATTERN,
  BLE_SERVER_EVENT_TRIGGER_OTA,
} ble_server_event_id_t;

esp_err_t ble_server_init(void);
