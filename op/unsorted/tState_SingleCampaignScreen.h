//	tState_SingleCampaignScreen.h: tState_Namespace_SingleCampaignScreen::tState_SingleCampaignScreen,
//	shared by its own unit and the unit that defines its global (0x00913318).

#if !defined( tState_SingleCampaignScreen_h )
#define tState_SingleCampaignScreen_h

#include "unsorted/tGameState.h"

namespace tState_Namespace_SingleCampaignScreen
{

// HYPOTHESIS: derived from tGameState like the other states. Only the slot needed here is
// declared; its own members are not placed. The constructor is 0x0047c1d5 (the symbol table
// gives that address another, folded name) and the destructor 0x0047c336.
class tState_SingleCampaignScreen : public tGameState
{
public:
	tState_SingleCampaignScreen();
	virtual ~tState_SingleCampaignScreen();
	virtual char *vfunction13();
};

}

#endif // tState_SingleCampaignScreen_h
