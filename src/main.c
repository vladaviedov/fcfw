/**
 * @file main.c
 * @author Vladyslav Aviedov <vladaviedov at protonmail dot com>
 * @version 1.0.0
 * @date 2025-2026
 * @license GPLv3.0
 */
#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/delay.h>

#include "io.h"
#include "meas.h"
#include "pins.h"
#include "ssd1306.h"
#include "util.h"

typedef struct {
	gate_speed gate;
	source_channel source;
	logic hold;
} state;

// Interrupt flags
static volatile uint8_t trig_flag = 0;

// Button debouncing
#define BTN_THRESH 100
static uint8_t trig_btn_counter = 0;
static uint8_t sel_btn_counter = 0;

static void reset_pins(void);
static void reset_interrupts(void);
static noreturn void hcf(void);
static logic debounce(const pin *p, uint8_t *ctr);
static uint32_t adjust_count(const state *st, uint32_t raw);

int main(void) {
	state st = {
		.gate = GS_1S,
		.source = SC_CH_A,
		.hold = L_LOW,
	};

	// Init IO
	reset_pins();
	reset_interrupts();

	// Init measurement unit
	meas_reset();
	meas_set_gate(st.gate);
	meas_set_source(st.source);

	// Init indicators
	io_pin_write(&pin_io_acq_led, L_HIGH);
	io_pin_write(&pin_io_hold_led, L_HIGH);

	// Try init display
	if (!ssd1306_init()) {
		hcf();
	}
	ssd1306_render_result(0);

	// Start device logic
	while (1) {
		if (trig_btn_counter > 0 && debounce(&pin_io_trig, &trig_btn_counter)) {
			// Trig btn hit
		}
		if (sel_btn_counter > 0 && debounce(&pin_io_sel, &sel_btn_counter)) {
			// Sel btn hit
		}

		if (trig_flag) {
			trig_flag = 0;
			if (st.hold) {
				continue;
			}

			meas_capture();
			uint32_t result = meas_load_raw();
			uint32_t adjusted = adjust_count(&st, result);
			ssd1306_render_result(adjusted);
		}
	}
}

/**
 * @brief Initialize pin directions & pull-ups.
 */
static void reset_pins(void) {
	// Time Reference
	io_pin_mode(&pin_ref_div0, PC_OUTPUT);
	io_pin_mode(&pin_ref_div1, PC_OUTPUT);
	io_pin_mode(&pin_ref_div2, PC_OUTPUT);
	io_pin_mode(&pin_ref_reset, PC_OUTPUT);
	io_pin_mode(&pin_ref_trig, PC_INPUT_PU);

	// IO
	io_pin_mode(&pin_io_hold_led, PC_OUTPUT);
	io_pin_mode(&pin_io_acq_led, PC_OUTPUT);
	io_pin_mode(&pin_io_sel, PC_INPUT_PU);
	io_pin_mode(&pin_io_trig, PC_INPUT_PU);

	// Serializer
	io_pin_mode(&pin_s_data, PC_INPUT);
	io_pin_mode(&pin_s_clk, PC_OUTPUT);
	io_pin_mode(&pin_s_load, PC_OUTPUT);

	// Display
	// I2C lines are released, external pull-up
	io_pin_mode(&pin_disp_sda, PC_INPUT);
	io_pin_mode(&pin_disp_scl, PC_INPUT);

	// Ensure that I2C ports are programmed to output LOW when set as output
	io_pin_write(&pin_disp_sda, L_LOW);
	io_pin_write(&pin_disp_scl, L_LOW);

	// Counter & channel gate
	io_pin_mode(&pin_ctr_reset, PC_OUTPUT);
	io_pin_mode(&pin_cg_ch_sel, PC_OUTPUT);
}

static void reset_interrupts(void) {
	io_enable_interrupt(&pin_ref_trig);

	sei();
}

static noreturn void hcf(void) {
	uint8_t flag = 0;
	while (1) {
		if (flag) {
			io_pin_write(&pin_io_acq_led, L_HIGH);
			io_pin_write(&pin_io_hold_led, L_HIGH);
		} else {
			io_pin_write(&pin_io_acq_led, L_LOW);
			io_pin_write(&pin_io_hold_led, L_LOW);
		}

		flag = !flag;
		delay_ms(100);
	}
}

static logic debounce(const pin *p, uint8_t *ctr) {
	if (!io_pin_read(p)) {
		(*ctr)++;
	} else {
		(*ctr) = 0;
	}

	return *ctr >= BTN_THRESH ? L_HIGH : L_LOW;
}

static uint32_t adjust_count(const state *st, uint32_t raw) {
	uint32_t count = raw;

	// Channel B does not use the two lowest bits
	if (st->source == SC_CH_B) {
		count >>= 2;
	}

	// Gate scaling
	switch (st->gate) {
	case GS_16HZ:
		return count * 16;
	case GS_8HZ:
		return count * 8;
	case GS_4HZ:
		return count * 4;
	case GS_2HZ:
		return count * 2;
	case GS_1S:
		return count;
	case GS_2S:
		return count / 2;
	case GS_4S:
		return count / 4;
	case GS_8S:
		return count / 8;
	}
}

// Port C interrupts
ISR(PCINT2_vect) {
	// Reference clock trigger
	if (!io_pin_read(&pin_ref_trig)) {
		trig_flag = 1;
	}
}
