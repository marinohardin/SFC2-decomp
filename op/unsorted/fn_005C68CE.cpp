// Unit:      unsorted/fn_005C68CE.cpp
// Functions: 0x005c68ce to 0x005c6ffb, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "Switch/AsyncProcedure.h"
#include "unsorted/nAsyncTimeProcedures__tTurnBreak.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tUniqueName.h"

namespace nAsyncTimeProcedures
{

	// Unit-local stand-in for the RTTI class nAsyncTimeProcedures::tInitialize (ctor 0x005c5935). HYPOTHESIS: as below.
	class tAsyncTimeProcedure_tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncTimeProcedure_tInitialize( void* relay );

		unsigned char field_44[ 0x4c - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	// Unit-local stand-in for the RTTI class nAsyncTimeProcedures::tCauseTurnBreak (ctor 0x005c57e1). HYPOTHESIS: the parameter follows the model in unsorted/fn_005A7E55.cpp; only the size the owner allocates is known.
	class tAsyncTimeProcedure_tCauseTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncTimeProcedure_tCauseTurnBreak( void* relay );

		unsigned char field_44[ 0x48 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	// Unit-local stand-in for the RTTI class nAsyncTimeProcedures::tRegisterForTurnBreak (ctor 0x005c5bb4). HYPOTHESIS: as above.
	class tAsyncTimeProcedure_tRegisterForTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncTimeProcedure_tRegisterForTurnBreak( void* relay );

		unsigned char field_44[ 0x48 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	// Unit-local stand-in for the RTTI class nAsyncTimeProcedures::tToggleTime (ctor 0x005c5e8f). HYPOTHESIS: as above.
	class tAsyncTimeProcedure_tToggleTime : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncTimeProcedure_tToggleTime( void* relay );

		unsigned char field_44[ 0x48 - sizeof( nSwitch::tAsyncProcedure ) ];
	};

	// Unit-local stand-in for the RTTI class nAsyncTimeProcedures::tRSVP (ctor 0x005c5dcb). HYPOTHESIS: as above.
	class tAsyncTimeProcedure_tRSVP : public nSwitch::tAsyncProcedure
	{
	public:
		tAsyncTimeProcedure_tRSVP( void* relay );

		unsigned char field_44[ 0x48 - sizeof( nSwitch::tAsyncProcedure ) ];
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

// HYPOTHESIS: one class with a tOptex at +0xb8 whose methods create an async procedure under that lock; its name is not recovered.
class fn_005c6932_owner {
public:
	void fn_005c68ce( nAsyncTimeProcedures::tAsyncTimeProcedure_tInitialize** out );
	void fn_005c6996( nAsyncTimeProcedures::tTurnBreak** out );
	void fn_005c6932( nAsyncTimeProcedures::tAsyncTimeProcedure_tCauseTurnBreak** out );
	void fn_005c69fa( nAsyncTimeProcedures::tAsyncTimeProcedure_tRegisterForTurnBreak** out );
	void fn_005c6a5e( nAsyncTimeProcedures::tAsyncTimeProcedure_tToggleTime** out );
	void fn_005c6ac2( nAsyncTimeProcedures::tAsyncTimeProcedure_tRSVP** out );
	unsigned char fn_005c6932_pad0[ 0xb8 ];
	tOptex fAccess;
};

// FUNCTION: STARFLEETOP 0x005c68ce
void fn_005c6932_owner::fn_005c68ce( nAsyncTimeProcedures::tAsyncTimeProcedure_tInitialize** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncTimeProcedures::tAsyncTimeProcedure_tInitialize( this );
}

// FUNCTION: STARFLEETOP 0x005c6932
void fn_005c6932_owner::fn_005c6932( nAsyncTimeProcedures::tAsyncTimeProcedure_tCauseTurnBreak** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncTimeProcedures::tAsyncTimeProcedure_tCauseTurnBreak( this );
}

// FUNCTION: STARFLEETOP 0x005c6996
void fn_005c6932_owner::fn_005c6996( nAsyncTimeProcedures::tTurnBreak** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncTimeProcedures::tTurnBreak( this );
}

// FUNCTION: STARFLEETOP 0x005c69fa
void fn_005c6932_owner::fn_005c69fa( nAsyncTimeProcedures::tAsyncTimeProcedure_tRegisterForTurnBreak** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncTimeProcedures::tAsyncTimeProcedure_tRegisterForTurnBreak( this );
}

// FUNCTION: STARFLEETOP 0x005c6a5e
void fn_005c6932_owner::fn_005c6a5e( nAsyncTimeProcedures::tAsyncTimeProcedure_tToggleTime** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncTimeProcedures::tAsyncTimeProcedure_tToggleTime( this );
}

// FUNCTION: STARFLEETOP 0x005c6ac2
void fn_005c6932_owner::fn_005c6ac2( nAsyncTimeProcedures::tAsyncTimeProcedure_tRSVP** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncTimeProcedures::tAsyncTimeProcedure_tRSVP( this );
}

// HYPOTHESIS: a name with a counted pointer after it (+0x30, reference count at +0xc of the
// pointee, taken to be an address); the class is not identified.
struct fn_005c6e0f_entry
{
	~fn_005c6e0f_entry();

	nSwitch::tUniqueName name;
	tSmartPtr<nSwitch::tAddress> address;
};

// FUNCTION: STARFLEETOP 0x005c6e0f
fn_005c6e0f_entry::~fn_005c6e0f_entry()
{
}

#include "unsorted/tCurrentTime.h"

// HYPOTHESIS: the owner is unknown; it returns a copy of the clock position at +0x100.
class fn_005c6e83_owner
{
public:
	tCurrentTime fn_005c6e83();

	char			pad00[0x100];
	tCurrentTime	m_100;
};

// FUNCTION: STARFLEETOP 0x005c6e83
tCurrentTime fn_005c6e83_owner::fn_005c6e83()
{
	return m_100;
}
