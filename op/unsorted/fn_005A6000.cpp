// Unit:      unsorted/fn_005A6000.cpp
// Functions: 0x005a6014 to 0x005a60e9, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Thread/Optex.h"
#include "unsorted/nAsyncNewsProcedures__tTurnBreak.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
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

// HYPOTHESIS: the 0xe4-byte object built at the call site; the symbol table calls its constructor
// (0x005a529e) the tMemberCallback of nAsyncNewsProcedures::tAcceptNews. Real name and header unknown.
class fn_005a529e_callback {
public:
	fn_005a529e_callback( void* a );
	char pad00[0xe4];
};

// HYPOTHESIS: the 0x70-byte object built at the call site; the symbol table calls its constructor
// (0x005a57b8) the tMemberCallback of nAsyncNewsProcedures::tRequestNews. Real name and header unknown.
class fn_005a57b8_callback {
public:
	fn_005a57b8_callback( void* a );
	char pad00[0x70];
};

// HYPOTHESIS: a class with a tOptex at +0xb8 whose methods create a callback object under that lock;
// its name is not recovered.
class fn_005a6014_owner {
public:
	void fn_005a6014( fn_005a529e_callback** out );
	void fn_005a6080( fn_005a57b8_callback** out );
	void fn_005a60e9( nAsyncNewsProcedures::tTurnBreak** out );
	unsigned char fn_005a6014_pad0[ 0xb8 ];
	tOptex fAccess;
	unsigned char fn_005a6014_padcc[ 4 ];
	void* field_d0;
};

// FUNCTION: STARFLEETOP 0x005a6014
void fn_005a6014_owner::fn_005a6014( fn_005a529e_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_005a529e_callback( field_d0 );
}

// FUNCTION: STARFLEETOP 0x005a6080
void fn_005a6014_owner::fn_005a6080( fn_005a57b8_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_005a57b8_callback( field_d0 );
}

// FUNCTION: STARFLEETOP 0x005a60e9
void fn_005a6014_owner::fn_005a60e9( nAsyncNewsProcedures::tTurnBreak** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncNewsProcedures::tTurnBreak();
}
