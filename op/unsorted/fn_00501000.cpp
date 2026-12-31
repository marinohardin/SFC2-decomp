#include "unsorted/fn_008cc620_object.h"

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00966d38_VALUE { \
	{ fn_005050e2( 84.0f ), fn_005050e2( 45.0f ), fn_005050e2( 125.0f ), fn_005050e2( 4.0f ) }, \
	{ fn_005050e2( 126.0f ), fn_005050e2( 45.0f ), fn_005050e2( 167.0f ), fn_005050e2( 4.0f ) }, \
	{ fn_005050e2( 168.0f ), fn_005050e2( 45.0f ), fn_005050e2( 209.0f ), fn_005050e2( 4.0f ) }, \
	{ fn_005050e2( 210.0f ), fn_005050e2( 45.0f ), fn_005050e2( 251.0f ), fn_005050e2( 4.0f ) } }
// HYPOTHESIS: 4 sets of texture coordinates (left, top, right, bottom), one for each frame of a
// tFx_Plasma point; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x005019cb
float g_00966d38[4][4] = g_00966d38_VALUE;

extern char g_00966d78;
extern long g_00966acc;
extern long g_00966ad0;
extern long g_00966ad4;
extern long g_00966ad8;
extern long g_00966adc;
extern long g_00966ae0;
extern long g_00966ae4;

// FUNCTION: STARFLEETOP 0x00501b0e
void fn_00501b0e()
{
	if( !g_00966d78 )
	{
		g_00966acc = g_008cc620->vfunction2( "assets/textures/red-plasma.bmp", 1, 0, 0 );
		g_00966ad0 = g_008cc620->vfunction2( "assets/textures/orange-plasma.bmp", 1, 0, 0 );
		g_00966ad4 = g_008cc620->vfunction2( "assets/textures/yellow-plasma.bmp", 1, 0, 0 );
		g_00966ad8 = g_008cc620->vfunction2( "assets/textures/green-plasma.bmp", 1, 0, 0 );
		g_00966adc = g_008cc620->vfunction2( "assets/textures/violet-plasma.bmp", 1, 0, 0 );
		g_00966ae0 = g_008cc620->vfunction2( "assets/textures/FastPlasma.bmp", 1, 0, 0 );
		g_00966ae4 = g_008cc620->vfunction2( "assets/textures/PlasmaSnare.bmp", 1, 0, 0 );
		g_00966d78 = 1;
	}
}
