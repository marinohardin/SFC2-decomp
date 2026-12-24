// Unit:      unsorted/tWeaponsPanel.cpp
// Functions: 0x0048d683 to 0x0048dce2, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/fn_004D3143.h"

class fn_004d3ef7_object;
#include "unsorted/tVisObject.h"
#include "unsorted/tArea3Panel.h"
#include "unsorted/tA3WeaponButton.h"

#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tOfficerSystem.h"

extern tEntityMgr g_008e1060;
// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;

class tWeaponsPanel : public tArea3Panel
{
public:
	tWeaponsPanel();
	virtual void vfunction3( int *param_1 );
	virtual void vfunction4();
	// HYPOTHESIS: vtable slot 5, called with no arguments after the ship changes.
	virtual void vfunction6();

	// HYPOTHESIS: names and the gap at +0x08 are unknown; offsets from 0x0048dce2.
	long field_08;
	tObject_00423831_entity* field_0c;
	double field_10;
};

fn_004d3ef7_object* fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
bool fn_004d31b2( long arg1, long arg2 );
long fn_004d338b( long arg1 );
long fn_004d33a8( long arg1, long arg2 );
void fn_004d3416( long arg1 );
void fn_0048d7e7();

// Two arrays: 0x0048d7e7 steps through each of them with an index.
extern tVarButtonGroup* g_00916f60[3];
extern tVarButtonGroup* g_00916f6c[2];

// HYPOTHESIS: the names of the weapon buttons ("Weap1" on) and the two sets of buttons they give:
// eighteen from the first three groups, eight from the last two.
extern const char* g_0084c65c[18];
extern tA3WeaponButton* g_00916e88[8];
extern tA3WeaponButton* g_00916ea8[18];

// HYPOTHESIS: the weapons panel's mode, the two names of its forms and a string at 0x0084cf04.
extern int g_0084c64c;
extern const char *g_0084c654[2];
extern const char g_0084cf04[];

// FUNCTION: STARFLEETOP 0x0048d683
tWeaponsPanel::tWeaponsPanel()
{
	field_08 = 2;
	m_psz04 = g_0084c654[g_0084c64c == 0x10051];
	vfunction6();
	fn_004d3331( m_psz04 );
	fn_004d3564( m_psz04, g_0084cf04, 1 );
	field_10 = 0.0;
}

// HYPOTHESIS: the five globals (0x00916f60 on) hold the weapon layout button groups; the
// arguments are the two parent objects handed to the control factory.
// FUNCTION: STARFLEETOP 0x0048d6f8
void fn_0048d6f8( long arg1, long arg2 )
{
	g_00916f60[0] = dynamic_cast<tVarButtonGroup*>( (tVisObject*) fn_004d3232( (long) "WeapLayout", (long) "A3_TEMPLATE", arg2, 0, 0 ) );
	g_00916f60[1] = dynamic_cast<tVarButtonGroup*>( (tVisObject*) fn_004d3232( (long) "WeapLayout2", (long) "A3_TEMPLATE", arg2, 0, 0 ) );
	g_00916f60[2] = dynamic_cast<tVarButtonGroup*>( (tVisObject*) fn_004d3232( (long) "WeapLayout3", (long) "A3_TEMPLATE", arg2, 0, 0 ) );
	g_00916f6c[0] = dynamic_cast<tVarButtonGroup*>( (tVisObject*) fn_004d3232( (long) "WeapLayoutA", (long) "A3_TEMPLATE", arg1, 0, 0 ) );
	g_00916f6c[1] = dynamic_cast<tVarButtonGroup*>( (tVisObject*) fn_004d3232( (long) "WeapLayoutB", (long) "A3_TEMPLATE", arg1, 0, 0 ) );
	fn_004d31b2( (long) "WeapPnlIcons", 0 );
	fn_004d3340( "WeapPnlIcons" );
	fn_0048d7e7();
}

