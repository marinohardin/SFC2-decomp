// Unit:      unsorted/fn_0058F000.cpp
// Functions: 0x0058f068 to 0x0058f8ce, 14 in op/UNITS.tsv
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

// MATCH-ONLY: the casts below name the folded Done (0x005f4352) by its one symbol, declared as in
// unsorted/tMetaClientPlayerListPanel__tRemoveItem.cpp.
class tAccessPointer_0060422e
{
public:
	void Done();
};

// HYPOTHESIS: an out-of-line copy of the SDK's tAccessPointer destructor, by its body (Done at
// 0x005f4352, then the tOptex at +0); the instantiation is not identified.
class tAccessPointer_0058f7c6
{
public:
	tOptex	field_00;
	~tAccessPointer_0058f7c6();
};

// FUNCTION: STARFLEETOP 0x0058f7c6
tAccessPointer_0058f7c6::~tAccessPointer_0058f7c6()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: one more such copy, by the same body; the instantiation is not identified.
class tAccessPointer_0058f84d
{
public:
	tOptex	field_00;
	~tAccessPointer_0058f84d();
};

// FUNCTION: STARFLEETOP 0x0058f84d
tAccessPointer_0058f84d::~tAccessPointer_0058f84d()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058f8b6
void fn_0058f8b6()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058f8c2
void fn_0058f8c2()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0058f8ce
void fn_0058f8ce()
{
	atexit(fn_004bd431);
}
