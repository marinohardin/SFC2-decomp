// Unit:      unsorted/tMissionMatcherWatchdog.cpp
// Functions: 0x005866fb to 0x005867ec, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

class tMissionMatcherRelayS;

// Name from the exe's RTTI (.?AVtMissionMatcherWatchdog@@, derived from tServerWatchdog). It adds no member.
class tMissionMatcherWatchdog : public tServerWatchdog
{
public:
	tMissionMatcherWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005867ec fills.
	virtual void	vfunction3( void );
};

// FUNCTION: STARFLEETOP 0x005866fb
tMissionMatcherWatchdog::tMissionMatcherWatchdog()
	: tServerWatchdog( "MissionMatcherServer", typeid( tMissionMatcherRelayS ) )
{
}
