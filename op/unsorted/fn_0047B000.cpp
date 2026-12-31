// Unit:      unsorted/fn_0047B000.cpp
// Functions: 0x0047b07e to 0x0047b2dc, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kSetGameSpeed.h"
#include "unsorted/tState_ContCampaign.h"
#include "unsorted/fn_00427145_Owner.h"
#include "unsorted/fn_00534f60_owner.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tSetupScript.h"
#include "unsorted/tWinClockGlobal.h"

tMatchedMission *fn_005edc3b();
void fn_004d353e( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x0047b07e
void tState_RunCampaign::fn_0047b07e()
{
	// MATCH-ONLY: the claim at 0x004d353e is declared void; its result is reached through a cast.
	tVisObject *timer = ( (tVisObject* (*)( long, long )) fn_004d353e )( (long) "BriefingMultiMeta", (long) "CountdownTimer" );
	if ( timer )
		timer->vfunction24( tString( field_1204 ) );
}

// FUNCTION: STARFLEETOP 0x0047b0db
bool tState_RunCampaign::fn_0047b0db()
{
	int32u now = tWinClockGlobal::Instance()->GetCurrentSystemTime();
	int elapsed = now - field_11f4;
	if ( (int)( now - field_11f8 ) > 1000 )
	{
		fn_0047aff7( --field_1200 );
		fn_0047b07e();
		field_11f8 = now;
	}
	reinterpret_cast<fn_005ee1f6_owner *>( fn_005edc3b() )->fn_005ee872();
	return elapsed > 120000;
}

// FUNCTION: STARFLEETOP 0x0047b144
bool tState_RunCampaign::fn_0047b144()
{
	return (int)( tWinClockGlobal::Instance()->GetCurrentSystemTime() - field_11f4 ) > 10000;
}

// MATCH-ONLY: 0x00427145 returns a copy of the mission by value. Its claimed declaration spells the
// hidden result pointer out as a parameter, so the call goes through the by-value type.
typedef tMatchedMission (fn_00427145_Owner::*fn_0047b1ec_byValue)();

int fn_0043244f();

// HYPOTHESIS: says whether everyone the mission waits for is connected and ready.
// MATCH-ONLY: the original calls 0x0043244f on gNetControl; the callee is claimed as a free function.
// FUNCTION: STARFLEETOP 0x0047b167
bool tState_RunCampaign::fn_0047b167()
{
	union { int (*plain)(); int (tNetControl::*member)(); } count;
	count.plain = fn_0043244f;
	gNetControl.fn_00432470();
	int connected = ( gNetControl.*count.member )();
	int expected = ( reinterpret_cast<fn_00427145_Owner *>( fn_005edc3b() )->*reinterpret_cast<fn_0047b1ec_byValue>( &fn_00427145_Owner::fn_00427145 ) )().field_130
		- (signed char)reinterpret_cast<fn_005ee1f6_owner *>( fn_005edc3b() )->fn_005eecb6();
	if ( connected == expected )
		return gNetControl.fn_0043301a();
	return false;
}

// FUNCTION: STARFLEETOP 0x0047b1ec
void tState_RunCampaign::fn_0047b1ec()
{
	( (tSetupScript &)g_00c2f468 ).fn_00534fc1(
		( reinterpret_cast<fn_00427145_Owner *>( fn_005edc3b() )->*reinterpret_cast<fn_0047b1ec_byValue>( &fn_00427145_Owner::fn_00427145 ) )().field_1c.c_str(),
		true, 0 );
}

// FUNCTION: STARFLEETOP 0x0047b260
void tState_RunCampaign::fn_0047b260()
{
	tNetMsg_kSetGameSpeed msg;
	msg.fSpeed = (long)( reinterpret_cast<fn_00427145_Owner *>( fn_005edc3b() )->*reinterpret_cast<fn_0047b1ec_byValue>( &fn_00427145_Owner::fn_00427145 ) )().field_12c;
	gNetControl.mQueueMsg( &msg, 0x1f, -1, 0.0 );
}

// HYPOTHESIS: the campaign state at 0x00910da0; its name is not known.
// FUNCTION: STARFLEETOP 0x0047b2d2
// FUNCTION: STARFLEETOP 0x0047b2c6
// FUNCTION: STARFLEETOP 0x0047b2bc
tState_ContCampaign g_00910da0;
