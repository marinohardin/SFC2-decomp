// Unit:      unsorted/nStoredProcedureArguments__tGetPoliticalTensionRequest.cpp
// Functions: 0x0054ba49 to 0x0054bb10, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nStoredProcedureArguments__tGetPoliticalTensionRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x0054ba49
nStoredProcedureArguments::tGetPoliticalTensionRequest::tGetPoliticalTensionRequest()
	: field_18( -1 ),
	  field_1c( -1 )
{
}

// MATCH-ONLY: the deleting destructor has no source line, so it is written out as a member; with
// inline expansion off it calls the destructor.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x0054ba63
nStoredProcedureArguments::tGetPoliticalTensionRequest* nStoredProcedureArguments::tGetPoliticalTensionRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tGetPoliticalTensionRequest::~tGetPoliticalTensionRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x0054ba7f
nStoredProcedureArguments::tGetPoliticalTensionRequest::tGetPoliticalTensionRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, int32 param_3, int32 param_4 )
	: nSwitch::tRequestWithResponse( replyAddress, param_2 ),
	  field_18( param_3 ),
	  field_1c( param_4 )
{
}

// FUNCTION: STARFLEETOP 0x0054badf
nStoredProcedureArguments::tGetPoliticalTensionRequest::~tGetPoliticalTensionRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054baea
void nStoredProcedureArguments::tGetPoliticalTensionRequest::fn_0054baea( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	output << field_18 << field_1c;
}

// MATCH-ONLY: with inline expansion off, operator>>( float& ) is called, as the original calls it.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x0054bb10
void nStoredProcedureArguments::tGetPoliticalTensionRequest::fn_0054bb10( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	input >> reinterpret_cast<float&>( field_18 ) >> reinterpret_cast<float&>( field_1c );
}
#pragma inline_depth()
