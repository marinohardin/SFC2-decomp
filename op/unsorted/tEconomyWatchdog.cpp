// Unit:      unsorted/tEconomyWatchdog.cpp
// Functions: 0x005a8cfa to 0x005a8deb, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"

// Name from the exe's RTTI (.?AVtEconomyWatchdog@@, derived from tServerWatchdog). It adds no member.
class tEconomyWatchdog : public tServerWatchdog
{
public:
	tEconomyWatchdog();
	virtual ~tEconomyWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005a8deb fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_005a8deb( void );
};

// FUNCTION: STARFLEETOP 0x005a8cfa
tEconomyWatchdog::tEconomyWatchdog()
	: tServerWatchdog( "EconomyServer", typeid( tEconomyRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005a8dc4
// FUNCTION: STARFLEETOP 0x005a8de0
tEconomyWatchdog::~tEconomyWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005a8deb
void* tEconomyWatchdog::fn_005a8deb( void )
{
	return new tEconomyRelayS;
}
