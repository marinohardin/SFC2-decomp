// Unit:      unsorted/nStoredProcedureArguments__tSetMustPlayRequest.cpp
// Functions: 0x00555bcf to 0x00555caa, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy (0x0042a31c)
#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"

#include "unsorted/nStoredProcedureArguments__tSetMustPlayRequest.h"
// The class is in the header; empty lines keep the line numbers.













#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// nothing names the object or its class.
// FUNCTION: STARFLEETOP 0x00555bc3
void fn_00555bc3()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00555bcf
void nStoredProcedureArguments::tSetMustPlayRequest::StreamIn( nDataStore::tInput& input )
{
	field_1c = ( input >> field_0c ).Get() != 0;
}

// FUNCTION: STARFLEETOP 0x00555bf4
void nStoredProcedureArguments::tSetMustPlayRequest::StreamOut( nDataStore::tOutput& output ) const
{
	( output << field_0c ).Put( field_1c );
}

// FUNCTION: STARFLEETOP 0x00555c20
nStoredProcedureArguments::tSetMustPlayRequest::tSetMustPlayRequest()
{
}

// FUNCTION: STARFLEETOP 0x00555c59 ??_GtSetMustPlayRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the class declares none.
// FUNCTION: STARFLEETOP 0x00555c75 ??1tSetMustPlayRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00555caa
nStoredProcedureArguments::tSetMustPlayRequest::tSetMustPlayRequest( nDatabase::tID param_1, bool param_2 )
	: field_0c( param_1 ), field_1c( param_2 )
{
}
