// Unit:      unsorted/fn_0049A866.cpp
// Functions: 0x0049a6ff to 0x0049a866, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

extern const float g_007961b0;
extern const float g_007961b4;
extern const float g_007961cc;
extern const float g_00799ed0;
extern const float g_007a08f8;
extern const float g_007a0924;
extern const float g_007a0ab8;
extern const float g_007a0af8;

float fn_004edd2f( float value );
// MATCH-ONLY: a literal passed through an inline function is loaded from the literal pool, as the
// original does at 0x0049a727.
inline float fn_emit_0049a727( float value ) { return fn_004edd2f( value ); }

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a static object.
// FUNCTION: STARFLEETOP 0x0049a6ff
void fn_0049a6ff()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0049a710
tMatrix gMatrix_00917730;

// HYPOTHESIS: the texture coordinates (left, top, right, bottom) of four rectangles, from pixel
// positions held in constants.
// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00917778_VALUE { \
	{ fn_emit_0049a727( 0.0f ), fn_004edd2f( g_007961cc ), fn_004edd2f( g_00799ed0 ), fn_emit_0049a727( 0.0f ) }, \
	{ fn_004edd2f( g_007961b0 ), fn_004edd2f( g_007961cc ), fn_004edd2f( g_007a08f8 ), fn_emit_0049a727( 0.0f ) }, \
	{ fn_004edd2f( g_007961b4 ), fn_004edd2f( g_007961cc ), fn_004edd2f( g_007a0924 ), fn_emit_0049a727( 0.0f ) }, \
	{ fn_004edd2f( g_007a0ab8 ), fn_004edd2f( g_007961cc ), fn_004edd2f( g_007961cc ), fn_emit_0049a727( 0.0f ) } }
// FUNCTION: STARFLEETOP 0x0049a727
float g_00917778[4][4] = g_00917778_VALUE;

// HYPOTHESIS: the ISC reticles' radius on the screen, at most 64.
// FUNCTION: STARFLEETOP 0x0049a85b
float g_00917728 = g_007a0af8;
