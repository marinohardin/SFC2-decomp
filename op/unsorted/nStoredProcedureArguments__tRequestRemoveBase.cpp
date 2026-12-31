// Unit:      unsorted/nStoredProcedureArguments__tRequestRemoveBase.cpp
// Functions: 0x0055e8bf to 0x0055e9c7, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the original calls the out-of-line copy of the 4-byte reader (0x00535998).
#define DATASTORE_OUT_OF_LINE_READ_INT32U

#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/tCompressedPosition.h"

#include "unsorted/nStoredProcedureArguments__tRequestRemoveBase.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0055e8b3
void fn_0055e8b3() { atexit( fn_004bd431 ); }









// FUNCTION: STARFLEETOP 0x0055e8bf
nStoredProcedureArguments::tRequestRemoveBase::tRequestRemoveBase()
	: field_0c( -1, -1 )
{
}

// FUNCTION: STARFLEETOP 0x0055e918
nStoredProcedureArguments::tRequestRemoveBase::tRequestRemoveBase( const tCompressedPosition& position, int32u param_2, int32u param_3 )
	: field_0c( position ), field_20( param_2 ), field_24( param_3 )
{
}

// FUNCTION: STARFLEETOP 0x0055e8fc
// FUNCTION: STARFLEETOP 0x0055e966
nStoredProcedureArguments::tRequestRemoveBase::~tRequestRemoveBase()
{
}

// FUNCTION: STARFLEETOP 0x0055e9a1
void nStoredProcedureArguments::tRequestRemoveBase::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_20 << field_24;
}

// FUNCTION: STARFLEETOP 0x0055e9c7
void nStoredProcedureArguments::tRequestRemoveBase::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_20 >> field_24;
}
