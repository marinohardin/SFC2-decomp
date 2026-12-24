// Unit:      Meta/Servers/Mission/AsynchMissionProcedures/AsyncMissionProcedures_ClearMissionSetting.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

#include "unsorted/nAsyncMissionProcedures__tClearMissionSetting.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x0057ac8a
nAsyncMissionProcedures::tClearMissionSetting::tClearMissionSetting( void* ctlr ) :
	fCtlr( ctlr )
{
#line 39
	validate( ctlr );
#line 21
	fn_00718f10( 5, new tMemberCallback<tClearMissionSetting, const nDataStore::tBuffer*>( this, fn_0057ad45 ) );
	fn_00719050();
}
