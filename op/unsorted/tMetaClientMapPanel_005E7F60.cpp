// Unit:      unsorted/tMetaClientMapPanel_005E7F60.cpp
// Functions: 0x005e7f60 to 0x005e7f60, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/tClientCharacter.cpp, which claims its
// out-of-line copy (0x00429a18); the header cannot define it while that unit does.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}
// MATCH-ONLY: inline in the SDK; its out-of-line copy (0x004297fa) is claimed in
// unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's release,
// so the compiler knew Leave cannot throw; as in unsorted/tMetaClientMapPanel.cpp.
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

#include "unsorted/tMetaClientMapPanel.h"

// HYPOTHESIS: a click on the map at the point given; what the panel's mode 2 does instead of the
// move (0x005e4280) is not recovered.
// FUNCTION: STARFLEETOP 0x005e7f60
void tMetaClientMapPanel::fn_005e7f60( const tPoint* point, const tRect* area )
{
	tOptex::tGuard guard( &field_dc );

	if( fn_005e64ea() && !field_1cc )
	{
		tHexPoint position = fn_005e7925( (long) point, (long) area, 0 );
		if( position.fn_005b6a5c( 0, 0 ) )
		{
			if( field_1a0 == 2 )
				fpMetaMapControl->fn_005e4280();
			else
				fn_005e7d80( position );
		}
	}
	else
		fn_005e80ef();
}
