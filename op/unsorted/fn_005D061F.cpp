// Unit:      unsorted/fn_005D061F.cpp
// Functions: 0x005d061f to 0x005d07c4, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Thread/Optex.h"
#include "unsorted/nAsyncSecurityProcedures__tInitialize.h"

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

// HYPOTHESIS: the 0x70-byte object built at the call site; the symbol table calls its constructor
// (0x005cf967) the tMemberCallback of nAsyncSecurityProcedures::tVerifyClient. Real name and header unknown.
class fn_005cf967_callback {
public:
	fn_005cf967_callback( void* a );
	char pad00[0x70];
};

// HYPOTHESIS: the 0x48-byte object built at the call site; the symbol table calls its constructor
// (0x005cf50a) the tMemberCallback of nAsyncSecurityProcedures::tChallengeClient. Real name and header unknown.
class fn_005cf50a_callback {
public:
	fn_005cf50a_callback( void* a );
	char pad00[0x48];
};

// HYPOTHESIS: the 0x48-byte object built at the call site; the symbol table calls its constructor
// (0x005cf748) the tMemberCallback of nAsyncSecurityProcedures::tDisconnectAuthenticatedClient. Real name and
// header unknown.
class fn_005cf748_callback {
public:
	fn_005cf748_callback( void* a );
	char pad00[0x48];
};

// HYPOTHESIS: a class with a tOptex at +0xb8 whose methods create a callback object under that lock;
// its name is not recovered.
class fn_005d0689_owner {
public:
	void fn_005d061f( nAsyncSecurityProcedures::tInitialize** out );
	void fn_005d0689( fn_005cf967_callback** out );
	// HYPOTHESIS: the next two are taken to be members of the same class.
	void fn_005d06f2( fn_005cf50a_callback** out );
	void fn_005d075b( fn_005cf748_callback** out );
	unsigned char fn_005d0689_pad0[ 0xb8 ];
	tOptex fAccess;
	unsigned char fn_005d0689_padcc[ 4 ];
	void* field_d0;
};

// FUNCTION: STARFLEETOP 0x005d061f
void fn_005d0689_owner::fn_005d061f( nAsyncSecurityProcedures::tInitialize** out )
{
	tOptex::tGuard guard( &fAccess );
	// HYPOTHESIS: this class is the relay the procedure's constructor takes.
	*out = new nAsyncSecurityProcedures::tInitialize( (fn_005cf925_class*)this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x005d0689
void fn_005d0689_owner::fn_005d0689( fn_005cf967_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_005cf967_callback( field_d0 );
}

// FUNCTION: STARFLEETOP 0x005d06f2
void fn_005d0689_owner::fn_005d06f2( fn_005cf50a_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_005cf50a_callback( field_d0 );
}

// FUNCTION: STARFLEETOP 0x005d075b
void fn_005d0689_owner::fn_005d075b( fn_005cf748_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_005cf748_callback( field_d0 );
}
