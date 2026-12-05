#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; only the virtual destructor is recovered.
namespace nAsyncMapProcedures { class tEconomicReport : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tEconomicReport();
	};
}

// FUNCTION: STARFLEETOP 0x005ab613
// FUNCTION: STARFLEETOP 0x005ab62f
nAsyncMapProcedures::tEconomicReport::~tEconomicReport()
{
}
