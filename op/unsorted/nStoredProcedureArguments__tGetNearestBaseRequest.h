//	nStoredProcedureArguments__tGetNearestBaseRequest.h
//
//	Name from the exe's RTTI (.?AVtGetNearestBaseRequest@nStoredProcedureArguments@@), whose
//	base is nSwitch::tRequestWithResponse. Vftable 0x007b0e7c: the scalar deleting destructor
//	0x0054b766, StreamOut 0x0054b707, StreamIn 0x0054b6de, then the base's slots.
//	Constructors 0x0054b72f and 0x0054b7b7, destructor 0x0054b782.
//
#if !defined( nStoredProcedureArguments__tGetNearestBaseRequest_h )
#define nStoredProcedureArguments__tGetNearestBaseRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tHexPoint.h"

namespace nStoredProcedureArguments
{
	// The destructor of nAsyncMapProcedures::tGetNearestBase (0x005ac128) destroys the base and
	// a tHexPoint at +0x1c inline, so the destructor is the implicit one.
	class tGetNearestBaseRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// The nested response, by RTTI (.?AVtGetNearestBaseResponse@tGetNearestBaseRequest@
		// nStoredProcedureArguments@@): constructor 0x0054b627, scalar deleting destructor
		// 0x0054b663, destructor 0x0054b67f. Its layout is not recovered.
		class tGetNearestBaseResponse;

		tGetNearestBaseRequest();
		// 0x0054b7b7. HYPOTHESIS: the parameter names.
		tGetNearestBaseRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, long param_3, tHexPoint hex );

		// 0x0054b707: the base's StreamOut, +0x18 through operator<<( int32u ) (0x00535919),
		// then +0x1c through the tStreamable operator; 0x0054b6de reads them back after the
		// base's slot 2, the first with operator>>( long& ) (0x00535998).
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void vfunction3( nDataStore::tInput& input );
		// HYPOTHESIS: the original has only the one slot-2 override (vfunction3 here, because the
		// base names it so); this declaration keeps the class instantiable until the base declares
		// tStreamable's StreamIn.
		virtual	void StreamIn( nDataStore::tInput& input );

		long field_18;
		tHexPoint field_1c;
	};
};

typedef char nStoredProcedureArguments_tGetNearestBaseRequest_size_is_0x30[ sizeof( nStoredProcedureArguments::tGetNearestBaseRequest ) == 0x30 ? 1 : -1 ];

#endif
