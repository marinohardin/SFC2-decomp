// Unit:      unsorted/fn_0054D96F.cpp
// Functions: 0x0054d96f to 0x0054d9b4, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseObject.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexTerrainRequest__tResponse.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x0054d963
void fn_0054d963() { atexit( fn_004bd431 ); }

// HYPOTHESIS: the stream operators of the list at +0x140, not yet recovered.
nDataStore::tOutput& fn_0054db6f( nDataStore::tOutput& output, const void* list );
nDataStore::tInput& fn_0054dbba( nDataStore::tInput& input, void* list );

// FUNCTION: STARFLEETOP 0x0054d96f
void nStoredProcedureArguments::tMetaMapHexTerrainRequest::tResponse::StreamOut( nDataStore::tOutput& output ) const
{
	fn_0054db6f( output << m_10, field_140 ) << *reinterpret_cast< const nDatabase::tDatabaseObject* >( field_e0 );
}

// FUNCTION: STARFLEETOP 0x0054d9b4
void nStoredProcedureArguments::tMetaMapHexTerrainRequest::tResponse::StreamIn( nDataStore::tInput& input )
{
	fn_0054dbba( input >> m_10, field_140 ) >> *reinterpret_cast< nDatabase::tDatabaseObject* >( field_e0 );
}
