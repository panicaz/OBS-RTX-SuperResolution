/*
obs-rtx_superresolution
Copyright (C) 2023 Ben Jolley

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License along
with this program. If not, see <https://www.gnu.org/licenses/>
*/

#pragma once

#include <stdbool.h>
#include <stdint.h>

#define S_SCALE_NONE 0
#define S_SCALE_133x 1
#define S_SCALE_15x 2
#define S_SCALE_2x 3
#define S_SCALE_3x 4
#define S_SCALE_4x 5
#define S_SCALE_N 6
#define S_MAX_DIMENSION 16384

/*
* Input resolution limits for each scale, as defined by nVidia.
* See https://docs.nvidia.com/deeplearning/maxine/vfx-sdk-programming-guide/index.html#super-res-filter
*/
static const uint32_t nv_type_resolutions[S_SCALE_N][2][2] = {
	{{160, 90}, {1920, 1080}}, // S_SCALE_NONE, also used as the Artifact Reduction minimum
	{{160, 90}, {3840, 2160}}, // S_SCALE_133x
	{{160, 90}, {3840, 2160}}, // S_SCALE_15x
	{{160, 90}, {3840, 2160}}, // S_SCALE_2x
	{{160, 90}, {1280, 720}},  // S_SCALE_3x
	{{160, 90}, {960, 540}}    // S_SCALE_4x
};

static inline void get_scale_factor(uint32_t s_scale, uint32_t in_x, uint32_t in_y, uint32_t *out_x, uint32_t *out_y)
{
	const float scale_133 = 4.0f / 3.0f;
	float scale = 1.0f;

	switch (s_scale) {
	case S_SCALE_133x: scale = scale_133; break;
	case S_SCALE_15x: scale = 1.5f; break;
	case S_SCALE_2x: scale = 2.0f; break;
	case S_SCALE_3x: scale = 3.0f; break;
	case S_SCALE_4x: scale = 4.0f; break;
	}

	*out_x = (uint32_t)(in_x * scale + 0.5f);
	*out_y = (uint32_t)(in_y * scale + 0.5f);
}

static inline bool validate_scaling_aspect(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2)
{
	return (x1 * y2) == (y1 * x2);
}

/*
* return - True if the input resolution falls within the bounds defined by nVidia
* for the given scale. The output bounds are implied by the input bounds.
*/
static inline bool validate_source_size(uint32_t scale, uint32_t x1, uint32_t y1)
{
	if (scale >= S_SCALE_N)
		return false;

	const uint32_t min_width = nv_type_resolutions[scale][0][0];
	const uint32_t max_width = nv_type_resolutions[scale][1][0];
	const uint32_t min_height = nv_type_resolutions[scale][0][1];
	const uint32_t max_height = nv_type_resolutions[scale][1][1];

	return (x1 >= min_width && x1 <= max_width && y1 >= min_height && y1 <= max_height);
}

/*
* Validates a user supplied output resolution for the current input resolution.
*
* param x1, y1 - input dimensions
* param x2, y2 - requested output dimensions
* param is_superres - true for the Super Resolution filter, false for the Upscaling filter
* param matched_scale - optional output, the fixed scale enum matching the requested size for Super Resolution
*
* return - True if the requested output size is supported
*/
static inline bool validate_custom_size(uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, bool is_superres,
					int *matched_scale)
{
	if (matched_scale) {
		*matched_scale = S_SCALE_NONE;
	}

	if (x1 == 0 || y1 == 0 || x2 == 0 || y2 == 0) {
		return false;
	}

	if (x2 > S_MAX_DIMENSION || y2 > S_MAX_DIMENSION) {
		return false;
	}

	/* Only upscaling is supported. */
	if (x2 < x1 || y2 < y1) {
		return false;
	}

	/* The NVIDIA filters expect the output to keep the input aspect ratio. */
	if (!validate_scaling_aspect(x1, y1, x2, y2)) {
		return false;
	}

	if (!is_superres) {
		return true;
	}

	/* Super Resolution only supports the fixed multipliers in nv_type_resolutions. */
	for (uint32_t s = S_SCALE_133x; s < S_SCALE_N; ++s) {
		uint32_t sx, sy;
		get_scale_factor(s, x1, y1, &sx, &sy);

		if (sx == x2 && sy == y2 && validate_source_size(s, x1, y1)) {
			if (matched_scale) {
				*matched_scale = (int)s;
			}

			return true;
		}
	}

	return false;
}
