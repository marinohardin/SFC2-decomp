// Unit:      unsorted/nStoredProcedureArguments__tReportNewsRequest.cpp

// MATCH-ONLY: the original calls the out-of-line tInput::Get (0x0042a309).
#define DATASTORE_OUT_OF_LINE_GET

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tReportNewsRequest.h"
#include "unsorted/nSwitch__tAddress.h"

// FUNCTION: STARFLEETOP 0x0055ce1d
nStoredProcedureArguments::tReportNewsRequest::tReportNewsRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055ce70
nStoredProcedureArguments::tReportNewsRequest::tReportNewsRequest( const tNewsStory& story )
	: field_18( story ),
	  field_98( false )
{
}

// FUNCTION: STARFLEETOP 0x0055ceb3
nStoredProcedureArguments::tReportNewsRequest::tReportNewsRequest( const tNewsStory& story, tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_3 )
	: tRequestWithResponse( replyAddress, param_3 ),
	  field_18( story ),
	  field_98( true )
{
}

// FUNCTION: STARFLEETOP 0x0055ce54
// FUNCTION: STARFLEETOP 0x0055cf21
nStoredProcedureArguments::tReportNewsRequest::~tReportNewsRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055cf5c
void nStoredProcedureArguments::tReportNewsRequest::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_18 << field_98;
	if( field_98 )
		tRequestWithResponse::StreamOut( output );
}

// FUNCTION: STARFLEETOP 0x0055cfac
void nStoredProcedureArguments::tReportNewsRequest::StreamIn( nDataStore::tInput& input )
{
	input >> field_18 >> field_98;
	if( field_98 )
		tRequestWithResponse::vfunction3( input );
}
