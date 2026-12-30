// Unit:      unsorted/fn_004EED96.cpp
// Functions: 0x004eed96 to 0x004eef2e, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_009339f8_VALUE { \
	{ fn_005050e2( 128.0f ), fn_005050e2( 255.0f ), fn_005050e2( 191.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 255.0f ), fn_005050e2( 255.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 191.0f ), fn_005050e2( 191.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 191.0f ), fn_005050e2( 255.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 127.0f ), fn_005050e2( 255.0f ), fn_005050e2( 64.0f ) } }
// HYPOTHESIS: texture coordinates (left, top, right, bottom), one set for each value of
// tFx_Drone's field_44; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004eed96
float g_009339f8[5][4] = g_009339f8_VALUE;

#define g_00933a48_VALUE { \
	{ fn_005050e2( 0.0f ), fn_005050e2( 255.0f ), fn_005050e2( 21.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 22.0f ), fn_005050e2( 255.0f ), fn_005050e2( 43.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 44.0f ), fn_005050e2( 255.0f ), fn_005050e2( 65.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 66.0f ), fn_005050e2( 255.0f ), fn_005050e2( 87.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 88.0f ), fn_005050e2( 255.0f ), fn_005050e2( 109.0f ), fn_005050e2( 128.0f ) } }
// HYPOTHESIS: the drone trail's texture coordinates (left, top, right, bottom), one set for each
// kind; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004eef2e
float g_00933a48[5][4] = g_00933a48_VALUE;
