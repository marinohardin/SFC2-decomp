#include "unsorted/fn_008cc620_object.h"

extern char g_00946688;
extern long g_00946534;
extern long g_00946538;

// FUNCTION: STARFLEETOP 0x004fed0a
void fn_004fed0a()
{
	if (!g_00946688)
	{
		g_00946534 = g_008cc620->vfunction2( "assets/textures/natesplosion1.bmp", 1, 0, 0 );
		g_00946538 = g_008cc620->vfunction2( "assets/textures/natesplosion2.bmp", 1, 0, 0 );
	}
	g_00946688 = 1;
}
