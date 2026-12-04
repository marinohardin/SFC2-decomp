// Unit:      unsorted/tState_Namespace_TutorialSelector__tState_TutorialSelector.cpp
// Functions: 0x004881bd to 0x00488959, 13 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tGameState.h"
#include "Tiger/tstring.h"

// The state's name: a pointer to the string "TutorialSelector" (exe 0x0084c270).
extern char *g_0084c270;

// HYPOTHESIS: a table of strings from 0x00915908 up to 0x00915c50, the end address of the
// loop in fn_004886b0.
extern tString g_00915908[];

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

// HYPOTHESIS: __stdcall free function. The original pops its one argument and never reads
// ecx, so it could also be a member that does not use this; the symbol table gives no class.
// FUNCTION: STARFLEETOP 0x004886b0
int __stdcall fn_004886b0(const tString &name)
{
	for (int i = 0; i < 21; i++)
	{
		if (name == g_00915908[i])
			return i;
	}
	return 0;
}

// HYPOTHESIS: __stdcall free function, as fn_004886b0; copies out the string for the lowest
// set bit among the first 21.
// FUNCTION: STARFLEETOP 0x004886e0
void __stdcall fn_004886e0(unsigned long flags, tString &name)
{
	int i;
	for (i = 0; i < 21; i++)
	{
		if (flags & (1 << i))
			break;
	}
	name = g_00915908[i];
}
