//	nStoredProcedureArguments__tRequestBaseTransitionVictoryPointAdjustment.h
//
//	Name from the exe's RTTI. The members are in
//	unsorted/nStoredProcedureArguments__tRequestBaseTransitionVictoryPointAdjustment.cpp.
//
#if !defined( nStoredProcedureArguments__tRequestBaseTransitionVictoryPointAdjustment_h )
#define nStoredProcedureArguments__tRequestBaseTransitionVictoryPointAdjustment_h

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

#endif
