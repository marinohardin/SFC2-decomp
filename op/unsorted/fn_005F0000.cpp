// Unit:      unsorted/fn_005F0000.cpp
// Functions: 0x005f06f5 to 0x005f07c9, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/SingleAccessWrapper.h"

class tObject_005391b0;

// MATCH-ONLY: the SDK's inline tOptex destructor restated with throw(), as in
// unsorted/fn_005EA000.cpp; the original sets no unwind state before calling it.
inline tOptex::~tOptex() throw() { if (fUse != tThreadState::kIgnoreThreadObject) { if (fUseCriticalSections && fpSharedInfo != NULL) ::DeleteCriticalSection(&fpSharedInfo->fCriticalSection); if (fEvent != NULL) ::CloseHandle(fEvent); if (fFileMapping == NULL) { delete fpSharedInfo; } else { ::UnmapViewOfFile(fpSharedInfo); ::CloseHandle(fFileMapping); } } }

// HYPOTHESIS: the owner is unknown. It is laid out like a tSingleAccessWrapper (an optex at +4),
// and its destructor calls the Delete instantiation at 0x005ff84a.
class tObject_005f07c9
{
public:
	~tObject_005f07c9();

	char	m_00[4];
	mutable tOptex	m_04;
};

// FUNCTION: STARFLEETOP 0x005f07c9
tObject_005f07c9::~tObject_005f07c9()
{
	((tSingleAccessWrapper< tObject_005391b0 >*) this)->Delete();
}
