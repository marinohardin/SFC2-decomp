// Unit:      unsorted/nAsyncClientPlayerProcedures__tGetSupplyDockInfo_005FDA5F.cpp
// Functions: 0x005fda5f to 0x005fda5f, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncClientPlayerProcedures__tGetSupplyDockInfo.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientPlayerProcedures;


// FUNCTION: STARFLEETOP 0x005fda5f
nAsyncClientPlayerProcedures::tGetSupplyDockInfo::tGetSupplyDockInfo()
{
	fn_00718f10( 4, new tMemberCallback<tGetSupplyDockInfo,const nDataStore::tBuffer*>( this, fn_005fdb0f ) );
	fn_00718f10( 5, new tMemberCallback<tGetSupplyDockInfo,const nDataStore::tBuffer*>( this, fn_005fdc04 ) );
	fn_00719050();
}
