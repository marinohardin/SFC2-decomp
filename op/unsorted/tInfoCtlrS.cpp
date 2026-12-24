// Unit:      unsorted/tInfoCtlrS.cpp
// Evidence:  class (RTTI)

#include <string>

#include "Common/Object.h"
#include "Common/Thread/Optex.h"
#include "unsorted/tCampaignInfo.h"

// Declared as in unsorted/fn_006CC000.cpp.
struct fn_006ccb20_record;
void fn_006cce80(fn_006ccb20_record *record);
void fn_006ccea0(fn_006ccb20_record *record);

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
#include "unsorted/tInfoCtlrS.h"


















// FUNCTION: STARFLEETOP 0x005d185d
// FUNCTION: STARFLEETOP 0x005d1879
tInfoCtlrS::~tInfoCtlrS()
{
	tOptex::tGuard guard( &m198 );

	delete m1ac;
	m1ac = 0;
	delete m1b0;
	m1b0 = 0;

	fn_006cce80( m2c );
	fn_006ccea0( m2c );
}
