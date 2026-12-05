//	tState_Namespace_Setup::tState_SelectGame.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"

namespace tState_Namespace_Setup
{

// HYPOTHESIS: derived from tGameState like the other states. Only the slot needed here is declared.
class tState_SelectGame : public tGameState
{
public:
	virtual char *vfunction13();
};

}

// HYPOTHESIS: the pointer at 0x00849d94 is this state's name, returned as the other states do.
extern char *g_00849d94;

namespace tState_Namespace_Setup
{

// FUNCTION: STARFLEETOP 0x0047b8f1
char *tState_SelectGame::vfunction13()
{
	return g_00849d94;
}

}
