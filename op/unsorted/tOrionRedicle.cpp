#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tOrionRedicle.h"

extern char g_00917c94;
// HYPOTHESIS: the Orion reticle texture handle.
extern long g_0084f1cc;

// FUNCTION: STARFLEETOP 0x0049ea34
void fn_0049ea34()
{
	if( !g_00917c94 )
	{
		g_0084f1cc = g_008cc620->vfunction2( "assets/textures/Orion_reticle.bmp", 1, 0, 0 );
	}
	g_00917c94 = 1;
}
