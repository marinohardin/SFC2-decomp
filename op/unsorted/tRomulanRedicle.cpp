#include "unsorted/fn_008cc620_object.h"

extern char g_00917d9c;
// HYPOTHESIS: three handles for the Romulan targeting textures.
extern long g_0084fb60[3];

// FUNCTION: STARFLEETOP 0x004a482a
void fn_004a482a()
{
	if ( !g_00917d9c )
	{
		g_0084fb60[0] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles.bmp", 1, 0, 0 );
		g_0084fb60[1] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise1.bmp", 1, 0, 0 );
		g_0084fb60[2] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise2.bmp", 1, 0, 0 );
	}
	g_00917d9c = 1;
}
