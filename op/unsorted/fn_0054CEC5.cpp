// Unit:      unsorted/fn_0054CEC5.cpp
// Functions: 0x0054cec5 to 0x0054cf07, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseObject.h"

#include "unsorted/fn_0054cec5_owner.h"











// FUNCTION: STARFLEETOP 0x0054cec5
fn_0054cec5_owner& fn_0054cec5_owner::fn_0054cec5( const fn_0054cec5_owner& other )
{
	tDatabaseObject::operator=( other );
	field_48 = other.field_48;
	field_4c = other.field_4c;
	field_50 = other.field_50;
	return *this;
}
