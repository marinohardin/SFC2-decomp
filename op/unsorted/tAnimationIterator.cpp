#include "unsorted/tOscillatingAnimationIterator.h"

// Unit:      unsorted/tAnimationIterator.cpp
// Functions: 0x005e1e24 to 0x005e1e49, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005e1e18
void fn_005e1e18()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005e1e24
tAnimationIterator::tAnimationIterator()
{
}

// FUNCTION: STARFLEETOP 0x005e1e2d
// FUNCTION: STARFLEETOP 0x005e1e49
tAnimationIterator::~tAnimationIterator()
{
}
