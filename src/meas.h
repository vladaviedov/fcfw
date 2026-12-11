/**
 * @file meas.h
 * @author Vladyslav Aviedov <vladaviedov at protonmail dot com>
 * @version 1.0.0
 * @date 2025-2026
 * @license GPLv3.0
 * @brief Frequency counter measurement unit driver.
 */
#pragma once

#include <stdint.h>

/**
 * @enum gate_speed
 * Measurement unit gate frequency setting.
 */
typedef enum {
	GS_16HZ = 0,
	GS_8HZ = 1,
	GS_4HZ = 2,
	GS_2HZ = 3,
	GS_1S = 4,
	GS_2S = 5,
	GS_4S = 6,
	GS_8S = 7,
} gate_speed;

typedef enum {
	SC_CH_A = 0,
	SC_CH_B = 1,
} source_channel;

/**
 * @brief Fully reset measurement unit.
 */
void meas_reset(void);

/**
 * @brief Change gate speed.
 *
 * @param[in] gs - New gate speed.
 */
void meas_set_gate(gate_speed gs);

/**
 * @brief Change measurement source.
 *
 * @param[in] sc - New channel to select.
 */
void meas_set_source(source_channel sc);

/**
 * @brief Sample & hold current counter value.
 */
void meas_capture(void);

/**
 * @brief Retrieve held data from serializer.
 *
 * @return Stored counter value.
 * @note This data is not scaled by the gate speed.
 */
uint32_t meas_load_raw(void);
