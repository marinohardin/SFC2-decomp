// Unit:      Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_KillCharacters.cpp
// Functions: 0x00596cf0 to 0x00596cf0, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncCharacterProcedures__tKillCharacters.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}
// The validates stay on the original's lines, 37 and 38.
#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00596ce4 _$E17
fn_004bd431_Object g_00596ce4_object;











// FUNCTION: STARFLEETOP 0x00596cf0
nAsyncCharacterProcedures::tKillCharacters::tKillCharacters( void* relay, void* ctlr ) :
	field_44( relay ),
	field_48( ctlr )
{
	validate( relay );
	validate( ctlr );
	fn_00718f10( 0xb, new tMemberCallback<tKillCharacters,const nDataStore::tBuffer*>( this, fn_00596e58 ) );
	fn_00718f10( 0xc, new tMemberCallback<tKillCharacters,const nDataStore::tBuffer*>( this, fn_00596f43 ) );
	fn_00719050();
}
