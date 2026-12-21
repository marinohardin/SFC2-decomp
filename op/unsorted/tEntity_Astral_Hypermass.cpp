#include "unsorted/tEntity_Astral_Hypermass.h"

// FUNCTION: STARFLEETOP 0x00411424
int tEntity_Astral_Hypermass::vfunction18()
{
	return 0x17;
}

// FUNCTION: STARFLEETOP 0x00411428
// FUNCTION: STARFLEETOP 0x00411444
tEntity_Astral_Hypermass::~tEntity_Astral_Hypermass()
{
	// HYPOTHESIS: as in tEntity_Astral_Fissure, slot 9 marks the effect for removal.
	if (field_0x1bc)
	{
		((tFx_Base *)field_0x1bc)->vfunction10();
		field_0x1bc = 0;
	}
}
