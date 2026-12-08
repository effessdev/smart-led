#include "mqtt.h"
#include "esp_event.h"
#include "esp_log.h"
#include "mqtt_client.h"
#include <stdio.h>

static const char *TAG = "mqtt_demo";
static esp_mqtt_client_handle_t s_mqtt_client = NULL;
static bool s_mqtt_connected = false;

static void publish_temperature_int(int temperature) {
  if (!s_mqtt_connected || s_mqtt_client == NULL) {
    ESP_LOGW(TAG, "MQTT not connected; skipping publish");
    return;
  }

  char payload[16];
  int written = snprintf(payload, sizeof(payload), "%d", temperature);
  if (written <= 0 || written >= (int)sizeof(payload)) {
    ESP_LOGE(TAG, "Failed to format temperature payload");
    return;
  }

  int msg_id = esp_mqtt_client_publish(
      s_mqtt_client, "effessdev/smart-led/temperature", payload,
      0, /* 0 computes length from null-terminated string */
      1, /* QoS 1 */
      0  /* retain = 0 */
  );

  if (msg_id >= 0) {
    ESP_LOGI(
        TAG,
        "Published %s to effessdev/smart-led/temperature (msg_id=%d)",
        payload, msg_id);
  } else {
    ESP_LOGE(TAG, "Failed to publish temperature");
  }
}

static void mqtt_event_handler(void *handler_args,
                               esp_event_base_t base,
                               int32_t event_id, void *event_data) {
  esp_mqtt_event_handle_t event = event_data;

  switch ((esp_mqtt_event_id_t)event_id) {
  case MQTT_EVENT_CONNECTED:
    s_mqtt_connected = true;
    ESP_LOGI(TAG, "Connected to HiveMQ broker");
    publish_temperature_int(25);
    break;

  case MQTT_EVENT_DISCONNECTED:
    s_mqtt_connected = false;
    ESP_LOGW(TAG, "Disconnected from HiveMQ broker");
    break;

  case MQTT_EVENT_PUBLISHED:
    ESP_LOGI(TAG, "Publish acknowledged, msg_id=%d", event->msg_id);
    break;

  case MQTT_EVENT_ERROR:
    ESP_LOGE(TAG, "MQTT error occurred");
    break;

  default:
    break;
  }
}

void mqtt_app_start(void) {
  const esp_mqtt_client_config_t mqtt_cfg = {
      .broker.address.uri = "mqtt://broker.hivemq.com:1883",
  };

  s_mqtt_client = esp_mqtt_client_init(&mqtt_cfg);
  esp_mqtt_client_register_event(s_mqtt_client, ESP_EVENT_ANY_ID,
                                 mqtt_event_handler, NULL);
  esp_mqtt_client_start(s_mqtt_client);
}
