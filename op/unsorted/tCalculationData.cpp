// Unit:      unsorted/tCalculationData.cpp
// Functions: 0x0051d8a5 to 0x0051d8d3, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include "unsorted/tCalculationData.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0051d899
void fn_0051d899()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0051d8a5
tCalculationData::tCalculationData( long param_1 ) :
	field_04( param_1 )
{
}

// FUNCTION: STARFLEETOP 0x0051d8b7
// FUNCTION: STARFLEETOP 0x0051d8d3
tCalculationData::~tCalculationData()
{
}
