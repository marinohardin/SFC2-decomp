#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; only the virtual destructor is recovered.
namespace nAsyncMapProcedures { class tCorrectBaseAIBug : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCorrectBaseAIBug();
	};
}

// FUNCTION: STARFLEETOP 0x005aa6e6
// FUNCTION: STARFLEETOP 0x005aa702
nAsyncMapProcedures::tCorrectBaseAIBug::~tCorrectBaseAIBug()
{
}
