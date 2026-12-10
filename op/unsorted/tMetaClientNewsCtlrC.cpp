#include "unsorted/tMetaClientNewsCtlrC.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The SDK's inline tOptex destructor, as in the other units; with its body in view the compiler
// knows it cannot throw and sets no unwind state before the call, as in the original.
// MATCH-ONLY: the SDK declares no throw() (as in unsorted/tPresence.cpp).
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

// FUNCTION: STARFLEETOP 0x005dd333
// FUNCTION: STARFLEETOP 0x005dd34f
tMetaClientNewsCtlrC::~tMetaClientNewsCtlrC()
{
	tOptex::tGuard guard( &fOptex );

	fn_005dd92c();
	fn_005dd45c( fStories );
}
