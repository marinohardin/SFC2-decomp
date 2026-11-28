#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncClientPlayerListProcedures@@).
namespace nAsyncClientPlayerListProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
	};
}

using namespace nAsyncClientPlayerListProcedures;

// FUNCTION: STARFLEETOP 0x00601fc5
// FUNCTION: STARFLEETOP 0x00601fe1
tInitialize::~tInitialize()
{
}
