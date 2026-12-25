// Unit:      unsorted/nStoredProcedureArguments__tSellShipRequest__tSellShipResponse.cpp
// Functions: 0x00559cd9 to 0x00559d31, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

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

// FUNCTION: STARFLEETOP 0x00559cd9
nStoredProcedureArguments::tSellShipRequest::tSellShipResponse::tSellShipResponse( int32 param_1 )
	: tResponse( param_1 )
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tSellShipRequest::tSellShipResponse fn_00559d31_Response;

#pragma inline_depth(0)
void fn_00559d31_use( fn_00559d31_Response* response )
{
	response->fn_00559d31_Response::~fn_00559d31_Response();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00559d15 ??_GtSellShipResponse@tSellShipRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x00559d31 ??1tSellShipResponse@tSellShipRequest@nStoredProcedureArguments@@UAE@XZ
