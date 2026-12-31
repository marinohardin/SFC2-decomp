// Unit:      unsorted/fn_005A9B56.cpp
// Functions: 0x005a9b56 to 0x005a9c19, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tChangeHexAttribute.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a9b4a _$E17
fn_004bd431_Object g_005a9b4a_object;

// FUNCTION: STARFLEETOP 0x005a9b56
nAsyncMapProcedures::tChangeHexAttribute::tChangeHexAttribute( void* ctlr ) :
	field_44( ctlr )
{
	fn_00718f10( 13, new tMemberCallback<tChangeHexAttribute,const nDataStore::tBuffer*>( this, fn_005a9c70 ) );
	fn_00718f10( 14, new tMemberCallback<tChangeHexAttribute,const nDataStore::tBuffer*>( this, fn_005a9de7 ) );
	fn_00718f10( 15, new tMemberCallback<tChangeHexAttribute,const nDataStore::tBuffer*>( this, fn_005a9fe1 ) );
	fn_00719050();
}
