// Unit:      unsorted/tMilesCallBack.cpp
// Functions: 0x0050eb44 to 0x0050eb44, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

#include "Tiger/tvectormath.h"
#include "unsorted/tSndMgr_Miles.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0050eb21
void fn_0050eb21()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a matrix at 0x0096d590 that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x0050eb32
tMatrix g_0096d590;

// HYPOTHESIS: the call through +0x74 is tSndMgr_Miles's slot 29; the result passed is not used.
// FUNCTION: STARFLEETOP 0x0050eb44
void tMilesCallBack::Callback( long result )
{
	field_4->vfunction30();
}
