// Unit:      unsorted/tMilesCallBack.cpp
// Functions: 0x0050eb44 to 0x0050eb44, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSndMgr_Miles.h"

// HYPOTHESIS: the call through +0x74 is tSndMgr_Miles's slot 29; the result passed is not used.
// FUNCTION: STARFLEETOP 0x0050eb44
void tMilesCallBack::Callback( long result )
{
	field_4->vfunction30();
}
