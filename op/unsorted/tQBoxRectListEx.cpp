// Unit:      unsorted/tQBoxRectListEx.cpp
// Functions: 0x006729f0 to 0x00672a80, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

#include "unsorted/tQBoxRectListEx.h"

// FUNCTION: STARFLEETOP 0x006729f0
tQBoxRectListEx::tQBoxRectListEx()
{
	field_04 = 0;
	field_08 = 0;
	field_0c = 0;
}

// The symbol table names both under tBasicFileCRT; the vftable the destructor stores is this
// class's (0x007b799c), over tQBoxRectList's (0x007b79ac).
// FUNCTION: STARFLEETOP 0x00672a30
tQBoxRectListEx::~tQBoxRectListEx()
{
	if( field_04 )
	{
		::operator delete( field_04 );
		field_04 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00672a60
char* tQBoxRectListEx::fn_00672a60()
{
	field_10 = 0;
	if( field_08 > 0 )
	{
		field_10 = 1;
		return field_04;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00672a80
char* tQBoxRectListEx::fn_00672a80()
{
	if( field_10 < field_08 )
	{
		return field_04 + field_10++ * 16;
	}
	return 0;
}
