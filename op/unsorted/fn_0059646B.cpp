// Unit:      unsorted/fn_0059646B.cpp
// Functions: 0x0059646b to 0x00596508, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define TGETLOGGEDONAICHARACTERSANYFORUPDATE_MEMBERS
#include "unsorted/nAsyncCharacterProcedures__tGetLoggedOnAICharactersAnyForUpdate.h"
#include "Common/MemberCallback.h"

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0059645f _$E17
fn_004bd431_Object g_0059645f_object;

// FUNCTION: STARFLEETOP 0x0059646b
nAsyncCharacterProcedures::tGetLoggedOnAICharactersAnyForUpdate::tGetLoggedOnAICharactersAnyForUpdate( fn_0059af50_owner* owner ) :
	field_5c( owner )
{
	fn_00718f10( 0xc, new tMemberCallback<tGetLoggedOnAICharactersAnyForUpdate,const nDataStore::tBuffer*>( this, fn_0059655f ) );
	fn_00718f10( 0xd, new tMemberCallback<tGetLoggedOnAICharactersAnyForUpdate,const nDataStore::tBuffer*>( this, fn_0059661f ) );
	fn_00719050();
}
