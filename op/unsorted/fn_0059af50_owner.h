//	fn_0059af50_owner.h
//
//	The owner of 0x0059af50, 0x0059afaf and 0x0059b00e to 0x0059b1e9, with the two inline
//	definitions their lock guard needs.
//
#if !defined( fn_0059af50_owner_h )
#define fn_0059af50_owner_h

#include "Common/Thread/Optex.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/nAsyncCharacterProcedures__tAwardMedal.h"

// Names from the exe's RTTI. Local declarations: only the constructor each method calls and the
// size it allocates. The classes' members are declared with their destructors, in their own units.
namespace nAsyncCharacterProcedures
{
	class tMoveToNearestBase : public nSwitch::tAsyncProcedure
	{
	public:
		tMoveToNearestBase();

		unsigned char field_44[ 0x74 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	class tGetFleetData : public nSwitch::tAsyncProcedure
	{
	public:
		tGetFleetData();

		unsigned char field_44[ 0x70 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	class tGetCharacterPosition : public nSwitch::tAsyncProcedure
	{
	public:
		tGetCharacterPosition();

		unsigned char field_44[ 0x70 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	class tGetCharacterShipIDs : public nSwitch::tAsyncProcedure
	{
	public:
		tGetCharacterShipIDs();

		unsigned char field_44[ 0x70 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	class tGetCharacterPrestige : public nSwitch::tAsyncProcedure
	{
	public:
		tGetCharacterPrestige();

		unsigned char field_44[ 0x70 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	class tGetCharacterOpenBidShipIDs : public nSwitch::tAsyncProcedure
	{
	public:
		tGetCharacterOpenBidShipIDs();

		unsigned char field_44[ 0x70 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	class tGetCharacterRank : public nSwitch::tAsyncProcedure
	{
	public:
		tGetCharacterRank();

		unsigned char field_44[ 0x70 - sizeof( nSwitch::tAsyncProcedure ) ];
	};
}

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

// HYPOTHESIS: one class with a tOptex at +0xb8 whose methods create an async procedure under
// that lock; its name is not recovered.
class fn_0059af50_owner
{
public:
	void fn_0059af50( nAsyncCharacterProcedures::tAwardMedal** out );
	void fn_0059afaf( nAsyncCharacterProcedures::tMoveToNearestBase** out );
	void fn_0059b00e( nAsyncCharacterProcedures::tGetFleetData** out );
	void fn_0059b06d( nAsyncCharacterProcedures::tGetCharacterPosition** out );
	void fn_0059b0cc( nAsyncCharacterProcedures::tGetCharacterShipIDs** out );
	void fn_0059b12b( nAsyncCharacterProcedures::tGetCharacterPrestige** out );
	void fn_0059b18a( nAsyncCharacterProcedures::tGetCharacterOpenBidShipIDs** out );
	void fn_0059b1e9( nAsyncCharacterProcedures::tGetCharacterRank** out );
	unsigned char fn_0059af50_pad0[ 0xb8 ];
	tOptex fAccess;
};

#endif
