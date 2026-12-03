#include "unsorted/fn_008cc620_object.h"

extern char g_009342d8;
extern long g_00857a44;

// FUNCTION: STARFLEETOP 0x004f3be2
void fn_004f3be2()
{
	if (!g_009342d8)
	{
		g_00857a44 = g_008cc620->vfunction2( "assets/textures/space-rift.bmp", 1, 0, 0 );
	}
	g_009342d8 = 1;
}
