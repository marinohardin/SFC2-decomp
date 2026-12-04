// Unit:      unsorted/tState_Namespace_Medals__tState_Medals.cpp
// Functions: 0x0046c691 to 0x0046d036, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"

namespace tState_Namespace_Medals
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slot recovered here is
// declared.
class tState_Medals : public tGameState
{
public:
	tState_Medals();
	virtual char *vfunction13();	// slot 12
};

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x0046c691
char *tState_Medals::vfunction13()
{
	return "Medals";
}

}
