// Unit:      unsorted/tFederationOutlinedRedicle.cpp
// Functions: 0x004978d4 to 0x0049795f, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_008cc620_object.h"

extern char g_009172dd;
// HYPOTHESIS: three targeting reticle texture handles.
extern long g_0084ec60[3];

// FUNCTION: STARFLEETOP 0x00497900
void fn_00497900()
{
	if( !g_009172dd )
	{
		g_0084ec60[0] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles.bmp", 1, 0, 0 );
		g_0084ec60[1] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise1.bmp", 1, 0, 0 );
		g_0084ec60[2] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise2.bmp", 1, 0, 0 );
	}
	g_009172dd = 1;
}
