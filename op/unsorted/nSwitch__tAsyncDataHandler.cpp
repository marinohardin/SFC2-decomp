// Unit:      unsorted/nSwitch__tAsyncDataHandler.cpp

#include "Switch/AsyncDataHandler.h"

// HYPOTHESIS: only the virtual destructor, which the delete below calls through slot 0; the
// members are declared where they are used, in Switch/AsyncDataHandler.cpp.
namespace nSwitch { class tAsyncDataHandler::tImpl
	{
	public:
		virtual ~tImpl();
	};
}

// FUNCTION: STARFLEETOP 0x0071b5a0
// FUNCTION: STARFLEETOP 0x0071b5c0
nSwitch::tAsyncDataHandler::~tAsyncDataHandler()
{
	delete field_b4;
}
