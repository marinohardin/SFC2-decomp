//	nAsyncEconomyProcedures__tBidRequest.h
//
#if !defined( nAsyncEconomyProcedures__tBidRequest_h )
#define nAsyncEconomyProcedures__tBidRequest_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tBidRequest.h"

// Name from the exe's RTTI (.?AVtBidRequest@nAsyncEconomyProcedures@@).
namespace nAsyncEconomyProcedures { class tBidRequest : public nSwitch::tAsyncProcedure
	{
	public:
		// The parameter name is from the validate( relay ) text; its type is not known.
		tBidRequest( void* relay );
		virtual ~tBidRequest();

		// HYPOTHESIS: the callback for message 3, which the constructor registers.
		void fn_005a65d7( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: the callback for the answer: sends it on to whoever sent the request at
		// +0x50.
		void fn_005a66e1( const nDataStore::tBuffer* pBuffer );

	protected:
		// HYPOTHESIS: member types and names are not recovered; field_48 follows the shape of
		// tTurnBreak's smart pointers.
		int32 field_44;
		tSmartPtr<tObject_005d3679> field_48;
		int32 field_4c;
		nStoredProcedureArguments::tBidRequest field_50;
	};
}

#endif
