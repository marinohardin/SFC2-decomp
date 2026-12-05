#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; only the virtual destructor is recovered.
namespace nAsyncMapProcedures { class tGetPoliticalTension : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tGetPoliticalTension();
	};
}

// FUNCTION: STARFLEETOP 0x005ac318
// FUNCTION: STARFLEETOP 0x005ac334
nAsyncMapProcedures::tGetPoliticalTension::~tGetPoliticalTension()
{
}
