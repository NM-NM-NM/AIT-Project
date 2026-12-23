#include <stdbool.h>
#include <string.h>

#include "thread.h"
#include "ztimer.h"

#include "periph/gpio.h"

#include "gpio_handler.h"
#include "led_matrix_1088bs_handler.h"

#define MATRIX1088BS_ROWS             (8U)
#define MATRIX1088BS_COLUMNS          (8U)
#define MATRIX1088BS_SCAN_TIME_MS     (1U)

/*
 * Default wiring for a user-wired 1088BS matrix on the Feather Sense.
 * Change these two arrays to match the actual matrix wiring.
 * P0.04 is reserved for the HW-38 sensor and is intentionally not used here.
 */
static const gpio_t _row_pins[MATRIX1088BS_ROWS] = {
    GPIO_PIN(0, 2), GPIO_PIN(0, 3), GPIO_PIN(0, 5), GPIO_PIN(0, 6),
    GPIO_PIN(0, 7), GPIO_PIN(0, 8), GPIO_PIN(0, 9), GPIO_PIN(0, 10),
};

static const gpio_t _column_pins[MATRIX1088BS_COLUMNS] = {
    GPIO_PIN(1, 0), GPIO_PIN(1, 1), GPIO_PIN(1, 3), GPIO_PIN(1, 4),
    GPIO_PIN(1, 5), GPIO_PIN(1, 6), GPIO_PIN(1, 7), GPIO_PIN(0, 16),
};

/* Adapt these values if the matrix is wired with inverted active levels. */
#define MATRIX1088BS_ROW_ACTIVE_LEVEL       (1)
#define MATRIX1088BS_COLUMN_ACTIVE_LEVEL    (1)

static char _scan_stack[THREAD_STACKSIZE_DEFAULT];
static uint8_t _frame[MATRIX1088BS_ROWS];
static uint8_t _active_row;

static void _set_pin_level(gpio_t pin, bool active, bool active_level)
{
    gpio_handler_set_pin(pin, active == active_level);
}

static void _disable_all_rows(void)
{
    for (unsigned row = 0; row < MATRIX1088BS_ROWS; row++) {
        _set_pin_level(_row_pins[row], false, MATRIX1088BS_ROW_ACTIVE_LEVEL);
    }
}

static void _set_columns(uint8_t row_data)
{
    for (unsigned col = 0; col < MATRIX1088BS_COLUMNS; col++) {
        bool pixel_on = (row_data & (1U << col)) != 0;
        _set_pin_level(_column_pins[col], pixel_on,
                       MATRIX1088BS_COLUMN_ACTIVE_LEVEL);
    }
}

static void *_scan_thread(void *arg)
{
    (void)arg;

    while (1) {
        _disable_all_rows();
        _set_columns(_frame[_active_row]);
        _set_pin_level(_row_pins[_active_row], true,
                       MATRIX1088BS_ROW_ACTIVE_LEVEL);

        _active_row = (uint8_t)((_active_row + 1U) % MATRIX1088BS_ROWS);
        ztimer_sleep(ZTIMER_MSEC, MATRIX1088BS_SCAN_TIME_MS);
    }

    return NULL;
}

int led_matrix_1088bs_init(void)
{
    for (unsigned row = 0; row < MATRIX1088BS_ROWS; row++) {
        int result = gpio_handler_init_pin(_row_pins[row], GPIO_OUT);
        if (result < 0) {
            return result;
        }
    }

    for (unsigned col = 0; col < MATRIX1088BS_COLUMNS; col++) {
        int result = gpio_handler_init_pin(_column_pins[col], GPIO_OUT);
        if (result < 0) {
            return result;
        }
    }

    led_matrix_1088bs_clear();
    _disable_all_rows();

    kernel_pid_t pid = thread_create(_scan_stack, sizeof(_scan_stack),
                                     THREAD_PRIORITY_MAIN - 1,
                                     THREAD_CREATE_STACKTEST,
                                     _scan_thread, NULL,
                                     "1088bs-matrix");
    if (pid < 0) {
        return (int)pid;
    }

    return 0;
}

void led_matrix_1088bs_clear(void)
{
    memset(_frame, 0, sizeof(_frame));
}

void led_matrix_1088bs_set_pixel(uint8_t row, uint8_t col, bool on)
{
    if ((row >= MATRIX1088BS_ROWS) || (col >= MATRIX1088BS_COLUMNS)) {
        return;
    }

    if (on) {
        _frame[row] |= (uint8_t)(1U << col);
    }
    else {
        _frame[row] &= (uint8_t)~(1U << col);
    }
}

void led_matrix_1088bs_set_row(uint8_t row, uint8_t columns)
{
    if (row < MATRIX1088BS_ROWS) {
        _frame[row] = columns;
    }
}

void led_matrix_1088bs_get_frame(uint8_t frame[8])
{
    if (frame != NULL) {
        memcpy(frame, _frame, sizeof(_frame));
    }
}
