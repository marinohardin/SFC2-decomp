// Unit:      unsorted/tISCOutlinedRedicle.cpp
// Functions: 0x0049ae63 to 0x0049aeba, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tISCOutlinedRedicle.h"

extern char g_009177bd;
// HYPOTHESIS: the ISC outlined reticle texture handle.
extern long g_0084ef84;

// FUNCTION: STARFLEETOP 0x0049ae8f
void fn_0049ae8f()
{
	if( !g_009177bd )
	{
		g_0084ef84 = g_008cc620->vfunction2( "assets/textures/ISCRedicle.bmp", 1, 0, 0 );
	}
	g_009177bd = 1;
}
