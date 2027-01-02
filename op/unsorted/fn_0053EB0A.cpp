#include "Common/DynamicAllocator.h"

class tPreparedMissions;

#include <stdlib.h>

void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0053eaf4
void fn_0053eaf4()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0053eb20
// FUNCTION: STARFLEETOP 0x0053eb14
// FUNCTION: STARFLEETOP 0x0053eb0a
tClassAllocator<tPreparedMissions> g_00c384a4;
