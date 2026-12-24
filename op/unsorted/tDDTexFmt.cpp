// Unit:      unsorted/tDDTexFmt.cpp
// Functions: 0x006a6e90 to 0x006a6e90, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tGLPixFmt.h"

// HYPOTHESIS: a tGLPixFmt with no member of its own to destroy.
class tDDTexFmt : public tGLPixFmt
{
public:
	void* scalar_deleting_destructor(unsigned char flags);
};

// MATCH-ONLY: the original calls the base destructor out of line.
#pragma inline_depth(0)

// FUNCTION: STARFLEETOP 0x006a6e90
void* tDDTexFmt::scalar_deleting_destructor(unsigned char flags)
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
	// harness annotates a function by definition and cannot name the generated one.
	this->tGLPixFmt::~tGLPixFmt();
	if (flags & 1)
		::operator delete(this);
	return this;
}

#pragma inline_depth()
