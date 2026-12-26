// Unit:      unsorted/tISCRedicle.cpp
// Functions: 0x0049a86b to 0x0049a8c2, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tISCRedicle.h"

extern char g_009177bc;
// HYPOTHESIS: the ISC reticle texture handle.
extern long g_0084ef80;

// FUNCTION: STARFLEETOP 0x0049a897
void fn_0049a897()
{
	if( !g_009177bc )
	{
		g_0084ef80 = g_008cc620->vfunction2( "assets/textures/ISCRedicle.bmp", 1, 0, 0 );
	}
	g_009177bc = 1;
}
