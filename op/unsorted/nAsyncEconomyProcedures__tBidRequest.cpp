#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

// Name from the exe's RTTI. Layout from the destructor 0x005562cc, which destroys the vector
// at +0x48 and the IDs at +0x28 and +0x18 before the base; it stores no vtable pointer, as
// only VC6's implicit destructor does, so the class declares none.
// The constructor 0x0055631c stores two dwords at +0x38 and +0x3c and the eight bytes of
// 1.0 at +0x40. HYPOTHESIS: the meaning of those members and of its arguments.
namespace nStoredProcedureArguments { class tBidRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tBidRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID param_3, nDatabase::tID param_4, int32 param_5, int32 param_6 );
		tBidRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID param_3, nDatabase::tID param_4, int32 param_5, int32 param_6, double param_7, const fn_005717f7_vector& param_8 );
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		nDatabase::tID field_18;
		nDatabase::tID field_28;
		int32 field_38;
		int32 field_3c;
		double field_40;
		fn_005717f7_vector field_48;
	};
}

// Name from the exe's RTTI (.?AVtBidRequest@nAsyncEconomyProcedures@@).
namespace nAsyncEconomyProcedures { class tBidRequest : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tBidRequest();

	protected:
		// HYPOTHESIS: member types and names are not recovered; field_48 follows the shape of
		// tTurnBreak's smart pointers.
		int32 field_44;
		tSmartPtr<tObject_005d3679> field_48;
		int32 field_4c;
		nStoredProcedureArguments::tBidRequest field_50;
	};
}

using namespace nAsyncEconomyProcedures;

// The implicit destructor, emitted here for field_50.
// FUNCTION: STARFLEETOP 0x005562cc ??1tBidRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055631c
nStoredProcedureArguments::tBidRequest::tBidRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID param_3, nDatabase::tID param_4, int32 param_5, int32 param_6 )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 ), field_28( param_4 ), field_38( param_5 ), field_3c( param_6 ), field_40( 1.0 )
{
}

// The original copies param_8 through the vector copy constructor 0x00571b81; its declaration
// is not on fn_005717f7_vector yet, so this build copies the vector inline.
// FUNCTION: STARFLEETOP 0x005563dd
nStoredProcedureArguments::tBidRequest::tBidRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID param_3, nDatabase::tID param_4, int32 param_5, int32 param_6, double param_7, const fn_005717f7_vector& param_8 )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 ), field_28( param_4 ), field_38( param_5 ), field_3c( param_6 ), field_40( param_7 ), field_48( param_8 )
{
}

// FUNCTION: STARFLEETOP 0x005a656a
// FUNCTION: STARFLEETOP 0x005a6586
nAsyncEconomyProcedures::tBidRequest::~tBidRequest()
{
}
