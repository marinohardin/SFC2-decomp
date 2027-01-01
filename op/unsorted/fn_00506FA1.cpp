// Unit:      unsorted/fn_00506FA1.cpp
// Functions: 0x00506fa1 to 0x00506fa1, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"

float fn_005050e2( float value );

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x00506f79
void fn_00506f79()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: an identity matrix (the name tFx_Tractor uses).
// FUNCTION: STARFLEETOP 0x00506f8a
tMatrix gMatrix_00967998;

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_009679e0_VALUE { { fn_005050e2( 192.0f ), fn_005050e2( 191.0f ) }, { fn_005050e2( 255.0f ), fn_005050e2( 128.0f ) } }
// HYPOTHESIS: the texture's two corners; one initializer stores both.
// FUNCTION: STARFLEETOP 0x00506fa1
tPoint2 g_009679e0[2] = g_009679e0_VALUE;

// MATCH-ONLY: a macro, as above, for the manifest tool.
#define g_00967988_VALUE tPoint3( 0.3f, 0.36f, 0.98f )
// HYPOTHESIS: the beam's bright colour (tFx_Tractor's use of it).
// FUNCTION: STARFLEETOP 0x00506ff9
tPoint3 g_00967988 = g_00967988_VALUE;
