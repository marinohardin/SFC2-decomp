// Unit:      unsorted/fn_005C68CE.cpp
// Functions: 0x005c68ce to 0x005c6ffb, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/nAsyncTimeProcedures__tInitialize.h"
#include "unsorted/nAsyncTimeProcedures__tTurnBreak.h"
#include "unsorted/nAsyncTimeProcedures__tCauseTurnBreak.h"
#include "unsorted/nAsyncTimeProcedures__tToggleTime.h"
#include "unsorted/nAsyncTimeProcedures__tRSVP.h"
#include "unsorted/nAsyncTimeProcedures__tRegisterForTurnBreak.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/fn_005c5e5a_owner.h"
#include "unsorted/fn_00715500_Object.h"

namespace nAsyncTimeProcedures
{













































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

#include "unsorted/fn_005c6932_owner.h"
// The class is in unsorted/fn_005c6932_owner.h; empty lines keep the line numbers.









// FUNCTION: STARFLEETOP 0x005c68ce
void fn_005c6932_owner::fn_005c68ce( nAsyncTimeProcedures::tInitialize** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncTimeProcedures::tInitialize( this );
}

// FUNCTION: STARFLEETOP 0x005c6932
void fn_005c6932_owner::fn_005c6932( nAsyncTimeProcedures::tAsyncTimeProcedure_tCauseTurnBreak** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = (nAsyncTimeProcedures::tAsyncTimeProcedure_tCauseTurnBreak*) new nAsyncTimeProcedures::tCauseTurnBreak( this );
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
	*out = (nAsyncTimeProcedures::tAsyncTimeProcedure_tRegisterForTurnBreak*) new nAsyncTimeProcedures::tRegisterForTurnBreak( this );
}

// FUNCTION: STARFLEETOP 0x005c6a5e
void fn_005c6932_owner::fn_005c6a5e( nAsyncTimeProcedures::tAsyncTimeProcedure_tToggleTime** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = (nAsyncTimeProcedures::tAsyncTimeProcedure_tToggleTime*) new nAsyncTimeProcedures::tToggleTime( this );
}

// FUNCTION: STARFLEETOP 0x005c6ac2
void fn_005c6932_owner::fn_005c6ac2( nAsyncTimeProcedures::tAsyncTimeProcedure_tRSVP** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = (nAsyncTimeProcedures::tAsyncTimeProcedure_tRSVP*) new nAsyncTimeProcedures::tRSVP( this );
}

// HYPOTHESIS: slot 1 of the object at +0xd4 is given the two settings, the other object and 0.
// FUNCTION: STARFLEETOP 0x005c6b26
void fn_005c5e5a_target::fn_005c6b26()
{
	tOptex::tGuard guard( &m_b8 );
	m_d4->vfunction2( m_dc.fn_005c7bd8(), m_dc.fn_005c7bf0(), m_d8, 0 );
}

// FUNCTION: STARFLEETOP 0x005c6b96
void fn_005c5e5a_target::fn_005c6b96()
{
	tOptex::tGuard guard( &m_b8 );
	m_d4->vfunction6();
}

// HYPOTHESIS: a name with a counted pointer after it (+0x30, reference count at +0xc of the
// pointee, taken to be an address); the class is not identified.
struct fn_005c6e0f_entry
{
	~fn_005c6e0f_entry();
	fn_005c6e0f_entry& operator=( const fn_005c6e0f_entry& other );

	nSwitch::tUniqueName name;
	tSmartPtr<nSwitch::tAddress> address;
	// HYPOTHESIS: the word the assignment copies last.
	int32u field_34;
};

// FUNCTION: STARFLEETOP 0x005c6e0f
fn_005c6e0f_entry::~fn_005c6e0f_entry()
{
}

// HYPOTHESIS: the casts: the name's assignment (0x00715500) is declared on fn_00715500_Object.
// FUNCTION: STARFLEETOP 0x005c6e4b
fn_005c6e0f_entry& fn_005c6e0f_entry::operator=( const fn_005c6e0f_entry& other )
{
	((fn_00715500_Object*)&name)->fn_00715500( (int32u)&other.name );
	address = other.address.Get();
	field_34 = other.field_34;
	return *this;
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

// FUNCTION: STARFLEETOP 0x005c6ea1
void fn_005c5e5a_target::fn_005c6ea1()
{
	tOptex::tGuard guard( &m_b8 );
	if( m_161 && m_15c == 0 )
	{
		m_161 = false;
		m_160 = false;
		m_cc->fn_00714000( &m_164, m_1ac, NULL );
	}
}

// FUNCTION: STARFLEETOP 0x005c6f12
void fn_005c5e5a_target::fn_005c6f12()
{
	tOptex::tGuard guard( &m_b8 );
	m_15c--;
	fn_005c6ea1();
}
