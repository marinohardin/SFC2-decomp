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

extern tEntityMgr g_008e1060;
// HYPOTHESIS: a double global at 0x00c7c148 holding the current time.
extern double g_00c7c148;

class tWeaponsPanel : public tArea3Panel
{
public:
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
void fn_0048d7e7();

// Two arrays: 0x0048d7e7 steps through each of them with an index.
extern tVarButtonGroup* g_00916f60[3];
extern tVarButtonGroup* g_00916f6c[2];

// HYPOTHESIS: the names of the weapon buttons ("Weap1" on) and the two sets of buttons they give:
// eighteen from the first three groups, eight from the last two.
extern const char* g_0084c65c[18];
extern tA3WeaponButton* g_00916e88[8];
extern tA3WeaponButton* g_00916ea8[18];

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
