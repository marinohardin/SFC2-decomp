// Unit:      unsorted/fn_005A94BD.cpp
// Functions: 0x005a94bd to 0x005a94bd, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tBaseTransitionVictoryPointAdjustment.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a94b1 _$E17
fn_004bd431_Object g_005a94b1_object;

// FUNCTION: STARFLEETOP 0x005a94bd
nAsyncMapProcedures::tBaseTransitionVictoryPointAdjustment::tBaseTransitionVictoryPointAdjustment()
{
	fn_00718f10( 14, new tMemberCallback<tBaseTransitionVictoryPointAdjustment,const nDataStore::tBuffer*>( this, fn_005a9544 ) );
	fn_00719050();
}
