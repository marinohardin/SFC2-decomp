// Unit:      Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_Initialize.cpp
// Functions: 0x005966fd to 0x005966fd, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncCharacterProcedures__tInitialize.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 35 and 36.
#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005966f1 _$E17
fn_004bd431_Object g_005966f1_object;








// FUNCTION: STARFLEETOP 0x005966fd
nAsyncCharacterProcedures::tInitialize::tInitialize( void* relay, void* ctlr ) :
	field_44( relay ),
	field_48( ctlr )
{
	validate( relay );
	validate( ctlr );
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_0059687f ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_00596938 ) );
	fn_00718f10( 2, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005969e7 ) );
	fn_00718f10( 3, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_00596b24 ) );
	fn_00718f10( 4, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_00596c25 ) );
	fn_00719050();
}
