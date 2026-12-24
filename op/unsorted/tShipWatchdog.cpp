// Unit:      unsorted/tShipWatchdog.cpp
// Functions: 0x0058fb94 to 0x0058fc85, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

class tShipRelayS;

// Name from the exe's RTTI (.?AVtShipWatchdog@@, derived from tServerWatchdog). It adds no member.
class tShipWatchdog : public tServerWatchdog
{
public:
	tShipWatchdog();
	virtual ~tShipWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x0058fc85 fills.
	virtual void	vfunction3( void );
};

// FUNCTION: STARFLEETOP 0x0058fb94
tShipWatchdog::tShipWatchdog()
	: tServerWatchdog( "ShipServer", typeid( tShipRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x0058fc5e
// FUNCTION: STARFLEETOP 0x0058fc7a
tShipWatchdog::~tShipWatchdog()
{
}
