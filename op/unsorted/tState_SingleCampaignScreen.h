//	tState_SingleCampaignScreen.h: tState_Namespace_SingleCampaignScreen::tState_SingleCampaignScreen,
//	shared by its own unit and the unit that defines its global (0x00913318).

#if !defined( tState_SingleCampaignScreen_h )
#define tState_SingleCampaignScreen_h

#include "Tiger/tstring.h"
#include "unsorted/tGameState.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"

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

	// HYPOTHESIS: a member of this state, whose code it follows; the symbol table names it after
	// the tValueI<tString> constructor it expands.
	void fn_0047cc08();

	char pad_00c[0xd24 - 0x00c];
	// HYPOTHESIS: bound to "RaceLogo", as in tState_PersonalCampaignSetup.
	tValue<long> field_d24;
	char pad_d40[0xd44 - 0xd40];
	// The value bound to the control "CharacterName".
	tValueI<tString> field_d44;
};

}

#endif // tState_SingleCampaignScreen_h
