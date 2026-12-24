#include <sstream>

#include "unsorted/tState_ContCampaign.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_00427145_Owner.h"
#include "unsorted/fn_00432f3b_owner.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/tApplication.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tWinClockGlobal.h"
#include "unsorted/s_00844ed0_entry.h"

tMatchedMission *fn_005edc3b();
bool fn_0046a62d(char *name);
char fn_0046a713();
void fn_0052ea02();
void fn_004d3306( long arg1 );
long fn_004d315e( long arg1, long arg2, long arg3, long arg4 );
bool fn_004d31b2( long arg1, long arg2 );
void fn_004d32ef( long arg1, long arg2, long arg3 );
int fn_0046abb9();
int fn_0046abc5();

// HYPOTHESIS: a step number; vfunction3 acts on 1 and 3 and reads no messages while it is set.
extern int g_00913234;
extern char *g_00849b0c;	// "SelectGame"

// HYPOTHESIS: the global state object of tState_RunCampaign, by analogy with the other
// tState getters; its one-line definition is not written yet.
extern tState_RunCampaign g_00911fc8;

// MATCH-ONLY: the compiler emits the implicit destructor only in a unit that uses it.
void fn_emit_00479bbe( tState_RunCampaign *state )
{
	state->tState_RunCampaign::~tState_RunCampaign();
}

// FUNCTION: STARFLEETOP 0x00479bbe ??1tState_RunCampaign@@UAE@XZ

// HYPOTHESIS: __stdcall and the void* return follow the other state getters (0x00473c34).
// FUNCTION: STARFLEETOP 0x00479c5a
void* __stdcall fn_00479c5a()
{
	return &g_00911fc8;
}

// FUNCTION: STARFLEETOP 0x00479c60
char *tState_RunCampaign::vfunction13()
{
	return "RunCampaign";
}

// HYPOTHESIS: the names of the state's controls, and of the value objects bound to them. The first
// loop's bound reaches into the second table.
extern s_00844ed0_entry g_00849a54[ 11 ];
extern const char *g_00849aa8[ 10 ];
// The first table from its start; the declaration above begins at its second field.
extern s_00844ed0_entry g_00849a50[ 11 ];

// HYPOTHESIS: a member of this class, by the members it uses; the counterpart of 0x00479d45.
// FUNCTION: STARFLEETOP 0x00479c66
void tState_RunCampaign::fn_00479c66()
{
	int i;
	for ( i = 0; i < 11; i++ )
		fn_004d35e3( g_00849a50[ i ].name, g_00849a50[ i ].group, 0 );
	for ( i = 0; i < 10; i++ )
		fn_004d35ac( new tValueI<tString>, g_00849aa8[ i ] );
	fn_004d35ac( &field_11a4, "BriefingTextScene" );
	fn_004d31b2( (long)"MapIcons", 0 );
	fn_004d3340( "MapIcons" );
	field_1188 = (fn_0046abb9() - 640) / 2;
	field_118c = (fn_0046abc5() - 480) / 2;
}

// FUNCTION: STARFLEETOP 0x00479d45
void fn_00479d45()
{
	int i;
	for ( i = 0; i < 11; i++ )
		fn_004d35fa( g_00849a54[ i ].name );
	for ( i = 0; i < 10; i++ )
		delete fn_004d35bf( g_00849aa8[ i ], false );
	fn_004d35bf( "BriefingTextScene", false );
	fn_004d3306( (long)"MapIcons" );
}

// FUNCTION: STARFLEETOP 0x00479da0
void tState_RunCampaign::fn_00479da0()
{
	tRect area;
	fn_004d32ef( (long)"cMapArea", (long)&area, m_1110 );
	area.mOffset( field_1188, field_118c );
	gObject_0092deb4->vfunction87();

	field_1190.x = area.mWidth() / 2 + 5;
	field_1190.y = area.mHeight() / 2 + 55;
	if (field_1190.x + 630 < area.mWidth())
		field_1190.x = area.mWidth() - 630;
	if (field_1190.y + 324 < area.mHeight())
		field_1190.y = area.mHeight() - 324;
	if (field_1190.x > 0)
		field_1190.x = 0;
	if (field_1190.y > 0)
		field_1190.y = 0;

	fn_004d315e( (long)"ControlMap", 0, field_1190.x, field_1190.y );
	fn_004d315e( (long)"ControlMap2", 0, field_1190.x, field_1190.y );
}

// HYPOTHESIS: a member of this class, by the members it uses; adds text to the briefing shown.
// FUNCTION: STARFLEETOP 0x00479ef6
void tState_RunCampaign::fn_00479ef6( const std::string &aText )
{
	field_11e4 += aText;
	tString text( field_11e4.c_str() );
	field_11a4 = text;
}

// FUNCTION: STARFLEETOP 0x00479f71
void tState_RunCampaign::fn_00479f71( std::stringstream *aText )
{
	field_11e4 += aText->str();
	tString text( field_11e4.c_str() );
	field_11a4 = text;
}

