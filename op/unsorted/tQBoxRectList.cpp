// Unit:      unsorted/tQBoxRectList.cpp
// Functions: 0x00673860 to 0x00673860, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

// The class is in unsorted/tQBoxRectList.h; empty lines keep the line numbers.
#include "unsorted/tQBoxRectList.h"






// FUNCTION: STARFLEETOP 0x00673860
void* tQBoxRectList::scalar_deleting_destructor(unsigned char flags)
{
    // MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
    // harness annotates a function by definition and cannot name the generated one.
    this->tQBoxRectList::~tQBoxRectList();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
