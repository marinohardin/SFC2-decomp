// Unit:      unsorted/tEmpireEconomicStatus.cpp
// Functions: 0x005b65f8 to 0x005b68a4, 9 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/Streamable.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/Optex.h"
#include "unsorted/tEmpireEconomicStatus.h"

// The SDK's inline guard destructor, as in unsorted/tDistanceToEmpireBase.cpp.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: the header keeps the tOptex inside field_0c, so it is destroyed by hand. The
// destructor itself (0x005b67cf) is not claimed: that shape does not match it.
// FUNCTION: STARFLEETOP 0x005b666d
tEmpireEconomicStatus::~tEmpireEconomicStatus()
{
	tOptex* optex = (tOptex*)&field_0c[0x0c];

	// The original waits for the lock once before destroying it.
	optex->Enter();
	optex->Leave();
	optex->~tOptex();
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

// HYPOTHESIS: field_0c holds three floats and, at +0x18 of the object, a tOptex.
// FUNCTION: STARFLEETOP 0x005b68a4
void tEmpireEconomicStatus::fn_005b68a4( nDataStore::tInput& input )
{
	tOptex::tGuard guard( (tOptex*)&field_0c[0x0c] );
	input >> *(float*)&field_0c[0] >> *(float*)&field_0c[4] >> *(float*)&field_0c[8];
	guard.Leave();
}
