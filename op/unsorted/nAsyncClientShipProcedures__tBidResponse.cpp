#include "Switch/AsyncProcedure.h"

namespace nAsyncClientShipProcedures
{

	// Name from the exe's RTTI. Only the destructor is declared; the other members are not
	// recovered yet.
	class tBidResponse : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tBidResponse();
	};

};

using namespace nAsyncClientShipProcedures;

// FUNCTION: STARFLEETOP 0x005f18b5
// FUNCTION: STARFLEETOP 0x005f18d1
tBidResponse::~tBidResponse()
{
}
