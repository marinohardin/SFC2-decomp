// Unit:      unsorted/tKlingonOutlinedRedicle.cpp
// Functions: 0x0049bef9 to 0x0049bf84, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tKlingonOutlinedRedicle.h"

extern char g_009178fd;
// HYPOTHESIS: three targeting reticle texture handles.
extern long g_0084f000[3];

// FUNCTION: STARFLEETOP 0x0049bf25
void fn_0049bf25()
{
	if( !g_009178fd )
	{
		g_0084f000[0] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles.bmp", 1, 0, 0 );
		g_0084f000[1] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise1.bmp", 1, 0, 0 );
		g_0084f000[2] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise2.bmp", 1, 0, 0 );
	}
	g_009178fd = 1;
}
