/**
 * @file state.h
 * @author Vladyslav Aviedov <vladaviedov at protonmail dot com>
 * @version dev
 * @date 2026
 * @license GPLv3.0
 * @brief State object definition.
 */
#pragma once

#include "meas.h"
#include "util.h"

typedef struct {
	gate_speed gate;
	source_channel source;
	logic hold;
	uint32_t frequency;
} state;
