//	tState_Namespace_Race__tState_PersonalCampaignSetup.cpp: tState_Namespace_Race::tState_PersonalCampaignSetup.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tGameState.h"

// HYPOTHESIS: a pointer to the state's name string, like the one tState_CampaignSelector returns.
extern char *g_00849738;

namespace tState_Namespace_Race
{

// HYPOTHESIS: derived from tGameState like the other states. Only the slot needed here is declared;
// the members are not placed yet.
class tState_PersonalCampaignSetup : public tGameState
{
public:
	virtual char *vfunction13();
};

// FUNCTION: STARFLEETOP 0x00478359
char *tState_PersonalCampaignSetup::vfunction13()
{
	return g_00849738;
}

}
