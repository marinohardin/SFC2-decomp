#include <sstream>

#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/tState_ContCampaign.h"
#include "unsorted/C_0060e11e.h"
#include "unsorted/c_0043127f_node.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_00427145_Owner.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_004309ad_Object.h"
#include "unsorted/fn_00432f3b_owner.h"
#include "unsorted/fn_00462b0d_elem.h"
#include "unsorted/fn_0052cd0f_owner.h"
#include "unsorted/fn_00538c23_value.h"
#include "unsorted/fn_005f745f_object.h"
#include "unsorted/fn_005ee1f6_owner.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/fn_0060a597_owner.h"
#include "unsorted/fn_00714170_owner.h"
#include "unsorted/tApplication.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tMetaClientMissionPanelCreator.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tPanelMgr.h"
#include "unsorted/tPlayingTeamInfo.h"
#include "unsorted/tWinClockGlobal.h"
#include "unsorted/s_00844ed0_entry.h"

tMatchedMission *fn_005edc3b();
fn_005f745f_object *fn_005f72ab();
bool fn_0046a62d(char *name);
char fn_0046a713();
void fn_0052ea02();
void fn_004d3306( long arg1 );
bool fn_004d315e( long arg1, long arg2, long arg3, long arg4 );
bool fn_004d31b2( long arg1, long arg2 );
void fn_004d32ef( long arg1, long arg2, long arg3 );
int fn_0046abb9();
int fn_0046abc5();
void fn_004311f6();
// HYPOTHESIS: 0x0047a6de passes the mission's name and builds a string from the result, which it then
// passes to 0x0060ddd3 for the index of the session's script.
const char *fn_0060e219( const tString &name );
short fn_0060ddd3( char *name );

// HYPOTHESIS: a step number; vfunction3 acts on 1 and 3 and reads no messages while it is set.
extern int g_00913234;
extern char *g_00849b0c;	// "SelectGame"

// HYPOTHESIS: the global state object of tState_RunCampaign, by analogy with the other
// tState getters; its one-line definition is not written yet.
extern tState_RunCampaign g_00911fc8;

// FUNCTION: STARFLEETOP 0x00479ae3
tState_RunCampaign::tState_RunCampaign()
	: field_1128( false ), field_11f4( 0 ), field_11fc( false ), field_11fd( false ),
	field_11fe( false ), field_1218( 0.0 ), field_1220( 0.0 )
{
}

// MATCH-ONLY: the compiler emits the implicit destructor only in a unit that uses it.
void fn_emit_00479bbe( tState_RunCampaign *state )
{
	state->tState_RunCampaign::~tState_RunCampaign();
}

// FUNCTION: STARFLEETOP 0x00479bbe ??1tState_RunCampaign@@UAE@XZ

// HYPOTHESIS: the atexit registration of the global state object; the destructor wrapper at 0x00479c50
// is not defined in a unit yet.
void fn_00479c50();

// FUNCTION: STARFLEETOP 0x00479c44
void fn_00479c44()
{
	atexit(fn_00479c50);
}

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

void fn_0060de93( char *aRecord );
void *fn_0060df6e();
C_0060e11e *fn_0060e11e();
int fn_0060e124();
char *fn_006003c2();
char *fn_006003ce();

// HYPOTHESIS: a table whose address is passed to 0x004d31ed; its type is not known.
extern char g_00849ad0[];
// HYPOTHESIS: a flag, set once the state has been entered.
extern bool g_00849b08;

// MATCH-ONLY: 0x00427145 returns a copy of the mission by value. Its claimed declaration spells the
// hidden result pointer out as a parameter, so the call goes through the by-value type.
typedef tMatchedMission (fn_00427145_Owner::*fn_00427145_byValue)();
#define fn_missionCopy() \
	((reinterpret_cast<fn_00427145_Owner *>( fn_005edc3b() )->*reinterpret_cast<fn_00427145_byValue>( &fn_00427145_Owner::fn_00427145 ))())

// MATCH-ONLY: 0x006003c2 and 0x006003ce are claimed as plain functions; the original loads the value
// 0x0060a597 returns into ecx for each. What each returns is a std::string.
typedef std::string *(__fastcall *fn_0047a00b_name)( int );

