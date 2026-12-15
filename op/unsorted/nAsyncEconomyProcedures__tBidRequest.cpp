#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments
{

	// Name from the exe's RTTI. Layout from the destructor 0x005562cc, which destroys the vector
	// at +0x48 and the IDs at +0x28 and +0x18 before the base; it stores no vtable pointer, as
	// only VC6's implicit destructor does, so the class declares none.
	// HYPOTHESIS: the bytes at +0x38 are not recovered.
	class tBidRequest : public nSwitch::tRequestWithResponse
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		nDatabase::tID field_18;
		nDatabase::tID field_28;
		int8u field_38[0x10];
		fn_005717f7_vector field_48;
	};

};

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

// FUNCTION: STARFLEETOP 0x005a656a
// FUNCTION: STARFLEETOP 0x005a6586
nAsyncEconomyProcedures::tBidRequest::~tBidRequest()
{
}
