// Unit:      unsorted/fn_005ABBD9.cpp
// Functions: 0x005abbd9 to 0x005abbd9, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tGetHex.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005abbcd _$E17
fn_004bd431_Object g_005abbcd_object;

// FUNCTION: STARFLEETOP 0x005abbd9
nAsyncMapProcedures::tGetHex::tGetHex( void* relay ) :
	field_44( relay )
{
	fn_00718f10( 10, new tMemberCallback<tGetHex,const nDataStore::tBuffer*>( this, fn_005abc68 ) );
	fn_00719050();
}
