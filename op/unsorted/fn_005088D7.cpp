// Unit:      unsorted/fn_005088D7.cpp
// Functions: 0x005088d7 to 0x005088e1, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>
#include <stdlib.h>

#include "unsorted/tNebula_GlobalExt.h"

// The destructor the atexit stubs of the library's statics register: it only returns.
void fn_004bd431();

extern const float g_007aad48;
extern const double g_007aad40;
extern const double gObject_007a13a8;	// 1 / 180
extern const double gObject_007977c8;	// 0.5

// HYPOTHESIS: the atexit registration of a library static's exit destructor; which static
// is not known.
// FUNCTION: STARFLEETOP 0x00508868
void fn_00508868()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00967b30; its name is not known.
// FUNCTION: STARFLEETOP 0x00508879
tMatrix g_00967b30;

// HYPOTHESIS: half of an angle given in degrees, in radians; its name is not known.
// FUNCTION: STARFLEETOP 0x00508890
double g_00967b28 = g_007aad48 * g_007aad40 * gObject_007a13a8 * gObject_007977c8;

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00967b20_VALUE tan(g_00967b28)
// HYPOTHESIS: the tangent of the angle above; its name is not known.
// FUNCTION: STARFLEETOP 0x005088b4
double g_00967b20 = g_00967b20_VALUE;

// HYPOTHESIS: the nebula backdrop at 0x00967af8; its name is not known.
// FUNCTION: STARFLEETOP 0x005088ed
// FUNCTION: STARFLEETOP 0x005088e1
// FUNCTION: STARFLEETOP 0x005088d7
tNebula_GlobalExt g_00967af8;
