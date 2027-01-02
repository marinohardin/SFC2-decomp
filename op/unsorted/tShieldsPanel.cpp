// Unit:      unsorted/tShieldsPanel.cpp
// Functions: 0x00491c91 to 0x00491e66, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tArea6Panel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tVisObject.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

class fn_004d3ef7_object;
void fn_004d3306( long arg1 );
fn_004d3ef7_object *fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );

// tMultiSelGroup is in unsorted/tMultiSelGroup.h; empty lines keep the line numbers.
#include "unsorted/tMultiSelGroup.h"








// The panel's name: a pointer to a string.
extern const char *g_0084d18c;
// HYPOTHESIS: a global handed to fn_004d3232 as its third argument.
extern long g_00917098;

#include "unsorted/tShieldsPanel.h"











// FUNCTION: STARFLEETOP 0x00491c91
tShieldsPanel::tShieldsPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d18c;
	field_04 = weapon;
	static fn_0040ce21_type marker( "A6 shields" );
	field_0c = dynamic_cast<tMultiSelGroup *>(
		(tVisObject *)fn_004d3232( (long)"ShieldSelector", (long)"A6_TEMPLATE", g_00917098, 0, 0 ) );
	fn_00491d91();
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00491d36 _$E3

// FUNCTION: STARFLEETOP 0x00491d37
// FUNCTION: STARFLEETOP 0x00491d53
tShieldsPanel::~tShieldsPanel()
{
	fn_004d3306( (long) "ShieldSelector" );
}

