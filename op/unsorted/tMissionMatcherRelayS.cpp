// Unit:      unsorted/tMissionMatcherRelayS.cpp
// Functions: 0x005861fe to 0x00586301, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/DataHandler.h"

// Name from the exe's RTTI (.?AVtMissionMatcherRelayS@@).
// HYPOTHESIS: derived from nSwitch::tDataHandler, perhaps indirectly: 0x005862e3 calls the
// virtual at +0x1c on its own object and releases the result through a tRefCount at +0xc, as
// tDataHandler's slot 7 returns it.
class tMissionMatcherRelayS : public nSwitch::tDataHandler
{
public:
	// HYPOTHESIS: a member of this class by its place between the class's virtuals.
	void fn_005862e3();
};

// FUNCTION: STARFLEETOP 0x005862e3
void tMissionMatcherRelayS::fn_005862e3()
{
	fn_slot7();
}
