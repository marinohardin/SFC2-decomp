// Unit:      unsorted/fn_004F67C6.cpp
// Functions: 0x004f67c6 to 0x004f6ad2, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00934798_VALUE { fn_005050e2( 224.0f ), fn_005050e2( 95.0f ), fn_005050e2( 255.0f ), fn_005050e2( 64.0f ) }
// HYPOTHESIS: one array of texture coordinates (u, v, u, v); one initializer stores all four.
// FUNCTION: STARFLEETOP 0x004f6a36
float g_00934798[4] = g_00934798_VALUE;
