// Unit:      Source/MetaClient/MetaClientShip/AsyncClientShipProcedures/AsyncClientShipProcedures_CharacterChanged.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientShipProcedures__tCharacterChanged.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientShipProcedures;

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005f19a8
void fn_005f19a8()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x005f19b9
tMatrix g_00c39698;

// FUNCTION: STARFLEETOP 0x005f19cb
nAsyncClientShipProcedures::tCharacterChanged::tCharacterChanged( void* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 5, new tMemberCallback<tCharacterChanged, const nDataStore::tBuffer*>( this, fn_005f1a86 ) );
	fn_00719050();
}
