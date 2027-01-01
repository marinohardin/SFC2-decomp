// Unit:      Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_GetCharactersForUpdate.cpp
// Functions: 0x00595595 to 0x00595595, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharactersForUpdate.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 39 and 40.

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00595589 _$E24
fn_004bd431_Object g_00595589_object;










// FUNCTION: STARFLEETOP 0x00595595
nAsyncCharacterProcedures::tGetCharactersForUpdate::tGetCharactersForUpdate( void* relay, void* ctlr ) :
	fMyRelay( relay ),
	fMyCtlr( ctlr ),
	field_4c( tAddressMgr::Instance()->fn_005d2d7e() )
{
	validate( fMyRelay );
	validate( fMyCtlr );
	fn_00718f10( 9, new tMemberCallback<tGetCharactersForUpdate,const nDataStore::tBuffer*>( this, fn_00595724 ) );
	fn_00718f10( 10, new tMemberCallback<tGetCharactersForUpdate,const nDataStore::tBuffer*>( this, fn_005957e5 ) );
	fn_00719050();
}
