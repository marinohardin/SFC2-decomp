// Unit:      unsorted/nStoredProcedureArguments__tRequestBaseTransitionVictoryPointAdjustment.cpp
// Functions: 0x0054e9c2 to 0x0054ead2, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/Streamable.h"
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the constructor builds a tHexPoint at +0x0c; later members are not recovered.
namespace nStoredProcedureArguments { class tRequestBaseTransitionVictoryPointAdjustment : public nDataStore::tStreamable
	{
	public:
		tRequestBaseTransitionVictoryPointAdjustment();
		virtual ~tRequestBaseTransitionVictoryPointAdjustment();
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		tHexPoint field_0c;
	};
}

// FUNCTION: STARFLEETOP 0x0054e9c2
nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment::tRequestBaseTransitionVictoryPointAdjustment()
{
}

// FUNCTION: STARFLEETOP 0x0054ea67
nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment::~tRequestBaseTransitionVictoryPointAdjustment()
{
}
