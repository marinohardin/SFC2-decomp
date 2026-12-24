//	unsorted/nAsyncClientShipProcedures__tGetShipsResponse.h
//
//	Name from the exe's RTTI. The constructor is in its Source/MetaClient unit, the destructor
//	in the .cpp beside this header.

#if !defined( nAsyncClientShipProcedures__tGetShipsResponse_h )
#define nAsyncClientShipProcedures__tGetShipsResponse_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientShipProcedures { class tGetShipsResponse : public nSwitch::tAsyncProcedure
	{
	public:
		// Parameter name from the validate text.
		tGetShipsResponse( void* relay );
		virtual ~tGetShipsResponse();
		// HYPOTHESIS: the callback registered for message 2.
		void fn_005f1c04( const nDataStore::tBuffer* buffer );
	protected:
		// HYPOTHESIS: what the relay is.
		void* field_44;
	};
}

// HYPOTHESIS: the size, from the caller's allocation.
typedef char nAsyncClientShipProcedures_tGetShipsResponse_size_is_0x48[ sizeof( nAsyncClientShipProcedures::tGetShipsResponse ) == 0x48 ? 1 : -1 ];

#endif
