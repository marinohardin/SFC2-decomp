#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

// Name from the exe's RTTI.
namespace nAsyncMapProcedures { class tRequestMapData : public nSwitch::tAsyncProcedure
	{
	public:
		tRequestMapData( void* MapCtlrS );
		virtual ~tRequestMapData();

		void fn_005b2e77( const nDataStore::tBuffer* pBuffer );

		void* fMapCtlr; // +0x44 HYPOTHESIS: named as in tRequestTerrainAtHex.
	};
}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005b2dbc
nAsyncMapProcedures::tRequestMapData::tRequestMapData( void* MapCtlrS ) :
	fMapCtlr( MapCtlrS )
{
#line 24
	validate( MapCtlrS );
#line 31 "AsyncMapProcedures_RequestMapData.cpp"
	fn_00718f10( 3, new tMemberCallback<tRequestMapData, const nDataStore::tBuffer*>( this, fn_005b2e77 ) );
	fn_00719050();
}

// FUNCTION: STARFLEETOP 0x005b2e50
// FUNCTION: STARFLEETOP 0x005b2e6c
nAsyncMapProcedures::tRequestMapData::~tRequestMapData()
{
}
