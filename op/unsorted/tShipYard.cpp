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

#include "unsorted/tShipYard.h"
















#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0058fccf _$E22
fn_004bd431_Object g_0058fccf_object;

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
tShipYard& tShipYard::operator=( const tShipYard& other )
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
