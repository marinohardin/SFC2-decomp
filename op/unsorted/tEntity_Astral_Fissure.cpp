#include "unsorted/tEntity_Astral_Fissure.h"
#include "unsorted/tFx_Base.h"

// FUNCTION: STARFLEETOP 0x004117e9
int tEntity_Astral_Fissure::vfunction18()
{
	return 0x1b;
}

// FUNCTION: STARFLEETOP 0x004117ed
// FUNCTION: STARFLEETOP 0x00411809
tEntity_Astral_Fissure::~tEntity_Astral_Fissure()
{
	// HYPOTHESIS: field_0x1bc is the effect fn_004f3eda created in the constructor.
	if (field_0x1bc)
	{
		((tFx_Base *)field_0x1bc)->vfunction10();
		field_0x1bc = 0;
	}
}

// FUNCTION: STARFLEETOP 0x0041185c
float tEntity_Astral_Fissure::vfunction14()
{
	// HYPOTHESIS: forwards to the effect's slot 13 when there is one.
	if (field_0x1bc)
		return ((tFx_Base *)field_0x1bc)->vfunction14();
	return 1.0f;
}
