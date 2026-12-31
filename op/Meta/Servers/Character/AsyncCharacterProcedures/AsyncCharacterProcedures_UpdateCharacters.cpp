// Unit:      Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_UpdateCharacters.cpp
// Functions: 0x00598402 to 0x00598402, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncCharacterProcedures__tUpdateCharacters.h"
#include "unsorted/fn_004bd431_Object.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 39 and 40.










// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005983f6 _$E24
fn_004bd431_Object g_005983f6_object;

// FUNCTION: STARFLEETOP 0x00598402
nAsyncCharacterProcedures::tUpdateCharacters::tUpdateCharacters( void* relay, void* ctlr ) :
	field_44( relay ),
	field_48( ctlr ),
	field_4c( tAddressMgr::Instance()->fn_005d2d7e() )
{
	validate( relay );
	validate( ctlr );
	fn_00718f10( 10, new tMemberCallback<tUpdateCharacters,const nDataStore::tBuffer*>( this, fn_00598591 ) );
	fn_00718f10( 11, new tMemberCallback<tUpdateCharacters,const nDataStore::tBuffer*>( this, fn_00598650 ) );
	fn_00719050();
}
