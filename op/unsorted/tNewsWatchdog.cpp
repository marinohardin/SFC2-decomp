// Unit:      unsorted/tNewsWatchdog.cpp
// Functions: 0x005a6347 to 0x005a6438, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

class tNewsRelayS;
#include "unsorted/fn_005a5d88_owner.h"

// Name from the exe's RTTI (.?AVtNewsWatchdog@@, derived from tServerWatchdog). It adds no member.
class tNewsWatchdog : public tServerWatchdog
{
public:
	tNewsWatchdog();
	virtual ~tNewsWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005a6438 fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_005a6438( void );
};

// FUNCTION: STARFLEETOP 0x005a6347
tNewsWatchdog::tNewsWatchdog()
	: tServerWatchdog( "NewsServer", typeid( tNewsRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005a6411
// FUNCTION: STARFLEETOP 0x005a642d
tNewsWatchdog::~tNewsWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005a6438
void* tNewsWatchdog::fn_005a6438( void )
{
	return new fn_005a5d88_owner;
}
