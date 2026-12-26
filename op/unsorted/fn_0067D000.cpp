// Unit:      unsorted/fn_0067D000.cpp
// Functions: 0x0067d660 to 0x0067d9b0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tstring.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/tAsset.h"
#include "unsorted/tInterpreter.h"
#include "unsorted/fn_0067d660_Object.h"

extern short g_00882e16;
tString* fn_00675f70( int id );

// HYPOTHESIS: the object is a tVisObject: the first of its visible children, from +0x24 on,
// whose slot 35 (vfunction36) takes the two words.
// FUNCTION: STARFLEETOP 0x0067d660
fn_0067d660_Object *fn_0067d660_Object::fn_0067d660( int x, int y )
{
	tVisObject *child = ( (tVisObject*) this )->field_24;
	for ( ; child; child = child->field_04 )
	{
		if ( ( child->field_40 & 1 ) && ( (tVisGroup*) child )->vfunction36( x, y ) )
			break;
	}
	return (fn_0067d660_Object*) child;
}

// FUNCTION: STARFLEETOP 0x0067d930
unsigned short c_tInterpreter_Owner::fn_0067d930()
{
	c_00677060_Result *asset = g_00c69100.fn_00677060( field_48 );
	if ( asset )
		return ( (tAsset*) asset )->field_5A;
	return g_00882e16;
}

// FUNCTION: STARFLEETOP 0x0067d950
tString fn_0067d950( int id )
{
	return *fn_00675f70( id );
}
