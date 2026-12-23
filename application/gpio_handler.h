#pragma once

#include <stdbool.h>

#include "periph/gpio.h"

/**
 * @brief Configure an arbitrary GPIO pin.
 *
 * @param[in] pin   GPIO pin to configure.
 * @param[in] mode  RIOT GPIO mode, for example GPIO_OUT or GPIO_IN_PU.
 *
 * @return 0 on success, a negative errno value on failure.
 */
int gpio_handler_init_pin(gpio_t pin, gpio_mode_t mode);

/**
 * @brief Set an arbitrary GPIO output pin to a logic level.
 *
 * @param[in] pin   GPIO output pin.
 * @param[in] high  true for HIGH, false for LOW.
 */
void gpio_handler_set_pin(gpio_t pin, bool high);

/**
 * @brief Read the current logic level of an arbitrary GPIO pin.
 *
 * @param[in] pin GPIO pin to read.
 *
 * @return true when the pin is HIGH, otherwise false.
 */
bool gpio_handler_read_pin(gpio_t pin);

/**
 * @brief Initialize the board LEDs and user button GPIO interrupt.
 *
 * @return 0 on success, a negative errno value on failure.
 */
int gpio_handler_init(void);

/** @brief Set the red LED state. */
void gpio_handler_set_red(bool on);

/** @brief Set the blue LED state. */
void gpio_handler_set_blue(bool on);

/** @brief Toggle the red LED. */
void gpio_handler_toggle_red(void);

/** @brief Toggle the blue LED. */
void gpio_handler_toggle_blue(void);

/**
 * @brief Read the current user button state.
 *
 * @return true while the active-low user button is pressed.
 */
bool gpio_handler_button_is_pressed(void);
