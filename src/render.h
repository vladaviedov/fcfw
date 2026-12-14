/**
 * @file render.h
 * @author Vladyslav Aviedov <vladaviedov at protonmail dot com>
 * @version dev
 * @date 2026
 * @license GPLv3.0
 * @brief Display rendering component.
 */
#pragma once

#include "state.h"

/**
 * @brief Refresh the display with new data.
 *
 * @param[in] st - State object.
 */
void render_update(const state *st);
