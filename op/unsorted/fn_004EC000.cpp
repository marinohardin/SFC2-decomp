// Unit:      unsorted/fn_004EC000.cpp
// Functions: 0x004ec1eb to 0x004ec26a, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSphere.h"
#include "unsorted/tPrimitiveSphere.h"
#include "unsorted/g_0092f2d0_Owner.h"

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_0092f450_VALUE { fn_005050e2( 192.0f ), fn_005050e2( 39.0f ), fn_005050e2( 255.0f ), fn_005050e2( 22.0f ) }
// HYPOTHESIS: one array of texture coordinates (u, v, u, v); one initializer stores all four.
// FUNCTION: STARFLEETOP 0x004ec1dc
float g_0092f450[4] = g_0092f450_VALUE;

// HYPOTHESIS: the sphere every ADD blast draws; its name is not known.
// FUNCTION: STARFLEETOP 0x004ec24f
// FUNCTION: STARFLEETOP 0x004ec243
// FUNCTION: STARFLEETOP 0x004ec239
tPrimitiveSphere g_0092f2d0_Owner::g_0092f2d0;

// The base's destructor, expanded; the store of this class's own vftable is dropped.
// FUNCTION: STARFLEETOP 0x004ec26a
tPrimitiveSphere::~tPrimitiveSphere()
{
}
