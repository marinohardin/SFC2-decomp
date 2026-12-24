#include "unsorted/nAsyncSecurityProcedures__tVerifyClient.h"
// The class is in the header above; empty lines keep the line numbers.























// The SDK's inline tOptex destructor, as in other units: with its body in view the compiler
// knows it cannot throw and sets no unwind state before the call, as in the original.
// HYPOTHESIS: it belongs in Common/Thread/Optex.h, shared by the units, once they can move.
// MATCH-ONLY: the throw() here; the header's declaration has none.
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

// FUNCTION: STARFLEETOP 0x005cfa00
// FUNCTION: STARFLEETOP 0x005cfa1c
nAsyncSecurityProcedures::tVerifyClient::~tVerifyClient()
{
}
