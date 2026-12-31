// Unit:      unsorted/tEmpireEconomicStatus.cpp
// Functions: 0x005b65f8 to 0x005b68a4, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/Streamable.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Thread/Optex.h"
#include "unsorted/tEmpireEconomicStatus.h"
#include "unsorted/tDistanceToEmpireBase.h"

tThreadState *fn_005d4c97();

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005b65ec
void fn_005b65ec()
{
	atexit( fn_004bd431 );
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. 0x005b676a sets no unwind state before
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

// The SDK's inline guard destructor, as in unsorted/tDistanceToEmpireBase.cpp.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view, as in
// unsorted/fn_005F9000.cpp; with throw() 0x005b67cf sets no unwind state before the call.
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

// FUNCTION: STARFLEETOP 0x005b65f8
tEmpireEconomicStatus::tEmpireEconomicStatus() :
	m0c( -2 ),
	m10( -1 ),
	m14( 0 ),
	field_18( fn_005d4c97()->DefaultThreadObjectUse() )
{
	field_18.Enter();
	field_18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b6689
tEmpireEconomicStatus::tEmpireEconomicStatus( long first, long second, float third ) :
	m0c( first ),
	m10( second ),
	m14( third )
{
	field_18.Enter();
	field_18.Leave();
}

// FUNCTION: STARFLEETOP 0x005b66f7
tEmpireEconomicStatus::tEmpireEconomicStatus( const tEmpireEconomicStatus& copy )
{
	tOptex::tGuard guard( &field_18 );
	fn_005b676a( copy );
	guard.Leave();
}

// HYPOTHESIS: an assignment; the two longs are read by tDistanceToEmpireBase's locked readers,
// whose bodies the linker may have folded with this class's.
// FUNCTION: STARFLEETOP 0x005b676a
tEmpireEconomicStatus& tEmpireEconomicStatus::fn_005b676a( const tEmpireEconomicStatus& other )
{
	tOptex::tGuard guard( (tOptex*)&field_0c[0x0c] );

	if( this != &other )
	{
		*(long*)&field_0c[0] = ((tDistanceToEmpireBase*)&other)->dc_GetEmpire();
		*(long*)&field_0c[4] = ((tDistanceToEmpireBase*)&other)->fn_005b64dc();
		*(float*)&field_0c[8] = ((tEmpireEconomicStatus*)&other)->fn_005b681f();
	}

	return *this;
}

// FUNCTION: STARFLEETOP 0x005b666d
// FUNCTION: STARFLEETOP 0x005b67cf
tEmpireEconomicStatus::~tEmpireEconomicStatus()
{
	tOptex* optex = (tOptex*)&field_0c[0x0c];

	// The original waits for the lock once before destroying it.
	optex->Enter();
	optex->Leave();
}

// HYPOTHESIS: a locked read of the third float.
// FUNCTION: STARFLEETOP 0x005b681f
float tEmpireEconomicStatus::fn_005b681f()
{
	tOptex* optex = (tOptex*)&field_0c[0x0c];
	optex->Enter();
	float value = *(float*)&field_0c[8];
	optex->Leave();
	return value;
}

// FUNCTION: STARFLEETOP 0x005b6845
void tEmpireEconomicStatus::StreamOut( nDataStore::tOutput& output ) const
{
	tOptex::tGuard guard( (tOptex*)&field_18 );
	// MATCH-ONLY: the casts name the writes the linker folded into 0x00535919.
	output << (int32u)m0c << (int32u)m10 << m14;
	guard.Leave();
}

// HYPOTHESIS: the read takes all three values as floats, the first two being longs elsewhere.
// FUNCTION: STARFLEETOP 0x005b68a4
void tEmpireEconomicStatus::fn_005b68a4( nDataStore::tInput& input )
{
	tOptex::tGuard guard( (tOptex*)&field_0c[0x0c] );
	input >> *(float*)&field_0c[0] >> *(float*)&field_0c[4] >> *(float*)&field_0c[8];
	guard.Leave();
}
