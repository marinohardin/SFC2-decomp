// Unit:      unsorted/fn_005AC60B.cpp
// Functions: 0x005ac60b to 0x005ac60b, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tGetPoliticalTensionMatrixForUpdate.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005ac5ff _$E25
fn_004bd431_Object g_005ac5ff_object;

// FUNCTION: STARFLEETOP 0x005ac60b
nAsyncMapProcedures::tGetPoliticalTensionMatrixForUpdate::tGetPoliticalTensionMatrixForUpdate() :
	field_44( tAddressMgr::Instance()->fn_005d2d7e() )
{
	fn_00718f10( 20, new tMemberCallback<tGetPoliticalTensionMatrixForUpdate,const nDataStore::tBuffer*>( this, fn_005ac721 ) );
	fn_00718f10( 21, new tMemberCallback<tGetPoliticalTensionMatrixForUpdate,const nDataStore::tBuffer*>( this, fn_005ac7bb ) );
	fn_00719050();
}
