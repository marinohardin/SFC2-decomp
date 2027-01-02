// Unit:      unsorted/fn_004FEFF3.cpp
// Functions: 0x004feff3 to 0x004feff3, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tObject_0040ce21.h"

#include "unsorted/tFx_NatExplosion.h"
// The class is in unsorted/tFx_NatExplosion.h; empty lines keep the line numbers.








// HYPOTHESIS: a factory that builds the effect and, once, a report object.
// FUNCTION: STARFLEETOP 0x004feff3
tFx_NatExplosion *fn_004feff3()
{
	static tObject_0040ce21 report("Oh my, what will we do");
	return new tFx_NatExplosion;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004ff04f _$E2

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();
extern const float g_007aa7f0;
extern const float g_0079686c;

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x004ff065
void fn_004ff065()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x004ff076
tMatrix g_009666a0;

// HYPOTHESIS: a float global; its use is not known.
// FUNCTION: STARFLEETOP 0x004ff08d
float g_00966698 = g_0079686c * g_007aa7f0;
