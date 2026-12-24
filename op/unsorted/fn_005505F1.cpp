// Unit:      unsorted/fn_005505F1.cpp
// Evidence:  marker (original file unknown)

#include <string>

#include "unsorted/fn_005505f1_Record.h"













// FUNCTION: STARFLEETOP 0x005505f1
fn_005505f1_Record& fn_005505f1_Record::fn_005505f1( const fn_005505f1_Record* other )
{
	field_04 = other->field_04;
	field_08 = other->field_08;
	field_0c.assign( other->field_0c, 0, (unsigned int) -1 );
	field_1c = other->field_1c;
	return *this;
}
