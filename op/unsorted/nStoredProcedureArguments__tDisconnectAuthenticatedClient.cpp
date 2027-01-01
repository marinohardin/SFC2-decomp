//	nStoredProcedureArguments__tDisconnectAuthenticatedClient.cpp: the arguments of the
//	DisconnectAuthenticatedClient stored procedure.
// Evidence:  class (RTTI; original file unknown)

// MATCH-ONLY: the original calls the out-of-line copies of both string operators
// (0x0042a116, 0x0042a397), so their inline definitions are left out here.
#define DATASTORE_OUT_OF_LINE_WRITE
#define DATASTORE_OUT_OF_LINE_READ_STRING

#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tDisconnectAuthenticatedClient.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055f6b4
void fn_0055f6b4() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x0055f6c0
nStoredProcedureArguments::tDisconnectAuthenticatedClient::tDisconnectAuthenticatedClient()
{
}

// FUNCTION: STARFLEETOP 0x0055f701
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
nStoredProcedureArguments::tDisconnectAuthenticatedClient* nStoredProcedureArguments::tDisconnectAuthenticatedClient::scalar_deleting_destructor( unsigned char flags )
{
	this->tDisconnectAuthenticatedClient::~tDisconnectAuthenticatedClient();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0055f71d
nStoredProcedureArguments::tDisconnectAuthenticatedClient::tDisconnectAuthenticatedClient( const std::string& name )
	: field_0c( name )
{
}

// FUNCTION: STARFLEETOP 0x0055f777
nStoredProcedureArguments::tDisconnectAuthenticatedClient::~tDisconnectAuthenticatedClient()
{
}

// FUNCTION: STARFLEETOP 0x0055f7b4
void nStoredProcedureArguments::tDisconnectAuthenticatedClient::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c;
}

// FUNCTION: STARFLEETOP 0x0055f7c4
void nStoredProcedureArguments::tDisconnectAuthenticatedClient::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c;
}
