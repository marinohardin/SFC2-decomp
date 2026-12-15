#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tBmpSurf.h"
#include "unsorted/tFx_Base.h"









// FUNCTION: STARFLEETOP 0x005023f9
tFx_Plasma *fn_005023f9( tBmpSurf *arg )
{
	static tObject_0040ce21 marker("Toot Toot");
	return new tFx_Plasma( arg );
}

#include "unsorted/fn_008cc620_object.h"










extern char g_00967478;
extern long g_009672dc;

// FUNCTION: STARFLEETOP 0x00502b0a
void fn_00502b0a()
{
	if( !g_00967478 )
	{
		g_009672dc = g_008cc620->vfunction2( "assets/textures/ppd-beam.bmp", 1, 0, 0 );
	}
	g_00967478 = 1;
}
