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
























using namespace nAsyncShipProcedures;

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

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
