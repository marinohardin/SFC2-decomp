// Unit:      unsorted/fn_004F67C6.cpp
// Functions: 0x004f67c6 to 0x004f6ad2, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "Tiger/tvectormath.h"

float fn_005050e2( float value );

extern const double g_007aa4a8;	// pi
extern const float g_007aa4b0;	// 0.25f
extern const float g_007aa4b4;	// 1.5f
extern float g_007959c8;	// 0.5f

// The destructor the atexit stubs of the library's statics register: it only returns.
void fn_004bd431();

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id (its guard is at
// 0x00c8193c); the harness cannot claim the library's own copy, which has source lines.
// FUNCTION: STARFLEETOP 0x004f674e
void fn_004f674e()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x009346d0; its name is not known.
// FUNCTION: STARFLEETOP 0x004f675f
tMatrix g_009346d0;

// HYPOTHESIS: a global double at 0x009346c8; its name is not known.
// FUNCTION: STARFLEETOP 0x004f6776
double g_009346c8 = 1.0 / g_007aa4a8;

// HYPOTHESIS: a global float at 0x009346c0; its name is not known.
// FUNCTION: STARFLEETOP 0x004f678a
float g_009346c0 = 1.0f / g_007aa4b0;

// HYPOTHESIS: a global float at 0x009346bc; its name is not known.
// FUNCTION: STARFLEETOP 0x004f679e
float g_009346bc = 1.0f - g_007aa4b0;

// HYPOTHESIS: a global float at 0x009346b8; its name is not known.
// FUNCTION: STARFLEETOP 0x004f67b2
float g_009346b8 = 1.0f / g_009346bc;

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00934718_VALUE { \
	{ fn_005050e2( 0.0f ), fn_005050e2( 63.0f ), fn_005050e2( 63.0f ), fn_005050e2( 32.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 63.0f ), fn_005050e2( 127.0f ), fn_005050e2( 32.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 63.0f ), fn_005050e2( 191.0f ), fn_005050e2( 32.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 63.0f ), fn_005050e2( 255.0f ), fn_005050e2( 32.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 31.0f ), fn_005050e2( 63.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 31.0f ), fn_005050e2( 127.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 31.0f ), fn_005050e2( 191.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 31.0f ), fn_005050e2( 255.0f ), fn_005050e2( 0.0f ) } }
// HYPOTHESIS: texture coordinates (left, top, right, bottom), eight sets in two rows of four;
// one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004f67c6
float g_00934718[8][4] = g_00934718_VALUE;

#define g_00934798_VALUE { fn_005050e2( 224.0f ), fn_005050e2( 95.0f ), fn_005050e2( 255.0f ), fn_005050e2( 64.0f ) }
// HYPOTHESIS: one array of texture coordinates (u, v, u, v); one initializer stores all four.
// FUNCTION: STARFLEETOP 0x004f6a36
float g_00934798[4] = g_00934798_VALUE;

// HYPOTHESIS: a global float at 0x009346b4; its name is not known.
// FUNCTION: STARFLEETOP 0x004f6a8e
float g_009346b4 = g_007959c8 * g_007aa4b4;

// HYPOTHESIS: a global float at 0x009346b0; its name is not known.
// FUNCTION: STARFLEETOP 0x004f6aa6
float g_009346b0 = g_007aa4b4 * 2.0f;

// HYPOTHESIS: a global float at 0x009346ac; its name is not known.
// FUNCTION: STARFLEETOP 0x004f6aba
float g_009346ac = g_007959c8 * g_007aa4b4;

#define g_009347a8_VALUE { \
	{ fn_005050e2( 0.0f ), fn_005050e2( 255.0f ), fn_005050e2( 63.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 255.0f ), fn_005050e2( 127.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 255.0f ), fn_005050e2( 191.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 255.0f ), fn_005050e2( 255.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 191.0f ), fn_005050e2( 63.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 191.0f ), fn_005050e2( 127.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 191.0f ), fn_005050e2( 191.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 191.0f ), fn_005050e2( 255.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 127.0f ), fn_005050e2( 63.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 127.0f ), fn_005050e2( 127.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 127.0f ), fn_005050e2( 191.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 127.0f ), fn_005050e2( 255.0f ), fn_005050e2( 64.0f ) } }
// HYPOTHESIS: texture coordinates (left, top, right, bottom) of the 12 hellbore blast frames;
// one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004f6ad2
float g_009347a8[12][4] = g_009347a8_VALUE;
