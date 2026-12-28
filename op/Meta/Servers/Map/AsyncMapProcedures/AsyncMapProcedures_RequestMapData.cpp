#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Settings.h"
#include "Switch/Switch.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_005b7740_owner.h"
#include "unsorted/fn_005b77ce_owner.h"
#include "unsorted/fn_005b789c_owner.h"
#include "unsorted/fn_005b78b9_owner.h"
#include "unsorted/tMetaMapHex.h"
#define MAP_DATA_CHANNEL_VECTOR	// MATCH-ONLY: 0x005b2e77 expands the response's destructor (MetaMapDataRequest.h)
#include "Meta/MetaDatabase/StoredProcedures/MapProcedures/MetaMapDataRequest.h"

tSettings* fn_005d481f();
int __fastcall fn_0054c645( const void* pObject );
int __fastcall fn_0054c64a( const void* pObject );

// Name from the exe's RTTI.
namespace nAsyncMapProcedures { class tRequestMapData : public nSwitch::tAsyncProcedure
	{
	public:
		tRequestMapData( void* MapCtlrS );
		virtual ~tRequestMapData();

		void fn_005b2e77( const nDataStore::tBuffer* pBuffer );

		// +0x44, named by the assertion in 0x005b2e77.
		// HYPOTHESIS: the map controller; the type is the one its first call is claimed on.
		fn_005b7740_owner* fpMapCtlrS;
	};
}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005b2dbc
nAsyncMapProcedures::tRequestMapData::tRequestMapData( void* MapCtlrS ) :
	fpMapCtlrS( (fn_005b7740_owner*)MapCtlrS )
{
#line 24
	validate( MapCtlrS );
#line 49 "AsyncMapProcedures_RequestMapData.cpp"
	fn_00718f10( 3, new tMemberCallback<tRequestMapData, const nDataStore::tBuffer*>( this, fn_005b2e77 ) );
	fn_00719050();
}

// FUNCTION: STARFLEETOP 0x005b2e50
// FUNCTION: STARFLEETOP 0x005b2e6c
nAsyncMapProcedures::tRequestMapData::~tRequestMapData()
{
}

// Answers a request for the map: every hex when the request names none, or the one it names.
// The largest economy and victory values go along to scale each hex's own.
// MATCH-ONLY: the lists are declared as fn_005717f7_vector for the name of their destructor, and the
// casts name the controller's functions by the classes they are claimed on. The macro gives the
// assertion its original text while the call keeps the claimed name.
#define IsInitFinished fn_005b7740
// FUNCTION: STARFLEETOP 0x005b2e77
void nAsyncMapProcedures::tRequestMapData::fn_005b2e77( const nDataStore::tBuffer* pBuffer )
{
#line 51
	validate( fpMapCtlrS->IsInitFinished() );
#line 71 "AsyncMapProcedures_RequestMapData.cpp"

	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tMetaMapDataRequest request;
	input >> request;

	fn_00719050();

	fn_005717f7_vector economyValues;
	fn_005d481f()->GetList( "HexValues/Economy", (std::vector< long >*)&economyValues, NULL );
	fn_005717f7_vector victoryValues;
	fn_005d481f()->GetList( "HexValues/Victory", (std::vector< long >*)&victoryValues, NULL );
	fn_005717f7_vector speedValues;
	fn_005d481f()->GetList( "HexValues/Speed", (std::vector< float >*)&speedValues, NULL );

	int32 maxEconomyValue = ( (std::vector< long >&)economyValues ).back();
	int32 maxVictoryValue = ( (std::vector< long >&)victoryValues ).back();

	if( fn_0054c645( &request ) == -1 && fn_0054c64a( &request ) == -1 )
	{
		int32u width = ( (fn_005b789c_owner*)fpMapCtlrS )->fn_005b789c();
		int32u height = ( (fn_005b78b9_owner*)fpMapCtlrS )->fn_005b78b9();
		nStoredProcedureArguments::tMetaMapDataRequest::tResponse response( width, height, true );

		for( int32u x = 0; x < width; x++ )
		{
			for( int32u y = 0; y < height; y++ )
			{
				tMetaMapHex hex = ( (fn_005b77ce_owner*)fpMapCtlrS )->fn_005b77ce( x, y );
				response.fn_0054c311( hex, maxEconomyValue, maxVictoryValue );
			}
		}

		field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
	}
	else
	{
		nStoredProcedureArguments::tMetaMapDataRequest::tResponse response( true );

		tMetaMapHex hex = ( (fn_005b77ce_owner*)fpMapCtlrS )->fn_005b77ce( fn_0054c645( &request ), fn_0054c64a( &request ) );
		response.fn_0054c311( hex, maxEconomyValue, maxVictoryValue );

		field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
	}

	vfunction3();
}
#undef IsInitFinished
