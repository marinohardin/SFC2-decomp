#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tOrionOutlinedRedicle.h"

extern char g_00917c95;
// HYPOTHESIS: the outlined Orion reticle texture handle.
extern long g_0084f1d0;

// FUNCTION: STARFLEETOP 0x0049efa1
void fn_0049efa1()
{
	if( !g_00917c95 )
	{
		g_0084f1d0 = g_008cc620->vfunction2( "assets/textures/Orion_Reticle.bmp", 1, 0, 0 );
	}
	g_00917c95 = 1;
}
