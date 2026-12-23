#include <errno.h>
#include <stdbool.h>

#include "board.h"
#include "periph/gpio.h"

#include "gpio_handler.h"

static void _button_callback(void *arg)
{
    (void)arg;

    /* BTN0 is active-low. Reflect its state on the blue LED. */
    gpio_handler_set_blue(gpio_handler_button_is_pressed());
}

int gpio_handler_init_pin(gpio_t pin, gpio_mode_t mode)
{
    return gpio_init(pin, mode);
}

void gpio_handler_set_pin(gpio_t pin, bool high)
{
    if (high) {
        gpio_set(pin);
    }
    else {
        gpio_clear(pin);
    }
}

bool gpio_handler_read_pin(gpio_t pin)
{
    return gpio_read(pin);
}

int gpio_handler_init(void)
{
    int result = gpio_handler_init_pin(LED0_PIN, GPIO_OUT);
    if (result < 0) {
        return result;
    }
    gpio_clear(LED0_PIN);

    result = gpio_handler_init_pin(LED1_PIN, GPIO_OUT);
    if (result < 0) {
        return result;
    }
    gpio_clear(LED1_PIN);

    result = gpio_init_int(BTN0_PIN, BTN0_MODE, GPIO_BOTH,
                           _button_callback, NULL);
    if (result < 0) {
        return result;
    }

    return 0;
}

void gpio_handler_set_red(bool on)
{
    if (on) {
        gpio_handler_set_pin(LED0_PIN, true);
    }
    else {
        gpio_handler_set_pin(LED0_PIN, false);
    }
}

void gpio_handler_set_blue(bool on)
{
    if (on) {
        gpio_handler_set_pin(LED1_PIN, true);
    }
    else {
        gpio_handler_set_pin(LED1_PIN, false);
    }
}

void gpio_handler_toggle_red(void)
{
    gpio_toggle(LED0_PIN);
}

void gpio_handler_toggle_blue(void)
{
    gpio_toggle(LED1_PIN);
}

bool gpio_handler_button_is_pressed(void)
{
    return !gpio_handler_read_pin(BTN0_PIN);
}
