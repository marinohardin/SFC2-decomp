// Unit:      unsorted/tNotifyCtrlS.cpp
// Functions: 0x005cc8b3 to 0x005cc927, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/Thread/Optex.h"
#include "Switch/Switch.h"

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

// HYPOTHESIS: the member at +0x04 is a std::vector (the constructor zeroes three words after the
// allocator byte; its destructor is the one at 0x005ccd5b, not the vector<void*> one at
// 0x00671eb0); the element type is a guess and the member names are not recovered. m14 holds what
// nSwitch::tSwitch::fn_00713b20 returns.
namespace nSwitch { class tDataHandler; }

class tNotifyCtrlS
{
public:
	tNotifyCtrlS();
	virtual ~tNotifyCtrlS();

protected:
	std::vector<nSwitch::tDataHandler*>	m04;
	nSwitch::tSwitch*	m14;
	tOptex				m18;
};

// FUNCTION: STARFLEETOP 0x005cc8b3
tNotifyCtrlS::tNotifyCtrlS()
{
	m14 = nSwitch::tSwitch::fn_00713b20();
}

// FUNCTION: STARFLEETOP 0x005cc90b
// FUNCTION: STARFLEETOP 0x005cc927
tNotifyCtrlS::~tNotifyCtrlS()
{
}
