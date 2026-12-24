//	unsorted/nAsyncClientSupplyDockProcedures__tRepairShipsResponse.h
//
//	Name from the exe's RTTI. The constructor is in its Source/MetaClient unit, the destructor
//	in the .cpp beside this header.

#if !defined( nAsyncClientSupplyDockProcedures__tRepairShipsResponse_h )
#define nAsyncClientSupplyDockProcedures__tRepairShipsResponse_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientSupplyDockProcedures { class tRepairShipsResponse : public nSwitch::tAsyncProcedure
	{
	public:
		// Parameter name from the validate text.
		tRepairShipsResponse( void* relay );
		virtual ~tRepairShipsResponse();
	protected:
		// HYPOTHESIS: what the relay is.
		void* field_44;
	};
}

// HYPOTHESIS: the size, as the other procedures of this kind.
typedef char nAsyncClientSupplyDockProcedures_tRepairShipsResponse_size_is_0x48[ sizeof( nAsyncClientSupplyDockProcedures::tRepairShipsResponse ) == 0x48 ? 1 : -1 ];

#endif
