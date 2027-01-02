// Unit:      unsorted/fn_004B4000.cpp
// Functions: 0x004b4018 to 0x004b49d6, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>

#include "unsorted/fn_004b550b_owner.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_0046aa46_view.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tArea3Panel.h"
#include "unsorted/tArea5Schematic.h"
#include "unsorted/tArea7Schematic.h"

// MATCH-ONLY: both constructors are inline in the original; unsorted/tValueBase.h declares them out
// of line for other units' sake. Only with both inline here does VC6 call tValueI<tString>'s
// constructor (0x0043d2ef) for the first value below and expand it for the other two.
inline tNotifier::tNotifier()
{
}

inline tValueBase::tValueBase()
{
}

// FUNCTION: STARFLEETOP 0x004b4018
void fn_004b4018( const char *name, bool is64 )
{
	int at = strlen( name ) - 3;
	if( at >= 0 )
	{
		// The callers' string literals are patched in place.
		char *s = (char *)name;
		if( is64 )
		{
			s[at] = '6';
			s[at + 1] = '4';
		}
		else
		{
			s[at] = '8';
			s[at + 1] = '0';
		}
	}
}

// HYPOTHESIS: the analysis named this for the value constructors it inlines; it constructs the
// object that owns them, whose offsets and page are those of 0x004b550b's class.
// FUNCTION: STARFLEETOP 0x004b4046
fn_004b550b_owner::fn_004b550b_owner( tState_Namespace_Tactical::tState_Tactical *state )
{
	SetDouble( &m_d0, 0.0 );
	m_04 = false;
	m_b1 = false;
	m_fc = false;
	m_10c = false;
	m_fd = false;
	m_1f0 = -1;
	m_18[0] = '\0';
	m_b4 = -1;
	m_1e8 = false;
	SetDouble( &m_b8, 0.0 );
	SetDouble( &m_c0, 0.0 );
	m_208 = false;
	m_1ec = state;
	m_108 = 2;
	m_68 = 0;
	m_08 = 0;
	m_0c = 0;
	m_10 = 0;
	m_14 = 0;
	m_e4 = 0;
	m_e8 = 0;
	m_ec = 0;
	m_f0 = 0;
	m_f4 = 0;
	m_f8 = 0;
	m_110 = 0;
	fn_004d35ac( &m_128, "PlayerGameTime" );
	fn_004d35ac( &m_168, "PlayerEventTime" );
	fn_004d35ac( &m_1a8, "TacticalChatText" );
	m_1f4 = true;
	m_1f6 = 0;
	m_1f7 = false;
	m_1f5 = true;
	// The accessor hands the current view back as an integer.
	tView3D *view = (tView3D *) fn_0046aa46();
	if ( view )
		view->mGetViewport( &m_1f8.right, &m_1f8.bottom, &m_1f8.left, &m_1f8.top );
	else
		m_1f8 = *(fn_004b7f9e_Rect *) m_1ec->field_1f0;
	m_d8 = -1;
	m_dc = -1;
	m_e0 = -1;
	m_124 = 0;
}

void fn_004d3306( long arg1 );
void fn_004d35a2();
void fn_0048efa9();

#include "unsorted/g_00852da8_Entry.h"











// HYPOTHESIS: the analysis named this for the value destructors it inlines; it is the destructor
// of the class above: the same three values, unbound from the same names, and the same members.
// FUNCTION: STARFLEETOP 0x004b422c
fn_004b550b_owner::~fn_004b550b_owner()
{
	fn_004d35bf( "TacticalChatText", false );
	fn_004d35bf( "PlayerGameTime", false );
	fn_004d35bf( "PlayerEventTime", false );
	delete m_e4;
	m_e4 = 0;
	delete m_e8;
	m_e8 = 0;
	delete m_ec;
	m_ec = 0;
	delete m_f0;
	m_f0 = 0;
	delete m_f4;
	m_f4 = 0;
	delete m_f8;
	m_f8 = 0;
	if ( m_68 )
	{
		m_68 = 0;
		fn_004d3306( (long) m_18 );
	}
	for ( int i = 0; i < 45; i++ )
		fn_004d3306( (long) g_00852da8[i].name );
	delete m_0c;
	m_0c = 0;
	delete m_10;
	m_10 = 0;
	if ( m_08 == m_14 )
		m_08 = 0;
	if ( m_14 )
	{
		delete m_14;
		m_14 = 0;
	}
	delete m_ac;
	m_ac = 0;
	delete m_08;
	fn_0048efa9();
	fn_004d35a2();
	m_1ec->fn_004b97cc( (int *) &m_1f8 );
}

