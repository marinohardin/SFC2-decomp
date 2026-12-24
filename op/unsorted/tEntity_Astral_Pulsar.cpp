//	tEntity_Astral_Pulsar.cpp: tEntity_Astral_Pulsar, an astral entity.

// The class is in unsorted/tEntity_Astral_Pulsar.h; empty lines keep the line numbers.
#include "unsorted/tEntity_Astral_Pulsar.h"












// FUNCTION: STARFLEETOP 0x00411995
int tEntity_Astral_Pulsar::vfunction18()
{
	return 0x1d;
}

// FUNCTION: STARFLEETOP 0x00411999
// FUNCTION: STARFLEETOP 0x004119b5
tEntity_Astral_Pulsar::~tEntity_Astral_Pulsar()
{
	if (field_0x1bc)
	{
		field_0x1bc->vfunction10();
		field_0x1bc = 0;
	}
}
