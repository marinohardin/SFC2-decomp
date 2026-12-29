// Unit:      unsorted/nAsyncChatProcedures__tCharacterLoggedOff_005C8095.cpp
// Functions: 0x005c8095 to 0x005c8095, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncChatProcedures__tCharacterLoggedOff.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005c8095
nAsyncChatProcedures::tCharacterLoggedOff::tCharacterLoggedOff( int32u param_1 ) :
	field_44( param_1 )
{
	fn_00718f10( 5, new tMemberCallback<tCharacterLoggedOff,const nDataStore::tBuffer*>( this, fn_005c814d ) );
	fn_00718f10( 6, new tMemberCallback<tCharacterLoggedOff,const nDataStore::tBuffer*>( this, fn_005c82ae ) );
	fn_00719050();
}
