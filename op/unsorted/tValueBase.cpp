// Unit:      unsorted/tValueBase.cpp
// Functions: 0x00436633 to 0x00436633, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tValueBase.h"

// MATCH-ONLY: the original expands tNotifier's constructor here (unsorted/tValueBase.h).
inline tNotifier::tNotifier()
{
}

// MATCH-ONLY: inline, as the other units that need the body define it.
// FUNCTION: STARFLEETOP 0x00436633
inline tValueBase::tValueBase()
{
}

// MATCH-ONLY: never called; makes VC6 emit the constructor above out of line.
#pragma inline_depth( 0 )
tValueBase *fn_00436633_use()
{
	return new tValueBase;
}
#pragma inline_depth()
