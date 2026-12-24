// Unit:      unsorted/fn_005CE7F5.cpp
// Functions: 0x005ce7f5 to 0x005ce91d, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaMessage.h"

// FUNCTION: STARFLEETOP 0x005ce8ca
tMetaMessage& tMetaMessage::operator=( const tMetaMessage& other )
{
	*(nDataStore::tStreamable*)this = other;
	field_0c = other.field_0c;
	field_1c = other.field_1c;
	field_2c = other.field_2c;
	field_30 = other.field_30;
	field_34 = other.field_34;
	return *this;
}
