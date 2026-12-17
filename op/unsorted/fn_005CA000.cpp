// Unit:      unsorted/fn_005CA000.cpp
// Functions: 0x005ca06f to 0x005cadd3, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tChatChannel.h"

extern "C" int atexit(void (*func)(void));

// The SDK's inline tOptex destructor, the same body tClientCharacter.cpp claims as the game's
// copy (0x004296c8).
// MATCH-ONLY: the SDK declares no throw(); the build otherwise keeps the unwind state store
// (as in unsorted/fn_005BD000.cpp).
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

// HYPOTHESIS: the object's class is unknown; the callee takes five dword arguments.
class fn_005ca342_owner
{
public:
	void fn_005ca342(int a1, int a2, int a3, int a4, int a5);
};

// FUNCTION: STARFLEETOP 0x005ca563
void fn_005ca563(int a1, int a2, int a3, int a4, int a5, fn_005ca342_owner* object)
{
	object->fn_005ca342(a1, a2, a3, a4, a5);
}

// HYPOTHESIS: another instantiation of the SDK's tSingleAccessWrapper destructor, whose Delete is
// shared with the one at 0x005bd28c through identical code folding; the instantiation written
// here is arbitrary.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// MATCH-ONLY: the cast names the folded Delete by its one symbol.
// FUNCTION: STARFLEETOP 0x005cac94
template<> tSingleAccessWrapper<int>::~tSingleAccessWrapper()
{
	reinterpret_cast<tSingleAccessWrapper<std::vector<tChatChannel> >*>(this)->Delete();
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005cadbb
void fn_005cadbb()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005cadc7
void fn_005cadc7()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005cadd3
void fn_005cadd3()
{
	atexit(fn_004bd431);
}
