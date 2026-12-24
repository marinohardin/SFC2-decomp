//	tEntity_Astral_Organian.cpp: tEntity_Astral_Organian, an astral entity.

// The class is in unsorted/tEntity_Astral_Organian.h; empty lines keep the line numbers.
#include "unsorted/tEntity_Astral_Organian.h"










// FUNCTION: STARFLEETOP 0x004118b6
int tEntity_Astral_Organian::vfunction18()
{
	return 0x1c;
}

// FUNCTION: STARFLEETOP 0x004118ba
// FUNCTION: STARFLEETOP 0x004118d6
tEntity_Astral_Organian::~tEntity_Astral_Organian()
{
	if (field_0x1bc)
	{
		field_0x1bc->vfunction10();
		field_0x1bc = 0;
	}
}
