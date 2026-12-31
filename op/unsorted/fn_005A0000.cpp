// Unit:      unsorted/fn_005A0000.cpp
// Functions: 0x005a0129 to 0x005a0129, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncScoreProcedures__tPostMissionTeamUpdate.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a011d _$E24
fn_004bd431_Object g_005a011d_object;

// FUNCTION: STARFLEETOP 0x005a0129
nAsyncScoreProcedures::tPostMissionTeamUpdate::tPostMissionTeamUpdate() :
	field_68( -1, -1 ),
	field_7c( false ),
	field_7d( false )
{
	fn_00718f10( 3, new tMemberCallback<tPostMissionTeamUpdate,const nDataStore::tBuffer*>( this, fn_005a09ac ) );
	fn_00718f10( 4, new tMemberCallback<tPostMissionTeamUpdate,const nDataStore::tBuffer*>( this, fn_005a0b3f ) );
	fn_00718f10( 6, new tMemberCallback<tPostMissionTeamUpdate,const nDataStore::tBuffer*>( this, fn_005a0dc9 ) );
	fn_00718f10( 5, new tMemberCallback<tPostMissionTeamUpdate,const nDataStore::tBuffer*>( this, fn_005a10fb ) );
	fn_00718f10( 8, new tMemberCallback<tPostMissionTeamUpdate,const nDataStore::tBuffer*>( this, fn_005a13cb ) );
	fn_00718f10( 9, new tMemberCallback<tPostMissionTeamUpdate,const nDataStore::tBuffer*>( this, fn_005a1576 ) );
	fn_00718f10( 7, new tMemberCallback<tPostMissionTeamUpdate,const nDataStore::tBuffer*>( this, fn_005a1231 ) );
	fn_00718f10( 10, new tMemberCallback<tPostMissionTeamUpdate,const nDataStore::tBuffer*>( this, fn_005a12dd ) );
	fn_00719050();
}
