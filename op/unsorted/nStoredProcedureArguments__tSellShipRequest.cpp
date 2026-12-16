#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00559d66
tSellShipRequest::tSellShipRequest()
{
}

// The original declares no destructor: the one at 0x00559e17 stores no vtable pointer.
// The deleting destructor 0x00559dfb stays unclaimed: it needs a definition to sit on.
// FUNCTION: STARFLEETOP 0x00559e17 ??1tSellShipRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00559e7f
tSellShipRequest::tSellShipRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, const nDatabase::tID& param_4 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	  m_1c( param_3 ),
	  m_2c( param_4 )
{
	// HYPOTHESIS: the original stores -1 here before it copies the tIDs, as an initializer of
	// a 32-bit member at +0x18; the header still declares it as bytes for fn_0055e613.
	*reinterpret_cast<int32*>( m_18 ) = -1;
}

};
