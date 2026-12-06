#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI. Only the destructor is declared; the other members are not
// recovered yet. The namespace opens on the class's line so tools/manifest.py qualifies it.
namespace nAsyncClientSupplyDockProcedures { class tUpdateStoresResponse : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tUpdateStoresResponse();
	};

};

// FUNCTION: STARFLEETOP 0x005f493d
// FUNCTION: STARFLEETOP 0x005f4959
nAsyncClientSupplyDockProcedures::tUpdateStoresResponse::~tUpdateStoresResponse()
{
}
