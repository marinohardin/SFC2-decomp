#include "unsorted/tGameState.h"

// HYPOTHESIS: derived from tGameState like the other states. Only the slot needed here is declared;
// the members are not placed yet.
class tState_RunCampaign : public tGameState
{
public:
	virtual char *vfunction13();
};

// HYPOTHESIS: the global state object of tState_RunCampaign, by analogy with the other
// tState getters; its one-line definition is not written yet.
extern tState_RunCampaign g_00911fc8;

// HYPOTHESIS: __stdcall and the void* return follow the other state getters (0x00473c34).
// FUNCTION: STARFLEETOP 0x00479c5a
void* __stdcall fn_00479c5a()
{
	return &g_00911fc8;
}

// FUNCTION: STARFLEETOP 0x00479c60
char *tState_RunCampaign::vfunction13()
{
	return "RunCampaign";
}
