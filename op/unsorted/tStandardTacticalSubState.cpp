// Unit:      unsorted/tStandardTacticalSubState.cpp
// Functions: 0x004bc9aa to 0x004bca21, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: slots 0 to 3 are placeholders; only slot 4 (the name) is known from 0x004bc9aa.
#include "unsorted/tSState.h"
#include "unsorted/tTacticalSubState.h"
// The classes are in unsorted/tSState.h and unsorted/tTacticalSubState.h; empty lines keep the
// line numbers.
















class tStandardTacticalSubState : public tTacticalSubState
{
public:
	tStandardTacticalSubState();
	virtual ~tStandardTacticalSubState();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual char *vfunction4();
};

// FUNCTION: STARFLEETOP 0x004bc9aa
char *tStandardTacticalSubState::vfunction4()
{
	return "Standard";
}

// MATCH-ONLY: unclaimed constructor (0x004bc9c7) so the compiler emits the vtable and the deleting destructor.
tStandardTacticalSubState::tStandardTacticalSubState()
{
}

// FUNCTION: STARFLEETOP 0x004bca05
// FUNCTION: STARFLEETOP 0x004bca21
// MATCH-ONLY: the body is empty in the original; the work is the inlined base destructors (tTacticalSubState, tSState) above, exact at 100%.
tStandardTacticalSubState::~tStandardTacticalSubState()
{
}
