class tState_RunCampaign;

// HYPOTHESIS: the global state object of tState_RunCampaign, by analogy with the other
// tState getters; its one-line definition is not written yet.
extern tState_RunCampaign g_00911fc8;

// HYPOTHESIS: __stdcall and the void* return follow the other state getters (0x00473c34).
// FUNCTION: STARFLEETOP 0x00479c5a
void* __stdcall fn_00479c5a()
{
	return &g_00911fc8;
}
