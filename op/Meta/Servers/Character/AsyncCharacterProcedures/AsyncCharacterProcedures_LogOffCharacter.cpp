// Unit:      Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_LogOffCharacter.cpp
// Functions: 0x00596fed to 0x00596fed, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOffCharacter.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 41 and 42.
#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00596fe1 _$E17
fn_004bd431_Object g_00596fe1_object;














// FUNCTION: STARFLEETOP 0x00596fed
nAsyncCharacterProcedures::tLogOffCharacter::tLogOffCharacter( void* relay, void* ctlr ) :
	field_44( relay ),
	field_48( static_cast<tCharacterCtlrS*>( ctlr ) )
{
	validate( relay );
	validate( ctlr );
	fn_00718f10( 6, new tMemberCallback<tLogOffCharacter,const nDataStore::tBuffer*>( this, fn_00597125 ) );
	fn_00718f10( 7, new tMemberCallback<tLogOffCharacter,const nDataStore::tBuffer*>( this, fn_00597259 ) );
	fn_00718f10( 8, new tMemberCallback<tLogOffCharacter,const nDataStore::tBuffer*>( this, fn_0059737f ) );
	fn_00719050();
}
