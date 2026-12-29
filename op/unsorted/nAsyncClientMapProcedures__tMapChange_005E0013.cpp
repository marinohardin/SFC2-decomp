// Unit:      unsorted/nAsyncClientMapProcedures__tMapChange_005E0013.cpp
// Functions: 0x005e0013 to 0x005e0013, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tMapChange.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005e0013
nAsyncClientMapProcedures::tMapChange::tMapChange()
{
	fn_00718f10( 3, new tMemberCallback<tMapChange,const nDataStore::tBuffer*>( this, fn_005e009a ) );
	fn_00719050();
}
