// Unit:      Meta/Servers/Ship/AsyncShipProcedures/AsyncShipProcedures_TradeInShip.cpp
// Functions: 0x00588f04 to 0x005891a6, 5 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

// Name from the exe's RTTI.
namespace nAsyncShipProcedures { class tTradeInShip : public nSwitch::tAsyncProcedure
{

public:
	// The parameter's name is from the original's validate text. HYPOTHESIS: its type follows the
	// sibling procedures of this namespace.
	tTradeInShip( void* relay );
	virtual ~tTradeInShip();

	// HYPOTHESIS: the callbacks the constructor registers for messages 4 to 7. 0x005d0311 is an
	// empty function that other classes share.
	void fn_00589099( const nDataStore::tBuffer* buffer );
	void fn_005891a6( const nDataStore::tBuffer* buffer );
	void fn_0058932a( const nDataStore::tBuffer* buffer );
	void fn_005d0311( const nDataStore::tBuffer* buffer );

protected:
	// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
	void* field_44;
	tSmartPtr<tObject_005d3679> field_48;
	nStoredProcedureArguments::tSellShipRequest field_4c;
};

}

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
