// Unit:      unsorted/tHKEntry.cpp
// Functions: 0x004ccc7d to 0x004ccd50, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHKEntry.h"

// FUNCTION: STARFLEETOP 0x004ccc9e
// FUNCTION: STARFLEETOP 0x004ccc7d
tHKEntry::~tHKEntry()
{
	if( this == g_00925540 )
		g_00925540 = 0;
}
