// Unit:      unsorted/fn_005CB000.cpp
// Functions: 0x005cb053 to 0x005cb18f, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Thread/Optex.h"
#include "unsorted/nAsyncChatProcedures__tInitialize.h"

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

// HYPOTHESIS: the 0x48-byte object built at the call site; the symbol table calls its constructor
// (0x005c84b3) the tMemberCallback of nAsyncChatProcedures::tRequestChatChannels. Real name and header unknown.
class fn_005c84b3_callback {
public:
	fn_005c84b3_callback( void* a );
	char pad00[0x48];
};

// HYPOTHESIS: the 0x48-byte object built at the call site; the symbol table calls its constructor
// (0x005c874c) the tMemberCallback of nAsyncChatProcedures::tRequestServerInfo. Real name and header unknown.
class fn_005c874c_callback {
public:
	fn_005c874c_callback( void* a );
	char pad00[0x48];
};

// HYPOTHESIS: the 0x48-byte object built at the call site; the symbol table calls its constructor
// (0x005c8095) the tMemberCallback of nAsyncChatProcedures::tCharacterLoggedOff. Real name and header unknown.
class fn_005c8095_callback {
public:
	fn_005c8095_callback( void* a );
	char pad00[0x48];
};

// HYPOTHESIS: a class with a tOptex at +0xb8 whose methods create a callback object under that lock;
// its name is not recovered.
class fn_005cb0bd_owner {
public:
	void fn_005cb053( nAsyncChatProcedures::tInitialize** out );
	void fn_005cb0bd( fn_005c84b3_callback** out );
	void fn_005cb126( fn_005c874c_callback** out );
	void fn_005cb18f( fn_005c8095_callback** out );
	unsigned char fn_005cb0bd_pad0[ 0xb8 ];
	tOptex fAccess;
	unsigned char fn_005cb0bd_padcc[ 4 ];
	void* field_d0;
};

// FUNCTION: STARFLEETOP 0x005cb053
void fn_005cb0bd_owner::fn_005cb053( nAsyncChatProcedures::tInitialize** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncChatProcedures::tInitialize( this, field_d0 );
}

// FUNCTION: STARFLEETOP 0x005cb0bd
void fn_005cb0bd_owner::fn_005cb0bd( fn_005c84b3_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_005c84b3_callback( field_d0 );
}

// FUNCTION: STARFLEETOP 0x005cb126
void fn_005cb0bd_owner::fn_005cb126( fn_005c874c_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_005c874c_callback( field_d0 );
}

// FUNCTION: STARFLEETOP 0x005cb18f
void fn_005cb0bd_owner::fn_005cb18f( fn_005c8095_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_005c8095_callback( field_d0 );
}
