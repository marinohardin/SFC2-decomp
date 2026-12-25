// Unit:      unsorted/tClientChatData.cpp
// Functions: 0x005f733e to 0x005f73f6, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tClientChatData.h"

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is
// 0x004296c8); with throw() no unwind state is set before the call. The SDK declares no throw().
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

// FUNCTION: STARFLEETOP 0x005f733e
tClientChatData::tClientChatData()
{
	field_40.Enter();
	field_40.Leave();
}

// FUNCTION: STARFLEETOP 0x005f73cb
// FUNCTION: STARFLEETOP 0x005f73f6
tClientChatData::~tClientChatData()
{
	field_40.Enter();
	field_40.Leave();
}
