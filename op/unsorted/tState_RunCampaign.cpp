#include "unsorted/tState_ContCampaign.h"
#include "unsorted/tNetControl.h"

// HYPOTHESIS: the global state object of tState_RunCampaign, by analogy with the other
// tState getters; its one-line definition is not written yet.
extern tState_RunCampaign g_00911fc8;

// MATCH-ONLY: the compiler emits the implicit destructor only in a unit that uses it.
void fn_emit_00479bbe( tState_RunCampaign *state )
{
	state->tState_RunCampaign::~tState_RunCampaign();
}

// FUNCTION: STARFLEETOP 0x00479bbe ??1tState_RunCampaign@@UAE@XZ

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

// FUNCTION: STARFLEETOP 0x0047a4f5
void tState_RunCampaign::fn_0047a4f5()
{
	field_11fc = true;
	gNetControl.fn_00431917();
}

// FUNCTION: STARFLEETOP 0x0047a506
void tState_RunCampaign::fn_0047a506()
{
	field_11fd = true;
	fn_0047a6de();
}

// FUNCTION: STARFLEETOP 0x0047b249
void tState_RunCampaign::vfunction6( int param_1 )
{
	if (!field_1128)
		field_112c.fn_0046b995();
}
