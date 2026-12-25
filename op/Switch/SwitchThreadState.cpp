// Unit:      Switch/SwitchThreadState.cpp
// Functions: 0x007135d0 to 0x007135d0, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#include "Common/Exceptions/Validate.h"
#include "Common/Thread/ThreadEvent.h"
#include "unsorted/tSwitchThreadState.h"

// FUNCTION: STARFLEETOP 0x007135d0
tThreadState::eUse tSwitchThreadState::DefaultThreadObjectUse()
{
#line 41
	validate( fSetup );
#line 16 "SwitchThreadState.cpp"
	// MATCH-ONLY: the linker folded the base's function with tThreadEvent's handle conversion,
	// which is the name the call must carry.
	return (eUse)(int)((tThreadEvent*)this)->operator tThreadEvent::tHandle();
}
