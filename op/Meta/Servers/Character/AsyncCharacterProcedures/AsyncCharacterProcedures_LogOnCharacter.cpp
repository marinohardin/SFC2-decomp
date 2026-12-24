// Unit:      Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_LogOnCharacter.cpp
// Functions: 0x005974ed to 0x005974ed, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 35 and 36.











// FUNCTION: STARFLEETOP 0x005974ed
nAsyncCharacterProcedures::tLogOnCharacter::tLogOnCharacter( void* relay, void* ctlr ) :
	field_164( 0 ),
	field_26c( relay ),
	field_270( ctlr )
{
	validate( relay );
	validate( ctlr );
	fn_00718f10( 5, new tMemberCallback<tLogOnCharacter,const nDataStore::tBuffer*>( this, fn_0059769f ) );
	fn_00718f10( 6, new tMemberCallback<tLogOnCharacter,const nDataStore::tBuffer*>( this, fn_005977b4 ) );
	fn_00718f10( 7, new tMemberCallback<tLogOnCharacter,const nDataStore::tBuffer*>( this, fn_005978d9 ) );
	fn_00719050();
}
