/**
 * @file render.c
 * @author Vladyslav Aviedov <vladaviedov at protonmail dot com>
 * @version dev
 * @date 2026
 * @license GPLv3.0
 * @brief Display rendering component.
 */
#include "render.h"

#include <string.h>

#include "ssd1306.h"
#include "state.h"

void render_update(const state *st) {
	uint8_t page[PAGE_SIZE];

	// First page - blank
	memset(page, 0x00, PAGE_SIZE);
	ssd1306_render_page(page);

	// Second page - data
	memset(page, 0x00, PAGE_SIZE);
	uint8_t *trav = page + 128 - 16;
	for (uint32_t i = 0; i < 9; i++) {
		render_num(trav - 4, data % 10);
		trav -= 8;
		data = data / 10;
	}
	send_page(page);

	// Pages 3 to 8 - blank
	memset(page, 0x00, PAGE_SIZE);
	for (uint32_t i = 0; i < 6; i++) {
		send_page(page);
	}
}

/**
 * @brief Render a single digit in 4 columns.
 *
 * @param[out] buf - Pixel buffer.
 * @param[in] num - Number to render.
 */
// static void render_num(uint8_t *buf, uint8_t num) {
// 	switch (num) {
// 	case 0:
// 		buf[0] = 0xf0 | 0x0f;
// 		buf[1] = 0x80 | 0x01;
// 		buf[2] = 0x80 | 0x01;
// 		buf[3] = 0xf0 | 0x0f;
// 		break;
// 	case 1:
// 		buf[0] = 0x00;
// 		buf[1] = 0x00;
// 		buf[2] = 0x00;
// 		buf[3] = 0xf0 | 0x0f;
// 		break;
// 	case 2:
// 		buf[0] = 0xf0 | 0x01;
// 		buf[1] = 0x01 | 0x80 | 0x08;
// 		buf[2] = 0x01 | 0x80 | 0x08;
// 		buf[3] = 0x0f | 0x80;
// 		break;
// 	case 3:
// 		buf[0] = 0x01 | 0x80 | 0x08;
// 		buf[1] = 0x01 | 0x80 | 0x08;
// 		buf[2] = 0x01 | 0x80 | 0x08;
// 		buf[3] = 0xf0 | 0x0f;
// 		break;
// 	case 4:
// 		buf[0] = 0x0f;
// 		buf[1] = 0x08;
// 		buf[2] = 0x08;
// 		buf[3] = 0xff;
// 		break;
// 	case 5:
// 		buf[0] = 0x0f | 0x80;
// 		buf[1] = 0x01 | 0x80 | 0x08;
// 		buf[2] = 0x01 | 0x80 | 0x08;
// 		buf[3] = 0xf0 | 0x01;
// 		break;
// 	case 6:
// 		buf[0] = 0xf0 | 0x0f;
// 		buf[1] = 0x01 | 0x80 | 0x08;
// 		buf[2] = 0x01 | 0x80 | 0x08;
// 		buf[3] = 0xf0;
// 		break;
// 	case 7:
// 		buf[0] = 0x01;
// 		buf[1] = 0x01;
// 		buf[2] = 0x01;
// 		buf[3] = 0xf0 | 0x0f;
// 		break;
// 	case 8:
// 		buf[0] = 0x0f | 0xf0;
// 		buf[1] = 0x01 | 0x80 | 0x08;
// 		buf[2] = 0x01 | 0x80 | 0x08;
// 		buf[3] = 0x0f | 0xf0;
// 		break;
// 	case 9:
// 		buf[0] = 0x0f;
// 		buf[1] = 0x01 | 0x80 | 0x08;
// 		buf[2] = 0x01 | 0x80 | 0x08;
// 		buf[3] = 0xf0 | 0x0f;
// 		break;
// 	}
// }
