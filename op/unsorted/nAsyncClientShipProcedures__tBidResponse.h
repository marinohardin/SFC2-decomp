//	unsorted/nAsyncClientShipProcedures__tBidResponse.h
//
//	Name from the exe's RTTI. The constructor is in its Source/MetaClient unit, the destructor
//	in the .cpp beside this header.

#if !defined( nAsyncClientShipProcedures__tBidResponse_h )
#define nAsyncClientShipProcedures__tBidResponse_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientShipProcedures { class tBidResponse : public nSwitch::tAsyncProcedure
	{
	public:
		// Parameter name from the validate text.
		tBidResponse( void* relay );
		virtual ~tBidResponse();
		// HYPOTHESIS: the callback registered for message 4.
		void fn_005f18dc( const nDataStore::tBuffer* buffer );
	protected:
		// HYPOTHESIS: what the relay is.
		void* field_44;
	};
}

// HYPOTHESIS: the size, from the caller's allocation.
typedef char nAsyncClientShipProcedures_tBidResponse_size_is_0x48[ sizeof( nAsyncClientShipProcedures::tBidResponse ) == 0x48 ? 1 : -1 ];

#endif
