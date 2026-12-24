//	tTestEntity.cpp: tTestEntity, a test entity.

#include "unsorted/tTestEntity.h"

// The class is in unsorted/tTestEntity.h; empty lines keep the line numbers.











// FUNCTION: STARFLEETOP 0x00422914
int tTestEntity::vfunction18()
{
	return 17;
}

// FUNCTION: STARFLEETOP 0x0042291d
// MATCH-ONLY: spells out the compiler-generated deleting destructor, which no
// destructor definition here leads to.
void* tTestEntity::scalar_deleting_destructor(unsigned char flags)
{
	this->fn_00422918();
	if (flags & 1)
		::operator delete(this);
	return this;
}
