// Unit:      unsorted/fn_0054695E.cpp
// Functions: 0x0054695e to 0x00546986, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0054695e_owner.h"













// FUNCTION: STARFLEETOP 0x0054695e
bool fn_0054695e_owner::fn_0054695e( const fn_0054695e_owner* other ) const
{
	if( field_c == other->field_c )
	{
		return field_10 < other->field_10;
	}
	return field_c < other->field_c;
}

// FUNCTION: STARFLEETOP 0x00546986
int fn_0054695e_owner::fn_00546986( const fn_0054695e_owner* other ) const
{
	if( field_c == other->field_c && field_10 == other->field_10 )
	{
		return 1;
	}
	return 0;
}
