// Unit:      unsorted/nAsyncClientMapProcedures__tPlayerChange_005E04F5.cpp
// Functions: 0x005e04f5 to 0x005e04f5, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncClientMapProcedures__tPlayerChange.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMetaClientMapPanel.h"
#include "unsorted/tObject_0092deb4.h"

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00531000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// Shows the player's character on the map panel at the hex it is on.
// The relay is the map panel (0x005e56ea passes itself to the constructor).
// MATCH-ONLY: the casts reach the folded operator* (0x00604259) under its one symbol.
// FUNCTION: STARFLEETOP 0x005e04f5
void nAsyncClientMapProcedures::tPlayerChange::fn_005e04f5( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kPlayerChange" << nLog::report;

	tHexPoint position = ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042abe4();
	( (tMetaClientMapPanel*)field_44 )->fn_005e67a8(
		( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba(), position, 9, nDatabase::tID( 0 ) );

	fn_00719050();
}
