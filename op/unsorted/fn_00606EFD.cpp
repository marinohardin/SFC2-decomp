#include <string>
#include "Common/Thread/Optex.h"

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

class fn_00606f87_owner;

// HYPOTHESIS: the 0x47c-byte object built by fn_00606f87 is unnamed; its constructor takes the owner.
class fn_00606f87_object
{
public:
	fn_00606f87_object( fn_00606f87_owner *owner );

	char	m_pad[0x47c];
};

#include "unsorted/fn_00606f87_owner.h"













#include "unsorted/tSecurityRelayC.h"

// The SDK's template bodies, which Common/MemberCallback.h leaves to the units that instantiate
// them.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

namespace nSwitch { class tAsyncProcedure; }

// Emitted here, not in unsorted/tSecurityRelayC.cpp: it needs a Leave that cannot throw.
// FUNCTION: STARFLEETOP 0x00606e96
void tSecurityRelayC::fn_slot4()
{
	typedef void (tSecurityRelayC::*iResult)( nSwitch::tAsyncProcedure** result );
	tOptex::tGuard guard( &field_b8 );
	// MATCH-ONLY: the callee 0x00606f87 is claimed on fn_00606f87_owner, which is this class.
	fn_0071b620( 0,new tMemberCallback<tSecurityRelayC,nSwitch::tAsyncProcedure**>( this, reinterpret_cast<iResult>( &fn_00606f87_owner::fn_00606f87 ) ) );
}

#include "unsorted/tBaseWeapon.h"

// FUNCTION: STARFLEETOP 0x00606efd
void tBaseWeapon::vfunction145(int param_1)
{
    field_d0 = param_1;
}

// FUNCTION: STARFLEETOP 0x00606f0a
void fn_00606f87_owner::fn_00606f0a( std::string value )
{
	m_d4 = value;
}

// FUNCTION: STARFLEETOP 0x00606f4b
std::string fn_00606f87_owner::fn_00606f4b() const
{
	return m_d4;
}

// FUNCTION: STARFLEETOP 0x00606f87
void fn_00606f87_owner::fn_00606f87( fn_00606f87_object **out )
{
	tOptex::tGuard guard( &m_b8 );

	*out = new fn_00606f87_object( this );
}
