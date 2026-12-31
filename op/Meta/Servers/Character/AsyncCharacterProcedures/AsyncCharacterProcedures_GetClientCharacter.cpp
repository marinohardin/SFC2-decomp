// Unit:      Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_GetClientCharacter.cpp
// Functions: 0x00595b91 to 0x00595b91, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/fn_00595d6a_object.h"
#include "unsorted/nAsyncCharacterProcedures__tGetClientCharacter.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 42 and 43.

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00595b85 _$E24
fn_004bd431_Object g_00595b85_object;










// MATCH-ONLY: the callback for message 8 is claimed on fn_00595d6a_object, which has this
// class's layout; the cast names it there.
// FUNCTION: STARFLEETOP 0x00595b91
nAsyncCharacterProcedures::tGetClientCharacter::tGetClientCharacter( void* relay, void* ctlr ) :
	field_44( relay ),
	field_48( ctlr ),
	field_4c( tAddressMgr::Instance()->GetMapRelayAddress() )
{
	validate( relay );
	validate( ctlr );
	fn_00718f10( 8, new tMemberCallback<tGetClientCharacter,const nDataStore::tBuffer*>( this, reinterpret_cast<void (tGetClientCharacter::*)( const nDataStore::tBuffer* )>( &fn_00595d6a_object::fn_00595d6a ) ) );
	fn_00718f10( 9, new tMemberCallback<tGetClientCharacter,const nDataStore::tBuffer*>( this, fn_00595e48 ) );
	fn_00718f10( 10, new tMemberCallback<tGetClientCharacter,const nDataStore::tBuffer*>( this, fn_00595f23 ) );
	fn_00719050();
}
