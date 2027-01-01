// Unit:      unsorted/fn_005E0EAA.cpp
// Functions: 0x005e0eaa to 0x005e0f0d (op/UNITS.tsv); original file unknown.

#include <string>
#include "Tiger/tvectormath.h"
#include "Common/MemberCallback.h"
#include "Source/MetaClient/MetaClientMap/AsyncClientMapProcedures/nAsyncClientMapProcedures__tRequestLogonInformation.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005e0e94
void fn_005e0e94()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global std::string at 0x00c38cf8; its name is not known.
// FUNCTION: STARFLEETOP 0x005e0ee9
// FUNCTION: STARFLEETOP 0x005e0edd
// FUNCTION: STARFLEETOP 0x005e0eaa
std::string g_00c38cf8 = "MetaViewPortHandlerNameC";

// HYPOTHESIS: a global tMatrix at 0x00c38cb0; its name is not known.
// FUNCTION: STARFLEETOP 0x005e0efb
tMatrix g_00c38cb0;

// FUNCTION: STARFLEETOP 0x005e0f0d
nAsyncClientMapProcedures::tRequestLogonInformation::tRequestLogonInformation( void* relay ) :
	field_44( relay ),
	field_48( 0 ),
	field_4c( 0 ),
	field_50( 0 )
{
	fn_00718f10( 5, new tMemberCallback<tRequestLogonInformation,const nDataStore::tBuffer*>( this, fn_005e100b ) );
	fn_00718f10( 6, new tMemberCallback<tRequestLogonInformation,const nDataStore::tBuffer*>( this, fn_005e10a6 ) );
	fn_00719050();
}
