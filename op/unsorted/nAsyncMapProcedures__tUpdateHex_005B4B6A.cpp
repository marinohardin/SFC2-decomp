// Unit:      unsorted/nAsyncMapProcedures__tUpdateHex_005B4B6A.cpp
// Functions: 0x005b4b6a to 0x005b4c29, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMapProcedures__tUpdateHex.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "Meta/Servers/Map/MapCtlrS.h"
#include "unsorted/tCompressedPosition.h"
#include "unsorted/tNotifierAgent.h"

// The library's vector assignment for object updates, claimed in unsorted/nAsyncCharacterProcedures__tUpdateCharacters_00598591.cpp.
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

// HYPOTHESIS: the callback for the database's answer: hands the updated hex to the map controller,
// notifies the hex's position and passes the response on to whoever asked for the update.
// MATCH-ONLY: 0x005cbff6 is claimed with the owner of 0x00538c01 as its parameter; the original
// passes a tCompressedPosition.
// FUNCTION: STARFLEETOP 0x005b4c29
void nAsyncMapProcedures::tUpdateHex::fn_005b4c29( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapHexUpdateRequest::tMetaMapHexUpdateResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	( (tMapCtlrS*)fpMapCtlrS )->fn_005b9549( response.m_10 );

	tNotifierAgent agent;
	agent.fn_005cbff6( (const fn_00538c01_owner*)&tCompressedPosition( (int)response.m_10.fn_00539f04(), (int)response.m_10.fn_00539f50() ) );

	field_1c->fn_00714020( field_48.vfunction8().Get(), field_48.vfunction9(), &response );
}
