// Unit:      unsorted/tState_Namespace_Upsell__tState_Upsell.cpp
// Functions: 0x00489395 to 0x004895bd, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"

namespace tState_Namespace_Upsell
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the constructor and
// destructor the global needs, and the override of the pure virtual, are declared.
class tState_Upsell : public tGameState
{
public:
	tState_Upsell();
	virtual ~tState_Upsell();
	virtual char *vfunction13();
};

}
// FUNCTION: STARFLEETOP 0x00489572
// FUNCTION: STARFLEETOP 0x00489568
tState_Namespace_Upsell::tState_Upsell g_00915c48;
