#include "unsorted/tMetaClientChatPanelCreator.h"
#include "unsorted/fn_004D3143.h"
#include <stdlib.h>
#include <string>

void fn_004d3306( long arg1 );
void fn_004bd431();

#include "unsorted/g_00c39a70_Owner.h"


// The SDK's template bodies, which Common/MemberCallback.h leaves to the units that instantiate
// them.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. The original sets no unwind state before
// the guard's release, so the compiler knew Leave cannot throw; here that takes the throw().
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

// Inline in the SDK; Optex.h declares it only.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// Emitted here, not in unsorted/tMetaClientChatPanel.cpp: it needs a Leave that cannot throw.
// FUNCTION: STARFLEETOP 0x005fc2a0
void tMetaClientChatPanel::fn_slot4()
{
	tOptex::tGuard guard( &field_b8 );
	fn_0071b620( 0,new tMemberCallback<tMetaClientChatPanel,nSwitch::tAsyncProcedure**>( this, &tMetaClientChatPanel::fn_005fc7c3 ) );
}

// FUNCTION: STARFLEETOP 0x005fc46f
void tMetaClientChatPanel::fn_005fc46f()
{
	tOptex::tGuard guard( &field_b8 );
	fn_004d3306( (long)g_00c39a70_Owner::g_s00c39a70.c_str() );
	fn_004d3306( (long)g_00c39a70_Owner::g_s00c39a48.c_str() );
}

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005fc842
void fn_005fc842()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005fc84e
tMetaClientChatPanelCreator::tMetaClientChatPanelCreator()
	: tMetaClientCreator("MetaClientChatPanel")
{
}

// FUNCTION: STARFLEETOP 0x005fc8bb
// FUNCTION: STARFLEETOP 0x005fc8d7
tMetaClientChatPanelCreator::~tMetaClientChatPanelCreator()
{
}

// HYPOTHESIS: the original returns the new object (a null-checked result is left in eax); the
// base declares the slot as void, so it is discarded here.
// FUNCTION: STARFLEETOP 0x005fc8e2
void tMetaClientChatPanelCreator::vfunction3()
{
	new tMetaClientChatPanel;
}