// HYPOTHESIS: the state's entry: loads the mission's script, shows the briefing and the mission's map.
// FUNCTION: STARFLEETOP 0x0047a00b
bool tState_RunCampaign::vfunction2()
{
	field_11fe = false;
	fn_0047a4c3();

	std::string mission( fn_missionCopy().field_1c );
	tString name( mission.c_str() );
	fn_0060de93( (char *)&tString( fn_0060e219( name ) ) );
	fn_0060df6e();
	field_1184 = reinterpret_cast<fn_005ee1f6_owner *>( fn_005edc3b() )->fn_005ee289();

	int mode = gObject_0090b730.fn_0060ca4f();
	tString *briefingText = (tString *)((fn_0052cd0f_owner *)&gObject_0096ed60)->fn_0052cd0f( 0 );
	std::string text( briefingText->mCharStr( 0 ) );
	fn_00479ef6( text );
	if (mode == 4)
	{
		m_1110 = (int)reinterpret_cast<fn_0047a00b_name>( fn_006003c2 )( ((fn_0060a597_owner *)fn_00607d61())->dc_GetBriefing() )->c_str();
	}
	else if (mode == 5)
	{
		field_11f8 = tWinClockGlobal::Instance()->GetCurrentSystemTime();
		// The original tests the flag and sets the same value either way.
		if (reinterpret_cast<fn_005ee1f6_owner *>( fn_005edc3b() )->fn_005ee872())
			field_1200 = 120;
		else
			field_1200 = 120;
		m_1110 = (int)reinterpret_cast<fn_0047a00b_name>( fn_006003ce )( ((fn_0060a597_owner *)fn_00607d61())->dc_GetBriefing() )->c_str();
		std::stringstream stream;
		stream << std::endl;
		stream << "Waiting for other teams...";
		fn_00479f71( &stream );
	}

	fn_004d31b2( (long)"MapIcons", 0 );
	fn_004d3340( "MapIcons" );
	if (field_1128)
	{
		fn_004d31ed( (const char *)m_1110, 1, g_00849ad0, 640, 480 );
		fn_004d315e( (long)"ControlMap", 0, field_1190.x, field_1190.y );
		fn_004d315e( (long)"ControlMap2", 0, field_1190.x, field_1190.y );
		field_112c.fn_0046b776();
		field_1128 = false;
	}
	else
	{
		field_119c = false;
		fn_00479c66();
		fn_004d31ed( (const char *)m_1110, 1, g_00849ad0, 640, 480 );
		// The store is in both branches: written once before the test, it compiles ahead of the compare.
		if (g_00849b08)
		{
			field_11a0 = field_1184;
			gObject_0092deb4->vfunction109();
		}
		else
		{
			field_11a0 = field_1184;
			g_00849b08 = true;
		}
		fn_004d34c5( 0x10003, true );
		g_00913234 = 1;

		C_0060e11e *script = fn_0060e11e();
		if (script)
		{
			tRect area;
			fn_004d32ef( (long)"cMapArea", (long)&area, m_1110 );
			area.mOffset( field_1188, field_118c );
			tPoint center;
			center.x = (area.left + area.right) / 2;
			center.y = (area.top + area.bottom) / 2;
			std::vector<fn_00462b0d_elem> &maps = *(std::vector<fn_00462b0d_elem> *)script->m_8c;
			if (maps.size() <= field_11a0)
			{
				field_1184 = 0;
				field_11a0 = 0;
			}
			field_112c.fn_0046b6df( &area, (int)&center, (int)&maps[field_11a0] );
			field_112c.fn_0046b800( 1 );
		}
	}

	tString briefing( text.c_str() );
	fn_004d3179( "BriefingText", briefing );
	tString title( gObject_0096ed60.fn_0052cd2f() );
	fn_004d3179( "MissionTitle", title );
	if (fn_0060e124() == 0 || fn_0060e124() == 1 || mode == 5)
		field_11f4 = tWinClockGlobal::Instance()->GetCurrentSystemTime();
	return true;
}

