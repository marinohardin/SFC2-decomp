// Unit:      unsorted/fn_005A21BB.cpp
// Functions: 0x005a21bb to 0x005a2276, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncScoreProcedures__tRemoveBase.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a21af _$E17
fn_004bd431_Object g_005a21af_object;

// FUNCTION: STARFLEETOP 0x005a21bb
nAsyncScoreProcedures::tRemoveBase::tRemoveBase()
{
	fn_00718f10( 5, new tMemberCallback<tRemoveBase,const nDataStore::tBuffer*>( this, fn_005a22cd ) );
	fn_00718f10( 6, new tMemberCallback<tRemoveBase,const nDataStore::tBuffer*>( this, fn_005a248e ) );
	fn_00718f10( 7, new tMemberCallback<tRemoveBase,const nDataStore::tBuffer*>( this, fn_005a25ce ) );
	fn_00719050();
}
