// Unit:      unsorted/fn_0059C7C4.cpp
// Functions: 0x0059c7c4 to 0x0059c810, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncScoreProcedures__tMissionComplete.h"
#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0059c7ae _$E28
fn_004bd431_Object g_0059c7ae_object;

// HYPOTHESIS: a global std::string at 0x00c387f8; its name is not known.
// FUNCTION: STARFLEETOP 0x0059c803
// FUNCTION: STARFLEETOP 0x0059c7f7
// FUNCTION: STARFLEETOP 0x0059c7c4
std::string g_00c387f8 = "MissionRelayNameC";

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x0059c810
nAsyncScoreProcedures::tMissionComplete::tMissionComplete( void* relay ) :
	field_54( relay ),
	field_130( false ),
	field_200( 0x17 ),
	field_204( -1 ),
	field_208( -1 ),
	field_20c( 0 ),
	field_210( 0 ),
	field_460( 0 )
{
	fn_00718f10( 2, new tMemberCallback<tMissionComplete,const nDataStore::tBuffer*>( this, fn_0059cb25 ) );
	fn_00718f10( 3, new tMemberCallback<tMissionComplete,const nDataStore::tBuffer*>( this, fn_0059cf14 ) );
	fn_00718f10( 4, new tMemberCallback<tMissionComplete,const nDataStore::tBuffer*>( this, fn_0059d5a8 ) );
	fn_00718f10( 5, new tMemberCallback<tMissionComplete,const nDataStore::tBuffer*>( this, fn_0059d737 ) );
	fn_00718f10( 6, new tMemberCallback<tMissionComplete,const nDataStore::tBuffer*>( this, fn_0059d857 ) );
	fn_00718f10( 7, new tMemberCallback<tMissionComplete,const nDataStore::tBuffer*>( this, fn_0059d9a9 ) );
	fn_00719050();
}
