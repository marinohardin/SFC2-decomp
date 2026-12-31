#include <string>

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tMedalsPanel.h"
#include "unsorted/tObject_0092deb4.h"

// HYPOTHESIS: the globals' names are not known; both are defined in fn_00600BE5.cpp.
#include "unsorted/g_00c39f28_Owner.h"
#include "unsorted/g_00c39f40_Owner.h"
void fn_004d3306( long arg1 );

// FUNCTION: STARFLEETOP 0x00600e70
tMedalsPanel::tMedalsPanel()
{
}

// FUNCTION: STARFLEETOP 0x00600e82
// FUNCTION: STARFLEETOP 0x00600e9e
tMedalsPanel::~tMedalsPanel()
{
}

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// Source/MetaClient/MetaClientPlayer/PlayerRelayC.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// MATCH-ONLY: the cast names the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x00600ea9
void tMedalsPanel::fn_slot18( void )
{
	fn_004d31ed( g_00c39f40_Owner::g_00c39f40.c_str(), 1, 0, fn_slot17(), fn_slot16() );
	fn_004d31ed( g_00c39f28_Owner::g_00c39f28.c_str(), 1, 0, fn_slot17(), fn_slot16() );

	fn_0042a480_object* character = &(fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2();
	FUN_00600f90( character );
}

// FUNCTION: STARFLEETOP 0x00600f61
void tMedalsPanel::fn_slot19( void )
{
	fn_004d3306( (long) g_00c39f28_Owner::g_00c39f28.c_str() );
	fn_004d3306( (long) g_00c39f40_Owner::g_00c39f40.c_str() );
}
