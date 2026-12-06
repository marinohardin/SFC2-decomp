// Unit:      unsorted/tMirakRedicle.cpp
// Functions: 0x0049d741 to 0x0049d798, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_008cc620_object.h"

extern char g_00917bbc;
// HYPOTHESIS: the Mirak reticle texture handle.
extern long g_0084f154;

// FUNCTION: STARFLEETOP 0x0049d76d
void fn_0049d76d()
{
	if( !g_00917bbc )
	{
		g_0084f154 = g_008cc620->vfunction2( "assets/textures/MirakReticles.bmp", 1, 0, 0 );
	}
	g_00917bbc = 1;
}
