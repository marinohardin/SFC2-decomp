// Unit:      unsorted/tState_Namespace_Setup__tState_Setup.cpp
// Functions: 0x0047bc96 to 0x0047c155, 10 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"

// HYPOTHESIS: tState_Namespace_Setup is a namespace, and the state derives from tGameState as
// the other states do; only the members the unit's claimed functions need are declared.
namespace tState_Namespace_Setup { class tState_Setup : public tGameState
{
public:
	tState_Setup();
	virtual ~tState_Setup();
	virtual char *vfunction13();	// slot 12
};

}

// FUNCTION: STARFLEETOP 0x0047bc96
char *tState_Namespace_Setup::tState_Setup::vfunction13()
{
    return "CS_setup";
}

// FUNCTION: STARFLEETOP 0x0047c100
tState_Namespace_Setup::tState_Setup g_009132a8;
