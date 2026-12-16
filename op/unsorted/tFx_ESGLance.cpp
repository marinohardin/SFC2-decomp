//	tFx_ESGLance.cpp: tFx_ESGLance, the effect of an ESG lance.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFx_ESGLance.h"
#include "unsorted/fn_008cc620_object.h"

extern long g_00934068;
extern bool g_009340d8;

// FUNCTION: STARFLEETOP 0x004f242a
tFx_ESGLance::tFx_ESGLance()
{
	field_38 = 0.0f;
	field_3c = 0;
	if (!g_009340d8)
	{
		g_00934068 = g_008cc620->vfunction2( "assets/textures/lance3.bmp", 1, 0, 0 );
		g_009340d8 = 1;
	}
}
