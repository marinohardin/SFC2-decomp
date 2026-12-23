//	tState_Namespace_Race__tState_PersonalCampaignSetup.cpp: tState_Namespace_Race::tState_PersonalCampaignSetup.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tState_PersonalCampaignSetup.h"

// HYPOTHESIS: a pointer to the state's name string, like the one tState_CampaignSelector returns.
extern char *g_00849738;

namespace tState_Namespace_Race
{

// FUNCTION: STARFLEETOP 0x00478359
char *tState_PersonalCampaignSetup::vfunction13()
{
	return g_00849738;
}

}
