//	nStoredProcedureArguments__tRegisterForNotify.cpp
//
//	Functions of nStoredProcedureArguments::tRegisterForNotify; the original file is unknown.
//
#define DATASTORE_OUT_OF_LINE_GET
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForNotify.h"

// FUNCTION: STARFLEETOP 0x0055f35a
nStoredProcedureArguments::tRegisterForNotify::tRegisterForNotify() :
	field_18( false )
{
}

// FUNCTION: STARFLEETOP 0x0055f3b1
nStoredProcedureArguments::tRegisterForNotify::tRegisterForNotify( const tNotify& notify ) :
	field_18( false ),
	field_1c( notify )
{
}

// FUNCTION: STARFLEETOP 0x0055f395
// FUNCTION: STARFLEETOP 0x0055f3f1
nStoredProcedureArguments::tRegisterForNotify::~tRegisterForNotify()
{
}

// FUNCTION: STARFLEETOP 0x0055f42c
void nStoredProcedureArguments::tRegisterForNotify::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_1c << field_18;

	if( field_18 )
	{
		tRequestWithResponse::StreamOut( output );
	}
}

// FUNCTION: STARFLEETOP 0x0055f476
void nStoredProcedureArguments::tRegisterForNotify::StreamIn( nDataStore::tInput& input )
{
	field_18 = ( input >> field_1c ).Get() != 0;

	if( field_18 )
	{
		tRequestWithResponse::vfunction3( input );
	}
}
