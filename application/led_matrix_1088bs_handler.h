#pragma once

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Initialize and start the multiplex scan for an 8x8 1088BS matrix.
 *
 * The default pin mapping is defined in led_matrix_1088bs_handler.c and can
 * be adapted to the user's wiring before flashing the board.
 *
 * @return 0 on success, a negative errno value on GPIO or thread failure.
 */
int led_matrix_1088bs_init(void);

/** @brief Clear all pixels in the matrix frame buffer. */
void led_matrix_1088bs_clear(void);

/**
 * @brief Set one pixel in the frame buffer.
 *
 * @param[in] row   Row index from 0 to 7.
 * @param[in] col   Column index from 0 to 7.
 * @param[in] on    true to light the pixel, false to clear it.
 */
void led_matrix_1088bs_set_pixel(uint8_t row, uint8_t col, bool on);

/**
 * @brief Replace one matrix row in the frame buffer.
 *
 * Bit 0 is column 0 and bit 7 is column 7.
 */
void led_matrix_1088bs_set_row(uint8_t row, uint8_t columns);

/** @brief Copy the current frame buffer into an 8-byte array. */
void led_matrix_1088bs_get_frame(uint8_t frame[8]);
