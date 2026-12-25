// Unit:      unsorted/tMetaClientPlayerListPanel.cpp
// Functions: 0x006024be to 0x00602bc7, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tInitialize.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOn.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOff.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterReceived.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

#include "Common/MemberCallback.h"
#include "unsorted/tMetaClientPanel.h"
#include "unsorted/tMetaClientPlayerListPanel.h"
#include "unsorted/tListBox_Base.h"
#include "unsorted/tNotifierAgent.h"

// The callback constructor is inlined at all four registrations.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>(
	tnMemberClass* pMemberClass, iMemberFunction pMemberFunction )
	: fpMemberClass( pMemberClass ), fpMemberFunction( pMemberFunction )
{
}

// HYPOTHESIS: a class with a tOptex at +0xb8 whose methods create a callback object under that lock,
// as 0x005f22f2 does; likely the panel itself, which is not declared that far.
class fn_00602784_owner {
public:
	void fn_00602784( nAsyncClientPlayerListProcedures::tInitialize** out );
	void fn_006027e8( nAsyncClientPlayerListProcedures::tCharacterLoggedOn** out );
	void fn_0060284c( nAsyncClientPlayerListProcedures::tCharacterLoggedOff** out );
	void fn_006028b0( nAsyncClientPlayerListProcedures::tCharacterReceived** out );
	unsigned char fn_00602784_pad0[ 0xb8 ];
	tOptex fAccess;
};

// MATCH-ONLY: slot 8 of the panel, seen two ways. 0x005cc106 takes a relay name and a number, so
// the 3 below is its second argument and slot 8 takes none; 0x005cc09f is declared with one
// argument, so there the 2 goes to slot 8.
class fn_006025f4_number
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual int32 vfunction8( int32 param_1 );
};

class fn_006025f4_name
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual const nSwitch::tUniqueName& vfunction8();
};

// FUNCTION: STARFLEETOP 0x006025f4
bool tMetaClientPlayerListPanel::fn_006025f4()
{
	tOptex::tGuard guard( (tOptex*)( (char*)this + 0xb8 ) );
	{
		tNotifierAgent agent;
		agent.fn_005cc09f( ( (fn_006025f4_number*)this )->vfunction8( 2 ) );
		agent.fn_005cc106( ( (fn_006025f4_name*)this )->vfunction8(), 3 );
	}
	return false;
}

// HYPOTHESIS: the panel's registration of its four procedure factories, as 0x005f5222. The panel
// is not declared far enough to show its base or its lock, hence the casts.
// FUNCTION: STARFLEETOP 0x00602670
void tMetaClientPlayerListPanel::fn_00602670()
{
	typedef tMemberCallback< tMetaClientPlayerListPanel, nSwitch::tAsyncProcedure** > tFactory;
	tOptex::tGuard guard( (tOptex*)( (char*)this + 0xb8 ) );
	((tMetaClientPanel*)this)->fn_0071b620( 0, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &fn_00602784_owner::fn_00602784 ) ) );
	((tMetaClientPanel*)this)->fn_0071b620( 2, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &fn_00602784_owner::fn_006027e8 ) ) );
	((tMetaClientPanel*)this)->fn_0071b620( 3, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &fn_00602784_owner::fn_0060284c ) ) );
	((tMetaClientPanel*)this)->fn_0071b620( 4, new tFactory( this, reinterpret_cast< tFactory::iMemberFunction >( &fn_00602784_owner::fn_006028b0 ) ) );
	guard.Leave();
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

struct fn_0060810e_entry;

// HYPOTHESIS: a global optex guards the table answered below; the original's names are not known.
extern tOptex g_00c3a138;
extern fn_0060810e_entry g_0087ae10;

// FUNCTION: STARFLEETOP 0x00602749
fn_0060810e_entry* fn_00602749()
{
	tOptex::tGuard guard( &g_00c3a138 );

	return &g_0087ae10;
}

// HYPOTHESIS: the int answered under the same lock; its name is not known.
extern int g_0087ae18;

// FUNCTION: STARFLEETOP 0x00602764
int fn_00602764()
{
	tOptex::tGuard guard( &g_00c3a138 );

	return g_0087ae18;
}

// FUNCTION: STARFLEETOP 0x00602784
void fn_00602784_owner::fn_00602784( nAsyncClientPlayerListProcedures::tInitialize** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerListProcedures::tInitialize( this );
}

// FUNCTION: STARFLEETOP 0x006027e8
void fn_00602784_owner::fn_006027e8( nAsyncClientPlayerListProcedures::tCharacterLoggedOn** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerListProcedures::tCharacterLoggedOn( (tMetaClientPlayerListPanel*)this );
}

// FUNCTION: STARFLEETOP 0x0060284c
void fn_00602784_owner::fn_0060284c( nAsyncClientPlayerListProcedures::tCharacterLoggedOff** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerListProcedures::tCharacterLoggedOff( this );
}

// FUNCTION: STARFLEETOP 0x006028b0
void fn_00602784_owner::fn_006028b0( nAsyncClientPlayerListProcedures::tCharacterReceived** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncClientPlayerListProcedures::tCharacterReceived( this );
}

// FUNCTION: STARFLEETOP 0x00602afd
void tMetaClientPlayerListPanel::fn_00602afd()
{
	tOptex::tGuard guard( (tOptex*)( (char*)this + 0xb8 ) );
	field_13c->vfunction51();
	field_13c = 0;
}

// FUNCTION: STARFLEETOP 0x00602b51
void tMetaClientPlayerListPanel::fn_00602b51( long message, long sender, long item, long type, long, long, long, long )
{
	tOptex::tGuard guard( (tOptex*)( (char*)this + 0xb8 ) );
	if( message == 0x202 && field_13c && sender == (long)field_13c && type == 6 && item > -1 )
	{
		fn_00602e18( (fn_00602e18_message*)field_13c->vfunction60( item ) );
	}
}
