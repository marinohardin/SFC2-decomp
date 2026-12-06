#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtCharacterReceived@nAsyncClientPlayerListProcedures@@). Only the
// destructor is declared yet.
namespace nAsyncClientPlayerListProcedures
{
	class tCharacterReceived : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterReceived();
	};
}

using namespace nAsyncClientPlayerListProcedures;

// FUNCTION: STARFLEETOP 0x00601dfd
// FUNCTION: STARFLEETOP 0x00601e19
tCharacterReceived::~tCharacterReceived()
{
}
