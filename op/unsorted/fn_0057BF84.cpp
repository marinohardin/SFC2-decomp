// Unit:      unsorted/fn_0057BF84.cpp
// Functions: 0x0057bf84 to 0x0057bfd0, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0057bf6e _$E16
fn_004bd431_Object g_0057bf6e_object;

// HYPOTHESIS: a global std::string at 0x00c38778; its name is not known.
// FUNCTION: STARFLEETOP 0x0057bfc3
// FUNCTION: STARFLEETOP 0x0057bfb7
// FUNCTION: STARFLEETOP 0x0057bf84
std::string g_00c38778 = "MissionRelayNameC";

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMissionProcedures__tMatchCharacter.h"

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

// FUNCTION: STARFLEETOP 0x0057bfd0
nAsyncMissionProcedures::tMatchCharacter::tMatchCharacter( void* param_1, void* param_2 ) :
	field_44( param_1 ),
	field_48( param_2 ),
	field_1bc( NULL ),
	field_1c4( -1 ),
	field_238( false )
{
	fn_00718f10( 2, new tMemberCallback<tMatchCharacter,const nDataStore::tBuffer*>( this, fn_0057c354 ) );
	fn_00718f10( 3, new tMemberCallback<tMatchCharacter,const nDataStore::tBuffer*>( this, fn_0057c4ec ) );
	fn_00718f10( 4, new tMemberCallback<tMatchCharacter,const nDataStore::tBuffer*>( this, fn_0057c6bb ) );
	fn_00718f10( 5, new tMemberCallback<tMatchCharacter,const nDataStore::tBuffer*>( this, fn_0057cc70 ) );
	fn_00718f10( 6, new tMemberCallback<tMatchCharacter,const nDataStore::tBuffer*>( this, fn_0057cdcf ) );
	fn_00718f10( 7, new tMemberCallback<tMatchCharacter,const nDataStore::tBuffer*>( this, fn_0057d24a ) );
	fn_00718f10( 8, new tMemberCallback<tMatchCharacter,const nDataStore::tBuffer*>( this, fn_0057d4ce ) );
	fn_00718f10( 9, new tMemberCallback<tMatchCharacter,const nDataStore::tBuffer*>( this, fn_0057d63c ) );
	fn_00718f10( 10, new tMemberCallback<tMatchCharacter,const nDataStore::tBuffer*>( this, fn_0057d899 ) );
	fn_00719050();
	field_1bc = new tMemberCallback<tMatchCharacter,nSwitch::tAddress::tStatusChangeInfo>( this, fn_0057e0d4 );
}
