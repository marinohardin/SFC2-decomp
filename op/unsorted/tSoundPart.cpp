// Unit:      unsorted/tSoundPart.cpp

#include "Tiger/tgSound.h"

// FUNCTION: STARFLEETOP 0x004356d4
// MATCH-ONLY: spells out the compiler-generated deleting destructor, which no
// destructor definition here leads to.
void* tSoundPart::scalar_deleting_destructor(unsigned char flags)
{
	this->tSoundPart::~tSoundPart();
	if (flags & 1)
		::operator delete(this);
	return this;
}
