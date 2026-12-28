#include "Common/Thread/Optex.h"
#include "unsorted/tMetaClientCreator.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterRankChanged.h"
#include "unsorted/nAsyncClientPlayerProcedures__tCharacterMedalsChanged.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/fn_0042A000.cpp.
inline tOptex::tGuard::~tGuard()
{
    if (fNeedToLeave) {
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

#include "unsorted/fn_00600035_owner.h"

// FUNCTION: STARFLEETOP 0x00600035
void fn_00600035_owner::fn_00600035(tMetaClientCreator **out)
{
    tOptex::tGuard guard(&m_b8);
    *out = reinterpret_cast<tMetaClientCreator *>(new nAsyncClientPlayerProcedures::tCharacterRankChanged);
}

// FUNCTION: STARFLEETOP 0x00600094
void fn_00600035_owner::fn_00600094(tMetaClientCreator **out)
{
    tOptex::tGuard guard(&m_b8);
    *out = reinterpret_cast<tMetaClientCreator *>(new nAsyncClientPlayerProcedures::tCharacterMedalsChanged);
}
