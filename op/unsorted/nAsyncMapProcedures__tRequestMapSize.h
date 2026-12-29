//	nAsyncMapProcedures__tRequestMapSize.h
//
//	nAsyncMapProcedures::tRequestMapSize, a procedure of the map server.
//
#if !defined( nAsyncMapProcedures__tRequestMapSize_h )
#define nAsyncMapProcedures__tRequestMapSize_h

#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; the constructor and the virtual destructor are recovered.
namespace nAsyncMapProcedures { class tRequestMapSize : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter type; the map relay's factory (unsorted/tMapRelayS_005C11CB.cpp)
		// passes its +0xd4, which the constructor only stores.
		tRequestMapSize( void* param_1 );
		virtual ~tRequestMapSize();

		// The callback the constructor registers.
		void fn_005b3369( const nDataStore::tBuffer* pBuffer );

	protected:
		void* field_44;
	};
}

#endif
