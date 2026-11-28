#include "ble_server.h"
#include "esp_app_desc.h"
#include "esp_err.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h" // IWYU pragma: keep
#include "freertos/task.h"
#include "led.h"
#include "nvs_flash.h"
#include "ota.h"
#include "string.h"
#include "wifi_manager.h"

static led_t *led_obj = NULL;

#define WIFI_MAX_RETRY 5

static void ble_server_event_handler(void *arg,
                                     esp_event_base_t event_base,
                                     int32_t event_id,
                                     void *event_data) {
  switch (event_id) {
  case BLE_SERVER_EVENT_SET_INTENSITY:
    if (led_obj != NULL && event_data != NULL) {
      uint8_t intensity = *(const uint8_t *)event_data;
      ESP_LOGI("APP_MGR", "Applying new intensity: %d%%", intensity);
      led_set_intensity(led_obj, intensity);
    }
    break;

  case BLE_SERVER_EVENT_SET_PATTERN:
    if (led_obj != NULL && event_data != NULL) {
      ESP_LOGI("APP_MGR", "Applying new pattern");
      led_set_pattern(led_obj, (const uint8_t *)event_data);
    }
    break;

  case BLE_SERVER_EVENT_TRIGGER_OTA:
    ESP_LOGI("APP_MGR", "Received OTA trigger via BLE");
    // Disable WiFi power save to ensure OTA works reliably
    esp_wifi_set_ps(WIFI_PS_NONE);
    perform_ota_update();
    break;
  }
}

void app_main(void) {
  const esp_app_desc_t *running_app_info = esp_app_get_description();

  ESP_LOGI("MAIN", "Firmware version: %s", running_app_info->version);
  ESP_LOGI("MAIN", "Compile date: %s", running_app_info->date);
  ESP_LOGI("MAIN", "Compile time: %s", running_app_info->time);

  esp_err_t ret = nvs_flash_init();
  if (ret == ESP_ERR_NVS_NO_FREE_PAGES ||
      ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    ESP_ERROR_CHECK(nvs_flash_erase());
    ret = nvs_flash_init();
  }
  ESP_ERROR_CHECK(ret);

  ESP_ERROR_CHECK(esp_event_loop_create_default());

  /* Initialize WiFi (connect to AP) so OTA and internet access work
   */
  wifi_manager_init_sta();

  led_obj = led_init(GPIO_NUM_18, LEDC_CHANNEL_0, LEDC_TIMER_0);

  uint8_t blink_pattern[12] = {1, 1, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0};
  led_set_pattern(led_obj, blink_pattern);
  led_start_pattern(led_obj);

  ESP_ERROR_CHECK(
      esp_event_handler_register(BLE_SERVER_EVENT, ESP_EVENT_ANY_ID,
                                 ble_server_event_handler, NULL));

  ble_server_init();

  // The main task can just clean up and delete itself now
  vTaskDelete(NULL);
}
