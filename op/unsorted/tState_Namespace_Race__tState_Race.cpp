// Unit:      unsorted/tState_Namespace_Race__tState_Race.cpp
// Functions: 0x00479486 to 0x00479a75, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"

namespace tState_Namespace_Race
{

// HYPOTHESIS: derives from tGameState, as the other states do; members are not recovered, and
// only what the global's definition needs is declared.
class tState_Race : public tGameState
{
public:
	tState_Race();
	virtual ~tState_Race();
	virtual char *vfunction13();	// slot 12
};

}

// FUNCTION: STARFLEETOP 0x004799d9
tState_Namespace_Race::tState_Race g_00910d18;
