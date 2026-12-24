//	fn_0059af50_owner.h
//
//	The owner of 0x0059af50, 0x0059afaf and 0x0059b00e to 0x0059b1e9, with the two inline
//	definitions their lock guard needs.
//
#if !defined( fn_0059af50_owner_h )
#define fn_0059af50_owner_h

#include "Common/Thread/Optex.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/nAsyncCharacterProcedures__tInitialize.h"
#include "unsorted/nAsyncCharacterProcedures__tTurnBreak.h"
#include "unsorted/nAsyncCharacterProcedures__tConnectPlayer.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOffCharacter.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacters.h"
#include "unsorted/nAsyncCharacterProcedures__tAwardMedal.h"
#include "unsorted/nAsyncCharacterProcedures__tMoveToNearestBase.h"
#include "unsorted/nAsyncCharacterProcedures__tGetFleetData.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterPosition.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterShipIDs.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterPrestige.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterOpenBidShipIDs.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterRank.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacterMedals.h"
#include "unsorted/nAsyncCharacterProcedures__tGetLoggedOnAICharactersAnyForUpdate.h"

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

// Defined in unsorted/fn_0059A9E2.cpp, the one unit that creates them.
namespace nAsyncCharacterProcedures { class tCreateCharacter; }
namespace nAsyncCharacterProcedures { class tCreateAICharacter; }

// HYPOTHESIS: one class with a tOptex at +0xb8 whose methods create an async procedure under
// that lock; its name is not recovered.
class fn_0059af50_owner
{
public:
	void fn_0059a9e2( nAsyncCharacterProcedures::tInitialize** out );
	void fn_0059aa4c( nAsyncCharacterProcedures::tTurnBreak** out );
	void fn_0059aab9( nAsyncCharacterProcedures::tConnectPlayer** out );
	void fn_0059ab26( nAsyncCharacterProcedures::tCreateCharacter** out );
	void fn_0059ab93( nAsyncCharacterProcedures::tCreateAICharacter** out );
	void fn_0059ac00( nAsyncCharacterProcedures::tLogOnCharacter** out );
	void fn_0059ac6d( nAsyncCharacterProcedures::tLogOffCharacter** out );
	void fn_0059acd7( nAsyncCharacterProcedures::tGetCharacters** out );
	void fn_0059aeec( nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate** out );
	void fn_0059af50(nAsyncCharacterProcedures::tAwardMedal** out );
	void fn_0059afaf( nAsyncCharacterProcedures::tMoveToNearestBase** out );
	void fn_0059b00e( nAsyncCharacterProcedures::tGetFleetData** out );
	void fn_0059b06d( nAsyncCharacterProcedures::tGetCharacterPosition** out );
	void fn_0059b0cc( nAsyncCharacterProcedures::tGetCharacterShipIDs** out );
	void fn_0059b12b( nAsyncCharacterProcedures::tGetCharacterPrestige** out );
	void fn_0059b18a( nAsyncCharacterProcedures::tGetCharacterOpenBidShipIDs** out );
	void fn_0059b1e9( nAsyncCharacterProcedures::tGetCharacterRank** out );
	void fn_0059b248( nAsyncCharacterProcedures::tGetCharacterMedals** out );
	unsigned char fn_0059af50_pad0[ 0xb8 ];
	tOptex fAccess;
	unsigned char fn_0059af50_padcc[ 0x4 ];
	// HYPOTHESIS: the type; the constructor of tConnectPlayer checks it as "ctlr".
	void* field_d0;
};

#endif
