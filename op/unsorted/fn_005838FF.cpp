// Unit:      unsorted/fn_005838FF.cpp
// Functions: 0x005838ff to 0x00583c9d, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>

#include "unsorted/fn_00585bde_owner.h"

// The copy unsorted/fn_00402000.cpp defines (0x00402d42).
template<> std::vector<std::string>::~vector();

// MATCH-ONLY: the destructor restated with throw(), as unsorted/fn_00583000.cpp does: the original
// sets no unwind state before calling it. Its body is the one at 0x004296c8.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		if( fEvent != NULL )
			::CloseHandle( fEvent );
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

// FUNCTION: STARFLEETOP 0x00583be7
fn_00585bde_owner::~fn_00585bde_owner()
{
	fAccess.Enter();
	fAccess.Leave();
}
