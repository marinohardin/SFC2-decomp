// Unit:      unsorted/fn_0057F000.cpp
// Functions: 0x0057f4de to 0x0057fa11, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8). The original sets no unwind state before calling it.
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/fn_005C8700.cpp).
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

// MATCH-ONLY: the cast below names the folded Done (0x005f4352) by its one symbol, declared as in
// unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
class tAccessPointer_0060422e
{
public:
	void Done();
};

// HYPOTHESIS: an out-of-line copy of the SDK's tAccessPointer destructor, by its body (Done at
// 0x005f4352, then the tOptex at +0); the instantiation is not identified.
class tAccessPointer_0057fa11
{
public:
	tOptex	field_00;
	~tAccessPointer_0057fa11();
};

// FUNCTION: STARFLEETOP 0x0057fa11
tAccessPointer_0057fa11::~tAccessPointer_0057fa11()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}
