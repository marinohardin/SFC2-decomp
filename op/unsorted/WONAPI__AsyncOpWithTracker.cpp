// Unit:      unsorted/WONAPI__AsyncOpWithTracker.cpp
// Functions: 0x005d90f6 to 0x005d90f6, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/WONAPI__AsyncOpWithTracker.h"

// FUNCTION: STARFLEETOP 0x005d90f6 ??1AsyncOpWithTracker@WONAPI@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the implicit destructor above (0x005d90f6),
// which no source line defines; not a function of the original.
void fn_emit_005d90f6( WONAPI::AsyncOpWithTracker* op )
{
	op->AsyncOpWithTracker::~AsyncOpWithTracker();
}
