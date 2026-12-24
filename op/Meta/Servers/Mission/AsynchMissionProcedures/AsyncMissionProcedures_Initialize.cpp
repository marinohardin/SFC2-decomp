// Unit:      Meta/Servers/Mission/AsynchMissionProcedures/AsyncMissionProcedures_Initialize.cpp
// Functions: 0x0057bbb4 to 0x0057bbb4, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncMissionProcedures__tInitialize.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 39 and 40.














// FUNCTION: STARFLEETOP 0x0057bbb4
nAsyncMissionProcedures::tInitialize::tInitialize( void* ctlr, void* relay ) :
	field_44( static_cast<tMissionMatcherCtlrS*>( ctlr ) ),
	field_48( static_cast<tMissionMatcherRelayS*>( relay ) ),
	field_4c( tAddressMgr::Instance()->fn_005d2d7e() )
{
	validate( ctlr );
	validate( relay );
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_0057bd39 ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_0057be22 ) );
	fn_00718f10( 2, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_0057be8d ) );
	fn_00719050();
}
