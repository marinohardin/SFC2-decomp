//	tState_ContCampaign.cpp: tState_ContCampaign.
// Evidence:  class (RTTI; original file unknown)
#include "unsorted/tState_ContCampaign.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/C_00c3a80c.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_00538c23_value.h"
#include "unsorted/fn_005ed4d1_owner.h"
#include "unsorted/fn_005f745f_object.h"
#include "unsorted/fn_0060a54d_class.h"
#include "unsorted/fn_0060a597_owner.h"
#include "unsorted/fn_00714180_owner.h"
#include "unsorted/fn_0084b47c_object.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"
#include "unsorted/tPanelMgr.h"

extern "C" __declspec( dllimport ) unsigned long __stdcall timeGetTime( void );
extern "C" __declspec( dllimport ) void __stdcall Sleep( unsigned long ms );

extern fn_0084b47c_object *g_0084b47c;
// The name of a state ("SelectGame").
extern char *g_00849b0c;
// HYPOTHESIS: the object 0x00529741 and 0x0052974e take; its class is not known.
extern char g_0096ecf8[];

// HYPOTHESIS: returns the kind of the game being played (2 to 5 and 8 are told apart).
int fn_0060e124();
char __fastcall fn_00529741( char *data );
char __fastcall fn_0052974e( char *data );
bool fn_00434584();
void fn_0060de93( char *record );
void *fn_0060df6e();
void fn_0060c3fa();
void fn_0060c41e();
bool fn_0046a62d( char *name );
char fn_0046a713();
void fn_0046a741();
void fn_0046aa58();
// HYPOTHESIS: returns the object 0x006071da is called on.
void *fn_00607150();
void __fastcall fn_006071da( void *object );
// HYPOTHESIS: returns the object whose queue at +0x2c 0x005f7635 fills.
fn_005f745f_object *fn_005f72ab();

// FUNCTION: STARFLEETOP 0x0047b2e1
tState_ContCampaign::tState_ContCampaign()
{
}

// HYPOTHESIS: the global at 0x00910da0 is the one tState_ContCampaign instance; __stdcall and the
// void* return follow the other state getters (0x00473c34, 0x00479c5a).
extern tState_ContCampaign g_00910da0;

// FUNCTION: STARFLEETOP 0x0047b2f3 ??_GtState_ContCampaign@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0047b30f
void* __stdcall fn_0047b30f()
{
	return &g_00910da0;
}

// FUNCTION: STARFLEETOP 0x0047b315
char *tState_ContCampaign::vfunction13()
{
	return "ContinueCampaign";
}

char *fn_006003c8();
char *fn_006003d4();

// MATCH-ONLY: both are claimed without a parameter; the original loads a number into ecx before
// each call and reads a string through the result, as 0x0047a00b does.
typedef std::string *( __fastcall *fn_0047b31b_name )( int );

// MATCH-ONLY: 0x004d34c5 is claimed with a bool; the original passes a whole register here, so the
// flag was an int to this caller.
typedef void ( *fn_0047b31b_enable )( int, int );

// HYPOTHESIS: the table handed to 0x004d31ed with the panel's name; its type is not known.
extern char g_00849ad0[];

// HYPOTHESIS: not exact by one instruction: for the last call of 0x0060ca56 the original still has
// the address of 0x0090b730 in ebx (mov ecx, ebx), and this build loads it again. With enable set
// just before or after the first call of 0x004d34c5 the size (578) and everything from the call of
// 0x0060e124 on are right, but a shared 0 then takes edi from the switch down to the loop. With
// enable where it is and the last result of 0x0060ca56 in a local first, ebx keeps the address and
// all else agrees, but enable moves from edi to the stack.
// FUNCTION: STARFLEETOP 0x0047b31b
bool tState_ContCampaign::vfunction2()
{
	int result = gObject_0096ed60.fn_0052ce40();
	g_0084b47c->vfunction20( 0.0, 1 );
	unsigned long start = timeGetTime();
	while ( g_0084b47c->vfunction5() && timeGetTime() - start < 5000 )
		Sleep( 1 );
	switch ( result )
	{
	case 2:
	case 3:
	case 4:
		g_0084b47c->vfunction19( 0x1a );
		break;
	case 0:
	case 1:
		g_0084b47c->vfunction19( 0x1b );
		break;
	default:
		g_0084b47c->vfunction19( 0x1c );
		break;
	}

	fn_00479c66();
	tString text( "" );
	fn_004d3179( "DebriefingText", text );
	int count = gObject_0096ed60.fn_0052ce1a();
	for ( int i = 0; i < count; i++ )
		text = text + *gObject_0096ed60.fn_0052ce67( (tString *)gObject_0096ed60.fn_0052ce21( i ) );

	if ( gObject_0090b730.fn_0060ca56() )
	{
		int mode = gObject_0090b730.fn_0060ca4f();
		if ( mode == 4 )
			m_1110 = (int)reinterpret_cast<fn_0047b31b_name>( fn_006003c8 )( ( (fn_0060a597_owner *)fn_00607d61() )->dc_GetBriefing() )->c_str();
		else if ( mode == 5 )
			m_1110 = (int)reinterpret_cast<fn_0047b31b_name>( fn_006003d4 )( ( (fn_0060a597_owner *)fn_00607d61() )->dc_GetBriefing() )->c_str();
	}
	else
		m_1110 = (int)"DebriefingSP";

	fn_004d3179( "DebriefingText", text );
	fn_004d31ed( (const char *)m_1110, 1, g_00849ad0, 640, 480 );
	int enable = 1;
	if ( gObject_0096ed60.fn_0052ccf9() )
		field_1198 = gObject_0092deb4->vfunction105();
	if ( g_00c3a80c )
	{
		( (C_0060c1c7 *)g_00c3a80c )->fn_0060c1c7();
		g_00c3a80c->fn_0060c51d( true );
	}
	gObject_0096ed60.fn_0052bf32();

	int kind = fn_0060e124();
	fn_004d34c5( 0x10004, true );
	if ( gObject_0092deb4->vfunction29() && kind != 5 && !gObject_0090b730.fn_0060ca56() )
		enable = 0;
	( (fn_0047b31b_enable)fn_004d34c5 )( 0x10005, enable );
	gNetControl.fn_00431821();
	return true;
}

