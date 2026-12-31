// Unit:      Source/MetaClient/MetaClientSupplyDock/AsyncClientSDProcedures/AsyncClientSDProcedures_ShipsChanged.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientSupplyDockProcedures__tCharacterShipsChanged.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientSupplyDockProcedures;

#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005f4749
void fn_005f4749()
{ atexit(fn_004bd431); }

// HYPOTHESIS: a global tMatrix at 0x00c39868; its name is not known.
// FUNCTION: STARFLEETOP 0x005f475a
tMatrix g_00c39868;



// FUNCTION: STARFLEETOP 0x005f476c
nAsyncClientSupplyDockProcedures::tCharacterShipsChanged::tCharacterShipsChanged( void* relay ) :
	field_44( relay )
{
	validate( relay );
	fn_00718f10( 5, new tMemberCallback<tCharacterShipsChanged, const nDataStore::tBuffer*>( this, fn_005f4827 ) );
	fn_00719050();
}
