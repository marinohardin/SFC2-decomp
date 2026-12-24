// Unit:      unsorted/nException__tInvalidAccess.cpp
// Functions: 0x005b331a to 0x005b331a, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Exceptions/InvalidAccess.h"

namespace nException
{

// FUNCTION: STARFLEETOP 0x005b331a
tInvalidAccess::tInvalidAccess( const tInvalidAccess& other )
	: tBaseException( other ),
	fObject( other.fObject )
{
}

}
