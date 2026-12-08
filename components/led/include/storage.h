#ifndef STORAGE_H
#define STORAGE_H

#include "esp_err.h"

/**
 * Note: Errors are logged and povided to the caller. No need to log
 * them twice.
 */
esp_err_t led_get_intensity_from_flash(uint8_t *intensity_percent);

/**
 * Note: Errors are logged and povided to the caller. No need to log
 * them twice.
 */
esp_err_t led_set_intensity_in_flash(uint8_t intensity_percent);

#endif // STORAGE_H