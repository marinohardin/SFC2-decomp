#include "unsorted/tGameState.h"
#include "unsorted/tNetControl.h"

// HYPOTHESIS: derived from tGameState like the other states. Only the slot and members needed here
// are declared; the rest are not placed yet.
class tState_RunCampaign : public tGameState
{
public:
	virtual char *vfunction13();
	// HYPOTHESIS: a member of this class by its place in the unit; the symbol table gives none.
	void fn_0047a4f5();
	// HYPOTHESIS: members of this class too, by their place and the member they follow.
	void fn_0047a506();
	void fn_0047a6de();

	char m_0c[0x11fc - 0xc];
	bool field_11fc;
	bool field_11fd;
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
