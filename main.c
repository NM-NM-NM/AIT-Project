#include <stdio.h>

#include "application/cord_rd_discovery.h"
#include "application/gcoap_receiver.h"
#include "application/gcoap_sender.h"
#include "application/gpio_handler.h"
#include "application/hw38_handler.h"
#include "application/led_matrix_1088bs_handler.h"
#include "application/saul_receiver.h"

int main(void)
{
    puts("AIT-PR-03: initializing SAUL, gcoap and CoRE RD");

    saul_init();
    if (gpio_handler_init() < 0) {
        puts("GPIO handler initialization failed");
        return 1;
    }
    if (hw38_handler_init() < 0) {
        puts("HW-38 soil moisture sensor initialization failed");
        return 1;
    }
    if (led_matrix_1088bs_init() < 0) {
        puts("1088BS LED matrix initialization failed");
        return 1;
    }
    gcoap_server_init();
    cord_rd_discovery_reset();
    cord_rd_discovery_start();

    /* gcoap_client_init() starts the interactive shell and runs until the
     * application is stopped. */
    gcoap_client_init();

    return 0;
}
