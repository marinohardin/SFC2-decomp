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
#include "unsorted/tVisObject.h"

// Only the slot and members needed here are declared; the rest are not placed yet. The constructor
// is at 0x00479ae3; the global g_00911fc8 (fn_00479AD9.cpp) registers the destructor for exit.
// The original declares no destructor: the implicit one (0x00479bbe) stores no vtable, destroys
// four members and calls tCampaignState's.
class tState_RunCampaign : public tCampaignState
{
public:
	tState_RunCampaign();
	// 0x0047a00b, slot 1: the state's entry.
	virtual bool vfunction2();
	// 0x0047ab69, slot 2: the state's update.
	virtual void vfunction3();
	// 0x0047aaf4, slot 3: the state's exit.
	virtual bool vfunction4();
	virtual void vfunction6( int param_1 );
	virtual char *vfunction13();
	// HYPOTHESIS: a member of this class by its place in the unit; the symbol table gives none.
	void fn_0047a4f5();
	// HYPOTHESIS: a member too, by the member calls it makes on its own `this`.
	void fn_0047a4c3();
	// HYPOTHESIS: members of this class too, by their place and the member they follow.
	void fn_0047a506();
	void fn_00479ef6( const std::string &aText );
	void fn_0047a6de();
	// HYPOTHESIS: members of this class too; vfunction3 calls each on its own `this`.
	void fn_00479da0();
	// HYPOTHESIS: and this one, by the members it sets.
	void fn_00479c66();
	void fn_0047a512();
	void fn_0047a961();
	void fn_0047b1ec();
	// HYPOTHESIS: 0x0047ad51 passes its own `this` and a stream of text to 0x00479f71, which lies in
	// this class's unit. The symbol table calls 0x0047ad51 tNetMsg_kSetPlayerTeam::~tNetMsg_kSetPlayerTeam,
	// from the message's vtable.
	void fn_00479f71( std::stringstream *aText );
	void fn_0047ad51();
	// HYPOTHESIS: 0x0047a961 calls each on its own `this`; the first three return a flag (tested in
	// al). The symbol table calls 0x0047b260 tNetMsg_kSetGameSpeed::~tNetMsg_kSetGameSpeed, from the
	// message's vtable.
	bool fn_0047b0db();
	bool fn_0047b144();
	bool fn_0047b167();
	void fn_0047aff7( int aSeconds );	// HYPOTHESIS: the argument is the countdown at +0x1200.
	void fn_0047b07e();
	void fn_0047b260();

	// HYPOTHESIS: a flag; vfunction6 calls the object's method only while it is clear.
	bool field_1128;
	char m_1129[0x112c - 0x1129];
	// The class other states hold and call 0x0046b995 on from the same slot.
	fn_0046b6ac_Object field_112c;
	// HYPOTHESIS: set from the mission's byte at +0x44 and raised by the messages 0x204 to 0x206.
	int field_1184;
	// HYPOTHESIS: the offset that centres the 640 by 480 screen in the window; 0x00479c66 sets it.
	int field_1188;
	int field_118c;
	// HYPOTHESIS: the position 0x00479da0 gives the two map controls.
	tPoint field_1190;
	// HYPOTHESIS: a flag; vfunction3 sets it when the global at 0x00913234 is 1.
	bool field_1194;
	char m_1195[0x1198 - 0x1195];
	// HYPOTHESIS: the number slot 105 of the object at 0x0092deb4 returned; 0x0047b31b keeps it.
	int field_1198;
	// HYPOTHESIS: set while the "A3_CampaignQuit" dialog is shown.
	bool field_119c;
	char m_119d[0x11a0 - 0x119d];
	// HYPOTHESIS: the index of the map shown, in the script's vector at +0x8c.
	int32u field_11a0;
	tValueI<tString> field_11a4;
	std::string field_11e4;
	// HYPOTHESIS: two times in milliseconds: the countdown's start and its last step.
	int32u field_11f4;
	int32u field_11f8;
	bool field_11fc;
	bool field_11fd;
	bool field_11fe;
	char m_11ff[0x1200 - 0x11ff];
	int field_1200;	// HYPOTHESIS: the seconds left on the countdown.
	std::string field_1204;
	// HYPOTHESIS: the time, in seconds, after which 0x0047a512 looks at the network again.
	double field_1218;
	// HYPOTHESIS: the same for 0x0047a6de.
	double field_1220;
};

// The constructor (0x0047b2e1) calls tState_RunCampaign's and stores its own vtable.
// HYPOTHESIS: the original declares no destructor here either; the symbol table gives this class
// 0x00479bbe, which destroys tState_RunCampaign's members and lies next to its deleting destructor.
class tState_ContCampaign : public tState_RunCampaign
{
public:
	tState_ContCampaign();
	virtual bool vfunction2();
	virtual void vfunction3();
	virtual bool vfunction4();
	virtual char *vfunction13();
};

#endif	// tState_ContCampaign_h
