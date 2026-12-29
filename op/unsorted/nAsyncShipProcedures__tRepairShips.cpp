// Unit:      unsorted/nAsyncShipProcedures__tRepairShips.cpp
// Functions: 0x00588a3a to 0x00588c8f, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string>
#include <vector>

#include "unsorted/nAsyncShipProcedures__tRepairShips.h"
#include "unsorted/nStoredProcedureArguments__tRepairShipsRequest__tRepairShipsResponse.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042b0fd_owner.h"
#include "unsorted/fn_0058eab0_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tShip.h"

// Defined in unsorted/fn_00427382.cpp, unsorted/fn_00483000.cpp and unsorted/fn_00485000.cpp.
template<> std::vector< tShip >::vector( const std::vector< tShip >& _X );
template<> std::vector< tShip >::~vector();
template<> void std::_Tree<std::string, std::pair<const std::string, double>, std::map<std::string, double>::_Kfn, std::less<std::string>, std::allocator<double> >::_Init();

// HYPOTHESIS: the callback for the ships: replaces the request's IDs by those of the ships the
// database has, and sends them back to it with their repair rates to be repaired.
// HYPOTHESIS: the relay's function takes the map keyed by tID, where the symbol table names the
// tree of std::string keys for the local's initializer and destructor.
// MATCH-ONLY: the casts reach the folded functions under the names the symbol table has (0x0058c2e1,
// 0x00719490); fn_0042b0fd_owner stands for the vector of tIDs, whose range erase is 0x0042b0fd.
// FUNCTION: STARFLEETOP 0x00588a3a
void nAsyncShipProcedures::tRepairShips::fn_00588a3a( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse stored( 0 );
	input >> stored;

	fn_00719050();

	std::vector< tShip > ships( *(const std::vector< tShip >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)stored ).fn_0058c2e1() );
	if( !ships.empty() )
	{
		std::map< std::string, double > rates;
		( (fn_0058eab0_owner*)field_44 )->fn_0058e2b1( ships, (std::map< nDatabase::tID, double >&)rates );

		( (fn_0042b0fd_owner*)( (fn_005596e9_owner&)field_4c ).fn_005596e9() )->clear();
		for( std::vector< tShip >::iterator ship = ships.begin(); ship != ships.end(); ++ship )
		{
			( (std::vector< nDatabase::tID >*)( (fn_005596e9_owner&)field_4c ).fn_005596e9() )->push_back( ship->GetID() );
		}

		nStoredProcedureArguments::tRepairShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 9 ), (const nDatabase::tID&)( (const nStoredProcedureArguments::tGetCharactersRequest&)field_4c ).fn_0055e877(), *(const std::vector< nDatabase::tID >*)( (fn_005596e9_owner&)field_4c ).fn_005596e9(), rates );
		field_1c->fn_00714020( field_48.Get(), 9, &request );
	}
	else
	{
		fn_00588c8f();
	}
}

// The request is called through a reference: the original goes through its vftable.
// FUNCTION: STARFLEETOP 0x00588be3
void nAsyncShipProcedures::tRepairShips::fn_00588be3( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tRepairShipsRequest::tRepairShipsResponse response;
	input >> response;
	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_4c;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}

// HYPOTHESIS: a member of this class by the request at +0x4c, to whose sender it sends an empty
// response; what calls it is not known.
// FUNCTION: STARFLEETOP 0x00588c8f
void nAsyncShipProcedures::tRepairShips::fn_00588c8f()
{
	vfunction3();
	nStoredProcedureArguments::tRepairShipsRequest::tRepairShipsResponse response;

	nSwitch::tRequestWithResponse& request = field_4c;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