#include <stdio.h>
#include "unsorted/fn_00529e49_owner.h"
#include "unsorted/fn_0052cd0f_owner.h"
#include "unsorted/tActualPlayer.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tApplication.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tHelpMgr_Base.h"
#include "unsorted/tObject_004c2669_slot.h"
#include "unsorted/tObject_0096ed60.h"

void fn_004d3592( long arg1, long arg2 );
int fn_0046abb9();
void fn_004b3f79( int width );
char *fn_0046abf2();
fn_004d3ef7_object *fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
tActualPlayer *fn_0049f46c();
void fn_0048d6f8( long arg1, long arg2 );
long fn_004d33a8( long arg1, long arg2 );
void fn_004aba3c( char value );
void fn_004aba46();
void fn_004bb317();
void fn_004bb34b();

extern tEntityMgr g_008e1060;
extern tHelpMgr_Base *g_009252b4;
extern const char *g_00852d8c;	// HYPOTHESIS: the name m_6c is bound to
extern const char *g_00852d98;	// the template of area 3's controls
extern const char *g_00852da0;	// the template of area 6's controls

// The controls of areas 3 and 6 that the panels make their own controls under.
extern tVisObject *g_00916f3c;
extern tVisObject *g_00916f44;
extern tVisObject *g_00916f48;
extern tVisObject *g_00916f54;
extern tVisObject *g_00916f58;
extern tObjBase *g_00916f78;
extern tObjBase *g_00916f7c;
extern long g_00917098;
extern long g_0091709c;
extern long g_009170a0;

