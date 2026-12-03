#include "unsorted/fn_008cc620_object.h"

extern char g_00966930;
extern long g_00857f40;

// FUNCTION: STARFLEETOP 0x004ffac8
void fn_004ffac8()
{
	if( !g_00966930 )
	{
		g_00857f40 = g_008cc620->vfunction2( "assets/textures/Organian.bmp", 1, 0, 0 );
	}
	g_00966930 = 1;
}
