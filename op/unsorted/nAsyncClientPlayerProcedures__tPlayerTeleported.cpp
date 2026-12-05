#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtPlayerTeleported@nAsyncClientPlayerProcedures@@). Only the
// destructor is declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tPlayerTeleported : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tPlayerTeleported();
	};
}

using namespace nAsyncClientPlayerProcedures;

// FUNCTION: STARFLEETOP 0x005fe17c
// FUNCTION: STARFLEETOP 0x005fe198
tPlayerTeleported::~tPlayerTeleported()
{
}
