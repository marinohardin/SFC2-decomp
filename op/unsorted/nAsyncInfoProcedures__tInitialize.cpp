#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncInfoProcedures@@).
namespace nAsyncInfoProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
	};
}

using namespace nAsyncInfoProcedures;

// FUNCTION: STARFLEETOP 0x005d1353
// FUNCTION: STARFLEETOP 0x005d136f
tInitialize::~tInitialize()
{
}
