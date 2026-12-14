//	tState_Namespace_SingleCampaignScreen::tState_SingleCampaignScreen.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tGameState.h"

namespace tState_Namespace_SingleCampaignScreen
{

// HYPOTHESIS: derived from tGameState like the other states. Only the slot needed here is declared.
class tState_SingleCampaignScreen : public tGameState
{
public:
	virtual char *vfunction13();
};

}

// HYPOTHESIS: the pointer at 0x0084a0f0 is this state's name, returned as the other states do.
extern char *g_0084a0f0;

namespace tState_Namespace_SingleCampaignScreen
{

// FUNCTION: STARFLEETOP 0x0047cc02
char *tState_SingleCampaignScreen::vfunction13()
{
	return g_0084a0f0;
}

}
