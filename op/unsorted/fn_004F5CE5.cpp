// Unit:      unsorted/fn_004F5CE5.cpp
// Functions: 0x004f5ce5 to 0x004f5ce5, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "Tiger/tvectormath.h"

float fn_005050e2( float value );

extern double g_007aa438;	// pi
extern const double g_007aa448;	// 16.0
extern const double g_007aa450;	// 8.0

// The destructor the atexit stubs of the library's statics register: it only returns.
void fn_004bd431();

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id (its guard is at
// 0x00c8193c); the harness cannot claim the library's own copy, which has source lines.
// FUNCTION: STARFLEETOP 0x004f5c8d
void fn_004f5c8d()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00934588; its name is not known.
// FUNCTION: STARFLEETOP 0x004f5c9e
tMatrix g_00934588;

// HYPOTHESIS: a global float at 0x00934580; its name is not known.
// FUNCTION: STARFLEETOP 0x004f5cb5
float g_00934580 = g_007aa448 * g_007aa438;

// HYPOTHESIS: a global float at 0x0093457c; its name is not known.
// FUNCTION: STARFLEETOP 0x004f5ccd
float g_0093457c = g_007aa450 * g_007aa438;

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_009345d0_VALUE { \
	{ fn_005050e2( 0.0f ), fn_005050e2( 191.0f ), fn_005050e2( 63.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 191.0f ), fn_005050e2( 127.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 191.0f ), fn_005050e2( 191.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 191.0f ), fn_005050e2( 255.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 127.0f ), fn_005050e2( 63.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 127.0f ), fn_005050e2( 127.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 127.0f ), fn_005050e2( 191.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 127.0f ), fn_005050e2( 255.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 63.0f ), fn_005050e2( 63.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 63.0f ), fn_005050e2( 127.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 63.0f ), fn_005050e2( 191.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 63.0f ), fn_005050e2( 255.0f ), fn_005050e2( 0.0f ) } }
// HYPOTHESIS: texture coordinates (left, top, right, bottom), one set for each of the 12 frames
// tFx_HeavyPhoton draws; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004f5ce5
float g_009345d0[12][4] = g_009345d0_VALUE;
