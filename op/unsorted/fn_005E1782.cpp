#include <string>
#include "Tiger/tvectormath.h"
#include "Common/MemberCallback.h"
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tUpdateFleetIcons.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005e176c
void fn_005e176c()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005e17c1
// FUNCTION: STARFLEETOP 0x005e17b5
// FUNCTION: STARFLEETOP 0x005e1782
std::string g_00c38d50 = "MetaViewPortHandlerNameC";

// HYPOTHESIS: a global tMatrix at 0x00c38d08; its name is not known.
// FUNCTION: STARFLEETOP 0x005e17d3
tMatrix g_00c38d08;

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005e17e5
nAsyncClientMapProcedures::tUpdateFleetIcons::tUpdateFleetIcons( void* param_1 ) :
	field_44( param_1 )
{
	fn_00718f10( 6, new tMemberCallback<tUpdateFleetIcons,const nDataStore::tBuffer*>( this, fn_005e189d ) );
	fn_00718f10( 7, new tMemberCallback<tUpdateFleetIcons,const nDataStore::tBuffer*>( this, fn_005e19f2 ) );
	fn_00719050();
}
