// Unit:      unsorted/tState_HotKeys.cpp
// Functions: 0x0046adf5 to 0x0046b421, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"

// HYPOTHESIS: derives from tGameState, as the other states do; only the slot recovered here is
// declared.
class tState_HotKeys : public tGameState
{
public:
	virtual char *vfunction13();	// slot 12
};

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x0046adf5
char *tState_HotKeys::vfunction13()
{
	return "HotKeys";
}
