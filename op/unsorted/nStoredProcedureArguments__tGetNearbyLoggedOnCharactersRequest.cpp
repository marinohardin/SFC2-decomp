// Unit:      unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest.cpp

// MATCH-ONLY: the original calls the out-of-line tInput::Get (0x0042a309).
#define DATASTORE_OUT_OF_LINE_GET

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tGetNearbyLoggedOnCharactersRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x00554fee
nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest::tGetNearbyLoggedOnCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const tServCharacter& character, int32 param_4, bool param_5, int32 param_6 )
	: tRequestWithResponse( replyAddress, param_2 ),
	  field_18( character ),
	  field_178( param_4 ),
	  field_17c( param_6 ),
	  field_180( param_5 )
{
}

// FUNCTION: STARFLEETOP 0x0055508c
nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest::tGetNearbyLoggedOnCharactersRequest()
	: field_18( 0 ),
	  field_178( 0 ),
	  field_17c( -1 ),
	  field_180( true )
{
}

// FUNCTION: STARFLEETOP 0x00555070
// FUNCTION: STARFLEETOP 0x005550da
nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest::~tGetNearbyLoggedOnCharactersRequest()
{
}

// FUNCTION: STARFLEETOP 0x00555115
void nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18 << field_178 << field_17c << field_180;
}

// FUNCTION: STARFLEETOP 0x00555173
void nStoredProcedureArguments::tGetNearbyLoggedOnCharactersRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> field_18 >> field_178 >> field_17c >> field_180;
}
