//	nAsyncShipProcedures__tTradeInShip.h
//
#if !defined( nAsyncShipProcedures__tTradeInShip_h )
#define nAsyncShipProcedures__tTradeInShip_h

#include "Switch/AsyncProcedure.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"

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

#endif
