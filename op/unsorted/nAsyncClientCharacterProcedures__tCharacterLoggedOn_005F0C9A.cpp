// Unit:      unsorted/nAsyncClientCharacterProcedures__tCharacterLoggedOn_005F0C9A.cpp
// Functions: 0x005f0c9a to 0x005f0c9a, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Source/MetaClient/MetaClientCharacter/nAsyncClientCharacterProcedures__tCharacterLoggedOn.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"	// tCharacterRequest
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tCharacterLogOnCtlrC.h"
#include "unsorted/tCharacterLogOnRelayC.h"

// MATCH-ONLY: the exe folds the getter with tBaseException::GetFile (0x006fd600); defined inline
// over that name, as nSwitch__tResponse.h asks.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for the server's answer to a log-on: hands the controller the character with a code
// for the result; for the result 2 it calls the relay's slot 7 instead.
// MATCH-ONLY: the response's character (+0x10, 0x0058c2e1) is read under a name the symbol table has.
// HYPOTHESIS: the member at 0x44 is the log-on controller; the meanings of the results and the
// codes are not recovered.
// FUNCTION: STARFLEETOP 0x005f0c9a
void nAsyncClientCharacterProcedures::tCharacterLoggedOn::fn_005f0c9a( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kCharacterLoggedOn" << nLog::report;

	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tCharacterRequest::tCharacterResponse response( 0 );
	input >> response;

	fn_00719050();

	int32 code;
	switch( response.GetResult() )
	{
	case 0:
		code = 4;
		break;
	case 2:
		field_48->fn_slot7();
		return;
	case 3:
		code = 2;
		break;
	case 4:
		code = 1;
		break;
	case 8:
		code = 5;
		break;
	case 10:
		code = 6;
		break;
	default:
		code = 0;
		break;
	}

	( (tCharacterLogOnCtlrC*)field_44 )->fn_005f120d( *(const tClientCharacter*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1(), code );
}
