// Unit:      unsorted/fn_005AC000.cpp
// Functions: 0x005ac098 to 0x005ac098, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tGetNearestBase.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005ac08c _$E17
fn_004bd431_Object g_005ac08c_object;

// FUNCTION: STARFLEETOP 0x005ac098
nAsyncMapProcedures::tGetNearestBase::tGetNearestBase( void* relay ) :
	field_44( relay )
{
	fn_00718f10( 0x19, new tMemberCallback<tGetNearestBase,const nDataStore::tBuffer*>( this, fn_005ac17b ) );
	fn_00719050();
}
