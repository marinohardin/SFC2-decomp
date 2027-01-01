// Unit:      unsorted/tAudioFileClass.cpp
// Functions: 0x00663620 to 0x006636c0, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/taudiopriority.h"

// Slot 12 of the vtable of tAudioFileClass (0x007b759c).

// FUNCTION: STARFLEETOP 0x00663650
void tAudioFileClass::vfunction8( long value )
{
	f28 = value;
}

// FUNCTION: STARFLEETOP 0x006636b0
double tAudioFileClass::mGetEarliestNextStartTime( void )
{
	return f38;
}
