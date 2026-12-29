// Unit:      unsorted/nAsyncShipProcedures__tUpdateStores_00589D9C.cpp
// Functions: 0x00589d9c to 0x00589f77, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string>
#include <vector>

#include "unsorted/nAsyncShipProcedures__tUpdateStores.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005618de_vector.h"
#include "unsorted/fn_0058eab0_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tMetaMapControl.h"	// tMetaMapNormalHex, whose name 0x005e488e has
#include "unsorted/tShip.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0048333e).
template<> std::vector<tShip>::~vector();

// Defined in unsorted/fn_00427382.cpp, unsorted/fn_0053D691.cpp, unsorted/nAsyncShipProcedures__tUpdateStores_0058A02F.cpp and
// unsorted/fn_00485000.cpp.
template<> std::vector<tShip>::vector( const std::vector<tShip>& _X );
template<> std::vector<nDatabase::tID>::~vector();
typedef std::map<std::string, float>::_Imp fn_0058a0b9_tree;
template<> void fn_0058a0b9_tree::_Init();
template<> fn_0058a0b9_tree::_Tree( const std::less<std::string>& _Parg, bool _Marg, const std::allocator<float>& _Al );
#include "unsorted/fn_00485d7f_tree.h"	// MATCH-ONLY: the tree's destructor (0x00485d47)

unsigned char* __fastcall fn_0055b083( unsigned char* object );	// unsorted/fn_0055B000.cpp

// MATCH-ONLY: 0x00589d9c needs these four small inline calls after its map of rates is declared for
// VC6 to leave the map's constructor (0x0058a0b9) out of line, as the original does. Which calls the
// original made is not known.
inline fn_0058eab0_owner* fn_00589d9c_relay( int32 relay ) { return (fn_0058eab0_owner*)relay; }
inline nSwitch::tAddress* fn_00589d9c_address( nSwitch::tAddress* address ) { return address; }
inline int32 fn_00589d9c_message( int32 message ) { return message; }

namespace nAsyncShipProcedures
{

// HYPOTHESIS: the callback for the ships: asks the database to buy the stores for those of the
// request's ships it has, at the rates the relay gives.
// MATCH-ONLY: the casts reach the folded functions under the names the symbol table has (0x0058c2e1,
// 0x005618de, 0x00719490, 0x0055e877, 0x0055b083, 0x005e488e); the last two return the request's
// maps at +0x38 and +0x4c.
// FUNCTION: STARFLEETOP 0x00589d9c
void tUpdateStores::fn_00589d9c( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetShipsRequest::tGetShipsResponse stored( 0 );
	input >> stored;

	fn_00719050();

	std::vector<tShip> ships( *(const std::vector<tShip>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)stored ).fn_0058c2e1() );
	if( !ships.empty() )
	{
		std::vector<nDatabase::tID> shipIDs;
		for( std::vector<tShip>::iterator ship = ships.begin(); ship != ships.end(); ++ship )
		{
			( (fn_005618de_vector&)shipIDs ).push_back( (const fn_005618de_elem&)ship->GetID() );
		}

		std::map<std::string, float> rates;
		fn_00589d9c_relay( field_44 )->fn_0058e5de( ships, rates );

		nStoredProcedureArguments::tTransactionUpdateStoresRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 10 ),
			(const nDatabase::tID&)( (const nStoredProcedureArguments::tGetCharactersRequest&)field_4c ).fn_0055e877(), shipIDs,
			*(const std::map< nDatabase::tID, std::string >*)fn_0055b083( (unsigned char*)&field_4c ),
			(const std::map< nDatabase::tID, tStoresState >&)( (tMetaMapNormalHex&)field_4c ).fn_005e488e(),
			rates, fn_00589d9c_relay( field_44 )->fn_0058ea51() );
		field_1c->fn_00714020( fn_00589d9c_address( (nSwitch::tAddress*)field_48.Get() ), fn_00589d9c_message( 10 ), &request );
		return;
	}
	fn_0058a02f();
}

// HYPOTHESIS: reads the database's response and passes it on to the address the request gives.
// FUNCTION: STARFLEETOP 0x00589f77
void tUpdateStores::fn_00589f77( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tTransactionUpdateStoresRequest::tTransactionUpdateStoresResponse response;
	input >> response;

	fn_00719050();
	field_1c->fn_00714020( field_4c.vfunction8().Get(), field_4c.vfunction9(), &response );
}

}
