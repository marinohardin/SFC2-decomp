// Unit:      unsorted/nAsyncSecurityProcedures__tVerifyClient_005CFA62.cpp
// Functions: 0x005cfa62 to 0x005cfd75, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Common/Settings.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tScrapShipsRequest.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0055fc9d_Object.h"
#include "unsorted/fn_005cfe9d_owner.h"
#include "unsorted/fn_005d01da_owner.h"
#include "unsorted/nAsyncSecurityProcedures__tVerifyClient.h"
#include "unsorted/nStoredProcedureArguments__tVerifyClientRequest.h"
#include "unsorted/nSwitch__tAddress.h"

std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// The callback for a client's request to be verified: checks its CD key and its files, and answers
// with the text of the result.
// MATCH-ONLY: the casts name the functions by the one symbol each has: the request's getters
// (0x0055e877 for the member at +0x18, 0x0055fc9d and its neighbours for the others) and its
// vfunction9 (tString::mStrLen, 0x00716950).
// HYPOTHESIS: not exact only because the analysis splits off the tail after the catch block
// (0x005cfd75), so the rebuilt tail scores as extra; the bytes before it have no difference.
// FUNCTION: STARFLEETOP 0x005cfa62
void nAsyncSecurityProcedures::tVerifyClient::fn_005cfa62( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tVerifyClientRequest request;
	nDataStore::tInput input( pBuffer );
	input >> request;

	fn_00719050();

	nStoredProcedureArguments::tVerifyClientRequest::tVerifyClientRequestResponse response;
	try
	{
		if( ( (fn_005cfe9d_owner*)this )->fn_005cfe9d( (int)( (fn_0055fc9d_Object*)&request )->fn_0055fcab(), (int)( (fn_0055fc9d_Object*)&request )->fn_0055fc9d(), (int)( (fn_0055fc9d_Object*)&request )->fn_0055fca4() ) )
		{
			std::stringstream reason;
			if( ( (fn_005d01da_owner*)field_44 )->fn_005d037d( (int)&( (nStoredProcedureArguments::tScrapShipsRequest*)&request )->fn_0055e877(), (int)&reason ) == true )
			{
				response.m10 = 0;
				response.m14 = "Successful security check";
			}
			else
			{
				std::string message;
				fn_005d481f()->GetValue( "Assets/Files/SecurityCheckFailureMessage", &message );

				std::stringstream error;
				fn_00404e8a( fn_00404e8a( error, message ), reason.str() );
				fn_00404e8a( nLog::info << "Client failed to authorize: ", reason.str() ) << nLog::report;
				throw error.str();
			}
		}
		else
		{
			std::string message;
			fn_005d481f()->GetValue( "Assets/Files/CDCheckFailureMessage", &message );

			std::stringstream error;
			fn_00404e8a( fn_00404e8a( error, message ), field_60 );
			throw error.str();
		}
	}
	catch( std::string message )
	{
		response.m10 = 1;
		response.m14 = message;
	}

	field_1c->fn_00714020( request.vfunction8().Get(), ( (const tString*)&request )->mStrLen(), &response );
}
