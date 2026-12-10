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

// HYPOTHESIS: only the members the destructor releases are declared. The three pointers are
// owned and have a virtual destructor first in their vtable; tObject stands for their types,
// which are not recovered.
class tSecurityCtlrS
{
public:
	virtual ~tSecurityCtlrS();

protected:
	tObject*	m04;
	std::string	m08;
	tObject*	m18;
	tObject*	m1c;
	tOptex		m20;
};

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
