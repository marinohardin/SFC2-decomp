#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

#include "unsorted/nStoredProcedureArguments__tStoreShipsRequest.h"
#include "unsorted/nSwitch__tResponse.h"
#include "Switch/Switch.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/nAsyncDatabaseProcedure__tStoreShips.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "unsorted/c_00546278.h"
#include "unsorted/fn_00483376_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005596e9_owner.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tStoreShipsRequest__tStoreShipsResponse.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"

namespace nAsyncDatabaseProcedure
{

// The class is declared in unsorted/nAsyncDatabaseProcedure__tStoreShips.h; empty lines keep
// the line numbers.















// FUNCTION: STARFLEETOP 0x0056906b
// FUNCTION: STARFLEETOP 0x00569087
tStoreShips::~tStoreShips()
{
}

// HYPOTHESIS: the callback for the request: reads the character the ships are for, stores each ship
// under that character, answers with the ships and, when there is a character, writes it back.
// MATCH-ONLY: the linker folded the getters this calls with others of the same code; the casts reach
// them under the names the symbol table has: the request's ID (+0x28, 0x005596e9) and ships (+0x18,
// 0x0055e877), the response's ships (+0x10, 0x0058c2e1) and tAsyncProcedure::fn_00719490
// (tThreadPool::GetThreadCount).
// FUNCTION: STARFLEETOP 0x005690e4
void tStoreShips::fn_005690e4( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> m_5c;
	m_94 = new nStoredProcedureArguments::tStoreShipsRequest::tStoreShipsResponse( &m_5c );

	std::vector<tServCharacter> characters;
	std::vector<tServCharacter>::iterator character = characters.begin();
	m_4c = *(const nDatabase::tID*)( (fn_005596e9_owner&)m_5c ).fn_005596e9();
	if( m_4c.IsValid() )
	{
		std::vector<nDatabase::tID> characterIDs;
		characterIDs.push_back( *(const nDatabase::tID*)( (fn_005596e9_owner&)m_5c ).fn_005596e9() );
		fpAsyncDatabase->vfunction3( characterIDs, &characters, 0 );
		character = characters.begin();
	}

	for( std::vector<tShip>::const_iterator it = ( (const std::vector<tShip>&)( (const nStoredProcedureArguments::tGetCharactersRequest&)m_5c ).fn_0055e877() ).begin();
		it != ( (const std::vector<tShip>&)( (const nStoredProcedureArguments::tGetCharactersRequest&)m_5c ).fn_0055e877() ).end(); ++it )
	{
		tShip ship( *it );
		( (c_00546278&)ship ).fn_005462f3( *(const nDatabase::tID*)( (fn_005596e9_owner&)m_5c ).fn_005596e9() );
		fpAsyncDatabase->vfunction34( &ship );
		// HYPOTHESIS: fn_005430ad_owner is the placeholder class unsorted/fn_00543000.cpp gives the
		// character record.
		if( character != characters.end() )
			( (fn_005430ad_owner*)character )->fn_0054372f( (fn_0054385d_source*)&ship );
		( (fn_00483376_owner*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse*)m_94 )->fn_0058c2e1() )->fn_00483376( (int)&ship );
	}

	if( character != characters.end() )
	{
		fn_00719050();
		nStoredProcedureArguments::tUpdateCharactersRequest update( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 9 ) );
		update.fn_00553ba5( characters );
		field_1c->fn_00714020( m_48.Get(), 0xa, &update );
	}
	else
		vfunction3();
}

// FUNCTION: STARFLEETOP 0x005692ff
void tStoreShips::fn_005692ff( const nDataStore::tBuffer* pBuffer )
{
	if( m_4c.IsValid() )
	{
		tNotifierAgent agent;
		agent.fn_005cbbaa( m_4c );
	}
	fn_00719050();
}

// FUNCTION: STARFLEETOP 0x00569356
void tStoreShips::vfunction5()
{
	m_94->fn_00716310( 0 );
	nStoredProcedureArguments::tStoreShipsRequest* request = &m_5c;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), m_94 );
	delete m_94;
}

}
