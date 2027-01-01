// Unit:      Source/MetaClient/MetaClientSupplyDock/AsyncClientSDProcedures/AsyncClientSDProcedures_CharacterChanged.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncClientSupplyDockProcedures__tCharacterChanged.h"
#include "unsorted/fn_005f45e5_owner.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncClientSupplyDockProcedures;

#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global whose destructor is the one folded at
// 0x004bd431; the global is not identified.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005f4507
void fn_005f4507()
{ atexit(fn_004bd431); }

// HYPOTHESIS: a global matrix at 0x00c397d8; its name is not known.
// FUNCTION: STARFLEETOP 0x005f4518
tMatrix g_00c397d8;


// FUNCTION: STARFLEETOP 0x005f452a
nAsyncClientSupplyDockProcedures::tCharacterChanged::tCharacterChanged( void* relay ) :
	field_44( relay )
{
	validate( relay );
	// MATCH-ONLY: the callback is claimed on fn_005f45e5_owner; the cast names it as the
	// symbol table does.
	fn_00718f10( 4, new tMemberCallback<tCharacterChanged, const nDataStore::tBuffer*>( this, reinterpret_cast<tMemberCallback<tCharacterChanged, const nDataStore::tBuffer*>::iMemberFunction>( &fn_005f45e5_owner::fn_005f45e5 ) ) );
	fn_00719050();
}
