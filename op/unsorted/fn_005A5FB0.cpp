// Unit:      unsorted/fn_005A5FB0.cpp
// Functions: 0x005a5fb0 to 0x005a5fb0, 1 in op/UNITS.tsv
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

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release below, so the compiler knew Leave cannot throw; here that takes the throw().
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

class fn_005a5fb0_owner;

// HYPOTHESIS: the 0x48-byte object built by fn_005a5fb0 is unnamed; its constructor takes the owner.
class fn_005a5fb0_object
{
public:
	fn_005a5fb0_object( fn_005a5fb0_owner *owner );

	char	m_pad[0x48];
};

// HYPOTHESIS: the owner is unknown; it holds an optex at +0xb8 and passes itself on.
class fn_005a5fb0_owner
{
public:
	void fn_005a5fb0( fn_005a5fb0_object **out );

	char	pad00[0xb8];
	tOptex	m_b8;
};

// FUNCTION: STARFLEETOP 0x005a5fb0
void fn_005a5fb0_owner::fn_005a5fb0( fn_005a5fb0_object **out )
{
	tOptex::tGuard guard( &m_b8 );
	*out = new fn_005a5fb0_object( this );
}
