//	tState_SingleCampaignScreen.h: tState_Namespace_SingleCampaignScreen::tState_SingleCampaignScreen,
//	shared by its own unit and the unit that defines its global (0x00913318).

#if !defined( tState_SingleCampaignScreen_h )
#define tState_SingleCampaignScreen_h

#include <string>
#include <vector>
#include "Tiger/tstring.h"
#include "Common/Callback.h"
#include "Common/Thread/Thread.h"
#include "unsorted/fn_00424ea9_map.h"
#include "unsorted/fn_004d2636_object.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tGameState.h"
#include "unsorted/tServerManager.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tValueI.h"

class c_00468677_source;

// MATCH-ONLY: defined in unsorted/fn_0047D000.cpp (0x0047dd68); declared here, before its first
// use, so that the state's destructor calls it.
template<> std::vector<tCampaignInfo>::~vector();

namespace tState_Namespace_SingleCampaignScreen
{

// HYPOTHESIS: derived from tGameState like the other states. Only the slots needed here are
// declared; the members are placed by the destructor and 0x0047c3ef. The constructor is
// 0x0047c1d5 (the symbol table gives that address another, folded name) and the destructor
// 0x0047c336.
class tState_SingleCampaignScreen : public tGameState
{
public:
	tState_SingleCampaignScreen();
	virtual ~tState_SingleCampaignScreen();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual char *vfunction13();
	// HYPOTHESIS: members of this state, which vfunction4 calls on itself; the second writes a
	// screen name into the buffer.
	void fn_0047cd54();
	void fn_0047d3cd( char *name );

	// HYPOTHESIS: a member of this state, whose code it follows; the symbol table names it after
	// the tValueI<tString> constructor it expands.
	void fn_0047cc08();
	// HYPOTHESIS: members of this state, which 0x0047c3ef calls on itself.
	void fn_0047cf6d();
	void fn_0047d17f();
	// HYPOTHESIS: a member of this state: it steps the number at +0xd20 and sets +0xe18.
	void fn_0047d23d( unsigned int step );
	// HYPOTHESIS: the member the constructor binds to the callback at +0x10.
	void fn_0047d2ec( tServerManager::tServerInitInfo info );
	// HYPOTHESIS: a member of this state: it sets +0xe17, +0xd20 and +0xe18 and calls slot 12.
	void fn_0047d477();
	// HYPOTHESIS: a member of this state: it calls the one above and starts the selected campaign.
	void fn_0047d5a6();

	bool field_00c;
	bool field_00d;
	// HYPOTHESIS: the callback whose tMemberCallback on this state is destroyed by 0x0047e13c; the
	// destructor deletes it through its first virtual slot.
	tCallback<tServerManager::tServerInitInfo> *field_010;
	tThread field_014;
	// HYPOTHESIS: the number of the loading picture, 1 to 4; 0x0047d23d compares it unsigned.
	unsigned int field_d20;
	// HYPOTHESIS: bound to "RaceLogo", as in tState_PersonalCampaignSetup.
	tValue<long> field_d24;
	int field_d40;
	// The value bound to the control "CharacterName".
	tValueI<tString> field_d44;
	c_00468677_source *field_d84;
	std::vector<tCampaignInfo> field_d88;
	// HYPOTHESIS: the index of the selected campaign, which 0x0047d5a6 takes from the list.
	int field_d98;
	fn_00424ea9_map field_d9c;
	fn_004d2636_object field_db0;
	bool field_e14;
	bool field_e15;
	bool field_e16;
	bool field_e17;
	int field_e18;
	bool field_e1c;
	bool field_e1d;
	int field_e20;	// HYPOTHESIS: 0x0047d5a6 sets it to 600.
	bool field_e24;
	bool field_e25;
	bool field_e26;
	float field_e28;
	int field_e2c;
};

}

#endif // tState_SingleCampaignScreen_h
