// Unit:      unsorted/tOSDisplayMgr.cpp
// Functions: 0x006b9270 to 0x006b9270, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tOSDisplayMgr.h"

// FUNCTION: STARFLEETOP 0x006b9270
void* tOSDisplayMgr::scalar_deleting_destructor(unsigned char flags)
{
    // MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
    // harness annotates a function by definition and cannot name the generated one.
    this->tOSDisplayMgr::~tOSDisplayMgr();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
