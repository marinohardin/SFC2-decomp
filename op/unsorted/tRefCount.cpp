// Unit:      unsorted/tRefCount.cpp
// Functions: 0x00702d50 to 0x00702d90, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/SmartPtr.h"

// Unclaimed: the deleting destructor 0x00702d60 calls 0x00702d80, which the library matches name
// as another class's destructor; claimed again once that name is corrected.
// FUNCTION: STARFLEETOP 0x00702d80
tRefCount::~tRefCount()
{
}
