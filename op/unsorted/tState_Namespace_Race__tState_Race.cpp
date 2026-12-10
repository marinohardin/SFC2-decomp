// Unit:      unsorted/tState_Namespace_Race__tState_Race.cpp
// Functions: 0x00479486 to 0x00479a75, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"

extern char *g_0084999c;	// HYPOTHESIS: the state's name

// HYPOTHESIS: derives from tGameState, as the other states do; members are not recovered, and
// only what the unit's claimed functions need is declared.
namespace tState_Namespace_Race { class tState_Race : public tGameState
{
public:
	tState_Race();
	virtual ~tState_Race();
	virtual char *vfunction13();	// slot 12
};

}

// FUNCTION: STARFLEETOP 0x00479486
char *tState_Namespace_Race::tState_Race::vfunction13()
{
	return g_0084999c;
}

// FUNCTION: STARFLEETOP 0x004799d9
tState_Namespace_Race::tState_Race g_00910d18;
