// unsorted/tPresence.cpp
#include <windows.h>
#include <string>
#include "Common/Thread/Optex.h"
#include "Common/Callback.h"
#include "unsorted/tPresence.h"

// HYPOTHESIS: free functions on the object at +0x04 of tPresence; their names and its type are
// not recovered.
void fn_006b9e20( void* object );
void fn_006b9c60( void* object );

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The SDK's inline tOptex destructor, as in the other units; with its body in view the compiler
// knows it cannot throw and sets no unwind state before the call, as in the original.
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

// FUNCTION: STARFLEETOP 0x005da6d2
// FUNCTION: STARFLEETOP 0x005da6ee
tPresence::~tPresence()
{
	tOptex::tGuard guard( &m3c );

	delete m68;
	m68 = NULL;

	delete m64;
	m64 = NULL;

	fn_006b9e20( m04 );
	fn_006b9c60( m04 );
}
