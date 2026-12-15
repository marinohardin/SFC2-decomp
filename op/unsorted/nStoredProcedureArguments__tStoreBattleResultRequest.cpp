#include "unsorted/nStoredProcedureArguments__tStoreBattleResultRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseObject.h"

// FUNCTION: STARFLEETOP 0x0054ceec
void nStoredProcedureArguments::tStoreBattleResultRequest::StreamIn( nDataStore::tInput& input )
{
	input >> *static_cast<nDataStore::tStreamable*>( reinterpret_cast<nDatabase::tDatabaseObject*>( field_10 ) );
}
