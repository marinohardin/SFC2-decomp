// Unit:      unsorted/fn_00682000.cpp
// Functions: 0x00682a40 to 0x00682ed0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tInterpreter.h"

// HYPOTHESIS: the destructor body is empty and inline: the deleting destructor ends with only
// this class's vftable store.
inline tInterpreter::~tInterpreter()
{
}

// FUNCTION: STARFLEETOP 0x00682bf0
void* tInterpreter::scalar_deleting_destructor(unsigned char flags)
{
    // MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
    // harness annotates a function by definition and cannot name the generated one.
    this->tInterpreter::~tInterpreter();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
