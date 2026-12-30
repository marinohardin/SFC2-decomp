// Unit:      unsorted/fn_00506FA1.cpp
// Functions: 0x00506fa1 to 0x00506fa1, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_009679e0_VALUE { { fn_005050e2( 192.0f ), fn_005050e2( 191.0f ) }, { fn_005050e2( 255.0f ), fn_005050e2( 128.0f ) } }
// HYPOTHESIS: the texture's two corners; one initializer stores both.
// FUNCTION: STARFLEETOP 0x00506fa1
tPoint2 g_009679e0[2] = g_009679e0_VALUE;
