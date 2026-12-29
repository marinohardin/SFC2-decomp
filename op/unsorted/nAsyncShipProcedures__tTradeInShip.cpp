// Unit:      unsorted/nAsyncShipProcedures__tTradeInShip.cpp
// Functions: 0x0058932a to 0x0058932a, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string>
#include <vector>

#include "unsorted/nAsyncShipProcedures__tTradeInShip.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0058eab0_owner.h"
#include "unsorted/fn_005eae6a_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tShip.h"
#include "unsorted/fn_00485818_init.h"

// Defined in unsorted/fn_00483000.cpp and unsorted/fn_00485000.cpp.
template<> std::vector< tShip >::~vector();
template<> void std::_Tree<std::string, std::pair<const std::string, double>, std::map<std::string, double>::_Kfn, std::less<std::string>, std::allocator<double> >::_Init();
template<> void std::_Tree<std::string, std::pair<const std::string, float>, std::map<std::string, float>::_Kfn, std::less<std::string>, std::allocator<float> >::_Init();

// HYPOTHESIS: the callback for the ships: asks the database to sell the ship, with the three maps of
// rates, which the relay fills in.
// HYPOTHESIS: the relay's functions take maps keyed by tID, where the symbol table names the tree
// of std::string keys for the locals' initializers and destructors.
// MATCH-ONLY: the casts reach the folded functions under the names the symbol table has (0x0058c2e1,
// 0x005eae6a, 0x00719490).
// FUNCTION: STARFLEETOP 0x0058932a
void nAsyncShipProcedures::tTradeInShip::fn_0058932a( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse stored( 0 );
	input >> stored;

	fn_00719050();

	if( !( (std::vector< tShip >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)stored ).fn_0058c2e1() )->empty() )
	{
		std::map< std::string, double > tradeInRates;
		std::map< std::string, double > repairRates;
		std::map< std::string, float > otherRates;
		( (fn_0058eab0_owner*)field_44 )->fn_0058e3fd( *(std::vector< tShip >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)stored ).fn_0058c2e1(), (std::map< nDatabase::tID, double >&)tradeInRates );
		( (fn_0058eab0_owner*)field_44 )->fn_0058e2b1( *(std::vector< tShip >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)stored ).fn_0058c2e1(), (std::map< nDatabase::tID, double >&)repairRates );
		( (fn_0058eab0_owner*)field_44 )->fn_0058e5de( *(std::vector< tShip >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)stored ).fn_0058c2e1(), otherRates );

		nStoredProcedureArguments::tSellShipRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ), field_4c.fn_0055e613(), *(const nDatabase::tID*)( (fn_005eae6a_owner&)field_4c ).fn_005eae6a(), tradeInRates, repairRates, otherRates );
		field_1c->fn_00714020( field_48.Get(), 0xc, &request );
	}
}
