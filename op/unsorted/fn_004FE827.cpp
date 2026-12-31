#include "unsorted/fn_008cc620_object.h"

extern char g_00946688;
extern long g_00946534;
extern long g_00946538;

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00946588_VALUE { \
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
// HYPOTHESIS: texture coordinates (left, top, right, bottom), one set for each of the 16 frames
// tFx_NatExplosion draws; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004fe827
float g_00946588[16][4] = g_00946588_VALUE;

// FUNCTION: STARFLEETOP 0x004fed0a
void fn_004fed0a()
{
	if (!g_00946688)
	{
		g_00946534 = g_008cc620->vfunction2( "assets/textures/natesplosion1.bmp", 1, 0, 0 );
		g_00946538 = g_008cc620->vfunction2( "assets/textures/natesplosion2.bmp", 1, 0, 0 );
	}
	g_00946688 = 1;
}
