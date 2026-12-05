//	tState_ContCampaign.cpp: tState_ContCampaign.
// Evidence:  class (RTTI; original file unknown)
#include "unsorted/tState_ContCampaign.h"

// FUNCTION: STARFLEETOP 0x0047b2e1
tState_ContCampaign::tState_ContCampaign()
{
}

// HYPOTHESIS: the global at 0x00910da0 is the one tState_ContCampaign instance; __stdcall and the
// void* return follow the other state getters (0x00473c34, 0x00479c5a).
extern tState_ContCampaign g_00910da0;

// FUNCTION: STARFLEETOP 0x0047b30f
void* __stdcall fn_0047b30f()
{
	return &g_00910da0;
}

// FUNCTION: STARFLEETOP 0x0047b315
char *tState_ContCampaign::vfunction13()
{
	return "ContinueCampaign";
}
