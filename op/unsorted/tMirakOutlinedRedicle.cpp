// Unit:      unsorted/tMirakOutlinedRedicle.cpp
// Functions: 0x0049e136 to 0x0049e18d, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_008cc620_object.h"

extern char g_00917bbd;
// HYPOTHESIS: the outlined Mirak reticle texture handle.
extern long g_0084f158;

// FUNCTION: STARFLEETOP 0x0049e162
void fn_0049e162()
{
	if( !g_00917bbd )
	{
		g_0084f158 = g_008cc620->vfunction2( "assets/textures/MirakReticles.bmp", 1, 0, 0 );
	}
	g_00917bbd = 1;
}
