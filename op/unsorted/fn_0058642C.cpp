// Unit:      unsorted/fn_0058642C.cpp
// Functions: 0x0058642c to 0x005866b3, 7 in op/UNITS.tsv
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

// HYPOTHESIS: the 0x54-byte object built at the call site; the symbol table calls its constructor
// (0x0057bbb4) the tMemberCallback of nAsyncMissionProcedures::tInitialize. Real name and header unknown.
class fn_0057bbb4_callback {
public:
	fn_0057bbb4_callback( void* a, void* owner );
	char pad00[0x54];
};

// HYPOTHESIS: the 0x8c-byte object built at the call site; the symbol table calls its constructor
// (0x0057e639) the tMemberCallback of nAsyncMissionProcedures::tTurnBreak. Real name and header unknown.
class fn_0057e639_callback {
public:
	fn_0057e639_callback( void* a, void* owner );
	char pad00[0x8c];
};

// HYPOTHESIS: the 0x3b8-byte object built at the call site; the symbol table calls its constructor
// (0x0057bfd0) the tMemberCallback of nAsyncMissionProcedures::tMatchCharacter. Real name and header unknown.
class fn_0057bfd0_callback {
public:
	fn_0057bfd0_callback( void* a, void* owner );
	char pad00[0x3b8];
};

// HYPOTHESIS: the 0x620-byte object built at the call site; the symbol table calls its constructor
// (0x0057727b) the tMemberCallback of nAsyncMissionProcedures::tChooseMission. Real name and header unknown.
class fn_0057727b_callback {
public:
	fn_0057727b_callback( void* a, void* owner );
	char pad00[0x620];
};

// HYPOTHESIS: the 0x9c-byte object built at the call site; the symbol table calls its constructor
// (0x0057aec6) the tMemberCallback of nAsyncMissionProcedures::tForfeitCharacter. Real name and header unknown.
class fn_0057aec6_callback {
public:
	fn_0057aec6_callback( void* a, void* owner );
	char pad00[0x9c];
};

// HYPOTHESIS: the 0x4c-byte object built at the call site; the symbol table calls its constructor
// (0x0057ac8a) the tMemberCallback of nAsyncMissionProcedures::tClearMissionSetting. Real name and header unknown.
class fn_0057ac8a_callback {
public:
	fn_0057ac8a_callback( void* a );
	char pad00[0x4c];
};

// HYPOTHESIS: a class with a tOptex at +0xb8 whose methods create a callback object under that lock;
// its name is not recovered.
class fn_0058642c_owner {
public:
	void fn_0058642c( fn_0057bbb4_callback** out );
	void fn_00586496( fn_0057e639_callback** out );
	void fn_00586503( fn_0057bfd0_callback** out );
	void fn_00586570( fn_0057727b_callback** out );
	void fn_005865dd( fn_0057aec6_callback** out );
	void fn_0058664a( fn_0057ac8a_callback** out );
	void fn_005866b3( void* value );
	unsigned char fn_0058642c_pad0[ 0xb8 ];
	tOptex fAccess;
	unsigned char fn_0058642c_padcc[ 4 ];
	void* field_d0;
	void* field_d4;
};

// FUNCTION: STARFLEETOP 0x0058642c
void fn_0058642c_owner::fn_0058642c( fn_0057bbb4_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_0057bbb4_callback( field_d0, this );
}

// FUNCTION: STARFLEETOP 0x00586496
void fn_0058642c_owner::fn_00586496( fn_0057e639_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_0057e639_callback( field_d0, this );
}

// FUNCTION: STARFLEETOP 0x00586503
void fn_0058642c_owner::fn_00586503( fn_0057bfd0_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_0057bfd0_callback( field_d0, this );
}

// FUNCTION: STARFLEETOP 0x00586570
void fn_0058642c_owner::fn_00586570( fn_0057727b_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_0057727b_callback( field_d0, this );
}

// FUNCTION: STARFLEETOP 0x005865dd
void fn_0058642c_owner::fn_005865dd( fn_0057aec6_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_0057aec6_callback( field_d0, this );
}

// FUNCTION: STARFLEETOP 0x0058664a
void fn_0058642c_owner::fn_0058664a( fn_0057ac8a_callback** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new fn_0057ac8a_callback( field_d0 );
}

// FUNCTION: STARFLEETOP 0x005866b3
void fn_0058642c_owner::fn_005866b3( void* value )
{
	tOptex::tGuard guard( &fAccess );
	field_d4 = value;
}
