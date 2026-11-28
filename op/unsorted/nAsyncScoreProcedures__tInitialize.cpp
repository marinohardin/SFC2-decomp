#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncScoreProcedures@@).
namespace nAsyncScoreProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
	};
}

using namespace nAsyncScoreProcedures;

// FUNCTION: STARFLEETOP 0x0059c68d
// FUNCTION: STARFLEETOP 0x0059c6a9
tInitialize::~tInitialize()
{
}
