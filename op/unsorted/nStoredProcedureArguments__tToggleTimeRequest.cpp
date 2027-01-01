// Unit:      unsorted/nStoredProcedureArguments__tToggleTimeRequest.cpp
// Functions: 0x0054f305 to 0x0054f37d, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: tInput::Get is called out of line (0x0042a309).
#define DATASTORE_OUT_OF_LINE_GET
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/Streamable.h"

#include "unsorted/nStoredProcedureArguments__tToggleTimeRequest.h"
// The class is in the header above.
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// nothing names the object or its class.
// FUNCTION: STARFLEETOP 0x0054f2f9
void fn_0054f2f9()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x0054f305
nStoredProcedureArguments::tToggleTimeRequest::tToggleTimeRequest() {}


// FUNCTION: STARFLEETOP 0x0054f319
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and nothing here defines a
// destructor to stack it on, so it is written out as a member.
nStoredProcedureArguments::tToggleTimeRequest* nStoredProcedureArguments::tToggleTimeRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tToggleTimeRequest::~tToggleTimeRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0054f335
nStoredProcedureArguments::tToggleTimeRequest::tToggleTimeRequest( bool param_1 )
	: field_0c( param_1 )
{
}

// FUNCTION: STARFLEETOP 0x0054f352
nStoredProcedureArguments::tToggleTimeRequest::~tToggleTimeRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054f35d
void nStoredProcedureArguments::tToggleTimeRequest::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c;
}

// FUNCTION: STARFLEETOP 0x0054f37d
void nStoredProcedureArguments::tToggleTimeRequest::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c;
}
