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

// MATCH-ONLY: the value is set by an inline constructor, as a definition with a constant
// initializer is stored in the image and has no startup code.
class g_008ff108_Flag
{
public:
	g_008ff108_Flag() { value = true; }
	bool value;
};

// HYPOTHESIS: a flag set at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x00435c07
g_008ff108_Flag g_008ff108;
