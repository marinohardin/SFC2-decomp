// Unit:      unsorted/fn_0045F000.cpp
// Functions: 0x0045f264 to 0x0045fecc, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
#include "unsorted/tVisObject.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tValueI.h"
#include "Tiger/tstring.h"
#include "unsorted/tState_CampaignSelector.h"
#include "unsorted/tSecurityRelayCreator.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_0046018d_class.h"
#include "unsorted/fn_004602b2_class.h"
#include "unsorted/fn_005d4ee3_class.h"
#include "unsorted/tListBox_Select.h"

// HYPOTHESIS: three pairs of a control name and its group, then two value names, as in
// tState_GameBrowser's tables.
extern const char *g_008440d0[];
extern const char *g_008440e8[];

// HYPOTHESIS: pointers to the names of the screen ("CampaignSelector") and of two of its controls
// ("CAMPAIGN_SELECTOR_JOIN" and "CAMPAIGN_SELECTOR_REFRESH").
extern char *g_00844118;
extern char *g_00844128;
extern char *g_00844130;

void fn_00460175();
bool __stdcall fn_004d269b( int a, int b, char c );

namespace tState_Namespace_CampaignSelector
{

// A member although it never reads ecx: 0x0045e70f loads the state into ecx for the call. It
// registers a screen's controls and values, as 0x00465f9e does for the game browser.
// FUNCTION: STARFLEETOP 0x0045f264
void tState_CampaignSelector::fn_0045f264()
{
	for (const char **p = g_008440d0; (int)p < (int)(g_008440d0 + 6); p += 2)
		fn_004d35e3( p[0], p[1], 0 );

	fn_004d35ac( new tValueI<tString>, "VersionString" );
	fn_004d35ac( new tValueI<tString>, g_008440e8[0] );
	fn_004d35ac( new tValueI<tString>, g_008440e8[1] );
}

}

// Undoes what 0x0045f264 registers: the groups of the three controls and the three values.
// FUNCTION: STARFLEETOP 0x0045f368
void fn_0045f368()
{
	for (const char **p = g_008440d0 + 1; (int)p < (int)(g_008440d0 + 7); p += 2)
		fn_004d35fa( *p );

	delete fn_004d35bf( "VersionString", false );
	delete fn_004d35bf( g_008440e8[0], false );
	delete fn_004d35bf( g_008440e8[1], false );
}

// HYPOTHESIS: the class is not known; it keeps two list boxes on the same selection. Only the
// members these functions use are declared.
class fn_0045f3d2_owner
{
public:
	void fn_0045f3d2( tListBox_Select *sender );
	void fn_0045f486( int index );
	void fn_0045f8bf();

	char	field_00[0x10];
	tListBox_Select *field_10;
	tListBox_Select *field_14;
	int field_18;
};

// FUNCTION: STARFLEETOP 0x0045f3d2
void fn_0045f3d2_owner::fn_0045f3d2( tListBox_Select *sender )
{
	tListBox_Select *box;
	if ( sender == (box = field_10) || sender == (box = field_14) )
		field_18 = box->vfunction71();
	fn_0045f486( field_18 );
}

namespace tState_Namespace_CampaignSelector
{

// Takes the waiting messages up to 0x1000f (the "ExitYesNo" control), then closes the question and
// switches two controls back on. False when that message has not come.
// The casts name 0x0046052c and 0x0046018d by their claims, which are written on views of this state.
// FUNCTION: STARFLEETOP 0x0045f400
bool tState_CampaignSelector::fn_0045f400()
{
	c_0046aa10_message msg;

	while ( fn_0046aa10( &msg ) )
	{
		if ( msg.id == 0x1000f )
		{
			// MATCH-ONLY: 0x00460175 and 0x004d269b ignore the object the original loads into ecx
			// for them, and are claimed as plain functions.
			union { void ( *plain )(); void ( tState_CampaignSelector::*member )(); } release;
			union { bool ( __stdcall *plain )( int, int, char ); bool ( fn_004d2636_object::*member )( int, int, char ); } enable;
			release.plain = ::fn_00460175;
			enable.plain = ::fn_004d269b;

			m_a4 = 0;
			reinterpret_cast<fn_004602b2_class *>( this )->fn_0046052c();
			( this->*release.member )();
			reinterpret_cast<fn_0046018d_class *>( this )->fn_0046018d();
			( m_2c.*enable.member )( (int)g_00844118, (int)g_00844128, true );
			( m_2c.*enable.member )( (int)g_00844118, (int)g_00844130, true );
			return true;
		}
	}
	return false;
}

}

// FUNCTION: STARFLEETOP 0x0045f486
void fn_0045f3d2_owner::fn_0045f486( int index )
{
	field_10->vfunction70( index );
	field_14->vfunction70( index );
	field_10->fn_0045f4c2();
	field_14->fn_0045f4c2();
	fn_0045f8bf();
}

// Hands the object's rectangle to its parent when it has one and the rectangle is not empty.
// HYPOTHESIS: a member of tVisObject. The address sits in tVarButtonGroup's vftable, but
// tListBox_Base, tScrollBar and tMetaMapControl call it directly on themselves, so it belongs
// to a base they share.
// FUNCTION: STARFLEETOP 0x0045f4c2
void tVisObject::fn_0045f4c2()
{
	if ( field_0C && !field_34.mIsEmpty() )
		field_0C->vfunction32( &field_34 );
}

namespace tState_Namespace_CampaignSelector
{

// FUNCTION: STARFLEETOP 0x0045f500
void tState_CampaignSelector::fn_0045f500()
{
	// MATCH-ONLY: 0x004d269b ignores the object the original loads into ecx for it, and is
	// claimed as a plain function.
	union { bool ( __stdcall *plain )( int, int, char ); bool ( fn_004d2636_object::*member )( int, int, char ); } enable;
	enable.plain = ::fn_004d269b;

	m_a4 = 1;
	m_ec.clear();
	m_a8 = false;
	m_e8->fn_005db155();
	m_fc = fn_005d5643()->fn_005d5a0f();
	( m_2c.*enable.member )( (int)g_00844118, (int)g_00844128, false );
	( m_2c.*enable.member )( (int)g_00844118, (int)g_00844130, false );
}

}

// HYPOTHESIS: what creator.vfunction2 makes; only the slot of its virtual destructor (10) is known.
class fn_0045fe71_object
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual ~fn_0045fe71_object();
};

// HYPOTHESIS: the class is not known; it replaces the object it holds at +0x100.
class fn_0045fe71_owner
{
public:
	void fn_0045fe71();

	char	pad00[0x100];
	fn_0045fe71_object*	m_100;
};

// FUNCTION: STARFLEETOP 0x0045fe71
void fn_0045fe71_owner::fn_0045fe71()
{
	if ( m_100 )
	{
		delete m_100;
		m_100 = 0;
	}
	tSecurityRelayCreator creator;
	m_100 = (fn_0045fe71_object *)creator.vfunction2();
}
