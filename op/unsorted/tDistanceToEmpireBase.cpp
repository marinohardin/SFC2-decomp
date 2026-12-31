// Unit:      unsorted/tDistanceToEmpireBase.cpp
#include "Common/DataStore/Streamable.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Thread/Optex.h"

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

#include "unsorted/tDistanceToEmpireBase.h"
#include "unsorted/tEmpireEconomicStatus.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005b6271
void fn_005b6271()
{
	atexit( fn_004bd431 );
}














// The copy constructor expands this destructor; the same definition is in Common/Thread/Thread.cpp.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The SDK's inline destructor; with its body in view the compiler sets no unwind state before
// calling it from ~tDistanceToEmpireBase, as the original does.
// HYPOTHESIS: the original took it from the SDK header; here it is repeated as
// unsorted/tMetaMapHex.cpp does.
inline tOptex::~tOptex()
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

// FUNCTION: STARFLEETOP 0x005b627d
tDistanceToEmpireBase::tDistanceToEmpireBase() :
	m0c( -2 ),
	m10( -1 ),
	m14( 1.0f ),
	m18( fn_005d4c97()->DefaultThreadObjectUse() )
{
	m18.Enter();
	m18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b630e
tDistanceToEmpireBase::tDistanceToEmpireBase( long first, long second ) :
	m0c( first ),
	m10( second )
{
	m18.Enter();
	m18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b6376
tDistanceToEmpireBase::tDistanceToEmpireBase( const tDistanceToEmpireBase& other )
{
	tOptex::tGuard guard( &m18 );
	dc_CopyValues( other );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005b63e9
tDistanceToEmpireBase& tDistanceToEmpireBase::dc_CopyValues( const tDistanceToEmpireBase& other )
{
	tOptex::tGuard guard( &m18 );
	if( this != &other )
	{
		m0c = ((tDistanceToEmpireBase&)other).dc_GetEmpire();
		m10 = ((tDistanceToEmpireBase&)other).fn_005b64dc();
		m14 = ((tEmpireEconomicStatus*)&other)->fn_005b681f();
	}
	guard.Leave();
	return *this;
}

// FUNCTION: STARFLEETOP 0x005b62f2
// FUNCTION: STARFLEETOP 0x005b644e
tDistanceToEmpireBase::~tDistanceToEmpireBase()
{
	m18.Enter();
	m18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b649e
long tDistanceToEmpireBase::dc_GetEmpire()
{
	m18.Enter();
	long value = m0c;
	m18.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005b64bb
void tDistanceToEmpireBase::fn_005b64bb( float value )
{
	m18.Enter();
	m14 = value;
	m18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b64dc
long tDistanceToEmpireBase::fn_005b64dc()
{
	m18.Enter();
	long value = m10;
	m18.Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005b64f9
void tDistanceToEmpireBase::fn_005b64f9( long value )
{
	m18.Enter();
	m10 = value;
	m18.Leave();
}

// HYPOTHESIS: the casts; the two longs go through the writer the linker folded into 0x00535919.
// FUNCTION: STARFLEETOP 0x005b651a
void tDistanceToEmpireBase::StreamOut( nDataStore::tOutput& output ) const
{
	tOptex::tGuard guard( &((tDistanceToEmpireBase*)this)->m18 );
	output << (int32u)m0c << (int32u)m10 << m14;
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x005b6579
void tDistanceToEmpireBase::StreamIn( nDataStore::tInput& input )
{
	tOptex::tGuard guard( &m18 );
	input >> m0c >> m10 >> m14;
	guard.Leave();
}
