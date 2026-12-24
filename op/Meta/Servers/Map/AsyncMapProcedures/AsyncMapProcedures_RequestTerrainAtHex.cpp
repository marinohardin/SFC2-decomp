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
