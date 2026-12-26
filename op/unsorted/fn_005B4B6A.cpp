// Unit:      unsorted/fn_005B4B6A.cpp
// Functions: 0x005b4b6a to 0x005b4c29, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMapProcedures__tUpdateHex.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"

// The library's vector assignment for object updates, claimed in unsorted/fn_00598591.cpp.
template<> std::vector< nDatabase::tDatabaseObjectUpdate >& std::vector< nDatabase::tDatabaseObjectUpdate >::operator=( const std::vector< nDatabase::tDatabaseObjectUpdate >& _X );

// HYPOTHESIS: the callback for the update request: keeps it and passes its updates on in a
// request of its own.
// MATCH-ONLY: tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount (0x00719490),
// the name the cast gives it.
// FUNCTION: STARFLEETOP 0x005b4b6a
void nAsyncMapProcedures::tUpdateHex::fn_005b4b6a( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	fn_00719050();

	nStoredProcedureArguments::tMetaMapHexUpdateRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 13 ) );
	const std::vector<nDatabase::tDatabaseObjectUpdate>& updates = field_48.GetHexUpdateVector();
	(std::vector<nDatabase::tDatabaseObjectUpdate>&)request.GetHexUpdateVector() = updates;
	field_1c->fn_00714020( field_44.Get(), 0x2b, &request );
}
