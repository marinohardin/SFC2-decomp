// Unit: original file unknown.

#include <string>
#include <vector>

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005717f7_vector.h"

// MATCH-ONLY: the destructor restated with throw(), which Optex.h does not declare: the original's
// ~tMapSettings stores no try state before calling it. Its body is the one at 0x004296c8.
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

// The class is in unsorted/tMapSettings.h; empty lines keep the line numbers.
#include "unsorted/tMapSettings.h"




































































// FUNCTION: STARFLEETOP 0x005c1fc9
// FUNCTION: STARFLEETOP 0x005c1fe5
tMapSettings::~tMapSettings()
{
    m004.Enter();
    m004.Leave();
}
