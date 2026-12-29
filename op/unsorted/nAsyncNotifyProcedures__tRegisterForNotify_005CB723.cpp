// Unit:      unsorted/nAsyncNotifyProcedures__tRegisterForNotify_005CB723.cpp
// Functions: 0x005cb723 to 0x005cb723, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncNotifyProcedures__tRegisterForNotify.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForNotify__tRegisterForNotifyResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tNotifyCtrlS.h"

// HYPOTHESIS: the callback for the request to be told of an event: registers the request's
// notification with the controller and answers, when an answer is asked for, whether it worked.
// MATCH-ONLY: the cast names the getter of the notification, folded with
// tSellShipRequest::fn_0055e613, by its one symbol.
// FUNCTION: STARFLEETOP 0x005cb723
void nAsyncNotifyProcedures::tRegisterForNotify::fn_005cb723( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tRegisterForNotify& request = field_4c;
	input >> request;

	fn_00719050();

	bool registered = false;
	if( ( (tNotifyCtrlS*)field_44 )->fn_005cc942( (const tNotify&)( (const nStoredProcedureArguments::tSellShipRequest&)request ).fn_0055e613() ) )
	{
		registered = true;
	}

	nStoredProcedureArguments::tRegisterForNotify::tRegisterForNotifyResponse response;
	if( registered )
	{
		response.fn_00716310( 0 );
	}
	else
	{
		response.fn_00716310( 2 );
	}

	if( request.vfunction7() )
	{
		nSwitch::tSwitch::fn_00713b20()->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
	}
}
