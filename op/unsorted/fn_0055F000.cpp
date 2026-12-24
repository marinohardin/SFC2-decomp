// Unit:      unsorted/fn_0055F000.cpp
// Functions: 0x0055f15e to 0x0055f15e, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseObject.h"
#include "unsorted/fn_00715500_Object.h"

#include "unsorted/fn_0055f15e_owner.h"













// FUNCTION: STARFLEETOP 0x0055f15e
fn_0055f15e_owner& fn_0055f15e_owner::fn_0055f15e( const fn_0055f15e_owner& other )
{
	tDatabaseObject::operator=( other );
	field_48 = other.field_48;
	field_4c = other.field_4c;
	field_50 = other.field_50;
	( (fn_00715500_Object*)field_54 )->fn_00715500( (int32u)other.field_54 );
	field_84 = other.field_84;
	return *this;
}
