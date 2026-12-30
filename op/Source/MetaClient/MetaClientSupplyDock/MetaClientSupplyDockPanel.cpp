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
#include "unsorted/fn_005618de_vector.h"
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

	if( field_144[field_148]->dc_GetRepairCost() > 0 )
	{
		std::vector< nDatabase::tID > ships;
		ships.push_back( nDatabase::tID( field_144[field_148]->dc_GetShipID() ) );
		( (fn_005f58f4_object*)this )->fn_005f5953();

		nStoredProcedureArguments::tRepairShipsRequest request( fMyAddress, 2, ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba(), ships );
// The original's line number: validate() compiles it in.
#line 643
		validate( fShipRelay );
		( (nSwitch::tSwitch*)field_cc )->fn_00714020( fShipRelay, 6, &request );
	}
	guard.Leave();
}
#line 64 "MetaClientSupplyDockPanel.cpp"

#include <map>
#include <string>
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/TransactionUpdateStoresRequest.h"
#include "unsorted/fn_005580fe_Container.h"
#include "unsorted/fn_0055b247_tree.h"
#include "unsorted/fn_0055b36d_tree.h"
#include "unsorted/fn_0055bfc1_map.h"
#include "unsorted/fn_0055c039_map.h"
#include "unsorted/fn_005f6ab1_object.h"

// MATCH-ONLY: the SDK's inline tOptex destructor. The SDK declares no throw(); the original's copy of
// the pointer destructor below (0x0042c75e) sets no unwind state before the call.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as above.
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast< tAccessPointer_0060422e* >( this )->Done();
}

// Asks the ship relay to sell the ship shown.
// MATCH-ONLY: the casts name 0x005f5abd and 0x005f5953 by the class they are claimed with, and the
// folded Lock (0x0042c709) and operator* (0x00604259) by their one symbol.
// FUNCTION: STARFLEETOP 0x005f61db
void tMetaClientSupplyDockPanel::fn_005f61db()
{
	tOptex::tGuard guard( &field_b8 );

	if( ( (fn_005f58f4_object*)this )->fn_005f5abd() )
	{
		nDatabase::tID ship( field_144[field_148]->dc_GetShipID() );
		( (fn_005f58f4_object*)this )->fn_005f5953();
		( (fn_005580fe_Container&)*(tAccessPointer< int, int >&)( (tSingleAccessWrapper< std::vector< int > >&)field_150 ).Lock() ).fn_005586d9();

		nStoredProcedureArguments::tSellShipRequest request( fMyAddress, 0, ship, ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );
// The original's line number: validate() compiles it in.
#line 684
		validate( fShipRelay );
		( (nSwitch::tSwitch*)field_cc )->fn_00714020( fShipRelay, 4, &request );
	}
	guard.Leave();
}
#line 123 "MetaClientSupplyDockPanel.cpp"

// MATCH-ONLY: the trees of the two maps below, whose members are called by the names of their
// stand-in classes (0x0055b31d, 0x0055b1d7, 0x005f6ab1 and 0x0055b20f).
typedef std::map< nDatabase::tID, std::string >::_Imp fn_005f6364_names;
template<> inline void fn_005f6364_names::_Init()
{
	( (fn_0055b247_tree*)this )->fn_0055b31d();
}

template<> inline fn_005f6364_names::~_Tree()
{
	( (fn_0055b247_tree*)this )->fn_0055b1d7();
}

typedef std::map< nDatabase::tID, tStoresState >::_Imp fn_005f6364_stores;
template<> inline fn_005f6364_stores::_Tree( const std::less< nDatabase::tID >& _Parg, bool _Marg, const std::allocator< tStoresState >& _Al )
{
	( (fn_005f6ab1_object*)this )->fn_005f6ab1_object::fn_005f6ab1_object( (const char&)_Parg, _Marg, (const char&)_Al );
}

template<> inline fn_005f6364_stores::~_Tree()
{
	( (fn_0055b36d_tree*)this )->fn_0055b20f();
}

// Asks the ship relay to buy the stores chosen for each ship, and to keep the ships' names.
// MATCH-ONLY: the casts name the vector's insert (0x005618de) and the maps' operator[] (0x0055bfc1
// and 0x0055c039) by the classes they are claimed with; the others are as above.
// FUNCTION: STARFLEETOP 0x005f6364
void tMetaClientSupplyDockPanel::fn_005f6364()
{
	tOptex::tGuard guard( &field_b8 );

	if( ( (fn_005f58f4_object*)this )->fn_005f5abd() )
	{
		std::vector< nDatabase::tID > ships;
		std::map< nDatabase::tID, std::string > names;
		std::map< nDatabase::tID, tStoresState > stores;

		for( int i = 0; i < field_14c; i++ )
		{
			tStoresState shipStores;
			nDatabase::tID ship( field_144[i]->dc_GetShipID() );
			field_144[i]->dc_GetTotalCostAndStores( &shipStores );
			( (fn_005618de_vector&)ships ).push_back( (const fn_005618de_elem&)nDatabase::tID( field_144[i]->dc_GetShipID() ) );
			( (fn_0055bfc1_map&)names ).dc_GetOrInsertString( ship ) = field_144[i]->dc_GetShipName();
			( (fn_0055c039_map&)stores ).dc_GetOrInsertStores( ship ).fn_004457b7( shipStores );
		}
		( (fn_005f58f4_object*)this )->fn_005f5953();

		nStoredProcedureArguments::tTransactionUpdateStoresRequest request( fMyAddress, 3, ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba(), ships, names, stores );
// The original's line number: validate() compiles it in.
#line 743
		validate( fShipRelay );
		( (nSwitch::tSwitch*)field_cc )->fn_00714020( fShipRelay, 7, &request );
	}
	guard.Leave();
}
#line 182 "MetaClientSupplyDockPanel.cpp"
