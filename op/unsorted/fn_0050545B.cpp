// Unit:      unsorted/fn_0050545B.cpp
// Functions: 0x0050545b to 0x0050550b, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_009676f0_VALUE { fn_005050e2( 64.0f ), fn_005050e2( 125.0f ), fn_005050e2( 127.0f ), fn_005050e2( 64.0f ) }
// HYPOTHESIS: one array of texture coordinates (u, v, u, v); one initializer stores all four.
// FUNCTION: STARFLEETOP 0x0050545b
float g_009676f0[4] = g_009676f0_VALUE;

#define g_00967700_VALUE { fn_005050e2( 64.0f ), fn_005050e2( 95.0f ), fn_005050e2( 95.0f ), fn_005050e2( 64.0f ) }
// HYPOTHESIS: one array of texture coordinates (u, v, u, v); one initializer stores all four.
// FUNCTION: STARFLEETOP 0x005054b3
float g_00967700[4] = g_00967700_VALUE;

#define g_00967710_VALUE { fn_005050e2( 1.0f ), fn_005050e2( 94.0f ), fn_005050e2( 62.0f ), fn_005050e2( 33.0f ) }
// HYPOTHESIS: one array of texture coordinates (u, v, u, v); one initializer stores all four.
// FUNCTION: STARFLEETOP 0x0050550b
float g_00967710[4] = g_00967710_VALUE;
