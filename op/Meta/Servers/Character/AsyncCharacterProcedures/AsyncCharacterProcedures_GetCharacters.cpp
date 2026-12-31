// Unit:      Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_GetCharacters.cpp
// Functions: 0x00595271 to 0x00595271, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncCharacterProcedures__tGetCharacters.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 40 and 41.












#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00595265 _$E24
fn_004bd431_Object g_00595265_object;

// FUNCTION: STARFLEETOP 0x00595271
nAsyncCharacterProcedures::tGetCharacters::tGetCharacters( void* relay, void* ctlr ) :
	field_44( relay ),
	field_48( ctlr )
{
	validate( relay );
	validate( ctlr );
	fn_00718f10( 7, new tMemberCallback<tGetCharacters,const nDataStore::tBuffer*>( this, fn_005953d9 ) );
	fn_00718f10( 8, new tMemberCallback<tGetCharacters,const nDataStore::tBuffer*>( this, fn_005954b7 ) );
	fn_00719050();
}
