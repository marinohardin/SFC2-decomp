// Unit:      unsorted/tPriorityPowerRequest.cpp
// Functions: 0x00524112 to 0x00524112, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tPriorityPowerRequest.h"

// FUNCTION: STARFLEETOP 0x00524112
tPriorityPowerRequest::tPriorityPowerRequest( int aParam ) :
	tEnergyRequest(),
	field_0x8( (tObject_005237dc *)aParam )
{
	field_0xc = field_0x8->fn_005238aa( this );
}
