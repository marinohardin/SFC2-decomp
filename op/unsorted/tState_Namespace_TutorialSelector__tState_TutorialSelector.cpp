// Unit:      unsorted/tState_Namespace_TutorialSelector__tState_TutorialSelector.cpp
// Functions: 0x004881bd to 0x00488959, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"

// The state's name: a pointer to the string "TutorialSelector" (exe 0x0084c270).
extern char *g_0084c270;

namespace tState_Namespace_TutorialSelector
{

// HYPOTHESIS: derives from tGameState, as the other states do; only the slot recovered here is
// declared.
class tState_TutorialSelector : public tGameState
{
public:
	virtual char *vfunction13();
};

// FUNCTION: STARFLEETOP 0x0048831d
char *tState_TutorialSelector::vfunction13()
{
	return g_0084c270;
}

}
