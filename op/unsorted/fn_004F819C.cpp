#include "unsorted/fn_008cc620_object.h"

extern char g_009461ac;
extern long g_00857c14;
extern long g_00857c18;

// FUNCTION: STARFLEETOP 0x004f819c
void fn_004f819c()
{
	if (!g_009461ac)
	{
		g_00857c14 = g_008cc620->vfunction2( "assets/textures/skybgnd-mono.BMP", 1, 0, 0 );
		g_00857c18 = g_008cc620->vfunction2( "assets/textures/SkyBgnd.bmp", 1, 0, 0 );
	}
	g_009461ac = 1;
}