// Makes the tactical interface: the frame for the screen's size, the two schematics, the controls
// of every panel, the interface settings and the six control movers. Does it once.
// MATCH-ONLY: 0x004bb317 and 0x004bb34b are called on m_1ec, which their claimed declarations, as
// free functions, do not take.
// FUNCTION: STARFLEETOP 0x004b4482
bool fn_004b550b_owner::fn_004b4482()
{
	if ( !m_b1 )
	{
		fn_004d3592( (long) &m_6c, (long) g_00852d8c );
		m_1f0 = ( (tObject_00525081 *) &g_008e1060 )->fn_00525081();
		fn_004b3f79( fn_0046abb9() );
		if ( !m_68 )
		{
			sprintf( m_18, "tactical%s", fn_0046abf2() );
			m_68 = (int) fn_004d3232( (long) m_18, 0, 0, 0, 0 );
			if ( !m_68 )
			{
				strcpy( m_18, "tactical800x600" );
				m_68 = (int) fn_004d3232( (long) m_18, 0, 0, 0, 0 );
			}
		}
		m_1f4 = true;
		m_1f5 = true;
		m_0c = new tArea5Schematic( m_68 );
		m_10 = new tArea7Schematic( m_68 );
		m_08 = 0;
		m_ac = fn_0049f46c();
		if ( !m_e4 )
		{
			for ( int i = 0; i < 45; i++ )
			{
				if ( !g_00852da8[i].form )
					break;
				long control = (long) fn_004d3232( (long) g_00852da8[i].name, (long) g_00852da8[i].form, m_68, 0, 0 );
				if ( g_00852da8[i].child1 )
					fn_004d3232( (long) g_00852da8[i].child1, (long) g_00852da8[i].form, control, 0, 0 );
				if ( g_00852da8[i].child2 )
					fn_004d3232( (long) g_00852da8[i].child2, (long) g_00852da8[i].form, control, 0, 0 );
				if ( g_00852da8[i].child3 )
					fn_004d3232( (long) g_00852da8[i].child3, (long) g_00852da8[i].form, control, 0, 0 );
				fn_004d3340( g_00852da8[i].name );
			}

			long weapons = (long) fn_004d3232( (long) "A3_WEAPONS", (long) g_00852d98, m_68, 0, 0 );
			long allWeapons = (long) fn_004d3232( (long) "A3_ALLWEAPONS", (long) g_00852d98, m_68, 0, 0 );
			fn_0048d6f8( weapons, allWeapons );
			fn_004d3340( "A3_WEAPONS" );
			fn_004d3340( "A3_ALLWEAPONS" );

			fn_00529e49_owner info;
			// HYPOTHESIS: 0x0052ce47 takes the record's address; it is declared with an int.
			( (fn_0052cd0f_owner *) &gObject_0096ed60 )->fn_0052ce47( (int) &info );
			const char *name = "A3_MultiSECURITY";
			if ( !( info.m_d4 & 0x10 ) )
				name = "A3_SECURITY";
			tVisObject *security = (tVisObject *) fn_004d3232( (long) name, (long) g_00852d98, m_68, 0, 0 );
			tVisObject *capture = (tVisObject *) fn_004d3232( (long) "A3_SECURITY_CAPTURE", (long) g_00852d98, m_68, 0, 0 );
			g_00916f54 = security;
			g_00916f58 = capture;
			fn_004d3340( name );
			fn_004d3340( "A3_SECURITY_CAPTURE" );

			g_0091709c = (long) fn_004d3232( (long) "A6_SHUTTLE", (long) g_00852da0, m_68, 0, 0 );
			fn_004d3340( "A6_SHUTTLE" );
			g_009170a0 = (long) fn_004d3232( (long) "A6_TRANSPORTER", (long) g_00852da0, m_68, 0, 0 );
			fn_004d3340( "A6_TRANSPORTER" );
			g_00917098 = (long) fn_004d3232( (long) "A6_SHIELDS", (long) g_00852da0, m_68, 0, 0 );
			fn_004d3340( "A6_SHIELDS" );
			g_00916f48 = (tVisObject *) fn_004d3232( (long) "A3_FLEET", (long) g_00852d98, m_68, 0, 0 );
			fn_004d3340( "A3_FLEET" );
			g_00916f44 = (tVisObject *) fn_004d3232( (long) "A3_ENGINEER", (long) g_00852d98, m_68, 0, 0 );
			fn_004d3340( "A3_ENGINEER" );
			g_00916f3c = (tVisObject *) fn_004d3232( (long) "A3_DEFENSE", (long) g_00852d98, m_68, 0, 0 );
			fn_004d3340( "A3_DEFENSE" );
			tObjBase *fighters = (tObjBase *) fn_004d3232( (long) "A3_FIGHTERS", (long) g_00852d98, m_68, 0, 0 );
			fn_004d3340( "A3_FIGHTERS" );
			g_00916f78 = (tObjBase *) fn_004d3232( (long) "A3_ShuttleConversion", (long) g_00852d98, m_68, 0, 0 );
			g_00916f7c = fighters;
			fn_004d3340( "A3_ShuttleConversion" );
		}

		int quickTip = g_p008cc580->vfunction5( "UI", "QuickTip", 1 );
		fn_004d33a8( 0x1011f, quickTip );
		switch ( quickTip )
		{
		case 0:
			g_009252b4->fn_004c5091( 0 );
			break;
		case 1:
			g_009252b4->fn_004c5091( 1 );
			break;
		}
		int grid = g_p008cc580->vfunction5( "UI", "Grid", 1 );
		fn_004d33a8( 0x10120, grid );
		switch ( grid )
		{
		case 1:
			fn_004aba3c( 1 );
			break;
		case 0:
			fn_004aba46();
			break;
		}

		( (void (__fastcall *)( void * )) fn_004bb317 )( m_1ec );
		( (void (__fastcall *)( void * )) fn_004bb34b )( m_1ec );
		fn_004d33a8( 0x1009b, 0 );
		if ( !m_e4 )
			m_e4 = (fn_005d80e0_Object *) new tObject_004c2669_slot;
		if ( !m_e8 )
			m_e8 = (fn_005d80e0_Object *) new tObject_004c2669_slot;
		if ( !m_ec )
			m_ec = (fn_005d80e0_Object *) new tObject_004c2669_slot;
		if ( !m_f0 )
			m_f0 = (fn_005d80e0_Object *) new tObject_004c2669_slot;
		if ( !m_f4 )
			m_f4 = (fn_005d80e0_Object *) new tObject_004c2669_slot;
		if ( !m_f8 )
			m_f8 = (fn_005d80e0_Object *) new tObject_004c2669_slot;
		m_b4 = -1;
		m_100 = 1;
		m_108 = 2;
		m_b1 = true;
	}
	return m_b1;
}

#include "Tiger/tStrManagerPart.h"
#include "unsorted/fn_0045d459_Object.h"
#include "unsorted/Object_004c5b85.h"
#include "unsorted/tHelmPanel.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"
#define fn_004B4000_cpp	// MATCH-ONLY: see vfunction113 in unsorted/tObject_0092deb4.h
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tScrollText_Base.h"

