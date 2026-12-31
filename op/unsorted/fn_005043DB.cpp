// Unit:      unsorted/fn_005043DB.cpp
// Functions: 0x005043db to 0x0050448b, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

float fn_005050e2( float value );

// MATCH-ONLY: the initial values are macros because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00967520_VALUE { fn_005050e2( 64.0f ), fn_005050e2( 125.0f ), fn_005050e2( 127.0f ), fn_005050e2( 64.0f ) }
// HYPOTHESIS: one array of four values; one initializer stores all four.
// FUNCTION: STARFLEETOP 0x005043db
float g_00967520[4] = g_00967520_VALUE;

#define g_00967540_VALUE { fn_005050e2( 1.0f ), fn_005050e2( 94.0f ), fn_005050e2( 62.0f ), fn_005050e2( 33.0f ) }
// HYPOTHESIS: one array of four values; one initializer stores all four.
// FUNCTION: STARFLEETOP 0x0050448b
float g_00967540[4] = g_00967540_VALUE;
