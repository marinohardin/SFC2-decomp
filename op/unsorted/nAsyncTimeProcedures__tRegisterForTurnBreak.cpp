#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtRegisterForTurnBreak@nAsyncTimeProcedures@@).
namespace nAsyncTimeProcedures { class tRegisterForTurnBreak : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tRegisterForTurnBreak();
	};
}

// FUNCTION: STARFLEETOP 0x005c5c48
// FUNCTION: STARFLEETOP 0x005c5c64
nAsyncTimeProcedures::tRegisterForTurnBreak::~tRegisterForTurnBreak()
{
}
