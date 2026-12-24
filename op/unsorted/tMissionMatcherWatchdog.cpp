// Unit:      unsorted/tMissionMatcherWatchdog.cpp
// Functions: 0x005866fb to 0x005867ec, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

class tMissionMatcherRelayS;
#include "unsorted/fn_00586198_owner.h"

// Name from the exe's RTTI (.?AVtMissionMatcherWatchdog@@, derived from tServerWatchdog). It adds no member.
class tMissionMatcherWatchdog : public tServerWatchdog
{
public:
	tMissionMatcherWatchdog();
	virtual ~tMissionMatcherWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005867ec fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_005867ec( void );
};

// FUNCTION: STARFLEETOP 0x005866fb
tMissionMatcherWatchdog::tMissionMatcherWatchdog()
	: tServerWatchdog( "MissionMatcherServer", typeid( tMissionMatcherRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005867c5
// FUNCTION: STARFLEETOP 0x005867e1
tMissionMatcherWatchdog::~tMissionMatcherWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005867ec
void* tMissionMatcherWatchdog::fn_005867ec( void )
{
	return new fn_00586198_owner;
}
