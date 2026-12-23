//	tState_PersonalCampaignSetup.h: tState_Namespace_Race::tState_PersonalCampaignSetup.
// Evidence:  class (RTTI; original file unknown)

#ifndef tState_PersonalCampaignSetup_h
#define tState_PersonalCampaignSetup_h 1

#include "Tiger/tstring.h"
#include "unsorted/tGameState.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"

namespace tState_Namespace_Race
{

// HYPOTHESIS: derived from tGameState like the other states. Only the slot needed here is declared;
// only the members 0x00478375 uses are placed.
class tState_PersonalCampaignSetup : public tGameState
{
public:
	virtual char *vfunction13();

	// HYPOTHESIS: a member of this state, whose code it follows and whose strings it shares;
	// the symbol table names it after the tValueI<tString> constructor it expands.
	void fn_00478375();

	char pad_0c[0x20 - 0x0c];
	// The value bound to the control "CharacterName".
	tValueI<tString> field_20;
	char pad_60[0xa0 - 0x60];
	// HYPOTHESIS: bound to "RacePortrait" and "RaceLogo"; tState_TutorialSelector binds a
	// tValue<long> to "RaceLogo".
	tValue<long> field_a0;
};

}

#endif	// tState_PersonalCampaignSetup_h
