// Unit:      Source/MetaClient/MetaClientPlayerList/AsyncClientPlayerListProcedures/AsyncClientPlayerListProcedures_CharacterLoggedOff.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientPlayerListProcedures__tCharacterLoggedOff.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientPlayerListProcedures;

#include "Tiger/tvectormath.h"
extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006018a5
void fn_006018a5()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x006018b6
tMatrix g_00c3a010;


// FUNCTION: STARFLEETOP 0x006018c8
nAsyncClientPlayerListProcedures::tCharacterLoggedOff::tCharacterLoggedOff( void* relay ) :
	field_44( (tMetaClientPlayerListPanel*)relay )
{
	validate( relay );
	fn_00718f10( 3, new tMemberCallback<tCharacterLoggedOff, const nDataStore::tBuffer*>( this, fn_00601983 ) );
	fn_00719050();
}
