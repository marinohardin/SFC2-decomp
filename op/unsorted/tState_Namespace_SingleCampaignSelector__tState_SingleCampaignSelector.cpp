// Unit:      unsorted/tState_Namespace_SingleCampaignSelector__tState_SingleCampaignSelector.cpp
// Functions: 0x0047e24a to 0x0047eaa7, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "Source/states/tState_Namespace_SingleCampaignSelector__tState_SingleCampaignSelector.h"
#include "unsorted/c_0047f439_Owner.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_004d2797_owner.h"
#include "unsorted/fn_004d27fa_owner.h"
#include "unsorted/fn_006fd720_owner.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0092deb4.h"
// The mouse at 0x00898c24.
#include "unsorted/tState_Tactical.h"
#include "unsorted/c_0047f6b1_Owner.h"
#include "unsorted/fn_004d2636_object.h"
#include "Common/Thread/AccessPointer.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005f105c_owner.h"
#include "unsorted/fn_005f10f4_owner.h"
#include "unsorted/fn_0090e008_class.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tCharacterLogOnCtlrC.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tServerManager.h"

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00478000.cpp does.
template<> inline tAccessPointer<fn_0042a480_object, tSingleAccessWrapper<fn_0042a480_object> >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the tables handed on with the state's screen and with the one 0x0084a4b4 names,
// and the names of three controls.
extern char *g_0084a3d8[];
extern char *g_0084a3e8[];
extern char *g_0084a4b4;
extern char *g_0084a4b8;
extern void *g_0084a4bc;
extern void *g_0084a4c0;

// HYPOTHESIS: a flag cleared when the state starts.
extern bool g_0090e010;

// HYPOTHESIS: the index of the save chosen in the panel (0x00609bb2), -1 when there is none.
extern int g_0084587c;

bool fn_004d31b2( long arg1, long arg2 );
void fn_004d3306( long arg1 );
void fn_0047f621();

extern tCharacterLogOnCtlrC *g_0090e00c;

// HYPOTHESIS: the name of the panel that asks whether to leave, the names of three states, and the
// text shown with the time the log-on has left.
extern const char *g_0084a49c;
extern const char *g_0084a4a0;
extern const char *g_0084a4a4;
extern const char *g_0084a4a8;
extern const char *g_0084a4ac;
extern const char *g_0084a4cc;

class fn_006071ba_Object;
fn_006071ba_Object *fn_00607150();
void fn_006071c8();
int fn_005d4753();
char fn_0046a713();

// FUNCTION: STARFLEETOP 0x0047e2ed
// FUNCTION: STARFLEETOP 0x0047e309
tState_Namespace_SingleCampaignSelector::tState_SingleCampaignSelector::~tState_SingleCampaignSelector()
{
}

// The casts name 0x0047f4ff, 0x004d2797 and 0x004d27fa by their claims, which are written on
// views of this state and of its member at +0x40.
// FUNCTION: STARFLEETOP 0x0047e363
bool tState_Namespace_SingleCampaignSelector::tState_SingleCampaignSelector::vfunction2()
{
	fn_006fd720_owner::fn_006fd720( true );
	m_0x0d = false;
	m_0x0c = false;
	m_0x0e = false;
	m_0xa4 = false;
	m_0xa7 = false;
	m_0xac = false;
	m_0xad = false;
	m_0xae = false;
	m_0xa5 = false;
	m_0xa6 = false;
	reinterpret_cast<c_0047f439_Owner *>( this )->fn_0047f4ff();
	reinterpret_cast<fn_004d2797_owner &>( m_0x40 ).fn_004d2797( 0x10002, g_0084a4b8, 0 );
	reinterpret_cast<fn_004d2797_owner &>( m_0x40 ).fn_004d2797( 0x10001, (const char *)g_0084a4bc, 0 );
	reinterpret_cast<fn_004d2797_owner &>( m_0x40 ).fn_004d2797( 0x10003, (const char *)g_0084a4c0, 0 );
	reinterpret_cast<fn_004d2797_owner &>( m_0x40 ).fn_004d2797( 0x10012, "ErrorOk", 0 );
	reinterpret_cast<fn_004d27fa_owner &>( m_0x40 ).fn_004d27fa( "ErrorMessage" );
	reinterpret_cast<fn_004d27fa_owner &>( m_0x40 ).fn_004d27fa( "BigYesNoMessage" );
	fn_0047eaad();
	g_0090e010 = false;
	g_0090be9c->vfunction3( (long)g_00c7c120.mGetTick() );
	g_00898c24->vfunction9( "arrow" );
	fn_004d31ed( vfunction13(), 1, g_0084a3d8, 640, 480 );
	fn_004d31b2( (long)g_0084a4b4, (long)g_0084a3e8 );
	tString version( gObject_0090b730.fn_0060ca77() );
	fn_004d3179( "VersionString", version );
	m_0x30 = reinterpret_cast<tListBox_Select *>( fn_004d3446( 0x10006 ) );
	m_0x34 = reinterpret_cast<tListBox_Select *>( fn_004d3446( 0x10007 ) );
	m_0x38 = reinterpret_cast<tListBox_Select *>( fn_004d3446( 0x1000a ) );
	if (m_0x30)
		m_0x30->vfunction68( true, 0 );
	if (m_0x34)
		m_0x34->vfunction68( true, 0 );
	if (m_0x38)
		m_0x38->vfunction68( true, 0 );
	m_0x3c = -1;
	fn_0047ebca();
	gObject_0092deb4->vfunction114( 0 );
	if (g_0084587c > -1)
	{
		m_0x3c = g_0084587c;
		g_0084587c = -1;
		fn_0047f141();
	}
	return true;
}

