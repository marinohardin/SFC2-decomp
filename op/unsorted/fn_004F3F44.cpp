// Unit:      unsorted/fn_004F3F44.cpp
// Functions: 0x004f3f44 to 0x004f3f49, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "Tiger/tvectormath.h"

float fn_005050e2( float value );
void fn_004bd431();

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00934330_VALUE { \
	{ fn_005050e2( 0.0f ), fn_005050e2( 255.0f ), fn_005050e2( 31.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 32.0f ), fn_005050e2( 255.0f ), fn_005050e2( 63.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 255.0f ), fn_005050e2( 95.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 96.0f ), fn_005050e2( 255.0f ), fn_005050e2( 127.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 255.0f ), fn_005050e2( 159.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 160.0f ), fn_005050e2( 255.0f ), fn_005050e2( 191.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 255.0f ), fn_005050e2( 223.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 224.0f ), fn_005050e2( 255.0f ), fn_005050e2( 255.0f ), fn_005050e2( 192.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 191.0f ), fn_005050e2( 31.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 32.0f ), fn_005050e2( 191.0f ), fn_005050e2( 63.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 191.0f ), fn_005050e2( 95.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 96.0f ), fn_005050e2( 191.0f ), fn_005050e2( 127.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 191.0f ), fn_005050e2( 159.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 160.0f ), fn_005050e2( 191.0f ), fn_005050e2( 191.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 191.0f ), fn_005050e2( 223.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 224.0f ), fn_005050e2( 191.0f ), fn_005050e2( 255.0f ), fn_005050e2( 128.0f ) } }
// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x004f3f21
void fn_004f3f21()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: an identity matrix (the name tFx_FusionCannon uses).
// FUNCTION: STARFLEETOP 0x004f3f32
tMatrix gMatrix_009342e8;

// HYPOTHESIS: a set of texture coordinates (u, v, u, v) for each of 16 frames, in cells of 32 by
// 64 pixels, eight to a row; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004f3f49
float g_00934330[16][4] = g_00934330_VALUE;
