// Unit:      unsorted/fn_004C1565.cpp
// Functions: 0x004c1565 to 0x004c178f, 14 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tDropList.h"

// The class is in unsorted/tDropList.h; empty lines keep the line numbers.






// FUNCTION: STARFLEETOP 0x004c16ba
tDropList *fn_004c16ba()
{
	return new tDropList;
}

#include "unsorted/tValueBtn.h"

// The analysis names it tNotifiee::~tNotifiee; the body is tValueBtn's constructor.
// FUNCTION: STARFLEETOP 0x004c178f
tValueBtn::tValueBtn()
{
	field_140 = 0;
}
