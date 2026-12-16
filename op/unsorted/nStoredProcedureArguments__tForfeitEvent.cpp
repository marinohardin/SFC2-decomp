#include "unsorted/nStoredProcedureArguments__tForfeitEvent.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x005509e2
void nStoredProcedureArguments::tForfeitEvent::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_1c;
}

// FUNCTION: STARFLEETOP 0x00550a00
void nStoredProcedureArguments::tForfeitEvent::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_1c;
}

// FUNCTION: STARFLEETOP 0x00550a1e
nStoredProcedureArguments::tForfeitEvent::tForfeitEvent()
{
}

// MATCH-ONLY: the class's implicit destructor (0x00550a7f, unclaimed: it stores no vtable
// pointer), written out for its deleting one.
// FUNCTION: STARFLEETOP 0x00550a63
nStoredProcedureArguments::tForfeitEvent::~tForfeitEvent()
{
}

// FUNCTION: STARFLEETOP 0x00550ac3
nStoredProcedureArguments::tForfeitEvent::tForfeitEvent( nDatabase::tID id, int x, int y )
	: field_0c( id ), field_1c( x, y )
{
}
