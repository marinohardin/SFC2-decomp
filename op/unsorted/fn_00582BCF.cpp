// Unit:      unsorted/fn_00582BCF.cpp
// Functions: 0x00582bcf to 0x00582dfd, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The class is in unsorted/tMissionMatcherCtlrS.h; empty lines keep the line numbers.
#include "unsorted/tMissionMatcherCtlrS.h"








// FUNCTION: STARFLEETOP 0x00582bcf
void tMissionMatcherCtlrS::fn_00582bcf()
{
	tOptex::tGuard guard( &field_08 );
}

#include <vector>
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/tCampaignInfo.h"

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is 0x004296c8,
// claimed in tClientCharacter.cpp); with throw() no unwind state is set before the call.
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

// HYPOTHESIS: the owner is unknown; a tCampaignInfo behind a single-access wrapper at +0x224, guarded
// by the optex at +0x08, is assigned.
class fn_00582ccb_owner
{
public:
	void fn_00582ccb(const tCampaignInfo & a1);
	tSingleAccessWrapper< std::vector< int > >::iPtr fn_00582d40();

	char	pad00[0x08];
	tOptex	m_08;
	char	pad_08[0x224 - 0x08 - 0x14];
	tSingleAccessWrapper< std::vector< int > >	m_224;
};

// The exe folds the wrapper's Lock (0x0042c709) and the pointer's operator* (0x00604259); the calls
// name the instances those are claimed as.
// FUNCTION: STARFLEETOP 0x00582ccb
void fn_00582ccb_owner::fn_00582ccb(const tCampaignInfo & a1)
{
	tOptex::tGuard guard( &m_08 );
	(tCampaignInfo &)*(tAccessPointer< int, int > &)m_224.Lock() = a1;
}

// FUNCTION: STARFLEETOP 0x00582d40
tSingleAccessWrapper< std::vector< int > >::iPtr fn_00582ccb_owner::fn_00582d40()
{
	return m_224.Lock();
}

#include "unsorted/tCurrentTime.h"

// HYPOTHESIS: the owner is unknown; it returns a copy of the clock position at +0x1f4, guarded by
// the optex at +0x08.
class fn_00582dab_owner
{
public:
	tCurrentTime fn_00582dab();

	char	pad00[0x08];
	tOptex	m_08;
	char	pad_1c[0x1f4 - 0x08 - 0x14];
	tCurrentTime	m_1f4;
};

// FUNCTION: STARFLEETOP 0x00582dab
tCurrentTime fn_00582dab_owner::fn_00582dab()
{
	tOptex::tGuard guard( &m_08 );
	return m_1f4;
}
