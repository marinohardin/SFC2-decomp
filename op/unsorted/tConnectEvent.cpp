// Unit:      unsorted/tConnectEvent.cpp
// Functions: 0x004cae26 to 0x004cae31, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tConnectEvent.h"

// The destructor (0x004cae26) and the deleting form are claimed on the header's definition.

// MATCH-ONLY: makes this unit emit the class's vftable.
tConnectEvent *fn_emit_004cae26()
{
	return new tConnectEvent;
}
