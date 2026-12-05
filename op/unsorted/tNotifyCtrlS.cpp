// Unit:      unsorted/tNotifyCtrlS.cpp
// Functions: 0x005cc8b3 to 0x005cc927, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>

#include "Common/Thread/Optex.h"

// The SDK's inline tOptex destructor. With its body in view the compiler sets no unwind state
// before the member's destructor call, as the original does.
// MATCH-ONLY: the SDK declares no throw(); the operator delete in the body would otherwise keep
// the unwind state store (as in unsorted/fn_00544000.cpp).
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

// HYPOTHESIS: the member at +0x04 is a std::list (its destructor is the one at 0x005ccd5b), its
// element type and the member names are not recovered, nor what lies from +0x10 to the tOptex
// at +0x18.
class tNotifyCtrlS
{
public:
	virtual ~tNotifyCtrlS();

protected:
	std::list<void*>	m04;
	char				m10[8];
	tOptex				m18;
};

// FUNCTION: STARFLEETOP 0x005cc90b
// FUNCTION: STARFLEETOP 0x005cc927
tNotifyCtrlS::~tNotifyCtrlS()
{
}
