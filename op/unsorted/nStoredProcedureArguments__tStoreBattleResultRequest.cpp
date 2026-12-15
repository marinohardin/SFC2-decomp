#include "unsorted/nStoredProcedureArguments__tStoreBattleResultRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Database/DatabaseObject.h"

// FUNCTION: STARFLEETOP 0x0054ceec
void nStoredProcedureArguments::tStoreBattleResultRequest::StreamIn( nDataStore::tInput& input )
{
	input >> *static_cast<nDataStore::tStreamable*>( reinterpret_cast<nDatabase::tDatabaseObject*>( field_10 ) );
}

// FUNCTION: STARFLEETOP 0x0054cf07
void nStoredProcedureArguments::tStoreBattleResultRequest::StreamOut( nDataStore::tOutput& output ) const
{
	output << *static_cast<const nDataStore::tStreamable*>( reinterpret_cast<const nDatabase::tDatabaseObject*>( field_10 ) );
}
