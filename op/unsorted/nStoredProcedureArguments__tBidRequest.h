//	nStoredProcedureArguments__tBidRequest.h
//
//	Name from the exe's RTTI (.?AVtBidRequest@nStoredProcedureArguments@@), whose base is
//	nSwitch::tRequestWithResponse. Vftable 0x007b1994: the scalar deleting destructor 0x005562b0,
//	StreamOut 0x005564a0, StreamIn 0x005564fa, then the base's slots. Its nested response,
//	tBidResponse, is in unsorted/nStoredProcedureArguments__tBidRequest__tBidResponse.h.
//
#if !defined( nStoredProcedureArguments__tBidRequest_h )
#define nStoredProcedureArguments__tBidRequest_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// Layout from the destructor 0x005562cc, which destroys the vector at +0x48 and the IDs at +0x28
// and +0x18 before the base; it stores no vtable pointer, as only VC6's implicit destructor does,
// so the class declares none.
// The constructor 0x0055631c stores two dwords at +0x38 and +0x3c and the eight bytes of
// 1.0 at +0x40. HYPOTHESIS: the meaning of those members and of its arguments.
namespace nStoredProcedureArguments { class tBidRequest : public nSwitch::tRequestWithResponse
	{
	public:
		// Defined by its qualified name in its own header, so that the manifest reads it.
		class tBidResponse;

		tBidRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID param_3, nDatabase::tID param_4, int32 param_5, int32 param_6 );
		tBidRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID param_3, nDatabase::tID param_4, int32 param_5, int32 param_6, double param_7, const fn_005717f7_vector& param_8 );
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		nDatabase::tID field_18;
		nDatabase::tID field_28;
		int32s field_38;
		int32s field_3c;
		double field_40;
		fn_005717f7_vector field_48;
	};
}

// HYPOTHESIS: the size; the vector at +0x48 is the last member the destructor destroys.
typedef char nStoredProcedureArguments_tBidRequest_size_is_0x58[ sizeof( nStoredProcedureArguments::tBidRequest ) == 0x58 ? 1 : -1 ];

#endif
