//	nAsyncMapProcedures__tEconomicStatusRequest.h
//
//	Name from the exe's RTTI, vftable 0x007b3d78. The constructor is 0x005ab671; scalar deleting
//	destructor 0x005ab6d9, destructor 0x005ab6f5.
//
#if !defined( nAsyncMapProcedures__tEconomicStatusRequest_h )
#define nAsyncMapProcedures__tEconomicStatusRequest_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncMapProcedures { class tEconomicStatusRequest : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
		tEconomicStatusRequest( void* relay );
		virtual ~tEconomicStatusRequest();
		// HYPOTHESIS: the callback for the message the constructor registers, 17.
		void fn_005ab700( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
		void* field_44;
	};
}

#endif
