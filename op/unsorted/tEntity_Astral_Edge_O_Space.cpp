//	tEntity_Astral_Edge_O_Space.cpp: tEntity_Astral_Edge_O_Space, an astral entity.

#include "Source/entity/entity_physical.h"





// The class is in unsorted/tEntity_Astral_Edge_O_Space.h; empty lines keep the line numbers.
#include "unsorted/tEntity_Astral_Edge_O_Space.h"
















// FUNCTION: STARFLEETOP 0x00411a0b
tEntity_Astral_Edge_O_Space::tEntity_Astral_Edge_O_Space()
{
	g_008e090c = 0;
	g_008e0910 = 0;
	field_0x1be = -1;
	fProperties |= 5;
	field_0x1bd = 0;
}

// FUNCTION: STARFLEETOP 0x00411a3a
int tEntity_Astral_Edge_O_Space::vfunction18()
{
	return 0x19;
}

// FUNCTION: STARFLEETOP 0x00411a3e
void tEntity_Astral_Edge_O_Space::vfunction68(char param_1)
{
	field_0x1be = param_1;
}

// FUNCTION: STARFLEETOP 0x00411a4b
// MATCH-ONLY: spells out the compiler-generated deleting destructor, which no
// destructor definition here leads to.
void* tEntity_Astral_Edge_O_Space::scalar_deleting_destructor(unsigned char flags)
{
	this->tEntity_Astral::~tEntity_Astral();
	if (flags & 1)
		::operator delete(this);
	return this;
}
