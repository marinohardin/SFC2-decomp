//	nStoredProcedureArguments__tSellShipRequest__tSellShipResponse.h
//
//	The response of tSellShipRequest (constructor 0x00559cd9).
//
#if !defined( nStoredProcedureArguments__tSellShipRequest__tSellShipResponse_h )
#define nStoredProcedureArguments__tSellShipRequest__tSellShipResponse_h

#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tResponse.h"

// HYPOTHESIS: only the member at +0x10, which the destructor destroys, is declared.
namespace nStoredProcedureArguments { class tSellShipRequest::tSellShipResponse : public nSwitch::tResponse
	{
	public:
		tSellShipResponse( int32 param_1 );

		nDatabase::tID field_10;
	};
}

#endif
