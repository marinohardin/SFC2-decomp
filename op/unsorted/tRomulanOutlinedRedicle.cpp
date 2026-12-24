// Unit:      unsorted/tRomulanOutlinedRedicle.cpp
// Functions: 0x004a54ce to 0x004a5559, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_008cc620_object.h"

extern char g_00917d9d;
// HYPOTHESIS: three handles for the outlined targeting textures.
extern long g_0084fb6c[3];

// FUNCTION: STARFLEETOP 0x004a54fa
void fn_004a54fa()
{
	if ( !g_00917d9d )
	{
		g_0084fb6c[0] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles.bmp", 1, 0, 0 );
		g_0084fb6c[1] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noices1.bmp", 1, 0, 0 );
		g_0084fb6c[2] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noices2.bmp", 1, 0, 0 );
	}
	g_00917d9d = 1;
}
