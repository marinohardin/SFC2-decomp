// Unit:      unsorted/fn_005979B3.cpp
// Functions: 0x005979b3 to 0x005979b3, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncCharacterProcedures__tMoveToNearestBase.h"
#include "unsorted/fn_004bd431_Object.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005979a7 _$E17
fn_004bd431_Object g_005979a7_object;

// FUNCTION: STARFLEETOP 0x005979b3
nAsyncCharacterProcedures::tMoveToNearestBase::tMoveToNearestBase()
{
	fn_00718f10( 14, new tMemberCallback<tMoveToNearestBase,const nDataStore::tBuffer*>( this, fn_00597b40 ) );
	fn_00718f10( 15, new tMemberCallback<tMoveToNearestBase,const nDataStore::tBuffer*>( this, fn_00597c37 ) );
	fn_00718f10( 16, new tMemberCallback<tMoveToNearestBase,const nDataStore::tBuffer*>( this, fn_00597dcd ) );
	fn_00718f10( 17, new tMemberCallback<tMoveToNearestBase,const nDataStore::tBuffer*>( this, fn_00597f41 ) );
	fn_00718f10( 18, new tMemberCallback<tMoveToNearestBase,const nDataStore::tBuffer*>( this, fn_00598102 ) );
	fn_00719050();
}
