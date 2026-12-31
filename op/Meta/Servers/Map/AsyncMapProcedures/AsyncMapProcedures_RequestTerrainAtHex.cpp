// Unit:      Meta/Servers/Map/AsyncMapProcedures/AsyncMapProcedures_RequestTerrainAtHex.cpp

#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

#include "unsorted/nAsyncMapProcedures__tRequestTerrainAtHex.h"

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005b348f
void fn_005b348f()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005b349b
nAsyncMapProcedures::tRequestTerrainAtHex::tRequestTerrainAtHex( void* MapCtlrS ) :
	fMapCtlr( MapCtlrS )
{
#line 24
	validate( MapCtlrS );
#line 21
	fn_00718f10( 5, new tMemberCallback<tRequestTerrainAtHex, const nDataStore::tBuffer*>( this, fn_005b3556 ) );
	fn_00719050();
}