void fn_0048efc1();
void fn_0048f0d6();
int fn_0060e124();

extern fn_0045d459_Object g_0090bed8;
extern tScrollText_Base *g_0096908c;
extern const char *g_00852d90;		// "TacticalChat"
extern const char *g_008531c4[2];	// the names of the templates of areas 5 and 7

// The interface's periodic step: moves the frame and the HET gauge, follows the player's ship,
// steps the panels, shows the game and event times and the countdown to destruction, and sends
// the chat line when chat mode ends.
// MATCH-ONLY: 0x004d3564 is claimed as void, so its result is read through a cast.
// FUNCTION: STARFLEETOP 0x004b49d6
void fn_004b550b_owner::fn_004b49d6()
{
	char text[40];

	if ( !m_b1 )
		m_b1 = fn_004b4482();

	if ( m_fc )
	{
		fn_004b7f9e_Rect rect = *(fn_004b7f9e_Rect *) m_1ec->field_1f0;
		m_fc = ( (tObject_004c2669_slot *) m_e4 )->fn_004be8f0();
		m_fc |= ( (tObject_004c2669_slot *) m_e8 )->fn_004be8f0();
		m_fc |= ( (tObject_004c2669_slot *) m_f0 )->fn_004be8f0();
		m_fc |= ( (tObject_004c2669_slot *) m_ec )->fn_004be8f0();
		m_fc |= ( (tObject_004c2669_slot *) m_f8 )->fn_004be8f0();
		m_fc |= ( (tObject_004c2669_slot *) m_f4 )->fn_004be8f0();
		if ( m_100 == 0 )
		{
			rect.left += ( (tVisObject *) m_68 )->field_34.left;
			static tObject_0040ce21 marker( "Going away...." );
		}
		else
		{
			rect.left = ( (tVisObject *) m_68 )->field_34.left + 200;
			static tObject_0040ce21 marker( "Coming back...." );
		}
		m_1ec->fn_004b97cc( (int *) &rect );
	}
	else if ( m_100 == 1 && m_1f5 != m_1f4 )
	{
		m_1f5 = m_1f4;
		int index = !m_1f4;
		if ( m_0c )
			m_0c->fn_004a6069( g_008531c4[index] );
		index ^= 1;
		if ( m_10 )
			m_10->fn_004a6069( g_008531c4[index] );
	}

	if ( m_10c )
	{
		fn_004b7f9e_Rect rect = *(fn_004b7f9e_Rect *) m_1ec->field_1f0;
		if ( m_108 == 2 )
		{
			m_10c = ( (tObject_004c2669_slot *) m_f8 )->fn_004be8f0();
			rect.bottom = m_110->field_34.top;
			if ( rect.bottom > ( (tVisObject *) m_118 )->field_34.top )
				rect.bottom = ( (tVisObject *) m_118 )->field_34.top;
			static tObject_0040ce21 marker( "Show HET...." );
		}
		else
		{
			m_10c = ( (tObject_004c2669_slot *) m_f8 )->fn_004be8f0();
			rect.bottom = m_110->field_34.top;
			if ( rect.bottom > ( (tVisObject *) m_118 )->field_34.top )
				rect.bottom = ( (tVisObject *) m_118 )->field_34.top;
			static tObject_0040ce21 marker( "Hide HET..." );
		}
		m_1ec->fn_004b97cc( (int *) &rect );
	}

	int id = ( (tObject_00525081 *) &g_008e1060 )->fn_00525081();
	if ( m_04 && m_1f0 != id && id != -1 )
	{
		m_1f0 = id;
		tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.mGetPlayersControledEntity();
		if ( m_0c )
			m_0c->fn_004a6048();
		if ( m_10 )
			m_10->fn_004a6048();
		m_ac->vfunction26();
		fn_0048f0d6();
		if ( ship )
		{
			char *helm = (char *) ship->field_0xad4->vfunction80();
			if ( helm )
				m_120 = helm + 0x100;
			else
				m_120 = 0;
		}
	}
	else if ( m_04 )
	{
		fn_0048efc1();
		m_0c->vfunction3();
		m_10->vfunction3();
		if ( m_14 )
			m_14->vfunction4();
		m_ac->vfunction26();
		if ( m_08 )
			m_08->vfunction4();
		else
		{
			sprintf( text, "officerbutton%d", fn_0046abb9() );
			if ( fn_004d3564( m_18, text, 1 ) == -1 )
				fn_004d3564( m_18, "officerbutton800", 1 );
			m_08 = new tHelmPanel;
		}

		int seconds = (int) g_0090bed8.fn_0045d50a();
		double now = seconds;
		if ( now != m_b8 )
		{
			tString time;
			m_b8 = now;
			if ( fn_0046abb9() < 800 )
				sprintf( text, "%2.2i:%2.2i", seconds % 3600 / 60, seconds % 60 );
			else
				sprintf( text, "%2.2i:%2.2i:%2.2i", seconds / 3600, seconds % 3600 / 60, seconds % 60 );
			time = text;
			( &m_128 )->vfunction2( time );

			int left = 0;
			if ( m_c0 != 0.0 )
			{
				double remaining = m_c0 - ( g_0090bed8.m18 - m_c8 );
				if ( remaining <= 0.0 )
				{
					remaining = 0.0;
					m_c0 = 0.0;
					gObject_0096ed60.fn_0052c7cc( (int32) 0x20, (int32) m_d8, (int32) m_dc, (int32) m_e0,
						(int32) 0, (int32) 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f );
				}
				left = (int) ( remaining / g_0090bed8.m04 );
			}
			sprintf( text, "%2.2i:%2.2i:%2.2i", left / 3600, left % 3600 / 60, left % 60 );
			time = text;
			( &m_168 )->vfunction2( time );
		}

		if ( m_b4 >= 0 )
		{
			tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.mGetPlayersControledEntity();
			if ( ship )
			{
				// HYPOTHESIS: the time left before the ship destroys itself.
				int count = (int) ( *(float *) ( (char *) ship->field_0xad4->vfunction83() + 0xb4 ) * 10.0f );
				if ( count < 0 )
					m_b4 = count;
				else if ( m_b4 > count )
				{
					char number[8] = "";
					sprintf( number, ":%d", count + 1 );
					m_b4 = count;
					tString message;
					message = tStrManagerPart::Search_tStrManagerPart()->mGetString( "ProgDestruct" );
					message = message + tString( number );
					g_0096908c->vfunction8( message.mWideStr(), 0 );
				}
			}
		}

		if ( g_008e1060.mGetPlayersControledEntity() && m_120 && ( (float *) m_120 )[6] > 0.0001f )
		{
			if ( m_108 == 3 )
				fn_004b6298();
		}
		else if ( m_108 == 2 )
			fn_004b6248();
	}
	else
	{
		m_1f0 = ( (tObject_00525081 *) &g_008e1060 )->fn_00525081();
		if ( m_0c )
			m_0c->fn_004a6048();
		if ( m_10 )
			m_10->fn_004a6048();
		m_04 = fn_004b52fe();
		if ( m_04 )
		{
			int kind = fn_0060e124();
			if ( kind != 0 && kind != 1 && kind != 4 )
				gObject_0092deb4->vfunction79();
			if ( gObject_0092deb4->vfunction57() && gNetControl.fn_004317c3() )
			{
				for ( tEntity *entity = g_008e1060.fn_0055f269(); entity; entity = entity->fPrev )
				{
					if ( ( entity->fClassification & 2 ) && g_008e1060.fn_00423735( entity->fID )
						&& !( (tObject_0042496f *) entity )->field_0x5d )
						gObject_0092deb4->vfunction113( entity );
				}
			}
		}
	}

	if ( g_00919b44 )
	{
		bool typing = ( (Object_004c5b85 *) g_00919b44 )->field_0c;
		if ( typing != m_1e8 )
		{
			if ( m_1e8 )
			{
				fn_004d3340( g_00852d90 );
				tString line = m_1a8;
				if ( line.mStrLen() > 0 )
					gNetControl.fn_004338f8( line, false, 0 );
				m_1e8 = false;
			}
			else
			{
				if ( m_1f7 )
				{
					m_1a8 = "/team ";
					m_1f7 = false;
				}
				else
					m_1a8 = "";
				fn_004d3331( g_00852d90 );
				m_1e8 = true;
			}
		}
	}

	if ( !m_10c && !m_fc && m_fd )
	{
		fn_004b5513();
		m_fd = false;
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004b52fa _$E28

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004b52fb _$E27

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004b52fc _$E26

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004b52fd _$E25
