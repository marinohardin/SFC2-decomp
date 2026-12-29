// Unit:      unsorted/nAsyncEconomyProcedures__tGetAuctionShips_005A68DC.cpp
// Functions: 0x005a68dc to 0x005a69cb, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"
#include "Switch/Switch.h"
#include "unsorted/fn_00557011_Iterator.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/nAsyncEconomyProcedures__tGetAuctionShips.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tAuctionItem.h"

// MATCH-ONLY: calls the vector's destructor by the name its folded body (0x00571a7a) is claimed
// under.
template<> inline std::vector< float >::~vector()
{
	( (fn_005717f7_vector*)this )->~fn_005717f7_vector();
}

// The callback for message 2, the request: it is passed on to the database with the relay's cost
// factor and its costs by class type.
// MATCH-ONLY: the casts reach folded getters under the names the symbol table has: the thread count
// (0x00719490) and the request's identifier (+0x18, 0x0055e877).
// FUNCTION: STARFLEETOP 0x005a68dc
void nAsyncEconomyProcedures::tGetAuctionShips::fn_005a68dc( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	fn_00719050();

	nStoredProcedureArguments::tGetAuctionShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ),
		(const nDatabase::tID&)( (const nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877(),
		( (tEconomyRelayS*)field_44 )->fn_005a804a(),
		(const fn_005717f7_vector&)( (tEconomyRelayS*)field_44 )->fn_005a816f() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x37, &request );
}

// The callback for message 3, the database's answer: 0x00545385 is called on each item with the
// request's identifier, then the answer goes back to the sender of the request.
// HYPOTHESIS: the response's container is a std::map from tID to tAuctionItem.
// MATCH-ONLY: the casts reach the response's container (+0x10) through the folded getter 0x0058c2e1,
// the request's identifier through 0x0055e877 and the iterator's increment (0x00557011), under names
// the symbol table has.
// FUNCTION: STARFLEETOP 0x005a69cb
void nAsyncEconomyProcedures::tGetAuctionShips::fn_005a69cb( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetAuctionShipsRequest::tGetAuctionShipsResponse response;
	input >> response;

	fn_00719050();

	typedef std::map< nDatabase::tID, tAuctionItem > tShipMap;
#define FN_SHIPS ( *(tShipMap*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )
	for( tShipMap::iterator ship = FN_SHIPS.begin(); ship != FN_SHIPS.end(); ( (fn_00557011_Iterator&)ship ).fn_00557011() )
	{
		( *ship ).second.fn_00545385( (const nDatabase::tID&)( (const nStoredProcedureArguments::tGetCharactersRequest&)field_48 ).fn_0055e877() );
	}
#undef FN_SHIPS

	nSwitch::tRequestWithResponse* request = &field_48;
	field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
}
