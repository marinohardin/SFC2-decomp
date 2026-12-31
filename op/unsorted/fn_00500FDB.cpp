// Unit:      unsorted/fn_00500FDB.cpp
// Functions: 0x00500fdb to 0x00500fdb, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

float fn_005050e2( float value );

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();
extern float g_007959c8;	// 0.5f
extern const float g_007aa930;

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x00500f9b
void fn_00500f9b()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: an identity matrix (the name tFx_Plasma uses).
// FUNCTION: STARFLEETOP 0x00500fac
tMatrix gMatrix_00966af0;

// HYPOTHESIS: the part of a point's life in which tFx_Plasma brightens it.
// FUNCTION: STARFLEETOP 0x00500fc3
float g_00966ae8 = g_007959c8 * g_007aa930;

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00966b38_VALUE { \
	{ fn_005050e2( 0.0f ), fn_005050e2( 255.0f ), fn_005050e2( 41.0f ), fn_005050e2( 214.0f ) }, \
	{ fn_005050e2( 42.0f ), fn_005050e2( 255.0f ), fn_005050e2( 83.0f ), fn_005050e2( 214.0f ) }, \
	{ fn_005050e2( 84.0f ), fn_005050e2( 255.0f ), fn_005050e2( 125.0f ), fn_005050e2( 214.0f ) }, \
	{ fn_005050e2( 126.0f ), fn_005050e2( 255.0f ), fn_005050e2( 167.0f ), fn_005050e2( 214.0f ) }, \
	{ fn_005050e2( 168.0f ), fn_005050e2( 255.0f ), fn_005050e2( 209.0f ), fn_005050e2( 214.0f ) }, \
	{ fn_005050e2( 210.0f ), fn_005050e2( 255.0f ), fn_005050e2( 251.0f ), fn_005050e2( 214.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 213.0f ), fn_005050e2( 41.0f ), fn_005050e2( 172.0f ) }, \
	{ fn_005050e2( 42.0f ), fn_005050e2( 213.0f ), fn_005050e2( 83.0f ), fn_005050e2( 172.0f ) }, \
	{ fn_005050e2( 84.0f ), fn_005050e2( 213.0f ), fn_005050e2( 125.0f ), fn_005050e2( 172.0f ) }, \
	{ fn_005050e2( 126.0f ), fn_005050e2( 213.0f ), fn_005050e2( 167.0f ), fn_005050e2( 172.0f ) }, \
	{ fn_005050e2( 168.0f ), fn_005050e2( 213.0f ), fn_005050e2( 209.0f ), fn_005050e2( 172.0f ) }, \
	{ fn_005050e2( 210.0f ), fn_005050e2( 213.0f ), fn_005050e2( 251.0f ), fn_005050e2( 172.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 171.0f ), fn_005050e2( 41.0f ), fn_005050e2( 130.0f ) }, \
	{ fn_005050e2( 42.0f ), fn_005050e2( 171.0f ), fn_005050e2( 83.0f ), fn_005050e2( 130.0f ) }, \
	{ fn_005050e2( 84.0f ), fn_005050e2( 171.0f ), fn_005050e2( 125.0f ), fn_005050e2( 130.0f ) }, \
	{ fn_005050e2( 126.0f ), fn_005050e2( 171.0f ), fn_005050e2( 167.0f ), fn_005050e2( 130.0f ) }, \
	{ fn_005050e2( 168.0f ), fn_005050e2( 171.0f ), fn_005050e2( 209.0f ), fn_005050e2( 130.0f ) }, \
	{ fn_005050e2( 210.0f ), fn_005050e2( 171.0f ), fn_005050e2( 251.0f ), fn_005050e2( 130.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 129.0f ), fn_005050e2( 41.0f ), fn_005050e2( 88.0f ) }, \
	{ fn_005050e2( 42.0f ), fn_005050e2( 129.0f ), fn_005050e2( 83.0f ), fn_005050e2( 88.0f ) }, \
	{ fn_005050e2( 84.0f ), fn_005050e2( 129.0f ), fn_005050e2( 125.0f ), fn_005050e2( 88.0f ) }, \
	{ fn_005050e2( 126.0f ), fn_005050e2( 129.0f ), fn_005050e2( 167.0f ), fn_005050e2( 88.0f ) }, \
	{ fn_005050e2( 168.0f ), fn_005050e2( 129.0f ), fn_005050e2( 209.0f ), fn_005050e2( 88.0f ) }, \
	{ fn_005050e2( 210.0f ), fn_005050e2( 129.0f ), fn_005050e2( 251.0f ), fn_005050e2( 88.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 87.0f ), fn_005050e2( 41.0f ), fn_005050e2( 46.0f ) }, \
	{ fn_005050e2( 42.0f ), fn_005050e2( 87.0f ), fn_005050e2( 83.0f ), fn_005050e2( 46.0f ) }, \
	{ fn_005050e2( 84.0f ), fn_005050e2( 87.0f ), fn_005050e2( 125.0f ), fn_005050e2( 46.0f ) }, \
	{ fn_005050e2( 126.0f ), fn_005050e2( 87.0f ), fn_005050e2( 167.0f ), fn_005050e2( 46.0f ) }, \
	{ fn_005050e2( 168.0f ), fn_005050e2( 87.0f ), fn_005050e2( 209.0f ), fn_005050e2( 46.0f ) }, \
	{ fn_005050e2( 210.0f ), fn_005050e2( 87.0f ), fn_005050e2( 251.0f ), fn_005050e2( 46.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 45.0f ), fn_005050e2( 41.0f ), fn_005050e2( 4.0f ) }, \
	{ fn_005050e2( 42.0f ), fn_005050e2( 45.0f ), fn_005050e2( 83.0f ), fn_005050e2( 4.0f ) } }
// HYPOTHESIS: texture coordinates (left, top, right, bottom) of the 32 plasma frames, six to a
// row; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x00500fdb
float g_00966b38[32][4] = g_00966b38_VALUE;
