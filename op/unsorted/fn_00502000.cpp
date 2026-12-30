#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tBmpSurf.h"
#include "unsorted/tFx_Base.h"









// FUNCTION: STARFLEETOP 0x005023f9
tFx_Plasma *fn_005023f9( tBmpSurf *arg )
{
	static tObject_0040ce21 marker("Toot Toot");
	return new tFx_Plasma( arg );
}

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00967338_VALUE { \
	{ fn_005050e2( 4.0f ), fn_005050e2( 255.0f ), fn_005050e2( 59.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 68.0f ), fn_005050e2( 255.0f ), fn_005050e2( 123.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 132.0f ), fn_005050e2( 255.0f ), fn_005050e2( 187.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 196.0f ), fn_005050e2( 255.0f ), fn_005050e2( 251.0f ), fn_005050e2( 0.0f ) } }
// HYPOTHESIS: a set of texture coordinates (left, top, right, bottom) for each of tFx_PPDWave's
// 4 frames; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x005024d1
float g_00967338[4][4] = g_00967338_VALUE;

#define g_00967378_VALUE { \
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
	{ fn_005050e2( 192.0f ), fn_005050e2( 127.0f ), fn_005050e2( 255.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 63.0f ), fn_005050e2( 63.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 63.0f ), fn_005050e2( 127.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 63.0f ), fn_005050e2( 191.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 63.0f ), fn_005050e2( 255.0f ), fn_005050e2( 0.0f ) } }
// HYPOTHESIS: a set of texture coordinates (left, top, right, bottom) for each cell of a 4 by 4
// grid, in the layout of g_00967338; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x00502609
float g_00967378[16][4] = g_00967378_VALUE;

#include "unsorted/fn_008cc620_object.h"

extern char g_00967478;
extern long g_009672dc;

// FUNCTION: STARFLEETOP 0x00502b0a
void fn_00502b0a()
{
	if( !g_00967478 )
	{
		g_009672dc = g_008cc620->vfunction2( "assets/textures/ppd-beam.bmp", 1, 0, 0 );
	}
	g_00967478 = 1;
}
