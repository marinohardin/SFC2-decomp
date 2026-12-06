#include "Switch/AsyncProcedure.h"

// Name from the exe's RTTI (.?AVtCharacterChange@nAsyncClientPlayerProcedures@@). Only the
// destructor is declared yet.
namespace nAsyncClientPlayerProcedures
{
	class tCharacterChange : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tCharacterChange();
	};
}

using namespace nAsyncClientPlayerProcedures;

// FUNCTION: STARFLEETOP 0x005fccbb
// FUNCTION: STARFLEETOP 0x005fccd7
tCharacterChange::~tCharacterChange()
{
}
