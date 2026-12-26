//	tState_PersonalCampaignSetup.h: tState_Namespace_Race::tState_PersonalCampaignSetup.
// Evidence:  class (RTTI; original file unknown)

#ifndef tState_PersonalCampaignSetup_h
#define tState_PersonalCampaignSetup_h 1

#include <string>

#include "Tiger/tstring.h"
#include "unsorted/tGameState.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"
#include "unsorted/fn_00424ea9_map.h"

typedef std::string fn_004d2238_string;
#include "unsorted/fn_004d2636_object.h"

namespace tState_Namespace_Race
{

// Derived from tGameState like the other states (vtable 0x0079f484, which overrides slots 0 to 3,
// 12 and 14). The members are placed by the constructor (0x00477a6d) and the destructor
// (0x00477b95); what most of them hold is not known.
class tState_PersonalCampaignSetup : public tGameState
{
public:
	tState_PersonalCampaignSetup();
	virtual ~tState_PersonalCampaignSetup();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual char *vfunction13();
	// HYPOTHESIS: the return type; 0x00478301 calls it on the state.
	void fn_00479234();
	// HYPOTHESIS: a member of this state; it clears the value bound to "CDKey" at +0x60.
	void fn_0047926b();
	// HYPOTHESIS: a member of this state, as 0x00477e40 passes it in ecx; the return type is unknown.
	void fn_004792fa();

	// HYPOTHESIS: a member of this state, whose code it follows and whose strings it shares;
	// the symbol table names it after the tValueI<tString> constructor it expands.
	void fn_00478375();

	// HYPOTHESIS: members called when the state is entered (0x00477c6e), the first with the kind
	// slot 39 of the object at 0x0092deb4 returns, the second with zero.
	void fn_004785e4(int kind);
	// The second returns the race it leaves chosen, and shows its text with 0x0047863f.
	int fn_00478559(int param_1);
	void fn_0047863f();
	// Hands the character's name and the CD key to the log-on controller at 0x0090e00c.
	void fn_00478792();

	std::string field_0c;
	bool field_1c;
	bool field_1d;
	// The value bound to the control "CharacterName".
	tValueI<tString> field_20;
	// The value bound to the control "CDKey".
	tValueI<tString> field_60;
	// HYPOTHESIS: bound to "RacePortrait" and "RaceLogo"; tState_TutorialSelector binds a
	// tValue<long> to "RaceLogo".
	tValue<long> field_a0;
	int field_bc;
	// HYPOTHESIS: a map from int to int; 0x00477c6e fills it with a list's entries, each under itself.
	fn_00424ea9_map field_c0;
	fn_004d2636_object field_d4;
	bool field_138;
	int field_13c;
	bool field_140;
	bool field_141;
	std::string field_144;
	std::string field_154;
	char pad_164[0x178 - 0x164];
	int field_178;
	bool field_17c;
};

// HYPOTHESIS: 0x180, the end of the constructor's last store; no allocation confirms it.
typedef char tState_PersonalCampaignSetup_size_is_0x180[sizeof(tState_PersonalCampaignSetup) == 0x180 ? 1 : -1];

}

#endif	// tState_PersonalCampaignSetup_h