// FUNCTION: STARFLEETOP 0x0047b55d
void tState_ContCampaign::vfunction3()
{
	c_0046aa10_message msg;

	while ( fn_0046aa10( &msg ) )
	{
		switch ( msg.id )
		{
		case 0x102:
		case 0x105:
			// MATCH-ONLY: 0x00434584 is claimed as a free function; the original calls it on gNetControl.
			union { bool (*plain)(); bool (tNetControl::*member)(); } test;
			test.plain = fn_00434584;
			if ( !(gNetControl.*test.member)() && !gNetControl.fn_00434576() )
			{
				if ( gObject_0090b730.fn_0060ca56() )
					fn_006071da( fn_00607150() );

				int kind = fn_0060e124();
				if ( kind == 4 )
				{
					fn_0046a62d( "skirmish" );
					fn_0046a741();
					return;
				}
				if ( kind == 5 )
				{
					fn_0046a62d( "GameConnections" );
					fn_0046a741();
					return;
				}
				if ( kind == 2 || kind == 3 )
				{
					fn_0046a62d( "TutorialSelector" );
					fn_0046a741();
					return;
				}
				if ( kind == 8 )
				{
					fn_0046a62d( g_00849b0c );
					fn_0046a741();
					return;
				}
				fn_0046a713();
			}
			else
			{
				gNetControl.fn_00431821();
				fn_0046aa58();
			}
			return;
		case 0x10004:
			return;
		case 0x10005:
			fn_0060de93( (char *)&tString( "Gen_Playback.scr" ) );
			fn_0060df6e();
			fn_0060c3fa();
			fn_0060c41e();
			if ( gNetControl.fn_00434439( "Auto1.rec" ) )
				return;
			break;
		}
	}

	if ( fn_00529741( g_0096ecf8 ) && fn_0052974e( g_0096ecf8 ) )
	{
		c_0046aa10_message send;
		send.id = 0x105;
		fn_0046aa2b( &send );
	}
}

// FUNCTION: STARFLEETOP 0x0047b6e0
bool tState_ContCampaign::vfunction4()
{
	g_0084b47c->vfunction20( 100.0, 0 );
	unsigned long start = timeGetTime();
	while ( g_0084b47c->vfunction5() && timeGetTime() - start < 5000 )
		Sleep( 1 );
	g_0084b47c->vfunction19( 0x1c );

	if ( !field_11fe )
	{
		// MATCH-ONLY: 0x005f7635 is claimed with an int parameter; the original builds the
		// one-word value in the argument's place.
		typedef void (fn_005f745f_object::*tPut)( fn_00538c23_value );
		( fn_005f72ab()->*(tPut)&fn_005f745f_object::FUN_005f7635 )( 0 );
	}
	field_11fe = false;

	gObject_0092deb4->vfunction107();
	fn_004d32c4( (const char *)m_1110 );

	if ( gObject_0090b730.fn_0060ca56() )
	{
		if ( gObject_0090b730.fn_0060ca4f() == 5 )
		{
			tThreadPool::Instance()->SetMemoryChecking( false );
			nLog::info << "Stop Meta message caching" << nLog::report;
			( (fn_00714180_owner *)nSwitch::tSwitch::fn_00713b20() )->fn_00714180();
		}
		( (fn_005ed4d1_owner *)( (tPanelMgr *)fn_00607d61() )->dc_GetMissionPanel() )->fn_005ed4d1();
	}
	return true;
}