// FUNCTION: STARFLEETOP 0x0048d7e7
void fn_0048d7e7()
{
	if ( g_00916f60[0] && g_00916f60[1] && g_00916f60[2] )
	{
		int group = 0;
		for ( int i = 0; i < 18; i++ )
		{
			g_00916ea8[i] = dynamic_cast<tA3WeaponButton*>( g_00916f60[group]->fn_004bec6b( g_0084c65c[i] ) );
			if ( g_00916ea8[i] == 0 )
			{
				group++;
				g_00916ea8[i] = dynamic_cast<tA3WeaponButton*>( g_00916f60[group]->fn_004bec6b( g_0084c65c[i] ) );
			}
		}
	}
	if ( g_00916f6c[0] && g_00916f6c[1] )
	{
		int group = 0;
		for ( int i = 0; i < 8; i++ )
		{
			g_00916e88[i] = dynamic_cast<tA3WeaponButton*>( g_00916f6c[group]->fn_004bec6b( g_0084c65c[i] ) );
			if ( g_00916e88[i] == 0 )
			{
				group++;
				g_00916e88[i] = dynamic_cast<tA3WeaponButton*>( g_00916f6c[group]->fn_004bec6b( g_0084c65c[i] ) );
			}
		}
	}
}

// HYPOTHESIS: the page of the panel, a control's id: 0x10051 shows every weapon, 0x10052 the
// phasers and 0x10053 the rest.
extern int g_0084c64c;
// The names of the system types and the 25 names "Weapon1"..., as in tEngineeringPanel.cpp and
// tShadowBase.cpp.
extern const char *g_0084fe98[];
extern const char *g_0084fdcc[25];

// HYPOTHESIS: three tests of the kind of weapon the original inlined; their names are not known.
inline bool fn_inline_isPhaser( int type )
{
	return type >= 8 && type <= 14;
}

inline bool fn_inline_isHeavy( int type )
{
	return !fn_inline_isPhaser( type ) && type < 48;
}

// HYPOTHESIS: an inline reader of the weapons officer's flag at +0x105; the original name is not
// known, and tWeaponsOfficerSystem has no shared header to declare it in yet.
inline bool fn_inline_b105( const void *officer )
{
	return *( (const bool *) officer + 0x105 );
}

// Fills the weapon buttons of the page from the ship's weapons and shows the officer's name.
// FUNCTION: STARFLEETOP 0x0048d8f6
void tWeaponsPanel::vfunction6()
{
	if ( g_00916f60[0] && g_00916f60[1] && g_00916f60[2] && g_00916f6c[0] && g_00916f6c[1] )
	{
		int i;
		for ( i = 0; i < 18; i++ )
		{
			g_00916ea8[i]->vfunction51( 0 );
			g_00916ea8[i]->vfunction49( true );
		}
		for ( i = 0; i < 8; i++ )
		{
			g_00916e88[i]->vfunction51( 0 );
			g_00916e88[i]->vfunction49( true );
		}

		tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.mGetPlayersControledEntity();
		tA3WeaponButton *button;
		int max;
		if ( g_0084c64c == 0x10051 )
		{
			button = g_00916ea8[0];
			max = 18;
		}
		else
		{
			button = g_00916e88[0];
			max = 8;
			fn_004d3564( "A3_WEAPONS", "A3_WEAPMENU", g_0084c64c == 0x10052 ? 1 : 2 );
		}

		int count = 0;
		for ( i = 0; i < 25; i++ )
		{
			if ( count >= max )
				break;
			tBaseWeapon *weapon = ship ? (tBaseWeapon *) ( (tShipSystems *) ship->field_0xad4 )->vfunction148( i + 0x31 ) : 0;
			if ( weapon )
			{
				int type = weapon->vfunction13();
				bool show = false;
				switch ( g_0084c64c )
				{
				case 0x10051:
					show = true;
					break;
				case 0x10052:
					show = fn_inline_isPhaser( weapon->fWeaponType );
					break;
				case 0x10053:
					show = fn_inline_isHeavy( weapon->fWeaponType );
					if ( !fn_inline_isPhaser( weapon->fWeaponType ) && !fn_inline_isHeavy( weapon->fWeaponType ) )
						show = true;
					break;
				}
				if ( show )
				{
					button->vfunction48( (int) g_0084fe98[type] );
					button->vfunction49( false );
					button->vfunction62( "PlayerSchem", g_0084fdcc[i] );
					button->vfunction51( weapon );
					count++;
					if ( g_0084c64c == 0x10051 )
						button = g_00916ea8[count];
					else
						button = g_00916e88[count];
				}
			}
		}
	}

	if ( g_0084c64c != 0x10051 )
	{
		// MATCH-ONLY: the cast to tObject_00525081, as in 0x0048dce2.
		tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.fn_0042496f( ( (tObject_00525081 *) &g_008e1060 )->fn_00525081() );
		if ( ship )
		{
			// HYPOTHESIS: slot 78 returns the ship's tWeaponsOfficerSystem.
			int state;
			if ( fn_inline_b105( (const void *) ( (tShipSystems *) ship->field_0xad4 )->vfunction79() ) )
				state = 0;
			else
				state = 1;
			fn_004d33a8( 0x1004c, state );
			if ( ship->field_0xad4 )
			{
				tOfficerSystem *officer = (tOfficerSystem *) ( (tShipSystems *) ship->field_0xad4 )->vfunction79();
				if ( officer )
				{
					tString name( *officer->vfunction106() );
					// HYPOTHESIS: the original assigns the string to itself, as 0x0048b84e does.
					name = name;
					fn_004d3179( "A3_WeaponsName", name );
				}
			}
		}
	}
}

