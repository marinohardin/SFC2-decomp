#include <string>
#include "Common/Thread/Optex.h"
#include "unsorted/tMessengerRelayCreator.h"

// MATCH-ONLY: the original's guard release is a bare Leave, with no flag test.
inline tOptex::tGuard::~tGuard()
{
	fOptex->Leave();
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release, so the compiler knew Leave cannot throw; here that takes the throw().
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

#include "unsorted/fn_00601747_class.h"
#include "unsorted/nAsyncClientMessengerProcedures__tAcceptMessage.h"

// FUNCTION: STARFLEETOP 0x00601747
void fn_00601747_class::fn_00601747( tMetaClientCreator** result )
{
	tOptex::tGuard guard( &fOptex );
	// HYPOTHESIS: the object is a tAcceptMessage (the constructor called is 0x006012bc), so the
	// parameter's type is wrong; the cast keeps the symbol the callback's maker uses.
	*result = reinterpret_cast<tMetaClientCreator*>( new nAsyncClientMessengerProcedures::tAcceptMessage );
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006017bb
void fn_006017bb()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a third global std::string built from the same literal as g_00c39fe0 and g_00c39ff0; its dynamic initializer is this function.
// FUNCTION: STARFLEETOP 0x00601810
// FUNCTION: STARFLEETOP 0x00601804
// FUNCTION: STARFLEETOP 0x006017d1
std::string g_00c3a000 = "MessengerRelayNameC";
