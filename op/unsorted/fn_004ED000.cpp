#include "unsorted/fn_008cc620_object.h"

extern char g_0092f7b0;
extern long g_008577b8;

// FUNCTION: STARFLEETOP 0x004ed88c
void fn_004ed88c()
{
	if (!g_0092f7b0)
	{
		g_008577b8 = g_008cc620->vfunction2( "assets/textures/Klingon-Splat.bmp", 1, 0, 0 );
	}
	g_0092f7b0 = 1;
}
