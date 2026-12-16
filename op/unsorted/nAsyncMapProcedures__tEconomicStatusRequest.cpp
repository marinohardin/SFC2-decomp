#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; only the virtual destructor is recovered.
namespace nAsyncMapProcedures { class tEconomicStatusRequest : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tEconomicStatusRequest();
	};
}

// FUNCTION: STARFLEETOP 0x005ab6d9
// FUNCTION: STARFLEETOP 0x005ab6f5
nAsyncMapProcedures::tEconomicStatusRequest::~tEconomicStatusRequest()
{
}
