// Unit:      unsorted/tSecurityCtlrS.cpp
// Evidence:  class (RTTI)

#include <string>

#include "Common/Object.h"
#include "Common/Thread/Optex.h"

void fn_006c1a70();

// Inline in the SDK; Optex.h declares them only. With the optex's body visible the compiler
// knows it cannot throw, and writes no unwind state before calling it, as in the original.
// MATCH-ONLY: the throw() here; the header's declaration has none.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The class is in the header below; empty lines keep the line numbers.
#include "unsorted/tSecurityCtlrS.h"














// FUNCTION: STARFLEETOP 0x005cff98
// FUNCTION: STARFLEETOP 0x005cffb4
tSecurityCtlrS::~tSecurityCtlrS()
{
	tOptex::tGuard guard( &m20 );

	fn_006c1a70();

	delete m1c;
	m1c = 0;
	delete m18;
	m18 = 0;
	delete m04;
	m04 = 0;
}
