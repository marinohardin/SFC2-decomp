// Unit:      unsorted/fn_00479AD9.cpp
// Functions: 0x00479ad9 to 0x00479ad9, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"

// HYPOTHESIS: the base is tGameState, as for the other tState_ classes; only the members the
// definition of the global needs are declared.
class tState_RunCampaign : public tGameState
{
public:
	tState_RunCampaign();
	virtual ~tState_RunCampaign();
	virtual char *vfunction13();
};

// FUNCTION: STARFLEETOP 0x00479ad9
tState_RunCampaign g_00911fc8;
