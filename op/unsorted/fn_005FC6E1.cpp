// Unit:      unsorted/fn_005FC6E1.cpp
// Functions: 0x005fc6e1 to 0x005fc7c3, 6 in op/UNITS.tsv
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

struct fn_0060810e_entry;

// HYPOTHESIS: a global optex guards the table answered below; the original's names are not known.
extern tOptex g_00c39a10;
extern fn_0060810e_entry g_00879390;

int fn_00607906( int param_1, int param_2, int param_3 );

// HYPOTHESIS: a colour with red in the low byte, converted by 0x00607906; no class is known.
// FUNCTION: STARFLEETOP 0x005fc762
int __stdcall fn_005fc762( unsigned int color )
{
	return (short)fn_00607906( color, color >> 8, color >> 16 );
}

// FUNCTION: STARFLEETOP 0x005fc781
fn_0060810e_entry* fn_005fc781()
{
	tOptex::tGuard guard( &g_00c39a10 );

	return &g_00879390;
}

// HYPOTHESIS: the int answered under the same lock; its name is not known.
extern int g_00879398;

// FUNCTION: STARFLEETOP 0x005fc79c
int fn_005fc79c()
{
	tOptex::tGuard guard( &g_00c39a10 );

	return g_00879398;
}

// The class is in a header of its own; empty lines keep the line numbers.
#include "unsorted/fn_005fc7bc_owner.h"








// FUNCTION: STARFLEETOP 0x005fc7bc
int fn_005fc7bc_owner::fn_005fc7bc()
{
	return m_f8;
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. The original sets no unwind state before
// the guard's release below, so the compiler knew Leave cannot throw; here that takes the throw().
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

#include "unsorted/tMetaClientChatPanelCreator.h"
#include "unsorted/nAsyncChatPanelProcedures__tInitialize.h"

// FUNCTION: STARFLEETOP 0x005fc7c3
void tMetaClientChatPanel::fn_005fc7c3( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncChatPanelProcedures::tInitialize( this, field_d8 );
}
