#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncShipProcedures@@).
namespace nAsyncShipProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
	};
}

using namespace nAsyncShipProcedures;

// FUNCTION: STARFLEETOP 0x005881de
// FUNCTION: STARFLEETOP 0x005881fa
tInitialize::~tInitialize()
{
}
