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

tThreadState *fn_005d4c97();

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005c19db
void fn_005c19db()
{
    atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005c19e7
tMapSettings::tMapSettings() :
    m004( fn_005d4c97()->DefaultThreadObjectUse() ),
    m01c( 250 ),
    m2a0( 0 ),
    m2a4( 0.0f ),
    m2b0( 0 ),
    m2b4( 0.0f ),
    m2b8( 0.0f ),
    m2bc( 0.0f ),
    m2c0( 0.0f ),
    m2c4( 0.0f ),
    m2c8( 3 ),
    m2cc( 10 ),
    m2e0( 0 ),
    m2e4( 5 ),
    m2e8( 1200 ),
    m2ec( 500 ),
    m2f0( 10 ),
    m2f4( 1 ),
    m30c( 100 ),
    m310( 75 ),
    m33c( 35 ),
    m340( 15 ),
    m344( 5 ),
    m348( 0.2f ),
    m34c( 3 ),
    m350( 0.0f ),
    m354( 0.0f ),
    m358( 0.0f ),
    m35c( 0.0f ),
    m360( 0.0f ),
    m484( 0.0f ),
    m488( 0.0f ),
    m48c( 60 ),
    m490( 20 ),
    m494( 300 )
{
}


























// FUNCTION: STARFLEETOP 0x005c1fc9
// FUNCTION: STARFLEETOP 0x005c1fe5
tMapSettings::~tMapSettings()
{
    m004.Enter();
    m004.Leave();
}
