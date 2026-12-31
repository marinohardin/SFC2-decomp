// Unit:      unsorted/fn_004A4750.cpp
// Functions: 0x004a4750 to 0x004a47f9, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: gives tMatrix the empty destructor whose exit registration 0x004a4728 is.
#define tvectormath_destructor
#include "Tiger/tvectormath.h"

float fn_005050e2( float value );

// HYPOTHESIS: the matrix the Romulan reticle draws with; its name is not known.
// FUNCTION: STARFLEETOP 0x004a4728
// FUNCTION: STARFLEETOP 0x004a4739
tMatrix gMatrix_00917d40;

// HYPOTHESIS: the Romulan reticles' texture coordinates, from pixel positions held in constants.
extern const float g_00797298;
extern const float g_007a0a94;
extern const float g_007a0f10;
extern const float g_007a0f14;

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00917d88_VALUE { { fn_005050e2( g_00797298 ), fn_005050e2( g_007a0f14 ) }, { fn_005050e2( g_007a0f10 ), fn_005050e2( g_007a0a94 ) } }
// FUNCTION: STARFLEETOP 0x004a4750
tPoint2 g_00917d88[2] = g_00917d88_VALUE;

// MATCH-ONLY: constants are stored at link time unless an inline function supplies them; the
// original stores these at startup.
static inline float fn_emit_004a47b8( float value )
{
	return value;
}

extern const float g_007a0f00;

// HYPOTHESIS: the reticle's radius, the frame's colour and the outline's colour.
// FUNCTION: STARFLEETOP 0x004a47a8
float g_00917d3c = g_007a0f00;

#define g_00917d30_VALUE { fn_emit_004a47b8( 0.94f ), fn_emit_004a47b8( 0.44f ), fn_emit_004a47b8( 0.71f ) }
// FUNCTION: STARFLEETOP 0x004a47b8
float g_00917d30[3] = g_00917d30_VALUE;

#define g_00917d20_VALUE { fn_emit_004a47b8( 0.0f ), fn_emit_004a47b8( 0.92f ), fn_emit_004a47b8( 0.388f ) }
// FUNCTION: STARFLEETOP 0x004a47dc
float g_00917d20[3] = g_00917d20_VALUE;
