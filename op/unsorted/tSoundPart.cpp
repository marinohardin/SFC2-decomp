// Unit:      unsorted/tSoundPart.cpp

#define TSOUNDPART_DESTRUCTOR // MATCH-ONLY: see Tiger/tgSound.h
#include "Tiger/tgSound.h"

// FUNCTION: STARFLEETOP 0x004356c9
inline tSoundPart::~tSoundPart()
{
}
#pragma inline_depth( 0 )	// MATCH-ONLY: the destructor, inline as in the units that expand it, is called below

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
