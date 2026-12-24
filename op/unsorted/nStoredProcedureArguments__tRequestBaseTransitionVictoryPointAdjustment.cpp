// Unit:      unsorted/nStoredProcedureArguments__tRequestBaseTransitionVictoryPointAdjustment.cpp
// Functions: 0x0054e9c2 to 0x0054ead2, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: a tHexPoint at +0x0c and three numbers after it; their names are not recovered,
// int32 follows the way StreamOut pushes them to the stream operators.
namespace nStoredProcedureArguments { class tRequestBaseTransitionVictoryPointAdjustment : public nDataStore::tStreamable
	{
	public:
		tRequestBaseTransitionVictoryPointAdjustment();
		tRequestBaseTransitionVictoryPointAdjustment( const tHexPoint& hex, int32 param_2, int32 param_3, int32 param_4 );
		virtual ~tRequestBaseTransitionVictoryPointAdjustment();
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		tHexPoint field_0c;
		int32 field_20;
		int32 field_24;
		int32 field_28;
	};
}

// FUNCTION: STARFLEETOP 0x0054e9c2
nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment::tRequestBaseTransitionVictoryPointAdjustment()
{
}

// FUNCTION: STARFLEETOP 0x0054ea17
nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment::tRequestBaseTransitionVictoryPointAdjustment( const tHexPoint& hex, int32 param_2, int32 param_3, int32 param_4 )
	: field_0c( hex ), field_20( param_2 ), field_24( param_3 ), field_28( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x0054ea67
nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment::~tRequestBaseTransitionVictoryPointAdjustment()
{
}

// FUNCTION: STARFLEETOP 0x0054eaa2
void nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_20 << field_24 << field_28;
}

// FUNCTION: STARFLEETOP 0x0054ead2
void nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_20 >> field_24 >> field_28;
}
