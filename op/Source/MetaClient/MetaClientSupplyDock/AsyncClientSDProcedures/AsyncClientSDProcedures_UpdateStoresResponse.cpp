// Unit:      Source/MetaClient/MetaClientSupplyDock/AsyncClientSDProcedures/AsyncClientSDProcedures_UpdateStoresResponse.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientSupplyDockProcedures__tUpdateStoresResponse.h"
#include "unsorted/fn_005f4964_owner.h"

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
// FUNCTION: STARFLEETOP 0x005f4886
void fn_005f4886()
{ atexit(fn_004bd431); }

// HYPOTHESIS: a global tMatrix at 0x00c398b0; its name is not known.
// FUNCTION: STARFLEETOP 0x005f4897
tMatrix g_00c398b0;



// FUNCTION: STARFLEETOP 0x005f48a9
nAsyncClientSupplyDockProcedures::tUpdateStoresResponse::tUpdateStoresResponse( void* relay ) :
	field_44( relay )
{
	validate( relay );
	// MATCH-ONLY: the callback is claimed on fn_005f4964_owner; the cast names it as the
	// symbol table does.
	fn_00718f10( 3, new tMemberCallback<tUpdateStoresResponse, const nDataStore::tBuffer*>( this, reinterpret_cast<tMemberCallback<tUpdateStoresResponse, const nDataStore::tBuffer*>::iMemberFunction>( &fn_005f4964_owner::fn_005f4964 ) ) );
	fn_00719050();
}
