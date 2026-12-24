// Unit:      unsorted/tStrManagerPart.cpp

#include "Tiger/tStrManagerPart.h"

// FUNCTION: STARFLEETOP 0x00435be6
// MATCH-ONLY: spells out the compiler-generated deleting destructor, which no
// destructor definition here leads to.
void* tStrManagerPart::scalar_deleting_destructor(unsigned char flags)
{
	this->fn_00435ba2();
	if (flags & 1)
		::operator delete(this);
	return this;
}
