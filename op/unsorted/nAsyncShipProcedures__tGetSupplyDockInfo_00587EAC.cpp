// Unit:      unsorted/nAsyncShipProcedures__tGetSupplyDockInfo_00587EAC.cpp
// Functions: 0x00587eac to 0x00587eac, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string>
#include <vector>

#include "unsorted/nAsyncShipProcedures__tGetSupplyDockInfo.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/fn_00485d7f_tree.h"	// the destructors of the supply dock's maps (0x00485d47, 0x004859bc)
#include "unsorted/fn_00558ddd_Object.h"
#include "unsorted/fn_0058eab0_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/tShip.h"

// Defined in unsorted/fn_00427382.cpp, unsorted/fn_00483000.cpp and unsorted/fn_0045D000.cpp.
template<> std::vector< tShip >::vector( const std::vector< tShip >& _X );
template<> std::vector< tShip >::~vector();
template<> std::vector< tShip >& std::vector< tShip >::operator=( const std::vector< tShip >& _X );

// HYPOTHESIS: the callback for the ships: answers the request with the ships and their three maps
// of rates, which the relay fills in.
// MATCH-ONLY: the casts reach the folded getters under the names the symbol table has (0x0058c2e1,
// 0x00558ddd, 0x00558de5, 0x00558df5).
// FUNCTION: STARFLEETOP 0x00587eac
void nAsyncShipProcedures::tGetSupplyDockInfo::fn_00587eac( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse stored( 0 );
	input >> stored;

	fn_00719050();

	std::vector< tShip > ships( *(const std::vector< tShip >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)stored ).fn_0058c2e1() );
	if( !ships.empty() )
	{
		nStoredProcedureArguments::tGetSupplyDockInfoRequest::tGetSupplyDockInfoResponse response;
		*(std::vector< tShip >*)( (fn_00558ddd_Object&)response ).fn_00558ddd() = ships;
		( (fn_0058eab0_owner*)field_44 )->fn_0058e2b1( ships, (std::map< nDatabase::tID, double >&)( (fn_00558ddd_Object&)response ).fn_00558de5() );
		( (fn_0058eab0_owner*)field_44 )->fn_0058e3fd( ships, *(std::map< nDatabase::tID, double >*)( (fn_00558ddd_Object&)response ).fn_00558ded() );
		( (fn_0058eab0_owner*)field_44 )->fn_0058e5de( ships, *(std::map< std::string, float >*)( (fn_00558ddd_Object&)response ).fn_00558df5() );
		nSwitch::tRequestWithResponse* request = &field_48;
		field_1c->fn_00714020( request->vfunction8().Get(), request->vfunction9(), &response );
		return;
	}
	fn_00588050();
}
