// Unit:      unsorted/tMapWatchdog.cpp
// Functions: 0x005c5679 to 0x005c576a, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/tMapRelayS.h"

// Name from the exe's RTTI (.?AVtMapWatchdog@@, derived from tServerWatchdog). It adds no member.
class tMapWatchdog : public tServerWatchdog
{
public:
	tMapWatchdog();
	virtual ~tMapWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005c576a fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_005c576a( void );
};

// FUNCTION: STARFLEETOP 0x005c5679
tMapWatchdog::tMapWatchdog()
	: tServerWatchdog( "MapServer", typeid( tMapRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005c5743
// FUNCTION: STARFLEETOP 0x005c575f
tMapWatchdog::~tMapWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005c576a
void* tMapWatchdog::fn_005c576a( void )
{
	return new tMapRelayS;
}
