//	tState_ContCampaign.h: tState_RunCampaign and tState_ContCampaign.
// Evidence:  class (RTTI; original file unknown)

#ifndef tState_ContCampaign_h
#define tState_ContCampaign_h 1

#include <iosfwd>
#include <string>

#include "Tiger/tstring.h"
#include "unsorted/fn_0046b6ac_Object.h"
#include "unsorted/tCampaignState.h"
#include "unsorted/tValueI.h"

// Only the slot and members needed here are declared; the rest are not placed yet. The constructor
// is at 0x00479ae3; the global g_00911fc8 (fn_00479AD9.cpp) registers the destructor for exit.
// The original declares no destructor: the implicit one (0x00479bbe) stores no vtable, destroys
// four members and calls tCampaignState's.
class tState_RunCampaign : public tCampaignState
{
public:
	tState_RunCampaign();
	virtual void vfunction6( int param_1 );
	virtual char *vfunction13();
	// HYPOTHESIS: a member of this class by its place in the unit; the symbol table gives none.
	void fn_0047a4f5();
	// HYPOTHESIS: members of this class too, by their place and the member they follow.
	void fn_0047a506();
	void fn_0047a6de();
	// HYPOTHESIS: 0x0047ad51 passes its own `this` and a stream of text to 0x00479f71, which lies in
	// this class's unit. The symbol table calls 0x0047ad51 tNetMsg_kSetPlayerTeam::~tNetMsg_kSetPlayerTeam,
	// from the message's vtable.
	void fn_00479f71( std::stringstream *aText );
	void fn_0047ad51();

	// HYPOTHESIS: a flag; vfunction6 calls the object's method only while it is clear.
	bool field_1128;
	char m_1129[0x112c - 0x1129];
	// The class other states hold and call 0x0046b995 on from the same slot.
	fn_0046b6ac_Object field_112c;
	char m_1184[0x11a4 - 0x1184];
	tValueI<tString> field_11a4;
	std::string field_11e4;
	char m_11f4[0x11fc - 0x11f4];
	bool field_11fc;
	bool field_11fd;
	char m_11fe[0x1204 - 0x11fe];
	std::string field_1204;
};

// The constructor (0x0047b2e1) calls tState_RunCampaign's and stores its own vtable.
// HYPOTHESIS: the original declares no destructor here either; the symbol table gives this class
// 0x00479bbe, which destroys tState_RunCampaign's members and lies next to its deleting destructor.
class tState_ContCampaign : public tState_RunCampaign
{
public:
	tState_ContCampaign();
	virtual char *vfunction13();
};

#endif	// tState_ContCampaign_h
