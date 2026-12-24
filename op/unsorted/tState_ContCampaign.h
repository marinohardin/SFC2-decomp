//	tState_ContCampaign.h: tState_RunCampaign and tState_ContCampaign.
// Evidence:  class (RTTI; original file unknown)

#ifndef tState_ContCampaign_h
#define tState_ContCampaign_h 1

#include <iosfwd>

#include "unsorted/tGameState.h"
#include "unsorted/tState_Skirmish.h"	// fn_0046b650_Object

// HYPOTHESIS: derived from tGameState like the other states. Only the slot and members needed here
// are declared; the rest are not placed yet. The constructor is at 0x00479ae3; the global
// g_00911fc8 (fn_00479AD9.cpp) registers the destructor for exit.
class tState_RunCampaign : public tGameState
{
public:
	tState_RunCampaign();
	virtual ~tState_RunCampaign();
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

	char m_0c[0x1110 - 0xc];
	const char *field_1110;	// HYPOTHESIS: the name of the screen shown ("DebriefingSP")
	char m_1114[0x1128 - 0x1114];
	// HYPOTHESIS: a flag; vfunction6 calls the object's method only while it is clear.
	bool field_1128;
	char m_1129[0x112c - 0x1129];
	// The class other states hold and call 0x0046b995 on from the same slot (0x4c bytes).
	fn_0046b650_Object field_112c;
	char m_1178[0x11fc - 0x1178];
	bool field_11fc;
	bool field_11fd;
	bool field_11fe;
};

// The constructor (0x0047b2e1) calls tState_RunCampaign's and stores its own vtable; the
// destructor is at 0x00479bbe.
class tState_ContCampaign : public tState_RunCampaign
{
public:
	tState_ContCampaign();
	virtual ~tState_ContCampaign();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual char *vfunction13();
};

#endif	// tState_ContCampaign_h
