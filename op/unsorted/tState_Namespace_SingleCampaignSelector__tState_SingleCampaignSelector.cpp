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
