#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; only the virtual destructor is recovered.
namespace nAsyncMapProcedures { class tRequestMapData : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRequestMapData();
	};
}

// FUNCTION: STARFLEETOP 0x005b2e50
// FUNCTION: STARFLEETOP 0x005b2e6c
nAsyncMapProcedures::tRequestMapData::~tRequestMapData()
{
}
