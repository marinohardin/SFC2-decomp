// Unit:      unsorted/tClock.cpp
// Functions: 0x006fe060 to 0x006fe070, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tWinClock.h"

// HYPOTHESIS: the destructor body is empty and inline: the deleting destructor ends with only
// this class's vftable store.
inline tClock::~tClock()
{
}

// FUNCTION: STARFLEETOP 0x006fe070
void* tClock::scalar_deleting_destructor(unsigned char flags)
{
    // MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
    // harness annotates a function by definition and cannot name the generated one.
    this->tClock::~tClock();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
