#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI. Only the destructor is declared; the other members are not
// recovered yet. The namespace opens on the class's line so tools/manifest.py qualifies it.
namespace nAsyncClientSupplyDockProcedures { class tRepairShipsResponse : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRepairShipsResponse();
	};

};

// FUNCTION: STARFLEETOP 0x005f46df
// FUNCTION: STARFLEETOP 0x005f46fb
nAsyncClientSupplyDockProcedures::tRepairShipsResponse::~tRepairShipsResponse()
{
}
