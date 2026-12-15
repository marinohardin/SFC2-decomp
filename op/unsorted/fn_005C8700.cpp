// Unit:      unsorted/fn_005C8700.cpp
// Functions: 0x005c8700 to 0x005c8700, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Thread/Optex.h"

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it at 0x00604290.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/tPlayerInfoPanel.cpp).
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

// HYPOTHESIS: the SDK's tAccessPointer, whose destructor releases the lock through Done
// (0x005f4352) and then destroys the tOptex it holds first.
class tAccessPointer_005c8700
{
public:
	tOptex	field_00;
	~tAccessPointer_005c8700();
	void Done();
};

// FUNCTION: STARFLEETOP 0x005c8700
tAccessPointer_005c8700::~tAccessPointer_005c8700()
{
	Done();
}
