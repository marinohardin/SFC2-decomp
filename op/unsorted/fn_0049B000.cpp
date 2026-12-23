// Unit:      unsorted/fn_0049B000.cpp
// Functions: 0x0049b34f to 0x0049b56a, 25 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_008cc620_object.h"

extern char g_009178fc;
// HYPOTHESIS: three targeting reticle texture handles.
extern long g_0084eff4[3];

// FUNCTION: STARFLEETOP 0x0049b56a
void fn_0049b56a()
{
	if( !g_009178fc )
	{
		g_0084eff4[0] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles.bmp", 1, 0, 0 );
		g_0084eff4[1] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise1.bmp", 1, 0, 0 );
		g_0084eff4[2] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise2.bmp", 1, 0, 0 );
	}
	g_009178fc = 1;
}
