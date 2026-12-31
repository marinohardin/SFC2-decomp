// Unit:      unsorted/fn_0059178D.cpp
// Functions: 0x0059178d to 0x00591848, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncCharacterProcedures__tAwardMedal.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x00591781 _$E17
fn_004bd431_Object g_00591781_object;

// FUNCTION: STARFLEETOP 0x0059178d
nAsyncCharacterProcedures::tAwardMedal::tAwardMedal()
{
	fn_00718f10( 13, new tMemberCallback<tAwardMedal,const nDataStore::tBuffer*>( this, fn_0059189f ) );
	fn_00718f10( 14, new tMemberCallback<tAwardMedal,const nDataStore::tBuffer*>( this, fn_005919b0 ) );
	fn_00718f10( 15, new tMemberCallback<tAwardMedal,const nDataStore::tBuffer*>( this, fn_00591b65 ) );
	fn_00719050();
}
