// Unit:      unsorted/tRelay.cpp
// Functions: 0x005d3b7c to 0x005d3c14, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/BaseTypes.h"
#include "Common/Thread/Thread.h"
#include "Switch/Switch.h"
#include "unsorted/tRelay.h"

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it in ~tRelay.
// MATCH-ONLY: the SDK declares no throw(); the operator delete in the body would otherwise keep
// the unwind state store (as in unsorted/tPlayerInfoPanel.cpp).
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// FUNCTION: STARFLEETOP 0x005d3b7c
tRelay::tRelay() :
	field_b8( fn_005d4c97()->DefaultThreadObjectUse() ),
	field_cc( (int32u)nSwitch::tSwitch::fn_00713b20() )
{
}

// FUNCTION: STARFLEETOP 0x005d3bdb
// FUNCTION: STARFLEETOP 0x005d3bf7
tRelay::~tRelay()
{
}
