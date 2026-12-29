// Unit:      unsorted/nAsyncClientMapProcedures__tRequestLogonInformation_005E100B.cpp

#include <string>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tRequestLogonInformation.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_00553d1a_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tLogonInformationRequest.h"
#include "unsorted/tMessageDialog.h"
#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/tNotifierAgent.h"

long __fastcall fn_005c7fb3( char* param_1 );	// defined in unsorted/fn_005C7EAC.cpp

// Reads the number of retries the server allows and asks for the player's character.
// FUNCTION: STARFLEETOP 0x005e100b
void nAsyncClientMapProcedures::tRequestLogonInformation::fn_005e100b( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kRequestLogonInformation" << nLog::report;

	nStoredProcedureArguments::tLogonInformationRequest request( 3 );
	nDataStore::tInput input( buffer );
	input >> request;

	fn_00719050();

	field_4c = fn_005c7fb3( (char*)&request );
	field_50 = 0;
	tRequestLogonInformation::vfunction5();
}

// Reads the player's character and puts its icon on the map panel, or asks again when the server
// could not give it.
// MATCH-ONLY: the exe folds the response's getter with nException::tBaseException::GetFile
// (0x006fd600); the casts call the folded and unnamed members by the names they are claimed with.
// FUNCTION: STARFLEETOP 0x005e10a6
void nAsyncClientMapProcedures::tRequestLogonInformation::fn_005e10a6( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	if( ( (nException::tBaseException&)response ).tBaseException::GetFile() )
	{
		if( field_48 == NULL )
		{
			field_48 = new tMessageDialog( "Character logon unsuccessful; retrying...", "Comm Error" );
			fn_005e151a();
		}
		else
			Sleep( 5000 );

		if( field_50++ < field_4c )
			tRequestLogonInformation::vfunction5();
		else
		{
			nLog::error << "Could not retrieve logon information from the server." << nLog::report;
			throw;
		}
	}
	else
	{
		if( field_48 != NULL )
		{
			field_48->fn_00600922( &std::string( "Success" ) );
			field_48->fn_00600857( &std::string( "Logon Complete!" ) );
			fn_005e151a();
			Sleep( 500 );
			delete field_48;
			field_48 = NULL;
		}

		fn_00719050();

		fn_0042a480_object* character = (fn_0042a480_object*)( (fn_00553d1a_owner&)response ).fn_00553d1a();
		if( character != NULL )
		{
			tHexPoint position = character->FUN_0042abe4();
			( (tMetaClientMapPanel*)field_44 )->fn_005e5c72( position );
			( (tMetaClientMapPanel*)field_44 )->fn_005e5abe();

			nDatabase::tID id = character->FUN_0042a9ba();
			tMetaMapNormalIcon icon( 9, id, 0, position, tPoint( -1, -1 ), *(const tPoint*)character->FUN_0042aa4b() );
			( (tMetaClientMapPanel*)field_44 )->fn_005e66b7( (const fn_005ea9ce_elem&)icon );

			tNotifierAgent agent;
			agent.fn_005cbd35( id );
		}
	}
}
