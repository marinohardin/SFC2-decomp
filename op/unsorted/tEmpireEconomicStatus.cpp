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

// HYPOTHESIS: field_0c holds three floats and, at +0x18 of the object, a tOptex.
// FUNCTION: STARFLEETOP 0x005b68a4
void tEmpireEconomicStatus::fn_005b68a4( nDataStore::tInput& input )
{
	tOptex::tGuard guard( (tOptex*)&field_0c[0x0c] );
	input >> *(float*)&field_0c[0] >> *(float*)&field_0c[4] >> *(float*)&field_0c[8];
	guard.Leave();
}
