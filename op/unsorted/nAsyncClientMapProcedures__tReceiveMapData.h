//	nAsyncClientMapProcedures__tReceiveMapData.h
//
//	nAsyncClientMapProcedures::tReceiveMapData, a procedure of the client map.
//
#if !defined( nAsyncClientMapProcedures__tReceiveMapData_h )
#define nAsyncClientMapProcedures__tReceiveMapData_h

#include "Switch/AsyncProcedure.h"
#include "Meta/MetaDatabase/StoredProcedures/MapProcedures/MetaMapDataRequest.h"

// Name from the exe's RTTI (.?AVtReceiveMapData@nAsyncClientMapProcedures@@).
namespace nAsyncClientMapProcedures { class tReceiveMapData : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tReceiveMapData( void* param_1 );
		virtual ~tReceiveMapData();

		// The callback the constructor registers.
		void fn_005e08aa( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: shows a hex at its two coordinates; whether the hex is passed by reference or
		// by pointer is not known.
		void fn_005e09cd( nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex& hex, int32 x, int32 y );
		// HYPOTHESIS: the value's share of the largest one on a logarithmic scale, from 0 to 1.
		float fn_005e0dcb( float value, float largest );

	protected:
		void* field_44;
	};
}

#endif
