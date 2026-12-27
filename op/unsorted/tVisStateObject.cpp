// Unit:      unsorted/tVisStateObject.cpp
// Functions: 0x004c0850 to 0x004c08bf, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define fn_tVisStateObject_cpp	// MATCH-ONLY: see unsorted/tVisStateObject.h
#include "unsorted/tControl.h"

// The class's slot 14: bit 0 of the state flags.
// FUNCTION: STARFLEETOP 0x004c0850
int tVisStateObject::fn_004c0850()
{
	return field_68 & 1;
}

// The class's slot 16: bit 2 of the state flags.
// FUNCTION: STARFLEETOP 0x004c0857
int tVisStateObject::fn_004c0857()
{
	return ( (unsigned int)field_68 >> 2 ) & 1;
}

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x004c08bf ??1tVisStateObject@@UAE@XZ

// MATCH-ONLY: never called; constructing an array hands the destructor's address to the vector
// iterator, which makes VC6 emit the implicit destructor above.
tVisStateObject* fn_new_vis_state_objects()
{
	return new tVisStateObject[2];
}
