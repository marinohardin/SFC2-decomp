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

// The destructor itself (0x005b67cf) is not claimed.
// FUNCTION: STARFLEETOP 0x005b666d
tEmpireEconomicStatus::~tEmpireEconomicStatus()
{
	tOptex* optex = (tOptex*)&field_0c[0x0c];

	// The original waits for the lock once before destroying it.
	optex->Enter();
	optex->Leave();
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

// HYPOTHESIS: an assignment; the two longs are read by tDistanceToEmpireBase's locked readers,
// whose bodies the linker may have folded with this class's.
// FUNCTION: STARFLEETOP 0x005b676a
tEmpireEconomicStatus& tEmpireEconomicStatus::fn_005b676a( const tEmpireEconomicStatus& other )
{
	tOptex::tGuard guard( (tOptex*)&field_0c[0x0c] );

	if( this != &other )
	{
		*(long*)&field_0c[0] = ((tDistanceToEmpireBase*)&other)->fn_005b649e();
		*(long*)&field_0c[4] = ((tDistanceToEmpireBase*)&other)->fn_005b64dc();
		*(float*)&field_0c[8] = ((tEmpireEconomicStatus*)&other)->fn_005b681f();
	}

	return *this;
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
