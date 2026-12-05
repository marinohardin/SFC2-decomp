#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; only the virtual destructor is recovered.
namespace nAsyncMapProcedures { class tProcessMap : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tProcessMap();
	};
}

// FUNCTION: STARFLEETOP 0x005b274c
// FUNCTION: STARFLEETOP 0x005b2768
nAsyncMapProcedures::tProcessMap::~tProcessMap()
{
}
