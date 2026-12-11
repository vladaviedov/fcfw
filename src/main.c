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

static volatile uint8_t trig_flag = 0;
static volatile uint8_t hold_btn_flag = 0;
static volatile uint8_t hold_state = 0;

#define BTN_THRESH 100
static uint8_t btn_counter = 0;

static void reset_pins(void);
static void reset_interrupts(void);
static noreturn void hcf(void);

int main(void) {
	// Init IO
	reset_pins();
	reset_interrupts();

	// Init measurement unit
	meas_reset();
	meas_set_gate(GS_1S);
	meas_set_source(SC_CH_A);

	// Init indicators
	io_pin_write(&pin_io_acq_led, L_HIGH);
	io_pin_write(&pin_io_hold_led, L_HIGH);

	// Try init display
	if (!ssd1306_init()) {
		hcf();
	}

	ssd1306_render_result(0);
	while (1) {
		if (hold_btn_flag) {
			if (!io_pin_read(&pin_io_hold_btn)) {
				btn_counter++;
			} else {
				hold_btn_flag = 0;
				btn_counter = 0;
			}

			if (btn_counter >= BTN_THRESH) {
				hold_state = !hold_state;
				hold_btn_flag = 0;
				btn_counter = 0;

				if (hold_state) {
					io_pin_write(&pin_io_acq_led, L_LOW);
					io_pin_write(&pin_io_hold_led, L_HIGH);
				} else {
					io_pin_write(&pin_io_acq_led, L_HIGH);
					io_pin_write(&pin_io_hold_led, L_LOW);
				}
			}
		}

		if (trig_flag) {
			trig_flag = 0;
			if (hold_state) {
				continue;
			}

			meas_capture();
			// TODO: scale by gate speed
			uint32_t result = meas_load();
			ssd1306_render_result(result);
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
	io_enable_interrupt(&pin_io_trig);
	io_enable_interrupt(&pin_io_sel);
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

ISR(PCINT0_vect) {
	// Digital encoder interrupts
	if (!io_pin_read(&pin_io_div_a)) {
	}
	if (!io_pin_read(&pin_io_hold_btn)) {
		hold_btn_flag = 1;
	}
}

ISR(PCINT2_vect) {
	// Reference clock trigger
	if (!io_pin_read(&pin_ref_trig)) {
		trig_flag = 1;
	}
}
