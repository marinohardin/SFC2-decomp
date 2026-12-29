// Unit:      unsorted/nAsyncMissionProcedures__tForfeitCharacter_0057AEC6.cpp
// Functions: 0x0057aec6 to 0x0057aec6, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMissionProcedures__tForfeitCharacter.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x0057aec6
nAsyncMissionProcedures::tForfeitCharacter::tForfeitCharacter( void* param_1, void* param_2 ) :
	field_44( param_1 ),
	field_98( false )
{
	fn_00718f10( 4, new tMemberCallback<tForfeitCharacter,const nDataStore::tBuffer*>( this, fn_0057b07e ) );
	fn_00718f10( 5, new tMemberCallback<tForfeitCharacter,const nDataStore::tBuffer*>( this, fn_0057b195 ) );
	fn_00718f10( 6, new tMemberCallback<tForfeitCharacter,const nDataStore::tBuffer*>( this, fn_0057b4ac ) );
	fn_00718f10( 7, new tMemberCallback<tForfeitCharacter,const nDataStore::tBuffer*>( this, fn_0057b73c ) );
	fn_00718f10( 8, new tMemberCallback<tForfeitCharacter,const nDataStore::tBuffer*>( this, fn_0057b8de ) );
	fn_00719050();
}
