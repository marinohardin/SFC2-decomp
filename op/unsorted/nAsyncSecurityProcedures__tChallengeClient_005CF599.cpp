// Unit:      unsorted/nAsyncSecurityProcedures__tChallengeClient_005CF599.cpp
// Functions: 0x005cf599 to 0x005cf599, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0055f80d_owner.h"
#include "unsorted/fn_005d01da_owner.h"
#include "unsorted/nAsyncSecurityProcedures__tChallengeClient.h"
#include "unsorted/nStoredProcedureArguments__tServerChallengeRequest__tServerChallengeResponse.h"
#include "unsorted/nSwitch__tAddress.h"

// HYPOTHESIS: the callback for a client's request for a challenge: answers with the string the
// security controller makes. The controller's class is the placeholder of its neighbours.
// MATCH-ONLY: the cast names the response's setter (0x0055f80d) by the one symbol it has.
// FUNCTION: STARFLEETOP 0x005cf599
void nAsyncSecurityProcedures::tChallengeClient::fn_005cf599( const nDataStore::tBuffer* pBuffer )
{
	fn_00719050();

	nStoredProcedureArguments::tServerChallengeRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();

	nStoredProcedureArguments::tServerChallengeRequest::tServerChallengeResponse response;
	( (fn_0055f80d_owner*)&response )->fn_0055f80d( ( (fn_005d01da_owner*)field_44 )->fn_005d024a() );

	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
