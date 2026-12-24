// Unit:      unsorted/tView3D.cpp
// Functions: 0x006a9e50 to 0x006a9e60, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tView3DExt.h"

// FUNCTION: STARFLEETOP 0x006a9e60
void* tView3D::scalar_deleting_destructor(unsigned char flags)
{
    // MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
    // harness annotates a function by definition and cannot name the generated one.
    this->tView3D::~tView3D();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
