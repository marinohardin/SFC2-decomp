//	nAsyncMapProcedures__tRequestMapData.h
//
//	nAsyncMapProcedures::tRequestMapData, a procedure of the map server.
//
#if !defined( nAsyncMapProcedures__tRequestMapData_h )
#define nAsyncMapProcedures__tRequestMapData_h

#include "Switch/AsyncProcedure.h"

class fn_005b7740_owner;

// Name from the exe's RTTI.
namespace nAsyncMapProcedures { class tRequestMapData : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the map relay's factory (unsorted/fn_005C1000.cpp)
		// passes its +0xd4, which the constructor tests and stores.
		tRequestMapData( void* MapCtlrS );
		virtual ~tRequestMapData();

		// The callback the constructor registers.
		void fn_005b2e77( const nDataStore::tBuffer* pBuffer );

		// +0x44, named by the assertion in 0x005b2e77.
		// HYPOTHESIS: the map controller; the type is the one its first call is claimed on.
		fn_005b7740_owner* fpMapCtlrS;
	};
}

#endif
