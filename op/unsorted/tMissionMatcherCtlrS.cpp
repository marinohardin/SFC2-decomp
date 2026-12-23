// Unit:      unsorted/tMissionMatcherCtlrS.cpp
// Functions: 0x00582aed to 0x00582b09, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

inline tOptex::tGuard::~tGuard()
{
    if( fNeedToLeave )
    {
        fOptex->Leave();
    }
}

#include "unsorted/tMissionMatcherCtlrS.h"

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

// FUNCTION: STARFLEETOP 0x00582aed
// FUNCTION: STARFLEETOP 0x00582b09
tMissionMatcherCtlrS::~tMissionMatcherCtlrS()
{
    tOptex::tGuard guard( &field_08 );
    fn_00582bcf();
    field_224.Delete();
}
