// Unit:      unsorted/fn_005AB700.cpp
// Functions: 0x005ab700 to 0x005aba0c, 6 in op/UNITS.tsv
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

// HYPOTHESIS: an out-of-line copy of the SDK's tAccessPointer destructor, by its body (the
// release at 0x005ab96a, then the tOptex at +0); the instantiation is not identified.
class tAccessPointer_005ab93f
{
public:
	tOptex	field_00;
	// HYPOTHESIS: +0x14 is nonzero while an access is held; +0x18 is the object whose tOptex at
	// +4 was entered for it.
	long	field_14;
	struct tTarget_005ab96a
	{
		long	field_00;
		tOptex	field_04;
		void Leave() { field_04.Leave(); }
	}* field_18;
	~tAccessPointer_005ab93f();
	void fn_005ab96a();
};

// FUNCTION: STARFLEETOP 0x005ab93f
tAccessPointer_005ab93f::~tAccessPointer_005ab93f()
{
	fn_005ab96a();
}

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if (fNeedToLeave) {
		fOptex->Leave();
	}
}

// FUNCTION: STARFLEETOP 0x005ab96a
void tAccessPointer_005ab93f::fn_005ab96a()
{
	tOptex::tGuard guard(&field_00);
	if (field_14 != 0) {
		field_18->Leave();
		field_14 = 0;
	}
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005ab9f4
void fn_005ab9f4()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005aba00
void fn_005aba00()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005aba0c
void fn_005aba0c()
{
	atexit(fn_004bd431);
}
