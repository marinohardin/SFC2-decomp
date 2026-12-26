// Unit:      unsorted/tCommandDestination.cpp
// Functions: 0x0052430e to 0x0052437a, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tCommandDestination.h"

// FUNCTION: STARFLEETOP 0x0052430e
tCommandDestination::tCommandDestination( tObject_00412f08 dest, bool param_2, int param_3 )
	: tShipCommand( 10, param_3 ), field_10( (const tPoint3&)dest ), field_1c( param_2 )
{
}

// HYPOTHESIS: a clone, as tCommandHelmDefendEntity's (0x005246c1).
// FUNCTION: STARFLEETOP 0x00524343
int tCommandDestination::fn_00524343()
{
	return (int)new tCommandDestination(*this);
}

// FUNCTION: STARFLEETOP 0x0052437a ??0tCommandDestination@@QAE@ABV0@@Z
