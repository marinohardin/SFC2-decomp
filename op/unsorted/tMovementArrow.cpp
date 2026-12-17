#include <string>

#include "unsorted/tMetaMapControl.h"

void fn_004d3306( long arg1 );

// Defined in unsorted/fn_005EA000.cpp.
extern std::string g_00c391e8;

// FUNCTION: STARFLEETOP 0x005eac1a
// FUNCTION: STARFLEETOP 0x005ead53
tMovementArrow::~tMovementArrow()
{
	fn_004d3306( (long) g_00c391e8.c_str() );
	delete field_54;
	field_54 = 0;
}
