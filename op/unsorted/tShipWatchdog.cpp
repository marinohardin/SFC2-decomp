// Unit:      unsorted/tShipWatchdog.cpp
// Functions: 0x0058fb94 to 0x0058fc85, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

class tShipRelayS;

// HYPOTHESIS: the class 0x0058d7fa constructs, 0x18c bytes by the allocation in 0x0058fc85; its
// name is not recovered.
class fn_0058d7fa_owner
{
public:
	fn_0058d7fa_owner();
	char m_00[0x18c];
};

// Name from the exe's RTTI (.?AVtShipWatchdog@@, derived from tServerWatchdog). It adds no member.
class tShipWatchdog : public tServerWatchdog
{
public:
	tShipWatchdog();
	virtual ~tShipWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x0058fc85 fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_0058fc85( void );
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

// FUNCTION: STARFLEETOP 0x0058fc85
void* tShipWatchdog::fn_0058fc85( void )
{
	return new fn_0058d7fa_owner;
}
