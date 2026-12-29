// Unit:      unsorted/nAsyncTimeProcedures__tRegisterForTurnBreak_005C5C6F.cpp
// Functions: 0x005c5c6f to 0x005c5c6f, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tScrapShipsRequest.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_005c5e5a_owner.h"
#include "unsorted/fn_005c6e83_owner.h"
#include "unsorted/nAsyncTimeProcedures__tRegisterForTurnBreak.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tNotify.h"

// HYPOTHESIS: the callback for a request to be told of the turn breaks: enters the name and the
// number of turns with the relay and answers with the relay's clock position.
// MATCH-ONLY: the linker folded three getters of the request with other classes' bodies, and the
// casts name them by the symbols they have there: the member at +0x48 (tNotify::fn_00547a1c), the
// name at +0x18 (tScrapShipsRequest::fn_0055e877) and vfunction9 (tString::mStrLen, 0x00716950).
// FUNCTION: STARFLEETOP 0x005c5c6f
void nAsyncTimeProcedures::tRegisterForTurnBreak::fn_005c5c6f( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tRegisterForTurnBreakRequest request;
	input >> request;

	fn_00719050();

	tCurrentTime time = ( (fn_005c6e83_owner*)fRelay )->fn_005c6e83();
	nStoredProcedureArguments::tRegisterForTurnBreakRequest::tRegisterForTurnBreakResponse response( time );
	if( ( (fn_005c5e5a_target*)fRelay )->fn_005c6d63( (const nSwitch::tUniqueName&)( (nStoredProcedureArguments::tScrapShipsRequest*)&request )->fn_0055e877(), ( (const tNotify*)&request )->fn_00547a1c() ) )
		response.fn_00716310( 0 );

	field_1c->fn_00714020( request.vfunction8().Get(), ( (const tString*)&request )->mStrLen(), &response );
}
