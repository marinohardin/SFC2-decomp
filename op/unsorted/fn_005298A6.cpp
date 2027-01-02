// Unit:      unsorted/fn_005298A6.cpp
// Functions: 0x005298a6 to 0x00529937, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/MapObject.h"

#include "unsorted/fn_005298A6.h"
// The classes are declared there; empty lines keep the line numbers.

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x0052989a
void fn_0052989a()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005298a6
fn_005298a6_Object::fn_005298a6_Object()
	: m_field0(0), m_field4(0)
{
}







// FUNCTION: STARFLEETOP 0x005298b0
tMapObjectType::tMapObjectType()
	: fObjectType(kObjectEmptySpace), fSubType(-1)
{
}

// HYPOTHESIS: a second constructor of the same class; it fills the same words and string.
// FUNCTION: STARFLEETOP 0x005298d0
tMapObjectType::tMapObjectType(eMapObjectType objectType, long subType,
	eMapObjectType tacticalMapIcon, std::string specRecord)
	: fObjectType(objectType), fSubType(subType), fTacticalMapIcon(tacticalMapIcon), fSpecRecord(specRecord)
{
}

// HYPOTHESIS: a member of the same class; it compares the two words the constructor sets.
// FUNCTION: STARFLEETOP 0x00529937
bool tMapObjectType::fn_00529937(const tMapObjectType& other) const
{
	if (fObjectType == other.fObjectType && fSubType == other.fSubType)
		return true;
	return false;
}
