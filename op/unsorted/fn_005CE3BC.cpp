// Unit:      unsorted/fn_005CE3BC.cpp
// Functions: 0x005ce3bc to 0x005ce491, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Thread/Optex.h"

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

// HYPOTHESIS: the 0xf0-byte object built at the call site; the symbol table calls its constructor
// (0x005cb62e) the tMemberCallback of nAsyncNotifyProcedures::tRegisterForNotify. Real name and header unknown.
class fn_005cb62e_callback {
public:
	fn_005cb62e_callback( void* a );
	char pad00[0xf0];
};

// HYPOTHESIS: the 0x48-byte object built at the call site; the symbol table calls its constructor
// (0x005cb843) the tMemberCallback of nAsyncNotifyProcedures::tSparkNotifyEvent. Real name and header unknown.
class fn_005cb843_callback {
public:
	fn_005cb843_callback( void* a );
	char pad00[0x48];
};

class fn_005ce3bc_owner;

// HYPOTHESIS: the 0x50-byte object built at the call site; the symbol table calls its constructor
// (0x005cb50c) the tMemberCallback of nAsyncNotifyProcedures::tInitialize. Real name and header unknown.
class fn_005cb50c_callback {
public:
	fn_005cb50c_callback( void* a, fn_005ce3bc_owner* owner );
	char pad00[0x50];
};

// HYPOTHESIS: a class with a tOptex at +0xb8 whose methods create a callback object under that lock;
// its name is not recovered.
class fn_005ce3bc_owner {
public:
	void fn_005ce3bc( fn_005cb62e_callback** out );
	void fn_005ce428( fn_005cb843_callback** out );
	void fn_005ce491( fn_005cb50c_callback** out );
	unsigned char fn_005ce3bc_pad0[ 0xb8 ];
	tOptex fAccess;
	unsigned char fn_005ce3bc_padcc[ 4 ];
	void* field_d0;
};

// FUNCTION: STARFLEETOP 0x005ce3bc
void fn_005ce3bc_owner::fn_005ce3bc( fn_005cb62e_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_005cb62e_callback( field_d0 );
}

// FUNCTION: STARFLEETOP 0x005ce428
void fn_005ce3bc_owner::fn_005ce428( fn_005cb843_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_005cb843_callback( field_d0 );
}

// FUNCTION: STARFLEETOP 0x005ce491
void fn_005ce3bc_owner::fn_005ce491( fn_005cb50c_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_005cb50c_callback( field_d0, this );
}
