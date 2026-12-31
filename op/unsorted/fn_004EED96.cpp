// Unit:      unsorted/fn_004EED96.cpp
// Functions: 0x004eed96 to 0x004eef2e, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

#include "Tiger/tvectormath.h"

float fn_005050e2( float value );

extern const float g_007a99b8;
extern const float g_00796418;
extern float g_007959c8;	// 0.5f

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x004eed26
void fn_004eed26()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: an identity matrix (the name other units use).
// FUNCTION: STARFLEETOP 0x004eed37
tMatrix gMatrix_009339b0;

// HYPOTHESIS: the drone trail's width.
// FUNCTION: STARFLEETOP 0x004eed4e
float g_009339ac = g_00796418 * g_007a99b8;

// HYPOTHESIS: the drone's size.
// FUNCTION: STARFLEETOP 0x004eed66
float g_009339a8 = g_007959c8 * g_007a99b8;

extern float g_007961b0;	// 32.0f
extern const float g_007a99bc;

// HYPOTHESIS: the time the drone's trail takes to fade, which tFx_Drone's 0x004f0760 reads.
// FUNCTION: STARFLEETOP 0x004eed7e
float g_009339a4 = g_007961b0 * g_007a99bc;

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