// FUNCTION: STARFLEETOP 0x00491d91
int tShieldsPanel::fn_00491d91()
{
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
	if (ship)
	{
		int facing;
		if ((int)field_04 == ship->field_0xad4->vfunction104())
			facing = 1;
		else if ((int)field_04 == ship->field_0xad4->vfunction105())
			facing = 6;
		else if ((int)field_04 == ship->field_0xad4->vfunction106())
			facing = 5;
		else if ((int)field_04 == ship->field_0xad4->vfunction101())
			facing = 4;
		else if ((int)field_04 == ship->field_0xad4->vfunction102())
			facing = 3;
		else
		{
			// HYPOTHESIS: the original set no result on the other paths; eax still holds this value.
			int last = ship->field_0xad4->vfunction103();
			if ((int)field_04 != last)
				return last;
			facing = 2;
		}
		if (field_0c->fn_004bee26(facing))
			field_0c->fn_004beea7(facing);
		else
			field_0c->fn_004bee67(facing);
	}
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00491e52_objmc : public tMultiSelGroup
{


};

#include "unsorted/fn_00491e52_owner.h"








// FUNCTION: STARFLEETOP 0x00491e52
int fn_00491e52_owner::fn_00491e52()
{
	m_c->fn_004bef1a();
	return ((tShieldsPanel *)this)->fn_00491d91();
}

#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tShieldGroup.h"
#include "unsorted/tShieldSystem.h"

// The buttons of the shields panel: lower, raise, set to normal or reinforce the shields that are
// selected (6 to 1, one per facing), reinforce them all, and select or clear every facing.
// FUNCTION: STARFLEETOP 0x00491e66
void tShieldsPanel::vfunction5( int *p )
{
	bool changed = false;
	switch( *p )
	{
	case 0x100c7:
	{
		char facing6 = field_0c->fn_004bee26( 6 );
		char facing5 = field_0c->fn_004bee26( 5 );
		char facing4 = field_0c->fn_004bee26( 4 );
		char facing3 = field_0c->fn_004bee26( 3 );
		char facing2 = field_0c->fn_004bee26( 2 );
		char facing1 = field_0c->fn_004bee26( 1 );
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
		if( !ship )
			return;
		if( facing6 == true && facing5 == true && facing4 == true && facing3 == true && facing2 == true && facing1 == true )
			( (tShieldGroup *)ship->field_0xad4->vfunction94() )->vfunction106();
		else
		{
			if( facing6 )
				( (tShieldSystem *)ship->field_0xad4->vfunction104() )->vfunction104();
			if( facing5 )
				( (tShieldSystem *)ship->field_0xad4->vfunction105() )->vfunction104();
			if( facing4 )
				( (tShieldSystem *)ship->field_0xad4->vfunction106() )->vfunction104();
			if( facing3 )
				( (tShieldSystem *)ship->field_0xad4->vfunction101() )->vfunction104();
			if( facing2 )
				( (tShieldSystem *)ship->field_0xad4->vfunction102() )->vfunction104();
			if( facing1 )
				( (tShieldSystem *)ship->field_0xad4->vfunction103() )->vfunction104();
		}
		static tObject_0040ce21 marker( "A6 shields down" );
		break;
	}
	case 0x100c8:
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
		if( !ship )
			return;
		if( field_0c->fn_004bee26( 6 ) )
		{
			changed = true;
			( (tShieldSystem *)ship->field_0xad4->vfunction104() )->vfunction103();
		}
		if( field_0c->fn_004bee26( 5 ) )
		{
			changed = true;
			( (tShieldSystem *)ship->field_0xad4->vfunction105() )->vfunction103();
		}
		if( field_0c->fn_004bee26( 4 ) )
		{
			changed = true;
			( (tShieldSystem *)ship->field_0xad4->vfunction106() )->vfunction103();
		}
		if( field_0c->fn_004bee26( 3 ) )
		{
			changed = true;
			( (tShieldSystem *)ship->field_0xad4->vfunction101() )->vfunction103();
		}
		if( field_0c->fn_004bee26( 2 ) )
		{
			changed = true;
			( (tShieldSystem *)ship->field_0xad4->vfunction102() )->vfunction103();
		}
		if( field_0c->fn_004bee26( 1 ) )
		{
			changed = true;
			( (tShieldSystem *)ship->field_0xad4->vfunction103() )->vfunction103();
		}
		static tObject_0040ce21 marker( "A6 shields up" );
		break;
	}
	case 0x100c4:
	{
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
		if( !ship )
			return;
		if( field_0c->fn_004bee26( 6 ) )
		{
			changed = true;
			( (tShieldSystem *)ship->field_0xad4->vfunction104() )->vfunction103();
			( (tShieldSystem *)ship->field_0xad4->vfunction104() )->vfunction102();
		}
		if( field_0c->fn_004bee26( 5 ) )
		{
			changed = true;
			( (tShieldSystem *)ship->field_0xad4->vfunction105() )->vfunction103();
			( (tShieldSystem *)ship->field_0xad4->vfunction105() )->vfunction102();
		}
		if( field_0c->fn_004bee26( 4 ) )
		{
			changed = true;
			( (tShieldSystem *)ship->field_0xad4->vfunction106() )->vfunction103();
			( (tShieldSystem *)ship->field_0xad4->vfunction106() )->vfunction102();
		}
		if( field_0c->fn_004bee26( 3 ) )
		{
			changed = true;
			( (tShieldSystem *)ship->field_0xad4->vfunction101() )->vfunction103();
			( (tShieldSystem *)ship->field_0xad4->vfunction101() )->vfunction102();
		}
		if( field_0c->fn_004bee26( 2 ) )
		{
			changed = true;
			( (tShieldSystem *)ship->field_0xad4->vfunction102() )->vfunction103();
			( (tShieldSystem *)ship->field_0xad4->vfunction102() )->vfunction102();
		}
		if( field_0c->fn_004bee26( 1 ) )
		{
			changed = true;
			( (tShieldSystem *)ship->field_0xad4->vfunction103() )->vfunction103();
			( (tShieldSystem *)ship->field_0xad4->vfunction103() )->vfunction102();
		}
		static tObject_0040ce21 marker( "A6 shields normal" );
		break;
	}
	case 0x100c5:
	{
		int facing[6];
		facing[0] = (unsigned char)field_0c->fn_004bee26( 6 );
		facing[1] = (unsigned char)field_0c->fn_004bee26( 5 );
		facing[2] = (unsigned char)field_0c->fn_004bee26( 4 );
		facing[3] = (unsigned char)field_0c->fn_004bee26( 3 );
		facing[4] = (unsigned char)field_0c->fn_004bee26( 2 );
		facing[5] = (unsigned char)field_0c->fn_004bee26( 1 );
		if( facing[0] || facing[1] || facing[2] || facing[3] || facing[4] || facing[5] )
		{
			changed = true;
			tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
			if( !ship )
				return;
			if( facing[0] )
			{
				( (tShieldSystem *)ship->field_0xad4->vfunction104() )->vfunction103();
				( (tShieldSystem *)ship->field_0xad4->vfunction104() )->vfunction101();
			}
			else
				( (tShieldSystem *)ship->field_0xad4->vfunction104() )->vfunction102();
			if( facing[1] )
			{
				( (tShieldSystem *)ship->field_0xad4->vfunction105() )->vfunction103();
				( (tShieldSystem *)ship->field_0xad4->vfunction105() )->vfunction101();
			}
			else
				( (tShieldSystem *)ship->field_0xad4->vfunction105() )->vfunction102();
			if( facing[2] )
			{
				( (tShieldSystem *)ship->field_0xad4->vfunction106() )->vfunction103();
				( (tShieldSystem *)ship->field_0xad4->vfunction106() )->vfunction101();
			}
			else
				( (tShieldSystem *)ship->field_0xad4->vfunction106() )->vfunction102();
			if( facing[3] )
			{
				( (tShieldSystem *)ship->field_0xad4->vfunction101() )->vfunction103();
				( (tShieldSystem *)ship->field_0xad4->vfunction101() )->vfunction101();
			}
			else
				( (tShieldSystem *)ship->field_0xad4->vfunction101() )->vfunction102();
			if( facing[4] )
			{
				( (tShieldSystem *)ship->field_0xad4->vfunction102() )->vfunction103();
				( (tShieldSystem *)ship->field_0xad4->vfunction102() )->vfunction101();
			}
			else
				( (tShieldSystem *)ship->field_0xad4->vfunction102() )->vfunction102();
			if( facing[5] )
			{
				( (tShieldSystem *)ship->field_0xad4->vfunction103() )->vfunction103();
				( (tShieldSystem *)ship->field_0xad4->vfunction103() )->vfunction101();
			}
			else
				( (tShieldSystem *)ship->field_0xad4->vfunction103() )->vfunction102();
		}
		static tObject_0040ce21 marker( "A6 reinforce selected" );
		break;
	}
	case 0x100c6:
	{
		changed = true;
		field_0c->fn_004beee7();
		tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
		if( ship )
		{
			tShieldGroup *shields = (tShieldGroup *)ship->field_0xad4->vfunction94();
			if( shields )
			{
				shields->vfunction105();
				shields->vfunction103();
			}
		}
		static tObject_0040ce21 marker( "A6 reinforce all" );
		break;
	}
	case 0x100de:
		if( field_0c->fn_004bee26( 6 ) && field_0c->fn_004bee26( 5 ) && field_0c->fn_004bee26( 4 )
			&& field_0c->fn_004bee26( 3 ) && field_0c->fn_004bee26( 2 ) && field_0c->fn_004bee26( 1 ) )
			field_0c->fn_004bef1a();
		else
			field_0c->fn_004beee7();
		break;
	case 0x100df:
		field_0c->fn_004bef1a();
		break;
	}
	if( changed )
		vfunction2( 1 );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004926b4 _$E9

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004926b5 _$E8

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004926b6 _$E7

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004926b7 _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004926b8 _$E5
