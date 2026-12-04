// Unit:      unsorted/tState_Namespace_IPandIPX__tState_IPandIPX.cpp
// Functions: 0x00473c84 to 0x00474fab, 19 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"

namespace tState_Namespace_IPandIPX
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slot recovered here is
// declared.
class tState_IPandIPX : public tGameState
{
public:
	virtual char *vfunction13();	// slot 12
};

// HYPOTHESIS: returns the state's name.
// FUNCTION: STARFLEETOP 0x00473c84
char *tState_IPandIPX::vfunction13()
{
	return "IPandIPX";
}

}
