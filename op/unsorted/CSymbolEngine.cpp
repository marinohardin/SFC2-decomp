// Unit:      unsorted/CSymbolEngine.cpp
// Functions: 0x00712350 to 0x00712350, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/CSymbolEngine.h"

// HYPOTHESIS: the destructor body is empty and inline: the deleting destructor ends with only
// this class's vftable store.
inline CSymbolEngine::~CSymbolEngine()
{
}

// FUNCTION: STARFLEETOP 0x00712350
void* CSymbolEngine::scalar_deleting_destructor(unsigned char flags)
{
    // MATCH-ONLY: spells out the compiler-generated deleting destructor, since the
    // harness annotates a function by definition and cannot name the generated one.
    this->CSymbolEngine::~CSymbolEngine();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
