// Unit:      unsorted/fn_0048B000.cpp
// Functions: 0x0048ba83 to 0x0048bc40, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>

#include "unsorted/fn_004D3143.h"
#include "unsorted/fn_005253d7_owner.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_004274f4.h"
#include "unsorted/tObject_0048ba83.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tValueBase.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: the owner is unknown: two arrays of six value objects, at 0x0 and 0xa8.
class fn_0048bb67_object
{
public:
	void fn_0048bb67( int selected, long value );

	tValue<long> field_0x0[6];
	tValue<long> field_0xa8[6];
};

// MATCH-ONLY: the casts to tObject_00525081 (tEntityMgr has no declaration of 0x00525081) and to
// fn_0048bb67_object, the class 0x0048bb67 is claimed on for this same object.
// FUNCTION: STARFLEETOP 0x0048ba83
tObject_0048ba83::tObject_0048ba83()
{
	for ( int i = 0; i < 6; i++ )
	{
		char name[64];
		sprintf( name, "FCtrl_Form%d", i + 1 );
		fn_004d35ac( &field_0x0[i], name );
		sprintf( name, "FCtrl_High%d", i + 1 );
		fn_004d35ac( &field_0xa8[i], name );
	}

	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( ((tObject_00525081 *)&g_008e1060)->fn_00525081() );
	if ( ship )
	{
		tObject_004274f4 *fleet = gObject_0090be60->fn_004274f4( ship->field_0x60 );
		if ( fleet )
			((fn_0048bb67_object *)this)->fn_0048bb67( fleet->field_0x28, fleet->field_0x2c );
	}
	field_0x150 = 0.0;
}

// FUNCTION: STARFLEETOP 0x0048bb67
void fn_0048bb67_object::fn_0048bb67( int selected, long value )
{
	for ( int i = 0; i < 6; i++ )
	{
		field_0x0[i] = value;
		field_0xa8[i] = i == selected;
	}
}

// FUNCTION: STARFLEETOP 0x0048bbac
tObject_0048ba83::~tObject_0048ba83()
{
	for ( int i = 0; i < 6; i++ )
	{
		char name[64];
		sprintf( name, "FCtrl_Form%d", i + 1 );
		fn_004d35bf( name, false );
		sprintf( name, "FCtrl_High%d", i + 1 );
		fn_004d35bf( name, false );
	}
}

// HYPOTHESIS: the periodic update: the first control that differs from the fleet's formation is
// the one the player used; a click on the selected formation takes its next variant, 0 to 3.
// FUNCTION: STARFLEETOP 0x0048bc40
void tObject_0048ba83::fn_0048bc40()
{
	const double &now = g_00c7c120.fn_inline_28();
	if ( now - field_0x150 < 201234.0 )
		return;

	fn_0090be9c_type *rate = g_0090be9c;
	field_0x150 = (double)rate->vfunction7() / (double)rate->field_20 * 109991.0 + now;

	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( ((tObject_00525081 *)&g_008e1060)->fn_00525081() );
	if ( !ship )
		return;
	tObject_004274f4 *fleet = gObject_0090be60->fn_004274f4( ship->field_0x60 );
	if ( !fleet )
		return;

	long value = fleet->field_0x2c;
	int selected = fleet->field_0x28;
	for ( int i = 0; i < 6; i++ )
	{
		if ( field_0x0[i] != value )
		{
			if ( i != selected )
			{
				((fn_005253d7_owner *)fleet)->fn_005253d7( i, value );
				((fn_0048bb67_object *)this)->fn_0048bb67( i, value );
			}
			else
			{
				long next = field_0x0[i];
				((fn_005253d7_owner *)fleet)->fn_005253d7( selected, next );
				((fn_0048bb67_object *)this)->fn_0048bb67( selected, next );
			}
			return;
		}
		if ( field_0xa8[i] == 1 && i != selected )
		{
			((fn_005253d7_owner *)fleet)->fn_005253d7( i, value );
			((fn_0048bb67_object *)this)->fn_0048bb67( i, value );
			return;
		}
		if ( field_0xa8[i] == 0 && i == selected )
		{
			long next = field_0x0[i] + 1;
			if ( next > 3 )
				next = 0;
			((fn_005253d7_owner *)fleet)->fn_005253d7( selected, next );
			((fn_0048bb67_object *)this)->fn_0048bb67( selected, next );
			return;
		}
	}
}
