//	tState_Namespace_Setup::tState_SelectGame.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"
#include "unsorted/fn_005717f7_vector.h"

namespace tState_Namespace_Setup
{

// HYPOTHESIS: derived from tGameState like the other states. Only the slot needed here is declared.
class tState_SelectGame : public tGameState
{
public:
	virtual char *vfunction13();

	// HYPOTHESIS: two words this class adds before the member; their types are not known.
	int field_0c;
	int field_10;
	// HYPOTHESIS: the member follows the destructor at 0x0047b8bc.
	fn_005717f7_vector field_14;
};

}

// HYPOTHESIS: the pointer at 0x00849d94 is this state's name, returned as the other states do.
extern char *g_00849d94;

namespace tState_Namespace_Setup
{

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x0047b8bc ??1tState_SelectGame@tState_Namespace_Setup@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the implicit destructor claimed above; not a
// function of the original.
void fn_0047b8bc_emit( tState_SelectGame* state )
{
	state->tState_SelectGame::~tState_SelectGame();
}

// FUNCTION: STARFLEETOP 0x0047b8f1
char *tState_SelectGame::vfunction13()
{
	return g_00849d94;
}

}
