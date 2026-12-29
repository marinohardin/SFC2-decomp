// Unit:      unsorted/fn_0049E000.cpp
// Functions: 0x0049e0a4 to 0x0049e131, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Tiger/tvectormath.h"

// HYPOTHESIS: the cosine; the symbol table has no name for it.
extern "C" double fn_00737fa4( double x );

// The original loads this one and multiplies it by the size; VC6 does so when the size is written first.
const float g_007a0be8 = 0.5f;

extern float g_00917ae8;	// HYPOTHESIS: a size; the turn is about a point 1.325 times it away

// HYPOTHESIS: turns a point by an angle about a point on the y axis. The first parameter may
// instead be the hidden one of a class returned by value.
// FUNCTION: STARFLEETOP 0x0049e0a4
void fn_0049e0a4( tPoint2 *out, float x, float y, float angle )
{
	y += g_00917ae8 * g_007a0be8 * 2.65;
	tPoint2 result;
	result.x = sin( angle ) * x - fn_00737fa4( angle ) * y;
	result.y = fn_00737fa4( angle ) * x + sin( angle ) * y - g_00917ae8 * g_007a0be8 * 2.65;
	out->x = result.x;
	out->y = result.y;
}
