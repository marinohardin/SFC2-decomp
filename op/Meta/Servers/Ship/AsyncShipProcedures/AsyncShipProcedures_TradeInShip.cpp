// Unit:      Meta/Servers/Ship/AsyncShipProcedures/AsyncShipProcedures_TradeInShip.cpp
// Functions: 0x00588f04 to 0x005891a6, 5 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"



// Name from the exe's RTTI.
namespace nAsyncShipProcedures { class tTradeInShip : public nSwitch::tAsyncProcedure
{

public:
	virtual ~tTradeInShip();

protected:
	// HYPOTHESIS: the member types follow the destructor, as in tUpdateStores.
	int32 field_44;
	tSmartPtr<tObject_005d3679> field_48;
	nStoredProcedureArguments::tSellShipRequest field_4c;
};

}

using namespace nAsyncShipProcedures;

// MATCH-ONLY: the body is empty on purpose; the bytes are the compiler's own member and base
// destruction, as in 0x00589a43.
// FUNCTION: STARFLEETOP 0x0058902c
// FUNCTION: STARFLEETOP 0x00589048
nAsyncShipProcedures::tTradeInShip::~tTradeInShip()
{
}
