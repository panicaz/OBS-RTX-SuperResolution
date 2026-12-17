#include <stdio.h>

#include "scale-utils.h"

static int failures = 0;

static void check(const char *name, int got, int want)
{
	if (got != want) {
		printf("FAIL %s: got %d, want %d\n", name, got, want);
		failures++;
	}
}

int main(void)
{
	uint32_t w = 0, h = 0;

	get_scale_factor(S_SCALE_133x, 1920, 1080, &w, &h);
	check("1.333x width", (int)w, 2560);
	check("1.333x height", (int)h, 1440);

	get_scale_factor(S_SCALE_15x, 1920, 1080, &w, &h);
	check("1.5x width", (int)w, 2880);
	check("1.5x height", (int)h, 1620);

	get_scale_factor(S_SCALE_2x, 1920, 1080, &w, &h);
	check("2x width", (int)w, 3840);
	check("2x height", (int)h, 2160);

	check("aspect 1080p -> 1440p", validate_scaling_aspect(1920, 1080, 2560, 1440), 1);
	check("aspect rejects rounding", validate_scaling_aspect(1920, 1080, 2560, 1441), 0);

	check("source min 160x90", validate_source_size(S_SCALE_2x, 160, 90), 1);
	check("source below min", validate_source_size(S_SCALE_2x, 159, 90), 0);
	check("source 1080p at 2x", validate_source_size(S_SCALE_2x, 1920, 1080), 1);
	check("source 1080p at 4x", validate_source_size(S_SCALE_4x, 1920, 1080), 0);
	check("source 720p at 3x", validate_source_size(S_SCALE_3x, 1280, 720), 1);
	check("source 721p at 3x", validate_source_size(S_SCALE_3x, 1280, 721), 0);

	int matched = -1;
	check("custom SR 1080p -> 1440p", validate_custom_size(1920, 1080, 2560, 1440, true, &matched), 1);
	check("custom SR matched 1.333x", matched, S_SCALE_133x);
	check("custom SR 1080p -> 2160p", validate_custom_size(1920, 1080, 3840, 2160, true, &matched), 1);
	check("custom SR matched 2x", matched, S_SCALE_2x);
	check("custom UP 1080p -> 1440p", validate_custom_size(1920, 1080, 2560, 1440, false, &matched), 1);
	check("custom wrong aspect", validate_custom_size(1920, 1080, 2560, 1441, true, NULL), 0);
	check("custom downscale", validate_custom_size(1920, 1080, 1280, 720, false, NULL), 0);
	check("custom unsupported SR ratio", validate_custom_size(1920, 1080, 2400, 1350, true, NULL), 0);
	check("custom zero size", validate_custom_size(1920, 1080, 0, 0, false, NULL), 0);
	check("custom too big", validate_custom_size(1920, 1080, S_MAX_DIMENSION + 2, 1080, false, NULL), 0);

	if (failures) {
		printf("%d test(s) failed\n", failures);
		return 1;
	}

	printf("all scale tests passed\n");
	return 0;
}
