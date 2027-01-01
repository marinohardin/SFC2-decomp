#include "unsorted/fn_008cc620_object.h"

extern char g_00966930;
extern long g_00857f40;

float fn_005050e2( float value );

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x004ff0b5
void fn_004ff0b5()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x004ff0c6
tMatrix g_009666e8;

// The Organian texture's 32 frames, six to a row: left, top, right and bottom in pixels of a
// 256 by 256 image, turned into texture coordinates.
// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00966730_VALUE { \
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
// HYPOTHESIS: 32 frames of four floats, as tFx_Organian indexes them.
// FUNCTION: STARFLEETOP 0x004ff0dd
float g_00966730[32][4] = g_00966730_VALUE;

// FUNCTION: STARFLEETOP 0x004ffac8
void fn_004ffac8()
{
	if( !g_00966930 )
	{
		g_00857f40 = g_008cc620->vfunction2( "assets/textures/Organian.bmp", 1, 0, 0 );
	}
	g_00966930 = 1;
}
