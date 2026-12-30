// Unit:      unsorted/fn_004FDC2F.cpp
// Functions: 0x004fdc2f to 0x004fdc87, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00946428_VALUE { fn_005050e2( 96.0f ), fn_005050e2( 127.0f ), fn_005050e2( 128.0f ), fn_005050e2( 95.0f ) }
// HYPOTHESIS: one array of four values; one initializer stores all four.
// FUNCTION: STARFLEETOP 0x004fdc2f
float g_00946428[4] = g_00946428_VALUE;
