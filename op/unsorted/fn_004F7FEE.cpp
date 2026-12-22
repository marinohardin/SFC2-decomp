// Unit:      unsorted/fn_004F7FEE.cpp
// Functions: 0x004f7fee to 0x004f7fee, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <math.h>

// HYPOTHESIS: the two globals are pi (a constant in .rdata) and 1/pi (set up at startup by
// 0x004f6771); the function wraps an angle in radians into a turn.
extern const double g_007aa4a8;
extern double g_009346c8;

// FUNCTION: STARFLEETOP 0x004f7fee
void fn_004f7fee(float *angle)
{
	if (fabs(*angle) > g_007aa4a8 + g_007aa4a8)
	{
		float value = *angle;
		int turns = (int)(value * g_009346c8 * 0.5);
		*angle = value - turns * g_007aa4a8 * 2.0;
	}
	if (*angle < 0.0f)
		*angle += g_007aa4a8 + g_007aa4a8;
}
