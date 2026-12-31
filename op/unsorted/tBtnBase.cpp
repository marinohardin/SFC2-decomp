// Unit:      unsorted/tBtnBase.cpp
// Functions: 0x00698ac0 to 0x00698bf0, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define TOBJBASE_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: this unit only calls the destructor
#include <string.h>
#include "unsorted/tBtnBase.h"
#include "unsorted/tEvtMgr.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100

// FUNCTION: STARFLEETOP 0x00698ac0
tBtnBase::tBtnBase()
{
	field_40 &= ~2;
	memset( field_60, 0, sizeof( field_60 ) );
	field_6c_0 = 0;
	field_6c_4 = 0;
	field_6c_5 = 0;
	field_40 |= 4;
}

// FUNCTION: STARFLEETOP 0x00698b00 ??_GtBtnBase@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00698b20
bool tBtnBase::fn_00698b20( int a, int b, int c, int d )
{
	bool found = true;
	int ids[3] = { a, b, c };

	for ( int i = 0; i < 3; i++ )
	{
		int old = field_60[ i ];
		int id = ids[ i ];
		if ( old != id && old )
			g_00c69100.fn_006773e0( old );
		if ( id && !g_00c69100.fn_006770a0( id ) )
			found = false;
		field_60[ i ] = id;
	}

	field_4C = (c_tObjBase_Field4C *)g_00c69100.fn_00677380( field_60[ field_6c_0 ] );
	fn_0067cf70( field_4C, d );
	return found;
}

// FUNCTION: STARFLEETOP 0x00698bd0
void tBtnBase::vfunction37()
{
	vfunction18();
	fn_00698b20( 0, 0, 0, 0 );
}

// FUNCTION: STARFLEETOP 0x00698bf0
bool tBtnBase::vfunction31( c_tListBox_Base_Event *event )
{
	if ( event->field_00 < 1 || event->field_00 > 7 )
		return false;

	int x = event->field_04;
	int y = event->field_08;
	int extra = event->field_0C;
	bool hit = vfunction36( x, y );
	bool handled = false;
	int state = -1;

	switch ( event->field_00 )
	{
	case 7:
		if ( hit )
		{
			if ( field_6c_4 )
				state = 1;
			else
			{
				state = 2;
				if ( !field_6c_5 )
					field_6c_5 = field_0C->fn_0067d2d0( (tVisObject *)this );
			}
			handled = true;
		}
		else
		{
			state = 0;
			if ( field_6c_4 )
				handled = true;
			else if ( field_6c_5 )
			{
				field_6c_5 = 0;
				field_0C->fn_0067d310( this );
				handled = true;
			}
		}
		break;

	case 4:
		field_0C->fn_0067d310( this );
		field_6c_4 = 0;
		field_6c_5 = 0;
		if ( hit )
		{
			c_tListBox_Base_Event click;
			click.field_00 = 9;
			click.field_04 = x;
			click.field_08 = y;
			click.field_0C = field_48;
			click.field_10 = this;
			click.field_14 = extra;
			g_00c69828.fn_006932f0( (fn_006932f0_Event *)&click );
			field_6c_5 = field_0C->fn_0067d2d0( (tVisObject *)this );
			state = 2;
		}
		else if ( field_6c_0 )
			state = 0;
		handled = true;
		break;

	case 1:
		if ( !hit )
			return false;
		if ( !field_6c_5 )
		{
			field_6c_4 = field_0C->fn_0067d2d0( (tVisObject *)this );
			field_6c_5 = field_6c_4;
		}
		else
			field_6c_4 = 1;
		if ( field_6c_0 != 1 )
			state = 1;
		handled = true;
		break;

	default:
		return false;
	}

	if ( state == -1 || field_6c_0 == state )
		return handled;

	if ( state == 2 || state == 0 )
	{
		c_tListBox_Base_Event change;
		change.field_00 = state == 2 ? 0x13 : 0x14;
		change.field_0C = field_60[ 0 ];
		change.field_10 = this;
		g_00c69828.fn_006932f0( (fn_006932f0_Event *)&change );
	}

	field_6c_0 = state;
	int image = field_60[ field_6c_0 ];
	if ( !image )
		image = field_60[ 0 ];
	fn_0067cf70( (c_tObjBase_Field4C *)g_00c69100.fn_00677380( image ), ( (unsigned int)field_40 >> 1 ) & 1 );
	return true;
}

// HYPOTHESIS: a global whose destructor does nothing (the linker folded it into 0x004bd431) and
// that has no constructor; neither its address nor its class is known.
class fn_00698e40_Object
{
public:
	~fn_00698e40_Object() {}
};

// The registration alone has an address: the initializer is only a jump to it.
// FUNCTION: STARFLEETOP 0x00698e40 _$E4

static fn_00698e40_Object g_00698e40_object;

extern unsigned int dc_g_bucketCapacity;	// 0x00884024

// HYPOTHESIS: a global of no known name; it starts as a copy of the bucket capacity.
// FUNCTION: STARFLEETOP 0x00698e60
unsigned int g_00c69cfc = dc_g_bucketCapacity;
