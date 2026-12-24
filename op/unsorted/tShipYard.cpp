// Unit:      unsorted/tShipYard.cpp
// Functions: 0x0058fcdb to 0x0058fded, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/fn_0058fef2_owner.h"

tThreadState* fn_005d4c97();

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. 0x0058fd8f sets no unwind state before the guard's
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

// MATCH-ONLY: the SDK's inline destructor, as in unsorted/tDistanceToEmpireBase.cpp; with its body
// in view and throw() the compiler sets no unwind state before calling it from ~tShipYard.
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// HYPOTHESIS: the member names; the optex at +0x04 and the values at +0x18 and +0x1c are laid out
// as fn_0058fef2_owner's, whose readers 0x0058fd8f calls on another tShipYard.
class tShipYard
{
public:
	tShipYard();
	tShipYard( int a1, int a2 );
	virtual ~tShipYard();
	void* scalar_deleting_destructor( unsigned char flags );
	tShipYard& fn_0058fd8f( const tShipYard& other );

	tOptex	m_04;
	int		m_18;
	int		m_1c;
	float	m_20;
};

// FUNCTION: STARFLEETOP 0x0058fcdb
tShipYard::tShipYard()
	: m_04( fn_005d4c97()->DefaultThreadObjectUse() )
{
}

// FUNCTION: STARFLEETOP 0x0058fd06
void* tShipYard::scalar_deleting_destructor( unsigned char flags )
{
	// MATCH-ONLY: spells out the compiler-generated deleting destructor, as
	// Common/DataStore/Streamable.cpp does; the destructor itself is not rebuilt.
	tShipYard::~tShipYard();
	if( flags & 1 )
	{
		::operator delete( this );
	}
	return this;
}

// FUNCTION: STARFLEETOP 0x0058fd22
tShipYard::tShipYard( int a1, int a2 )
	: m_04( fn_005d4c97()->DefaultThreadObjectUse() ),
	m_18( a1 ),
	m_1c( a2 ),
	m_20( 0.0f )
{
	m_04.Enter();
	m_04.Leave();
}

// FUNCTION: STARFLEETOP 0x0058fd8f
tShipYard& tShipYard::fn_0058fd8f( const tShipYard& other )
{
	tOptex::tGuard guard( &m_04 );

	if( this != &other )
	{
		m_18 = ((fn_0058fef2_owner*)&other)->fn_0058fef2();
		m_1c = ((fn_0058fef2_owner*)&other)->fn_0058ff0f();
		m_20 = 0.0f;
	}

	return *this;
}

// FUNCTION: STARFLEETOP 0x0058fded
tShipYard::~tShipYard()
{
	m_04.Enter();
	m_04.Leave();
}
