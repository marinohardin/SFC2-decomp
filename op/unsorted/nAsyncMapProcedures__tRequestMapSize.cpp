#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; only the virtual destructor is recovered.
namespace nAsyncMapProcedures { class tRequestMapSize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRequestMapSize();
	};
}

// FUNCTION: STARFLEETOP 0x005b32ee
// FUNCTION: STARFLEETOP 0x005b330a
nAsyncMapProcedures::tRequestMapSize::~tRequestMapSize()
{
}
