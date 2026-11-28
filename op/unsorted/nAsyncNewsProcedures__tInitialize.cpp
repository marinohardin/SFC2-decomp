#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncNewsProcedures@@).
namespace nAsyncNewsProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
	};
}

using namespace nAsyncNewsProcedures;

// FUNCTION: STARFLEETOP 0x005a5650
// FUNCTION: STARFLEETOP 0x005a566c
tInitialize::~tInitialize()
{
}
