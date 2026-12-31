// Unit:      Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_TurnBreak.cpp
// Functions: 0x005981fe to 0x005981fe, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncCharacterProcedures__tTurnBreak.h"
#include "unsorted/fn_004bd431_Object.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 37 and 38.









// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005981f2 _$E17
fn_004bd431_Object g_005981f2_object;

// FUNCTION: STARFLEETOP 0x005981fe
nAsyncCharacterProcedures::tTurnBreak::tTurnBreak( void* relay, void* ctlr ) :
	field_44( relay ),
	field_48( ctlr )
{
	validate( relay );
	validate( ctlr );
	fn_00718f10( 1, new tMemberCallback<tTurnBreak,const nDataStore::tBuffer*>( this, fn_0059833f ) );
	fn_00719050();
}
