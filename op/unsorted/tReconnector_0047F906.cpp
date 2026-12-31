// Unit:      unsorted/tReconnector_0047F906.cpp
// Functions: 0x0047f906 to 0x0047f941, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define TRECONNECTOR_DESTRUCTOR_IN_UNIT
#include "unsorted/tReconnector.h"

// MATCH-ONLY: the original's constructor is defined here so that this unit emits the destructor.
// FUNCTION: STARFLEETOP 0x0047f864
tReconnector::tReconnector()
{
	m28 = 0;
}

// The destructor is inline, as in tReconnector.h; the vftable the constructor stores makes this
// unit emit the copy claimed here.
// FUNCTION: STARFLEETOP 0x0047f941
// FUNCTION: STARFLEETOP 0x0047f906
inline tReconnector::~tReconnector()
{
}
