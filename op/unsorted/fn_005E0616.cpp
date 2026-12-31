// Unit:      unsorted/fn_005E0616.cpp
// Functions: 0x005e0616 to 0x005e081b (op/UNITS.tsv); original file unknown.

#include <string>

#include "unsorted/nAsyncClientMapProcedures__tReceiveMapData.h"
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

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005e0600
void fn_005e0600()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global std::string at 0x00c38c28; its name is not known.
// FUNCTION: STARFLEETOP 0x005e0655
// FUNCTION: STARFLEETOP 0x005e0649
// FUNCTION: STARFLEETOP 0x005e0616
std::string g_00c38c28 = "MetaViewPortHandlerNameC";

// FUNCTION: STARFLEETOP 0x005e081b
nAsyncClientMapProcedures::tReceiveMapData::tReceiveMapData( void* param_1 ) :
	field_44( param_1 )
{
	fn_00718f10( 2, new tMemberCallback<tReceiveMapData,const nDataStore::tBuffer*>( this, fn_005e08aa ) );
	fn_00719050();
}
