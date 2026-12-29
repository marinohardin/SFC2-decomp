// Unit:      unsorted/nAsyncCharacterProcedures__tKillCharacters_00596E58.cpp
// Functions: 0x00596e58 to 0x00596f43, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tKillCharacters.h"
#include "unsorted/nStoredProcedureArguments__tKillCharactersRequest__tKillCharactersResponse.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/fn_00555541_owner.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAddressMgr.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"

// MATCH-ONLY: declared only, so that both are called out of line (0x0053e07f, 0x0053d691).
template<> std::vector< nDatabase::tID >::vector( const std::vector< nDatabase::tID >& x );
template<> std::vector< nDatabase::tID >::~vector();

// The callback for the client's request: hands the characters it names on to the database.
// MATCH-ONLY: the linker folded tAsyncProcedure::fn_00719490 (0x00719490) with
// tThreadPool::GetThreadCount, and the getter of the request's identifiers with
// tGetCharactersRequest's (0x0055e877); the casts reach the bodies under those names.
// HYPOTHESIS: the setter 0x00555541 is a member of the request; it is claimed on
// fn_00555541_owner.
// FUNCTION: STARFLEETOP 0x00596e58
void nAsyncCharacterProcedures::tKillCharacters::fn_00596e58( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_4c;
	fn_00719050();

	nStoredProcedureArguments::tKillCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0xc ) );
	( (fn_00555541_owner&)request ).fn_00555541( ( (nStoredProcedureArguments::tGetCharactersRequest&)field_4c ).fn_0055e877() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x19, &request );
}

// The callback for the database's answer: answers the client's request with it.
// FUNCTION: STARFLEETOP 0x00596f43
void nAsyncCharacterProcedures::tKillCharacters::fn_00596f43( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tKillCharactersRequest::tKillCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;
	fn_00719050();

	field_4c.vfunction6( response );
}
