// Unit:      unsorted/nAsyncDatabaseProcedure__tAddNotifier_00572BBC.cpp
// Functions: 0x00572bbc to 0x00572bbc, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncDatabaseProcedure__tAddNotifier.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForNotify__tRegisterForNotifyResponse.h"

using namespace nAsyncDatabaseProcedure;

// MATCH-ONLY: the linker folded the request's getter of its notify (+0x1c) with
// tSellShipRequest's (0x0055e613); the cast reaches it under the name the symbol table has.
#define FN_00572BBC_NOTIFY( request ) \
	( (const tNotify&)( (const nStoredProcedureArguments::tSellShipRequest&)request ).fn_0055e613() )

// HYPOTHESIS: the callback for the request: stores the notify and answers with it, or answers
// with the status 2 when the database already holds one like it.
// MATCH-ONLY: the request's vfunction9 (+0x14, 0x00716950) is folded with tString::mStrLen.
// FUNCTION: STARFLEETOP 0x00572bbc
void tAddNotifier::fn_00572bbc( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tRegisterForNotify request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();
	if( !fpAsyncDatabase->vfunction63( (tNotify*)&FN_00572BBC_NOTIFY( request ) ) )
	{
		tNotify notify( FN_00572BBC_NOTIFY( request ) );
		fpAsyncDatabase->vfunction36( &notify );
		nStoredProcedureArguments::tRegisterForNotify::tRegisterForNotifyResponse response( notify );
		response.fn_00716310( 0 );
		nSwitch::tSwitch::fn_00713b20()->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
	}
	else
	{
		nStoredProcedureArguments::tRegisterForNotify::tRegisterForNotifyResponse response( FN_00572BBC_NOTIFY( request ) );
		response.fn_00716310( 2 );
		nSwitch::tSwitch::fn_00713b20()->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );
	}
}
