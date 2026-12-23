#pragma once

#include <stdbool.h>

/**
 * @brief Initialize the digital output (DO) of the HW-38 soil moisture sensor.
 *
 * The default pin is A0/P0.04 on the Adafruit Feather nRF52840 Sense. Override
 * HW38_DO_PIN in the build configuration when the sensor is connected to a
 * different GPIO.
 *
 * @return 0 on success, a negative errno value on failure.
 */
int hw38_handler_init(void);

/**
 * @brief Read the raw digital output of the HW-38 sensor.
 *
 * @return true when the sensor output is HIGH.
 */
bool hw38_handler_read_raw(void);

/**
 * @brief Determine whether the HW-38 reports wet soil.
 *
 * The HW-38 comparator is active-low by default. Override
 * HW38_WET_ACTIVE_LEVEL with 1 if the module is configured active-high.
 *
 * @return true when the configured digital output indicates wet soil.
 */
bool hw38_handler_is_wet(void);
