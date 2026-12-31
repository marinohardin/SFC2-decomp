#include "unsorted/fn_008cc620_object.h"

extern char g_009342d8;
extern long g_00857a44;

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_009341d8_VALUE { \
	{ fn_005050e2( 0.0f ), fn_005050e2( 255.0f ), fn_005050e2( 63.0f ), fn_005050e2( 206.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 255.0f ), fn_005050e2( 127.0f ), fn_005050e2( 206.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 255.0f ), fn_005050e2( 191.0f ), fn_005050e2( 206.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 255.0f ), fn_005050e2( 255.0f ), fn_005050e2( 206.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 205.0f ), fn_005050e2( 63.0f ), fn_005050e2( 156.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 205.0f ), fn_005050e2( 127.0f ), fn_005050e2( 156.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 205.0f ), fn_005050e2( 191.0f ), fn_005050e2( 156.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 205.0f ), fn_005050e2( 255.0f ), fn_005050e2( 156.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 155.0f ), fn_005050e2( 63.0f ), fn_005050e2( 106.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 155.0f ), fn_005050e2( 127.0f ), fn_005050e2( 106.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 155.0f ), fn_005050e2( 191.0f ), fn_005050e2( 106.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 155.0f ), fn_005050e2( 255.0f ), fn_005050e2( 106.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 105.0f ), fn_005050e2( 63.0f ), fn_005050e2( 56.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 105.0f ), fn_005050e2( 127.0f ), fn_005050e2( 56.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 105.0f ), fn_005050e2( 191.0f ), fn_005050e2( 56.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 105.0f ), fn_005050e2( 255.0f ), fn_005050e2( 56.0f ) } }
// HYPOTHESIS: texture coordinates (left, top, right, bottom), one set for each of the 16 frames
// tFx_Fissure draws; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004f36ef
float g_009341d8[16][4] = g_009341d8_VALUE;

// FUNCTION: STARFLEETOP 0x004f3be2
void fn_004f3be2()
{
	if (!g_009342d8)
	{
		g_00857a44 = g_008cc620->vfunction2( "assets/textures/space-rift.bmp", 1, 0, 0 );
	}
	g_009342d8 = 1;
}
