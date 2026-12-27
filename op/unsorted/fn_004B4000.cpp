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

// HYPOTHESIS: a 0x14-byte entry: a control, the template it is made from (null ends the list) and
// up to three controls made under it from the same template.
struct g_00852da8_Entry
{
	const char	*name;
	const char	*form;
	const char	*child1;
	const char	*child2;
	const char	*child3;
};
extern g_00852da8_Entry g_00852da8[45];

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
void fn_007364c0( char *aDest, const char *aSource );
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
				fn_007364c0( m_18, "tactical800x600" );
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