// FUNCTION: STARFLEETOP 0x0047a4c3
void tState_RunCampaign::fn_0047a4c3()
{
	if (gObject_0090b730.fn_0060ca4f() == 5)
	{
		if (reinterpret_cast<fn_005ee1f6_owner *>( fn_005edc3b() )->fn_005ee872())
			fn_0047a506();
		else
			fn_0047a4f5();
	}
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

// MATCH-ONLY: 0x004311f6 is claimed as a plain function and 0x004319c0 is declared void; the original
// loads the network control into ecx for the first and tests the flag the second returns.
typedef void (tNetControl::*fn_0047a6de_method)();
typedef bool (tNetControl::*fn_0047a6de_flag)();
inline fn_0047a6de_method fn_0047a6de_net( void (*function)() )
{
	union
	{
		void (*function)();
		fn_0047a6de_method member;
	} cast;
	cast.function = function;
	return cast.member;
}

// FUNCTION: STARFLEETOP 0x0047a6de
void tState_RunCampaign::fn_0047a6de()
{
	if (!field_11fd)
		return;
	if (!(tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() > field_1220))
		return;

	tString mission( fn_missionCopy().field_1c );
	tString script( fn_0060e219( mission ) );
	gNetControl.fn_00431821();
	gNetControl.fn_00431917();
	if (gNetControl.fn_004317bd() & 1)
	{
		gNetControl.fn_0043257a();
		gNetControl.fn_004325a9( 2 );
		if (gNetControl.fn_004317bd() & 2)
		{
			gNetControl.fn_0043290e( tString( "" ) );
			((fn_00432f3b_owner &) gNetControl).fn_00432f3b( fn_missionCopy().field_10c.c_str(), fn_missionCopy().field_11c.c_str() );
			if ((gNetControl.*reinterpret_cast<fn_0047a6de_flag>( &tNetControl::fn_004319c0 ))())
			{
				((tEntityMgr &) gObject_008e1060).mSetPlayerNumber( gNetControl.fn_00431c79() );
				gObject_008e1060.fField00[0x14] = 1;
				fn_004309ad_Object settings;
				settings.m_2 = (char)fn_missionCopy().field_2c;
				settings.m_3 = (char)((int)fn_missionCopy().field_12c + 0.5f);
				settings.m_4 = 0;
				settings.m_6 = 0;
				settings.m_0 = fn_0060ddd3( script.mCharStr( 0 ) );
				settings.m_8 = gObject_0090b730.fn_0060ca7d();
				gNetControl.fn_00434042();
				gNetControl.fn_00433c7e( (int)&settings, 6 );
				gNetControl.fn_00432cea();
				(gNetControl.*fn_0047a6de_net( fn_004311f6 ))();
				field_11fd = false;
				return;
			}
		}
	}
	field_1220 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() + 10.0;
}

// HYPOTHESIS: an inline search of the player list for a team's number; the original's code has the
// search in place, and its two ways out go straight to the caller's two branches.
inline bool fn_0047a961_joined( c_0043127f_node *player, int id )
{
	for (; player; player = player->next)
	{
		if (player->field_70 == id)
			return true;
	}
	return false;
}

// HYPOTHESIS: 0x005ee30a returns the mission's list of teams (+0x9c of the tMatchedMission at +0x18).
// A team whose player has not joined gets the state 2.
// FUNCTION: STARFLEETOP 0x0047a961
void tState_RunCampaign::fn_0047a961()
{
	if (reinterpret_cast<fn_005ee1f6_owner *>( fn_005edc3b() )->fn_005ee872())
	{
		bool start = false;
		if (!fn_0047b167() && fn_0047b0db())
		{
			std::vector< tPlayingTeamInfo > *teams =
				(std::vector< tPlayingTeamInfo > *)reinterpret_cast<fn_005ee1f6_owner *>( fn_005edc3b() )->fn_005ee30a();
			c_0043127f_node *players = gNetControl.fn_00431551();
			for (std::vector< tPlayingTeamInfo >::iterator team = teams->begin(); team != teams->end(); ++team)
			{
				if (team->field_0x54)
					start = true;
				else if (fn_0047a961_joined( players, team->field_0x28 ))
					start = true;
				else
					team->field_0x50 = 2;
			}
		}
		else if (fn_0047b167())
			start = true;

		if (start && fn_0047b144())
		{
			field_11fe = true;
			tThreadPool::Instance()->SetMemoryChecking( false );
			nLog::info << "Start Meta message caching" << nLog::report;
			((fn_00714170_owner *)nSwitch::tSwitch::fn_00713b20())->fn_00714170();
			fn_0047b260();
			fn_0047b1ec();
		}
	}
	else if (fn_0047b0db())
	{
		tThreadPool::Instance()->SetMemoryChecking( false );
		reinterpret_cast<tMetaClientMissionPanel *>( ((tPanelMgr *)fn_00607d61())->dc_GetMissionPanel() )->fn_005ed715( (*gObject_0092deb4->fn_004d16b2()).FUN_0042a9ba() );
		fn_0046a713();
	}
}

// HYPOTHESIS: the object 0x005edc3b returns is the one 0x005ee289 is called on; how the two
// classes relate is not known.
// FUNCTION: STARFLEETOP 0x0047aaf4
bool tState_RunCampaign::vfunction4()
{
	if (!field_11fe)
	{
		// MATCH-ONLY: 0x005f7635 is claimed with an int parameter; the original builds the
		// one-word value in the argument's place.
		typedef void (fn_005f745f_object::*tPut)( fn_00538c23_value );
		( fn_005f72ab()->*(tPut)&fn_005f745f_object::FUN_005f7635 )( 0 );
	}

	if (field_1128)
	{
		field_112c.fn_0046b742();
		fn_004d32c4( (const char *)m_1110 );
	}
	else
	{
		field_112c.fn_0046b731();
		// MATCH-ONLY: the original passes this in ecx to 0x00479d45, which does not read it and
		// is claimed as a free function.
		reinterpret_cast<void (__fastcall *)( void * )>( fn_00479d45 )( this );
		fn_004d32c4( (const char *)m_1110 );
		gObject_0092deb4->vfunction107();
	}
	field_11fe = false;
	return true;
}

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