// FUNCTION: STARFLEETOP 0x0047a4f5
void tState_RunCampaign::fn_0047a4f5()
{
	field_11fc = true;
	gNetControl.fn_00431917();
}

// FUNCTION: STARFLEETOP 0x0047a506
void tState_RunCampaign::fn_0047a506()
{
	field_11fd = true;
	fn_0047a6de();
}

// MATCH-ONLY: 0x00427145 returns a copy of the mission by value. Its claimed declaration spells the
// hidden result pointer out as a parameter, so the call goes through the by-value type.
typedef tMatchedMission (fn_00427145_Owner::*fn_00427145_byValue)();
#define fn_missionCopy() \
	((reinterpret_cast<fn_00427145_Owner *>( fn_005edc3b() )->*reinterpret_cast<fn_00427145_byValue>( &fn_00427145_Owner::fn_00427145 ))())

// FUNCTION: STARFLEETOP 0x0047a512
void tState_RunCampaign::fn_0047a512()
{
	if (!field_11fc)
		return;
	if (!(tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() > field_1218))
		return;

	int flags = gNetControl.fn_004317bd();
	if ((flags & 1) && !(flags & 2))
	{
		gNetControl.fn_0043257a();
		gNetControl.fn_004325a9( 2 );
		flags = gNetControl.fn_004317bd();
	}
	if (!(flags & 2))
	{
		field_1218 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() + 5.0;
		return;
	}

	gNetControl.fn_0043290e( tString( fn_missionCopy().field_fc ) );
	bool ready = true;
	int result = gNetControl.fn_00432cce( &ready, 0 );
	if (!ready)
	{
		gNetControl.fn_00433c46();
		field_1218 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() + 5.0;
		return;
	}
	if (!result)
	{
		field_1218 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() + 5.0;
		return;
	}

	((fn_00432f3b_owner &) gNetControl).fn_00432f3b( fn_missionCopy().field_10c.c_str(), fn_missionCopy().field_11c.c_str() );
	int status = gNetControl.fn_00431c7f();
	if (status == 1)
	{
		gNetControl.fn_00433c46();
		gNetControl.fn_00431bf8();
		field_1218 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() + 5.0;
		return;
	}
	if (status == 2)
	{
		gNetControl.fn_00433c46();
		gNetControl.fn_00431bf8();
		field_1218 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() + 5.0;
		return;
	}
	((tEntityMgr &) gObject_008e1060).mSetPlayerNumber( gNetControl.fn_00431c79() );
	gObject_008e1060.fField00[0x14] = 0;
	field_11fc = false;
	field_1218 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() + 5.0;
}

// HYPOTHESIS: the object 0x005edc3b returns is the one 0x005ee289 is called on; how the two
// classes relate is not known.
// FUNCTION: STARFLEETOP 0x0047ab69
void tState_RunCampaign::vfunction3()
{
	c_0046aa10_message msg;

	fn_0047a6de();
	fn_0047a512();
	if (g_00913234 != 0)
	{
		if (g_00913234 == 3)
		{
			fn_00479da0();
			fn_004d34c5(0x10003, false);
			g_00913234 = 0;
		}
		if (g_00913234 == 1)
		{
			fn_0052ea02();
			field_1184 = reinterpret_cast<fn_005ee1f6_owner *>(fn_005edc3b())->fn_005ee289();
			field_1194 = true;
			g_00913234 = 3;
		}
		return;
	}

	while (fn_0046aa10(&msg))
	{
		if (field_119c)
		{
			switch (msg.id)
			{
			case 0x10006:
				fn_004d32c4("A3_CampaignQuit");
				field_119c = false;
				break;
			case 0x10007:
			case 0x10008:
				fn_004d32c4("A3_CampaignQuit");
				field_119c = false;
				fn_0046a62d(g_00849b0c);
				return;
			case 0x10009:
				field_119c = false;
				fn_004d32c4("A3_CampaignQuit");
				fn_0046a62d("Upsell");
				return;
			}
		}
		else
		{
			switch (msg.id)
			{
			case 0x102:
				if (vfunction13() != "RunCampaign")
					return;
				if (g_p008cc580->vfunction5("Debug", "DebugKeys", 0))
					return;
				fn_004d31ed("A3_CampaignQuit", 0, 0, 640, 480);
				field_119c = true;
				break;
			case 0x204:
			case 0x205:
			case 0x206:
				field_1184++;
				fn_0046a62d("RunCampaign");
				return;
			case 0x10003:
				if (field_1194)
					fn_0047b1ec();
				else
					fn_0046a713();
				return;
			}
		}
	}

	fn_0047ad51();
	if (gObject_0090b730.fn_0060ca4f() == 5 && !field_11fe)
		fn_0047a961();
}

// FUNCTION: STARFLEETOP 0x0047b249
void tState_RunCampaign::vfunction6( int param_1 )
{
	if (!field_1128)
		field_112c.fn_0046b995();
}
