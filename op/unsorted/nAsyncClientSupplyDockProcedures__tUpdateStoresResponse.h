//	unsorted/nAsyncClientSupplyDockProcedures__tUpdateStoresResponse.h
//
//	Name from the exe's RTTI. The constructor is in its Source/MetaClient unit, the destructor
//	in the .cpp beside this header.

#if !defined( nAsyncClientSupplyDockProcedures__tUpdateStoresResponse_h )
#define nAsyncClientSupplyDockProcedures__tUpdateStoresResponse_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientSupplyDockProcedures { class tUpdateStoresResponse : public nSwitch::tAsyncProcedure
	{
	public:
		// Parameter name from the validate text.
		tUpdateStoresResponse( void* relay );
		virtual ~tUpdateStoresResponse();
	protected:
		// HYPOTHESIS: what the relay is.
		void* field_44;
	};
}

// HYPOTHESIS: the size, as the other procedures of this kind.
typedef char nAsyncClientSupplyDockProcedures_tUpdateStoresResponse_size_is_0x48[ sizeof( nAsyncClientSupplyDockProcedures::tUpdateStoresResponse ) == 0x48 ? 1 : -1 ];

#endif
