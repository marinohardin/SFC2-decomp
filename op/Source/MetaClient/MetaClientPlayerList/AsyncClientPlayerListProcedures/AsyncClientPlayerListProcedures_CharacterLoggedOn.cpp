// Unit:      Source/MetaClient/MetaClientPlayerList/AsyncClientPlayerListProcedures/AsyncClientPlayerListProcedures_CharacterLoggedOn.cpp
// Functions: 0x00601a4f to 0x00601b33, 4 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/tCharacterInfoProcedure.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOn.h"
// The class is in the header above; empty lines keep the line numbers.















// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// MATCH-ONLY: the cast. The callback for message 3, 0x00601ca9, is claimed on the placeholder
// class tCharacterInfoProcedure. The validate is on the original's line, 40.

// FUNCTION: STARFLEETOP 0x00601a4f
nAsyncClientPlayerListProcedures::tCharacterLoggedOn::tCharacterLoggedOn( tMetaClientPlayerListPanel* relay ) :
	fRelay( relay )
{

	validate( relay );
	fn_00718f10( 2, new tMemberCallback<tCharacterLoggedOn,const nDataStore::tBuffer*>( this, fn_00601b33 ) );
	fn_00718f10( 3, new tMemberCallback<tCharacterLoggedOn,const nDataStore::tBuffer*>( this,
		(void (tCharacterLoggedOn::*)( const nDataStore::tBuffer* ))&tCharacterInfoProcedure::fn_00601ca9 ) );
	fn_00719050();
}

// MATCH-ONLY: the body is empty on purpose: the destructor 0x00601b28 only sets the vtable and
// calls tAsyncProcedure's destructor, which the compiler emits implicitly.
// FUNCTION: STARFLEETOP 0x00601b0c
// FUNCTION: STARFLEETOP 0x00601b28
nAsyncClientPlayerListProcedures::tCharacterLoggedOn::~tCharacterLoggedOn()
{
}
