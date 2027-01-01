// Unit:      unsorted/fn_0057720D.cpp
// Functions: 0x0057720d to 0x0057727b, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <stdlib.h>

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0057720d
void fn_0057720d()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
// FUNCTION: STARFLEETOP 0x00577219
void fn_00577219()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global std::string at 0x00c38768; its name is not known.
// FUNCTION: STARFLEETOP 0x0057726e
// FUNCTION: STARFLEETOP 0x00577262
// FUNCTION: STARFLEETOP 0x0057722f
std::string g_00c38768 = "MissionRelayNameC";

#include "Common/MemberCallback.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/nAsyncMissionProcedures__tChooseMission.h"

// The SDK's template bodies, which the headers leave to the units that instantiate them.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

// Defined in unsorted/fn_0053D691.cpp.
template<> std::vector< nDatabase::tID >::~vector();

// FUNCTION: STARFLEETOP 0x0057727b
nAsyncMissionProcedures::tChooseMission::tChooseMission( void* param_1, void* param_2 ) :
	field_44( (tMissionMatcherCtlrS*)param_1 ),
	field_48( param_2 ),
	field_4c( NULL ),
	field_74( false ),
	field_1f4( NULL ),
	field_1fc( -1 ),
	field_270( false ),
	field_570( NULL ),
	field_574( NULL ),
	field_578( NULL ),
	field_57c( NULL ),
	field_618( false ),
	field_619( false ),
	field_61a( false )
{
	fn_00718f10( 3, new tMemberCallback<tChooseMission,const nDataStore::tBuffer*>( this, fn_005778c8 ) );
	fn_00718f10( 4, new tMemberCallback<tChooseMission,const nDataStore::tBuffer*>( this, fn_00577ab3 ) );
	fn_00718f10( 5, new tMemberCallback<tChooseMission,const nDataStore::tBuffer*>( this, fn_00577e43 ) );
	fn_00718f10( 6, new tMemberCallback<tChooseMission,const nDataStore::tBuffer*>( this, fn_00578222 ) );
	fn_00718f10( 7, new tMemberCallback<tChooseMission,const nDataStore::tBuffer*>( this, fn_00578aaf ) );
	fn_00718f10( 8, new tMemberCallback<tChooseMission,const nDataStore::tBuffer*>( this, fn_00578e53 ) );
	fn_00718f10( 9, new tMemberCallback<tChooseMission,const nDataStore::tBuffer*>( this, fn_00579034 ) );
	fn_00718f10( 10, new tMemberCallback<tChooseMission,const nDataStore::tBuffer*>( this, fn_005792ad ) );
	fn_00718f10( 11, new tMemberCallback<tChooseMission,const nDataStore::tBuffer*>( this, fn_005794ec ) );
	fn_00718f10( 12, new tMemberCallback<tChooseMission,const nDataStore::tBuffer*>( this, fn_00579960 ) );
	fn_00719050();
	field_570 = new tHeartbeatTimer;
	field_578 = new tHeartbeatTimer;
	field_574 = new tMemberCallback<tChooseMission,unsigned long>( this, fn_005788c0 );
	field_57c = new tMemberCallback<tChooseMission,unsigned long>( this, fn_0057987e );
	field_1f4 = new tMemberCallback<tChooseMission,nSwitch::tAddress::tStatusChangeInfo>( this, fn_00579e4c );
}
