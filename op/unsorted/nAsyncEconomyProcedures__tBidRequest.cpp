#include "Switch/AsyncProcedure.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments
{

	// Name from the exe's RTTI; destructor 0x005562cc.
	// HYPOTHESIS: a request with a response, like the other procedures' arguments.
	class tBidRequest : public nSwitch::tRequestWithResponse
	{
	public:
		virtual ~tBidRequest();

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );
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

// FUNCTION: STARFLEETOP 0x005a656a
// FUNCTION: STARFLEETOP 0x005a6586
nAsyncEconomyProcedures::tBidRequest::~tBidRequest()
{
}
