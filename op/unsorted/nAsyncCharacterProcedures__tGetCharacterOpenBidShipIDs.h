//	nAsyncCharacterProcedures__tGetCharacterOpenBidShipIDs.h
//
#if !defined( nAsyncCharacterProcedures__tGetCharacterOpenBidShipIDs_h )
#define nAsyncCharacterProcedures__tGetCharacterOpenBidShipIDs_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterOpenBidShipIDsRequest__tGetCharacterOpenBidShipIDsResponse.h"

// Name from the exe's RTTI; only the virtual destructor and the members it destroys are
// recovered.
namespace nAsyncCharacterProcedures { class tGetCharacterOpenBidShipIDs : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetCharacterOpenBidShipIDs();

	protected:
		// HYPOTHESIS: member names are not recovered; the smart pointer's type follows the
		// other procedures' (its tRefCount sits at +0xc).
		tSmartPtr<tObject_005d3679> field_44;
		nStoredProcedureArguments::tGetCharacterOpenBidShipIDsRequest field_48;

	public:
		tGetCharacterOpenBidShipIDs();
		// HYPOTHESIS: the callback for the request: reads it and sends its own to the address
		// 0x005d2d7e returns.
		void fn_0059486d( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: the callback for the answer, which the constructor registers under 0x14.
		void fn_00594943( const nDataStore::tBuffer* pBuffer );
	};
}

#endif
