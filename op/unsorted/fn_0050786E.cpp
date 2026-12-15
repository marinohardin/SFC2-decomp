#include "unsorted/tObject_0040ce21.h"

// The class is in unsorted/tFx_Tractor.h; empty lines keep the line numbers.
#include "unsorted/tFx_Tractor.h"






// FUNCTION: STARFLEETOP 0x0050786e
tFx_Tractor* fn_0050786e()
{
	static tObject_0040ce21 marker("Let's haul it!");
	return new tFx_Tractor;
}

extern char g_00967a44;

// FUNCTION: STARFLEETOP 0x00507903
void fn_00507903()
{
	g_00967a44 = 1;
}
