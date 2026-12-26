// Unit:      unsorted/nDatabase__tAccessViolationOnNonLockedObject.cpp
// Functions: 0x00705cd0 to 0x00705cd0, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/nDatabase__tAccessViolationOnNonLockedObject.h"

// MATCH-ONLY: never called; a throw by value makes VC6 emit the class's implicit copy constructor
// (0x00705cd0) out of line, with its base's constructor expanded in it.
void fn_00705cd0_use( const nDatabase::tAccessViolationOnNonLockedObject& source )
{
	throw source;
}

// The implicit copy constructor.
// FUNCTION: STARFLEETOP 0x00705cd0 ??0tAccessViolationOnNonLockedObject@nDatabase@@QAE@ABV01@@Z
