// Unit:      Meta/Servers/Ship/AsyncShipProcedures/AsyncShipProcedures_TradeInShip.cpp
// Functions: 0x00588f04 to 0x005891a6, 5 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

#include "unsorted/nAsyncShipProcedures__tTradeInShip.h"
// The class is there; empty lines keep the line numbers.























using nException::tBaseException;
using namespace nAsyncShipProcedures;

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00588ef8 _$E17
fn_004bd431_Object g_00588ef8_object;

// FUNCTION: STARFLEETOP 0x00588f04
nAsyncShipProcedures::tTradeInShip::tTradeInShip( void* relay ) :
	field_44( relay ),
	field_48( tAddressMgr::Instance()->fn_005d2d7e() )
{
#line 36
	validate( relay );
	fn_00718f10( 4, new tMemberCallback<tTradeInShip,const nDataStore::tBuffer*>( this, fn_00589099 ) );
	fn_00718f10( 5, new tMemberCallback<tTradeInShip,const nDataStore::tBuffer*>( this, fn_005891a6 ) );
	fn_00718f10( 6, new tMemberCallback<tTradeInShip,const nDataStore::tBuffer*>( this, fn_0058932a ) );
	fn_00718f10( 7, new tMemberCallback<tTradeInShip,const nDataStore::tBuffer*>( this, fn_005d0311 ) );
	fn_00719050();
}
#line 60 "AsyncShipProcedures_TradeInShip.cpp"

// MATCH-ONLY: the body is empty on purpose; the bytes are the compiler's own member and base
// destruction, as in 0x00589a43.
// FUNCTION: STARFLEETOP 0x0058902c
// FUNCTION: STARFLEETOP 0x00589048
nAsyncShipProcedures::tTradeInShip::~tTradeInShip()
{
}

#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005eae6a_owner.h"
#include "unsorted/fn_00919f00_object.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetShipsRequest__tGetShipsResponse.h"
#include "unsorted/tAddressMgr.h"

// Defined in unsorted/fn_0053D691.cpp.
template<> std::vector< nDatabase::tID >::~vector();

// HYPOTHESIS: the callback for the request: asks the character relay for the character it names,
// when its two IDs are valid.
// MATCH-ONLY: the casts reach the folded functions under the names the symbol table has (0x005eae6a,
// 0x00719490) and the one the tree declares (0x004b6642, a jump through the object's vftable).
// FUNCTION: STARFLEETOP 0x00589099
void nAsyncShipProcedures::tTradeInShip::fn_00589099( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_4c;

	fn_00719050();

	if( ( (const nDatabase::tID*)( (fn_005eae6a_owner&)field_4c ).fn_005eae6a() )->IsValid() && field_4c.fn_0055e613().IsValid() )
	{
		nStoredProcedureArguments::tGetClientCharacterRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 5 ), *(const nDatabase::tID*)( (fn_005eae6a_owner&)field_4c ).fn_005eae6a(), false );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 8, &request );
	}
	else
	{
		( (fn_00919f00_object*)this )->fn_004b6642();
	}
}

// HYPOTHESIS: the callback for the character: when it has more than one ship and the request's is
// one of them, asks the database for its ships, with that one named once more at the end.
// MATCH-ONLY: the casts reach the folded functions under the names the symbol table has (0x006fd600,
// 0x00719490) and the one the tree declares (0x004b6642); fn_0042a480_object stands for
// tClientCharacter.
// FUNCTION: STARFLEETOP 0x005891a6
void nAsyncShipProcedures::tTradeInShip::fn_005891a6( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse response;
	input >> response;

	fn_00719050();

	if( !( (tBaseException&)response ).tBaseException::GetFile() )
	{
		tClientCharacter* character = response.fn_00553d1a();
		std::vector< nDatabase::tID > shipIDs;
#line 101
		validate( character )
		else
		{
			( (fn_0042a480_object*)character )->FUN_0042ab25( shipIDs );
			if( shipIDs.size() > 1 )
			{
				for( std::vector< nDatabase::tID >::iterator ship = shipIDs.begin(); ship != shipIDs.end(); ++ship )
				{
					if( *ship == field_4c.fn_0055e613() )
					{
						shipIDs.push_back( *ship );
						nStoredProcedureArguments::tGetShipsRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ), shipIDs );
						field_1c->fn_00714020( field_48.Get(), 5, &request );
						return;
					}
				}
			}
		}
	}
	( (fn_00919f00_object*)this )->fn_004b6642();
}
#line 148 "AsyncShipProcedures_TradeInShip.cpp"