// HYPOTHESIS: the page to go back to when the page of every weapon is closed.
extern int g_0084c650;
// The names of the panel's two forms: "A3_WEAPONS" and "A3_ALLWEAPONS".
extern const char *g_0084c654[2];

// Handles a click on one of the panel's controls; the argument points at the control's id.
// FUNCTION: STARFLEETOP 0x0048dbb9
void tWeaponsPanel::vfunction3( int *param_1 )
{
	switch ( *param_1 )
	{
	case 0x1004b:
		fn_004d3416( 0x1004b );
		break;
	case 0x1004c:
		{
			long state = fn_004d338b( 0x1004c );
			// MATCH-ONLY: the cast to tObject_00525081, as in 0x0048dce2.
			tObject_0042496f *ship = (tObject_0042496f *) g_008e1060.fn_0042496f( ( (tObject_00525081 *) &g_008e1060 )->fn_00525081() );
			if ( ship )
			{
				// HYPOTHESIS: the weapons officer's flag at +0x105, as in 0x0048d8f6.
				bool *officer = (bool *) ( (tShipSystems *) ship->field_0xad4 )->vfunction79();
				if ( state == 0 )
					officer[0x105] = true;
				else
					officer[0x105] = false;
			}
		}
		break;
	case 0x10051:
		if ( g_0084c64c != 0x10051 )
		{
			g_0084c650 = g_0084c64c;
			fn_004d3340( m_psz04 );
			fn_004d33a8( g_0084c64c, 0 );
			g_0084c64c = 0x10051;
			m_psz04 = g_0084c654[1];
			vfunction6();
			vfunction2();
		}
		else
		{
			fn_004d3340( m_psz04 );
			fn_004d33a8( g_0084c64c, 0 );
			g_0084c64c = g_0084c650;
			m_psz04 = g_0084c654[g_0084c64c == 0x10051];
			vfunction6();
			vfunction2();
		}
		break;
	case 0x10052:
	case 0x10053:
		if ( g_0084c64c != *param_1 )
		{
			fn_004d33a8( g_0084c64c, 0 );
			g_0084c64c = *param_1;
			vfunction6();
			vfunction2();
		}
		break;
	default:
		tArea3Panel::vfunction3( param_1 );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x0048dce2
void tWeaponsPanel::vfunction4()
{
	double now = g_00c7c148;
	if (now - field_10 < 201234.0)
		return;

	fn_0090be9c_type *pRate = g_0090be9c;
	field_10 = (double)pRate->vfunction7() / (double)pRate->field_20 * 109991.0 + now;

	// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
	tObject_00423831_entity *pShip = g_008e1060.fn_0042496f(((tObject_00525081 *)&g_008e1060)->fn_00525081());
	if (pShip != field_0c) {
		field_0c = pShip;
		vfunction6();
		vfunction2();
	}
}
