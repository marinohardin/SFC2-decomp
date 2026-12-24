//	nAsyncClientMapProcedures__tReceiveMapData.h
//
//	nAsyncClientMapProcedures::tReceiveMapData, a procedure of the client map.
//
#if !defined( nAsyncClientMapProcedures__tReceiveMapData_h )
#define nAsyncClientMapProcedures__tReceiveMapData_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtReceiveMapData@nAsyncClientMapProcedures@@).
namespace nAsyncClientMapProcedures { class tReceiveMapData : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the constructor only stores it.
		tReceiveMapData( void* param_1 );
		virtual ~tReceiveMapData();

		// The callback the constructor registers.
		void fn_005e08aa( const nDataStore::tBuffer* pBuffer );

	protected:
		void* field_44;
	};
}

#endif
