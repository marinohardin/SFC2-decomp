// Unit:      unsorted/fn_004F4000.cpp
// Functions: 0x004f4449 to 0x004f4449, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00934430_VALUE { \
	{ fn_005050e2( 0.0f ), fn_005050e2( 127.0f ), fn_005050e2( 63.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 127.0f ), fn_005050e2( 127.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 127.0f ), fn_005050e2( 191.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 127.0f ), fn_005050e2( 255.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 63.0f ), fn_005050e2( 63.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 63.0f ), fn_005050e2( 127.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 63.0f ), fn_005050e2( 191.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 63.0f ), fn_005050e2( 255.0f ), fn_005050e2( 0.0f ) } }
// HYPOTHESIS: a set of texture coordinates (u, v, u, v) for each of 8 frames, in cells of 64
// pixels, four to a row; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004f4449
float g_00934430[8][4] = g_00934430_VALUE;
