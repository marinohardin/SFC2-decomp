// Unit:      unsorted/nAsyncMapProcedures__tRandomNews_005B27D9.cpp
// Functions: 0x005b27d9 to 0x005b27d9, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMapProcedures__tRandomNews.h"
#include "Common/MemberCallback.h"

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005b27d9
nAsyncMapProcedures::tRandomNews::tRandomNews( tMapRelayS* param_1, void* param_2 ) :
	field_44( param_1 ),
	field_48( param_2 )
{
	fn_00718f10( 0x1b, new tMemberCallback<tRandomNews,const nDataStore::tBuffer*>( this, fn_005b286e ) );
	fn_00719050();
}
