#include <stdbool.h>

#include "periph/gpio.h"

#include "gpio_handler.h"
#include "hw38_handler.h"

#ifndef HW38_DO_PIN
#define HW38_DO_PIN GPIO_PIN(0, 4)
#endif

#ifndef HW38_WET_ACTIVE_LEVEL
#define HW38_WET_ACTIVE_LEVEL 0
#endif

int hw38_handler_init(void)
{
    return gpio_handler_init_pin(HW38_DO_PIN, GPIO_IN);
}

bool hw38_handler_read_raw(void)
{
    return gpio_handler_read_pin(HW38_DO_PIN);
}

bool hw38_handler_is_wet(void)
{
    return hw38_handler_read_raw() == (HW38_WET_ACTIVE_LEVEL != 0);
}