// Runs the state: waits for the server to stop or start, follows the log-on, then handles the
// panel's messages.
// MATCH-ONLY: 0x005d4753, 0x0047f621 and 0x006071c8 read no `this` and are claimed as free
// functions, but the original passes an object in ecx; it tests only al of the first one's result.
// The cast to tAccessPointer<int, int> names the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x0047e561
void tState_Namespace_SingleCampaignSelector::tState_SingleCampaignSelector::vfunction3()
{
	c_0046aa10_message msg;

	if (m_0xae && g_0090e008 != 0)
	{
		if (( (bool (__fastcall *)( void * ))fn_005d4753 )( g_0090e008 ))
		{
			m_0xae = false;
			delete g_0090e008;
			g_0090e008 = 0;
			if (m_0x0e)
			{
				m_0x0e = false;
				fn_0046a713();
			}
			else if (m_0x0c)
			{
				m_0x0c = false;
				fn_004d32c4( g_0084a49c );
				fn_00469e0c( "Upsell" );
			}
		}
		return;
	}

	if (m_0xad && ( (tServerManager *)g_0090e008 )->fn_005d449a())
	{
		m_0xad = false;
		m_0xa7 = true;
		if (g_0090e00c == 0)
			g_0090e00c = new tCharacterLogOnCtlrC;
		g_0090e00c->fn_005f0f42(
			( (fn_0042a480_object &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2() ).FUN_0042a99a(),
			( (fn_0042a480_object &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2() ).FUN_0042aa0b(),
			std::string( "" ), std::string( "" ), 600.0 );
	}

	if (m_0xa7)
	{
		int code = ( (fn_005f105c_owner *)g_0090e00c )->fn_005f105c();
		if (code != 3)
		{
			( (void (__fastcall *)( void * ))fn_0047f621 )( this );
			m_0xa7 = false;
			m_0xac = true;
			if (code == 4)
			{
				( (tClientCharacter &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2() ).fn_0042984d(
					*(tClientCharacter *)( (fn_005f10f4_owner *)g_0090e00c )->fn_005f10f4() );
				( (void (__fastcall *)( void * ))fn_006071c8 )( fn_00607150() );
			}
			else
				( (c_0047f439_Owner *)this )->fn_0047f439( code );
		}
		else
		{
			double left = g_0090e00c->fn_005f10a2();
			if (left == 0.0)
			{
				( (void (__fastcall *)( void * ))fn_0047f621 )( this );
				m_0xa7 = false;
				( (c_0047f439_Owner *)this )->fn_0047f439( 1 );
			}
			else
			{
				if ((int)left != m_0xa8)
				{
					( (c_0047f439_Owner *)this )->fn_0047f53c( g_0084a4cc, m_0xa8 );
					m_0xa8 = (int)left;
				}
			}
		}
		return;
	}

	if (m_0xa5)
		return;

	while (fn_0046aa10( &msg ))
	{
		if (m_0x0c)
		{
			switch (msg.id)
			{
			case 0x10010:
				{
					( (c_0047f439_Owner *)this )->fn_0047f4ff();
					static tObject_0040ce21 marker( "I gave up!" );
					fn_004d32c4( g_0084a49c );
					fn_00469e0c( "Upsell" );
					return;
				}
			case 0x10011:
				m_0x0c = false;
				fn_004d32c4( g_0084a49c );
				return;
			}
			return;
		}
		else if (m_0xa4)
		{
			if (msg.id == 0x10012)
			{
				( (c_0047f6b1_Owner *)this )->fn_0047f6b1();
				fn_004d3306( (long)m_0x10.c_str() );
			}
		}
		else
		{
			switch (msg.id)
			{
			case 0x1000b:
				fn_00469e0c( g_0084a4a4 );
				return;
			case 0x1000e:
				gObject_0092deb4->vfunction6( 0 );
				fn_00469e0c( g_0084a4a8 );
				return;
			case 0x10003:
				fn_0047f41e();
				return;
			case 0x10000:
				( (c_0047f439_Owner *)this )->fn_0047f4ff();
				if (m_0xae)
					m_0x0e = true;
				else
					fn_0046a713();
				return;
			case 0x10001:
				fn_0047f141();
				return;
			case 0x10002:
				fn_00469e0c( g_0084a4ac );
				return;
			case 0x202:
				fn_0047eb5d( (tListBox_Select *)msg.m_04 );
				break;
			case 0x102:
				if (!m_0x0d)
				{
					fn_004d31ed( g_0084a49c, 0, 0, 640, 480 );
					m_0x0c = true;
				}
				break;
			case 0x1000d:
				fn_00469e0c( g_0084a4a0 );
				break;
			case 0x1000c:
				fn_00469e0c( "HotKeys" );
				break;
			}
		}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0047ea2d _$E26

// FUNCTION: STARFLEETOP 0x0047ea2e
bool tState_Namespace_SingleCampaignSelector::tState_SingleCampaignSelector::vfunction4()
{
	reinterpret_cast<fn_004d2636_object &>( m_0x40 ).fn_004d290d();
	fn_0047eb28();
	reinterpret_cast<c_0047f6b1_Owner *>( this )->fn_0047f6b1();
	// MATCH-ONLY: the original passes this in ecx to 0x0047f621, which does not read it and is
	// claimed as a free function.
	reinterpret_cast<void (__fastcall *)( void * )>( fn_0047f621 )( this );
	fn_004d3306( (long)g_0084a4b4 );
	fn_004d32c4( vfunction13() );
	if (m_0xa6)
		fn_004d32c4( m_0x10.c_str() );
	m_0xa7 = false;
	if (!m_0xac)
		reinterpret_cast<c_0047f439_Owner *>( this )->fn_0047f4ff();
	fn_006fd720_owner::fn_006fd720( false );
	return true;
}
