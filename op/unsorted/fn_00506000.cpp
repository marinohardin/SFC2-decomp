#include "unsorted/fn_008cc620_object.h"

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00967878_VALUE { \
	{ fn_005050e2( 2.0f ), fn_005050e2( 253.0f ), fn_005050e2( 61.0f ), fn_005050e2( 194.0f ) }, \
	{ fn_005050e2( 66.0f ), fn_005050e2( 253.0f ), fn_005050e2( 125.0f ), fn_005050e2( 194.0f ) }, \
	{ fn_005050e2( 130.0f ), fn_005050e2( 253.0f ), fn_005050e2( 189.0f ), fn_005050e2( 194.0f ) }, \
	{ fn_005050e2( 194.0f ), fn_005050e2( 253.0f ), fn_005050e2( 253.0f ), fn_005050e2( 194.0f ) }, \
	{ fn_005050e2( 2.0f ), fn_005050e2( 189.0f ), fn_005050e2( 61.0f ), fn_005050e2( 130.0f ) }, \
	{ fn_005050e2( 66.0f ), fn_005050e2( 189.0f ), fn_005050e2( 125.0f ), fn_005050e2( 130.0f ) }, \
	{ fn_005050e2( 130.0f ), fn_005050e2( 189.0f ), fn_005050e2( 189.0f ), fn_005050e2( 130.0f ) }, \
	{ fn_005050e2( 194.0f ), fn_005050e2( 189.0f ), fn_005050e2( 253.0f ), fn_005050e2( 130.0f ) }, \
	{ fn_005050e2( 2.0f ), fn_005050e2( 125.0f ), fn_005050e2( 61.0f ), fn_005050e2( 66.0f ) }, \
	{ fn_005050e2( 66.0f ), fn_005050e2( 125.0f ), fn_005050e2( 125.0f ), fn_005050e2( 66.0f ) }, \
	{ fn_005050e2( 130.0f ), fn_005050e2( 125.0f ), fn_005050e2( 189.0f ), fn_005050e2( 66.0f ) }, \
	{ fn_005050e2( 194.0f ), fn_005050e2( 125.0f ), fn_005050e2( 253.0f ), fn_005050e2( 66.0f ) }, \
	{ fn_005050e2( 2.0f ), fn_005050e2( 61.0f ), fn_005050e2( 61.0f ), fn_005050e2( 2.0f ) }, \
	{ fn_005050e2( 66.0f ), fn_005050e2( 61.0f ), fn_005050e2( 125.0f ), fn_005050e2( 2.0f ) }, \
	{ fn_005050e2( 130.0f ), fn_005050e2( 61.0f ), fn_005050e2( 189.0f ), fn_005050e2( 2.0f ) }, \
	{ fn_005050e2( 194.0f ), fn_005050e2( 61.0f ), fn_005050e2( 253.0f ), fn_005050e2( 2.0f ) } }
// HYPOTHESIS: a set of texture coordinates (left, top, right, bottom) for each of the 16 ring
// frames tFx_Shockwave2 draws; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x0050628c
float g_00967878[16][4] = g_00967878_VALUE;

extern char g_00967978;
extern long g_00967724;
extern long g_00967728;
extern long g_0096772c;

// FUNCTION: STARFLEETOP 0x0050678f
void fn_0050678f()
{
	if( !g_00967978 )
	{
		g_00967724 = g_008cc620->vfunction2( "assets/textures/expl_00-15.bmp", 1, 0, 0 );
		g_00967728 = g_008cc620->vfunction2( "assets/textures/expl_16-31.bmp", 1, 0, 0 );
		g_0096772c = g_008cc620->vfunction2( "assets/textures/expl_ring16f.bmp", 1, 0, 0 );
	}
	g_00967978 = 1;
}
