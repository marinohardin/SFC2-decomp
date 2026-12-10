// Unit:      unsorted/tState_Namespace_Startup__tState_Startup.cpp
// Functions: 0x004840fc to 0x004848a2, 17 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"

// HYPOTHESIS: tState_Namespace_Startup is a namespace, and the state derives from tGameState as
// the other states do; only the members the unit's claimed functions need are declared.
namespace tState_Namespace_Startup { class tState_Startup : public tGameState
{
public:
	virtual char *vfunction13();	// slot 12
};

}

// FUNCTION: STARFLEETOP 0x004840fc
char *tState_Namespace_Startup::tState_Startup::vfunction13()
{
    return "startup";
}
