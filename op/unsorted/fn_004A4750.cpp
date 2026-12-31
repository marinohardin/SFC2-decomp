// Unit:      unsorted/fn_004A4750.cpp
// Functions: 0x004a4750 to 0x004a47f9, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"

float fn_005050e2( float value );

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
