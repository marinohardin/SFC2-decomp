// Unit:      Source/MetaClient/MetaClientSupplyDock/MetaClientSupplyDockPanel.cpp
// Functions: 0x005f6055 to 0x005f6364, 3 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "Common/Exceptions/Validate.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/RepairShipsRequest.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005f58f4_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMetaClientSupplyDockPanel.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tSupplyDockShipInfo.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0058F000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector< nDatabase::tID >::~vector();

// Asks the ship relay to repair the ship shown.
// MATCH-ONLY: the casts name 0x005f5953 by the class it is claimed with and the folded operator*
// (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x005f6055
void tMetaClientSupplyDockPanel::fn_005f6055()
{
	tOptex::tGuard guard( &field_b8 );

	if( field_144[field_148]->fn_00487df0() > 0 )
	{
		std::vector< nDatabase::tID > ships;
		ships.push_back( nDatabase::tID( field_144[field_148]->fn_00487ef8() ) );
		( (fn_005f58f4_object*)this )->fn_005f5953();

		nStoredProcedureArguments::tRepairShipsRequest request( fMyAddress, 2, ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba(), ships );
// The original's line number: validate() compiles it in.
#line 643
		validate( fShipRelay );
		( (nSwitch::tSwitch*)field_cc )->fn_00714020( fShipRelay, 6, &request );
	}
	guard.Leave();
}
#line 62 "MetaClientSupplyDockPanel.cpp"
