// Unit:      unsorted/nAsyncTimeProcedures__tToggleTime_005C5E8F.cpp
// Functions: 0x005c5e8f to 0x005c5e8f, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncTimeProcedures__tToggleTime.h"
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

// FUNCTION: STARFLEETOP 0x005c5e8f
nAsyncTimeProcedures::tToggleTime::tToggleTime( void* param_1 ) :
	field_44( param_1 )
{
	fn_00718f10( 3, new tMemberCallback<tToggleTime,const nDataStore::tBuffer*>( this, fn_005c5f1e ) );
	fn_00719050();
}
