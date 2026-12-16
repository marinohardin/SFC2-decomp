// Unit:      unsorted/tFx_Disruptor.cpp
// Functions: 0x004ee046 to 0x004ee864, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tFx_Disruptor.h"
#include "unsorted/fn_008cc620_object.h"

extern float g_0092f7cc;	// HYPOTHESIS: the type (copied to the base's float)
extern long g_0092f7c4;
extern bool g_0092f8d0;

// FUNCTION: STARFLEETOP 0x004ee046
tFx_Disruptor::tFx_Disruptor()
{
	field_0e = 0;
	field_10 = g_0092f7cc;
	if (!g_0092f8d0)
	{
		g_0092f7c4 = g_008cc620->vfunction2( "assets/textures/disruptor-burst.bmp", 1, 0, 0 );
		g_0092f8d0 = 1;
	}
}
