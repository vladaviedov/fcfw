/**
 * @file ssd1306.h
 * @author Vladyslav Aviedov <vladaviedov at protonmail dot com>
 * @version 1.0.0
 * @date 2025-2026
 * @license GPLv3.0
 * @brief SSD1306 driver (I2C).
 */
#pragma once

#include <stdint.h>

#include "util.h"

#define PAGE_SIZE 128

/**
 * @brief Initialize display.
 *
 * @return L_HIGH - No errors.\n
 *         L_LOW - Error during init.
 */
logic ssd1306_init(void);

/**
 * @brief Send display data page over to the display.
 *
 * @param[in] data - Pixel data (one page).
 * @return L_HIGH - No errors.\n
 *         L_LOW - An error occured.
 */
logic ssd1306_render_page(const uint8_t data[PAGE_SIZE]);

/**
 * @brief Display numeric data to user.
 *
 * @param[in] data - Counter data.
 */
void ssd1306_render_result(uint32_t data);
