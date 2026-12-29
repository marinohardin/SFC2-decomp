// Unit:      unsorted/nAsyncMapProcedures__tTakeCensus_005B3701.cpp
// Functions: 0x005b3701 to 0x005b3701, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tTakeCensus.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005b3701
nAsyncMapProcedures::tTakeCensus::tTakeCensus( void* ctlr ) :
	field_44( (fn_005bbbcb_Object*)ctlr ),
	field_74( tAddressMgr::Instance()->GetCharacterRelayAddress().Get() )
{
	fn_00718f10( 15, new tMemberCallback<tTakeCensus,const nDataStore::tBuffer*>( this, fn_005b38c4 ) );
	fn_00718f10( 16, new tMemberCallback<tTakeCensus,const nDataStore::tBuffer*>( this, fn_005b39c1 ) );
	fn_00719050();
}
