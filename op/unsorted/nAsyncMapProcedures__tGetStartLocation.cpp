#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; only the virtual destructor is recovered.
namespace nAsyncMapProcedures { class tGetStartLocation : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetStartLocation();
	};
}

// FUNCTION: STARFLEETOP 0x005ac92b
// FUNCTION: STARFLEETOP 0x005ac947
nAsyncMapProcedures::tGetStartLocation::~tGetStartLocation()
{
}
