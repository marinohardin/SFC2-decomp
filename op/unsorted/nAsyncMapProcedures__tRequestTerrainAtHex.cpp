#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI; only the virtual destructor is recovered.
namespace nAsyncMapProcedures { class tRequestTerrainAtHex : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRequestTerrainAtHex();
	};
}

// FUNCTION: STARFLEETOP 0x005b352f
// FUNCTION: STARFLEETOP 0x005b354b
nAsyncMapProcedures::tRequestTerrainAtHex::~tRequestTerrainAtHex()
{
}
