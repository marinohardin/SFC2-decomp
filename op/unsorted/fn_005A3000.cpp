// Unit:      unsorted/fn_005A3000.cpp
// Functions: 0x005a3003 to 0x005a325d, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/nAsyncScoreProcedures__tTurnBreak.h"
#include "unsorted/nAsyncScoreProcedures__tMissionComplete.h"
#include "unsorted/nAsyncScoreProcedures__tPlaceBase.h"
#include "unsorted/nAsyncScoreProcedures__tPostMissionTeamUpdate.h"
#include "unsorted/nAsyncScoreProcedures__tRemoveBase.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. The original sets no unwind state before
// the guard's release below, so the compiler knew Leave cannot throw; here that takes the throw().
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

class fn_005a3003_owner;

// HYPOTHESIS: the 0x48-byte object built by fn_005a3003 is unnamed; its constructor takes the owner.
class fn_005a3003_object
{
public:
	fn_005a3003_object( fn_005a3003_owner *owner );

	char	m_pad[0x48];
};

// HYPOTHESIS: the owner is unknown; it holds an optex at +0xb8 and passes itself on.
class fn_005a3003_owner
{
public:
	void fn_005a3003( fn_005a3003_object **out );
	void fn_005a3067( nAsyncScoreProcedures::tTurnBreak **out );
	void fn_005a30ce( nAsyncScoreProcedures::tMissionComplete **out );
	void fn_005a3197( nAsyncScoreProcedures::tPlaceBase **out );
	void fn_005a3135( nAsyncScoreProcedures::tPostMissionTeamUpdate **out );
	void fn_005a31fe( nAsyncScoreProcedures::tRemoveBase **out );

	char	pad00[0xb8];
	tOptex	m_b8;
};

// FUNCTION: STARFLEETOP 0x005a3003
void fn_005a3003_owner::fn_005a3003( fn_005a3003_object **out )
{
	tOptex::tGuard guard( &m_b8 );
	*out = new fn_005a3003_object( this );
}

// FUNCTION: STARFLEETOP 0x005a3067
void fn_005a3003_owner::fn_005a3067( nAsyncScoreProcedures::tTurnBreak **out )
{
	tOptex::tGuard guard( &m_b8 );
	*out = new nAsyncScoreProcedures::tTurnBreak( this );
}

// FUNCTION: STARFLEETOP 0x005a30ce
void fn_005a3003_owner::fn_005a30ce( nAsyncScoreProcedures::tMissionComplete **out )
{
	tOptex::tGuard guard( &m_b8 );
	*out = new nAsyncScoreProcedures::tMissionComplete( this );
}

// FUNCTION: STARFLEETOP 0x005a3135
void fn_005a3003_owner::fn_005a3135( nAsyncScoreProcedures::tPostMissionTeamUpdate **out )
{
	tOptex::tGuard guard( &m_b8 );
	*out = new nAsyncScoreProcedures::tPostMissionTeamUpdate();
}

// FUNCTION: STARFLEETOP 0x005a3197
void fn_005a3003_owner::fn_005a3197( nAsyncScoreProcedures::tPlaceBase **out )
{
	tOptex::tGuard guard( &m_b8 );
	*out = new nAsyncScoreProcedures::tPlaceBase( this );
}

// FUNCTION: STARFLEETOP 0x005a31fe
void fn_005a3003_owner::fn_005a31fe( nAsyncScoreProcedures::tRemoveBase **out )
{
	tOptex::tGuard guard( &m_b8 );
	*out = new nAsyncScoreProcedures::tRemoveBase();
}

// HYPOTHESIS: the owner is unknown; the optex at +0xb8 guards the access below.
class fn_005a325d_owner
{
public:
	int *fn_005a325d();

	char	pad00[0xb8];
	tOptex	m_b8;
	char	padcc[0x8];
	int	m_d4;
};

// FUNCTION: STARFLEETOP 0x005a325d
int *fn_005a325d_owner::fn_005a325d()
{
	tOptex::tGuard guard( &m_b8 );

	return &m_d4;
}
