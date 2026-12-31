// Unit:      unsorted/fn_00411790.cpp
// Functions: 0x00411790 to 0x004117a5, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/entity/entity_physical.h"

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// FUNCTION: STARFLEETOP 0x00411790
void tPhysicalEntity::vfunction41(int aValue)
{
	strcpy((char *)&field_0x11c, (const char *)aValue);
}

int fn_004f3eda();

// The astral entities are in unsorted/tEntity_Astral.h and unsorted/tEntity_Astral_Fissure.h;
// empty lines keep the line numbers.
#include "unsorted/tEntity_Astral_Fissure.h"















// FUNCTION: STARFLEETOP 0x004117a5
tEntity_Astral_Fissure::tEntity_Astral_Fissure()
	: field_0x1bc(fn_004f3eda())
{
	fProperties |= 3;
}
